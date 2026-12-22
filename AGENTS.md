# Agent rules

bof3-decomp is a 1:1 byte-matching decompilation of *Breath of Fire III* (US, PS1, `SLUS-00422`):
all 428 code images compile to the retail bytes (`TARGET_PSX=1`) and build as portable 64-bit C
(`TARGET_PSX=0`). Preserve every matched function's bytes.

## Branches

| Branch     | Role                                                                   | Consumer                         |
| ---------- | ---------------------------------------------------------------------- | -------------------------------- |
| `main`     | 1:1 matching PS1 C + native-portability baseline                       | `bof3-classic`, release matching |
| `enhanced` | `main` + minimal hook, widescreen, and QoL seams (`config/hooks.toml`) | `bof3-enhanced` only             |

`config/hooks.toml`, `include/hooks/mods.h`, and `include/hooks/text.h` live on `enhanced`, not on
`main`.

- Land matching, portability, UB, header, build, and shared-doc fixes on `main` first.
- Keep `enhanced` limited to hook, widescreen, and enhanced-only seams; integrate `main` into
  `enhanced` with `git merge`, never rebase.
- **Continuous dogfooding:** `main` is continuously dogfooded by `bof3-classic`, and `enhanced`
  (forward-merged from `main` with minimal mod/port unblock seams) is continuously dogfooded by
  `bof3-enhanced`. Verify both `MATCHING=1` (428/428 PS1 retail SHA-1 byte-match) and `!MATCHING`
  (native 64-bit build and smoke tests) before landing.

## Code style and seam hygiene

- **No multi-statement inline `PORT(...)`/`FIX(...)` blocks:** Encapsulate every non-matching
  portability or bugfix seam behind a semantic named helper or seam macro (in `include/platform/`
  or the owning header) so retail function bodies stay clean single readable statements
  (`tools/checks/port_seams.py`).
- **Explicit retail vs non-retail provenance:** Original PS1 retail definitions carry `MATCH`
  (`tools/checks/markers.py`). Every non-retail helper definition (in `include/platform/`,
  `include/hooks/`, or non-retail `#if` branches) must prefix its signature with a zero-cost
  provenance qualifier: `PORT_HELPER`, `FIX_HELPER`, `SEAM_HELPER`, or `MOD_HELPER`
  (`include/platform/attributes.h`, enforced by `tools/checks/port_seams.py`).
- **Domain-focused comments:** Comments and docstrings explain what a function, symbol, or
  invariant means in game-domain terms (and why when non-obvious); never restate how the code
  executes line by line.

## Bug fixes

When fixing a bug or issue, search the game code and engine for the same pattern or root cause and
fix every affected occurrence systematically. Add or keep regression coverage, and verify 428/428
PS1 matching (`MATCHING=1`) plus native/parity tests (`!MATCHING`).

## Subsystem owners and entry points

All 428 images are configured under `config/exe/*/splat.yaml` and `config/emi/**/splat.yaml`. The
full table of records, declaring headers, shared helpers, and the generated debt ledger lives in
[docs/subsystems.md](docs/subsystems.md).

- **Engine modules (`src/engine/`):** `actor` (actors, motion, ops, scripts, tasks), `area` (area
  engine, actions, collision, encounters, maps), `camera`, `cd` (drive, LZ77), `emi` (loader),
  `game/00` (base game image data and handlers), `gfx` (fades, palettes, primitives), `input`
  (pad), `party` (characters, items, party), `sdk`, `slus` (main executable data and units),
  `sound` (SE, VAB, XA), `state` (battle, mode, progress, scene), `sys` (boot, flags, math), `ui`
  (menu, message, message answers, text), `worldmap`.
- **Standalone and shared:** `src/logo/` (logo executable), `src/shared/` (`.inc.c` bodies shared
  by two or more overlay groups).
- **Overlays (`src/overlays/`):** `area` (`area175` to `area185` count as Fairy Village), `battle`
  (`battle`, `batl_end`, `batl_ovr`), `bmagic` (`magic<NNN>`), `boss` (`boss<NNN>`), `commu`
  (`commu00` to `commu05`), `menu` (`bate`, `shisu`, `shop`, `sisyou`, `start`), `plchar`,
  `scenario` (`scena<NN>`, `sce<NN>ef<N>`), `title` (`game` slot 1).

