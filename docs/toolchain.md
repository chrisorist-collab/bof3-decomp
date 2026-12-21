# Toolchain

Compiler identity, build graph mechanics, inline RTL behavior, and PsyQ specifics. For routine
commands see [`tools/README.md`](../tools/README.md).

## Configure Decomp from a host build

In a CMake 3.24 project with C enabled, prepare the sources once per output directory.
Use the same CMake directory for preparation and target creation so each wrapper keeps
its source file's include directory. Supply a PsyQ provider target and, optionally, a
header to include before each image's prefix.

```cmake
include("${decomp}/cmake/native.cmake")
decomp_prepare(game PYTHON "${Python3_EXECUTABLE}" OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/decomp")
add_library(game_objects OBJECT)
decomp_target_game(game_objects game PROVIDER compat PRELUDE "${CMAKE_CURRENT_SOURCE_DIR}/port.h")
add_library(slots OBJECT)
decomp_target_slots(slots game)
```

The game target uses C90 extensions, unsigned `char`, `TARGET_PSX=0`, `LANGUAGE_C` and
`_LANGUAGE_C`. GCC and Clang use `-fwrapv` for signed arithmetic. MSVC uses `/J` for
unsigned `char`. The caller controls diagnostics, optimization, architecture and linkage.
Keep the slots target separate from game headers and link it once. To build a second
variant, call `decomp_target_game` on a second target and set its private definitions.

The prefix above gives `game_MODULES` (image IDs), `game_SOURCES`, `game_INCLUDE_DIRS`,
`game_HEADERS`, `game_SLOTS_SOURCE` and `game_SLOTS_INCLUDE_DIR`. Use
`decomp_module_sources(units game <image-id>)` for one image's ordered sources and
`decomp_source(unit game <image-id> <path-relative-to-src>)` for one wrapper.
`MODULES <image-id> ...` limits compilation. Other images may still be needed to link.

### Legacy subdirectory builds

Set `BOF3_DECOMP_GENERATOR_PYTHON` to the interpreter or launcher for the generators before
calling `add_subdirectory`. A parent that wraps Python must keep the interpreter and launcher in
separate variables. `BOF3_DECOMP_BUILD_PSX` defaults to on for a standalone build and off for a
subdirectory. The `BOF3_DECOMP_NATIVE_*` options in [native.cmake](../cmake/native.cmake) select
the host SDK, prelude, compiler settings and optional widescreen objects.

When upgrading an older build, update the parent and presets to these names and repeat the
configure command with `--fresh`. CMake rejects obsolete settings before running the generators.

## Reconfigure triggers

`tools/build/split.py` runs at CMake configure time and emits Ninja edges into `build/cmake/` (each
object is flattened with `+`, e.g. `src+a+b.c.o`, so tracked paths must never contain `+`).

Re-run `cmake -G Ninja -B build/cmake -S .` manually after adding:

- a header (`check-headers` reports it);
- an `asm/<target>/hand/<unit>.s` file (until reconfigured, it does not enter the build graph).

CMake auto-reconfigures when you edit `splat.yaml`, `target.toml`, `link.toml`, `symbols/*.toml`, a
Python module imported by `tools/build/split.py`, or a source whose match marker controls a placed
section. Other `config/` files (`address_names.toml`, `disc.toml`, `sdk_units.jsonl`) do not trigger
reconfigure.

## Compiler chain and identity

Every unit builds with the same compiler and flags:

- **Compiler:** `toolchains/gcc-2.7.2-psx/cc1` (from `decompals/old-gcc` 0.13, sha256
  `11f093cbb18b9ef1…cdb`), reporting `GNU C version 2.7.2 [AL 1.1, MM 40] Sony Playstation`.
- **Flags:** `-O2 -G0 -funsigned-char -msoft-float -gcoff -Wa,--aspsx-version=2.56,--expand-div`
  (recorded in `build/cmake/cflags.txt`; use these with `TARGET_PSX=1` on `decomp.me`).
- **Driver:** `tools/harness/cc.py` runs GCC 2.7.2 PSX → `third_party/maspsx` → `dmpsx.py` → GNU `as`, with
  a direct-mode object cache in `~/.cache/bof3-cc` (`BOF3_CC_CACHE=0` disables it). The direct
  index watches the source, dependency files and include directories so unchanged units skip
  preprocessing. The `psx-plain` and `host-c32` checks use the same direct index for their cached
  compile results.
- **Link symbols:** `tools/build/link_symbols.py --all` resolves every image's link script in one
  process pool; CMake invokes it as one restat custom command and only rewrites changed scripts.