Primary entry points:

- **Main executable (`exe/slus_004_22`, `0x80096800`):** `SYS_Main` in
  `src/engine/sys/boot/boot.c` initializes the runtime, runs the logo player, registers
  `SYS_StartFrontend` (`src/engine/sys/boot/sys_frontend.c`), and enters the frame loop.
- **Logo executable (`exe/logo`, separate address space):** `__SN_ENTRY_POINT` in
  `src/logo/__SN_ENTRY_POINT.c` clears BSS and tail-jumps to `Logo_Main` in `src/logo/playback.c`.
- **Resident base overlay (`emi/etc/game/00`, `0x80195800`):** loaded by `SYS_EnterFrontend` in
  `src/engine/sys/boot/sys_frontend.c`; owns shared record tables referenced by scene overlays
  (`config/link.toml`).

## Matching and decompilation workflow

Functions are addressed as `TARGET@0xADDRESS` (for example `exe/slus_004_22@0x8014AA04`).

1. Pick a target from open issues or `tools/checks/quality.py --queue`, and inspect it against
   retail with `make match FUNC=TARGET@0xADDRESS` (`tools/match.sh`).
2. Follow [docs/naming.md](docs/naming.md), [docs/conventions.md](docs/conventions.md),
   [docs/layout.md](docs/layout.md), and [docs/units.md](docs/units.md); rename symbols with
   `tools/build/symbol.py rename OLD NEW` so rows, breadcrumbs, and references move together.
3. Re-run `cmake -G Ninja -B build/cmake -S .` after adding or moving a header, `.c` unit, or
   `asm/<target>/hand/<unit>.s` file. Regenerate `exports/port_manifest.json` with
   `.venv/bin/python tools/build/port_manifest.py` after symbol or struct-alias changes.
4. Check the changed image with `make check-<image>` (write `/` as `+`), then commit and run the
   gate checks. See [docs/matching.md](docs/matching.md) for diagnosis and GCC 2.7.2 tactics.

## Native and port headers

Game code stays plain C89 without platform `#ifdef` blocks; platform differences live in the seam
folders (details in [docs/portability.md](docs/portability.md) and [docs/seams.md](docs/seams.md)):

- **Build axes:** `include/platform/config.h` defines `TARGET_PSX`, `PSX_ABI`, `MATCHING`,
  `USE_ASM`, `AVOID_UB`, and `DECOMP_FEATURE_WIDESCREEN`.
- **Umbrella headers:** `include/types.h` (types and assertions facade), `include/common.h` (base
  helpers, platform/mem/match seams), and `include/game.h` (shared game systems and resident
  declarations).
- **Platform headers (`include/platform/`):** `platform.h`, `types.h`, `mem.h`, `sdk.h`,
  `attributes.h`, `seams.h`, `runtime.h`, `assert.h`, plus `psx/` (with unmodified PsyQ 3.7 headers
  under `include/platform/psx/psyq/`) and `native/` backends.
- **Host hooks (`include/hooks/` on `main`):** `hooks.h`, `gameplay.h`, `overlay.h`, `runtime.h`,
  and `viewport.h`.
- **Matching helpers (`include/match/`):** `match.h` (`FAKE_DECL_*` and matching macros) and
  `bss_aliases.h` (host interior aliases).

## Verification

Commit changes first (the gate compares commits), then run the matching checks from
[tools/README.md#pre-push](tools/README.md#pre-push) (source of truth: `tools/gate.txt`):

- Full gate (with US disc): `make gate` (runs `tools/pre_push.sh`, all checks in `tools/gate.txt`).
- Single image byte check: `make check-<image>` (with `/` written as `+`).
- Disc-free setup and checks: `tools/setup.sh --dev --no-payloads --no-sdk`, then
  `cmake --build build/cmake --target native-smoke`, `make test`, and `tools/pre_push.sh`.
- Formatting, lint, type-check, and ShellCheck: `make format` (`CHECK=1` to verify only) or
  `dprint check` for Markdown, TOML, and JSON alone.
- Cross-target compile probe: `python3 tools/checks/native_clang.py build/cmake <triple>`.

## Public repository relationships

`bof3-decomp` is source-only and never tags or publishes releases.

- `bof3-classic` consumes `main` (1:1 retail matching baseline).
- `bof3-enhanced` consumes `enhanced` (forward-merged from `main` plus hook and widescreen seams).
- `bof3-modpacks` holds mod pack sources; `bof3-mods` holds public mod releases (targeting
  Enhanced).
- `bof3-downloads` distributes player builds; `bof3-tools`, `bof3-player`, `bof3-wiki`, and
  `bof3-status` are companion public repositories.

## Known limitations

- **Compiler residual:** `exe/slus_004_22@0x80162B08` has a delay-slot difference in raw GCC 2.7.2
  `cc1` output ([toolchain](docs/toolchain.md#known-compiler-residuals)).
- **Assembly-linked units:** the SLUS LZ77 stream decoder (`LZ77_DecodeBegin`, `LZ77_DecodeStep`,
  `LZ77_RestoreRegisters`, `LZ77_CopyBytes`) and `src/logo/__SN_ENTRY_POINT.c` link assembly under
  `#if USE_ASM` with C89 models under `#else`.
- **Assembler fork:** `third_party/maspsx` requires the `aspsx-div-branch-delay-nop` fix
  ([toolchain](docs/toolchain.md#maspsx-fork-rationale)).
- **SDK signature exception:** `src/engine/sdk/SpuGetKeyStatus.c` stays listed in
  `config/kept/portability.toml` (`direct-sdk`) for its verbatim PsyQ `long`/`unsigned long`
  signature against host `int32_t`/`uint32_t`.
- **Guarded retail defects:** retail UB kept for byte-matching sits behind `AVOID_UB` and is
  tracked in `config/kept/portability.toml`; matching builds preserve the original defect.
- **Local-only disc checks:** CI runs disc-free checks only; `make check` and `make disc` require a
  local US disc dump ([docs/ci.md](docs/ci.md)).
- **Cross-CPU probe scope:** `tools/checks/native_clang.py` checks code generation and type layout
  only, not linking or runtime execution ([docs/portability.md](docs/portability.md#checking-another-cpu)).
- **External tools:** no game data, SDK objects, or prebuilt binaries are tracked; `objdiff-cli`
  and Rizin are external tools not installed by `tools/setup.sh` ([third_party/README.md](third_party/README.md)).

## Git and pull requests

- Public repository: land all changes through pull requests. Never push directly to `main`, and
  never amend, force-push, rebase, or stash.
- PR titles must follow `type(scope): subject` (no final period); PR bodies must have `## What`,
  `## Why`, and `## Checks` in that order (`tools/checks/pr.py`). Add the `ci` label to trigger CI.
- Never commit copyrighted disc data, extracted assets, PsyQ binaries, private runner labels, or
  tool/model attribution.
- Never read another decompilation of this game. The one exception is the decompilation of the 2001
  PC port (`github.com/kerokline/BreathOfFire3PCPort`), as a guide to structure only.
- Only the owner adds a `Match-Removed` line.

## Workspace, branches, and mods

- Work in your own topic branch and worktree; never edit a shared `main` or `enhanced` checkout
  as a workspace. Keep `third_party/bof3-decomp` checkouts embedded in ports read-only.
- Mods target Enhanced: base hook, widescreen, and mod seams on `enhanced`; keep retail game
  fixes on `main` first and forward-merge `main` into `enhanced` before ports sync.
- Follow [CONTRIBUTING.md](CONTRIBUTING.md) for engineering rules and checks.

## References

- Index and LLM map: [docs/README.md](docs/README.md), [llms.txt](llms.txt)
- Matching: [docs/matching.md](docs/matching.md)
- Portability and seams: [docs/portability.md](docs/portability.md), [docs/seams.md](docs/seams.md)
- Tool and gate index: [tools/README.md](tools/README.md)