- **Parity:** PsyQ 4.0 `CC1PSX.EXE` (`2.7.2.SN32.3.7.0002 [AL 1.1, MM 40]`) emits identical bytes to
  our `cc1` on all 263 functions carrying helpers or drafts. GCC 2.6.3 matches only 43/253; 2.8.x
  matches 1; 2.95.2 matches 0. Real ASPSX 2.56 matches maspsx + GNU `as` on 1,628/1,651 units.
- **Global `--expand-div`:** retail expands every `div`/`divu` with zero-divisor (`bnez`/`break 7`)
  and overflow (`break 6`) guards; code without division is unaffected. Never rewrite C to fake
  assembler expansion.

### Known compiler residuals

- `exe/slus_004_22@0x80162B08`: GCC's delay-slot reorganization moves the common return into the
  jump delay slot in raw `cc1` output (not caused by maspsx/ASPSX).
- SLUS LZ77 stream decoder (`LZ77_DecodeBegin`, `LZ77_DecodeStep`, `LZ77_RestoreRegisters`,
  `LZ77_CopyBytes`): no exact C match under any tested GCC version; linked as `#if USE_ASM` with a
  C89 model in `#else`.

### `maspsx` fork rationale

`third_party/maspsx` is pinned to `raulcorreia7/maspsx` branch `aspsx-div-branch-delay-nop` (upstream
`mkst/maspsx` `2ef6e9c` + 2 lines). When `div` is followed by a branch on the quotient and then
`multu`, upstream drops the branch delay-slot `nop` and places `multu` in the slot; retail ASPSX
2.56 emits `mflo, nop, bgtz, nop, multu` (see `emi/battle/battle/03@0x801E5E2C`,
`Battle_StartDamageNumber`). `tools/tests/test_maspsx_pin.py` guards against dropping this fix.

## Inline functions and byte identity

GCC 2.7.2 integrates an inline function's saved RTL (not its text): each argument is evaluated once
into a new pseudo register, and `inline` bypasses the size heuristic. Measured under GCC 2.7.2-psx
`-O2`:

| Pattern                                                        | Effect on retail bytes                       |
| -------------------------------------------------------------- | -------------------------------------------- |
| Constant, scalar, or local args; ignored result; nested inline | Identical bytes                              |
| Global read directly inside the inline body                    | Identical bytes                              |
| Function-defining macro                                        | Identical bytes                              |
| Global pointer passed as an arg and used after a call          | Kept in `$s0`; stack frame grows             |
| `volatile` arg read twice in original code                     | Evaluated once; different memory accesses    |
| Parameter assigned inside the body                             | Writes local copy, not caller's object       |
| Same statements in a `do { } while (0)` macro                  | Different scheduling (extra block note)      |
| Value arg used after a branch, loop, or join                   | Held in register; literal store/offset moves |
| Non-volatile local `p = &GLOBAL` inside the body               | Folded into each access; shared base lost    |

Therefore: an inline should read its own globals and take values (not pointers held across calls),
and preserve `volatile` access counts. Because GCC 2.7.2 does no constant propagation across basic
blocks, twins whose argument is used after the first branch need a statement macro instead.

## PsyQ 3.7

Retail linked PsyQ 3.7 for every runtime library (both executables carry SCE 3.7 version word
`DA 94 37 00`). `exe/slus_004_22` and `exe/logo` link all SDK code; overlays link none and call the
main executable.

- `include/platform/psx/psyq/` holds the unmodified PsyQ 3.7 `INCLUDE/` tree (included via `-isystem include/platform/psx/psyq`).
  Never edit SDK headers; put game-only additions in `include/platform/sdk.h`.
- `config/sdk_units.jsonl` tracks all SDK units (JSON Lines: one object per line, UTF-8, fixed key
  order). Reproducible SDK members are `o` rows in `splat.yaml` (`toolchains/psyq/3.7/<lib>/<member>`);
  BIOS thunks and bss-owning members stay `asm` rows. No SDK function has a `.c` file in `src/`.
- **`SECTOR_SIZE` vs `EMI_SECTOR_SIZE`:** PsyQ's `CdGetSector` counts **32-bit words**, so PsyQ
  `SECTOR_SIZE` is `512` (words), whereas BoF3's `EMI_SECTOR_SIZE` in `include/sys/emi.h` is `0x800`
  (2048 bytes). Only promote `0x200` or `>> 11` once each caller's unit is match-validated.

## Matching helpers

`tools/setup.sh --matching` initializes the `third_party/m2c`, `third_party/asm-differ` and
`third_party/decomp-permuter` submodules and installs the Python `matching` group.
`tools/match.sh` compares one function's compiled bytes with retail; `make match` wraps it.
`make report` and `tools/build/objdiff_config.py` need an external `objdiff-cli` on `PATH`
(`bin/internal/find-tool` resolves it); `tools/setup.sh` does not install it. Optional disassembly
tools such as Rizin are external as well.
