# Build and verify

How to go from your own disc to 428 matching code images and a rebuilt disc. For every command
and CMake target, see the [tools reference](../tools/README.md).

## Requirements

- **OS:** Linux `x86_64` (use WSL2 on Windows).
- **Host tools:** `git`, `curl`, `tar`, `unzip`, `7z`, Python 3.12+,
  [`uv`](https://docs.astral.sh/uv/), a C compiler, CMake 3.24+, and
  [`dprint`](https://dprint.dev/) for Markdown/TOML/JSON formatting. Run `make doctor` (or
  `tools/setup.sh --check`) to see what is missing.
- **Game disc:** Your own dump of the US PlayStation release (`SLUS-00422`): a `.cue` sheet and two
  `.bin` tracks placed in `inputs/external/` ([sizes and hashes](../inputs/README.md)).

`make setup` downloads GCC 2.7.2 PSX, `maspsx`, MIPS binutils, and PsyQ 3.7 (each verified by
SHA-256) and installs pinned Ninja, `clang-format`, and `ruff` into `.venv`. Without a disc, you
can still edit code or docs and run the disc-free checks ([Contributing](../CONTRIBUTING.md#quickstart)).

## Flow

```mermaid
flowchart LR
    disc["Retail US Disc (SLUS-00422)"]
    setup["make setup (extract, split, configure)"]
    psx["CMake + Ninja (TARGET_PSX=1, GCC 2.7.2 + maspsx)"]
    check["make check (428/428 SHA-1 match)"]
    rebuild["make archives + make disc (887 files + 2 tracks)"]
    native["Native 64-bit Port (TARGET_PSX=0, portable C)"]

    disc --> setup --> psx --> check --> rebuild
    psx -. "same C source" .-> native
```

## Commands

`make help` lists every target. Each target is a thin wrapper over CMake + Ninja or a script in
`tools/` (`cmake --build build/cmake --target <name>` works without `make`):

| Command               | What it does                                                                |
| --------------------- | --------------------------------------------------------------------------- |
| `make doctor`         | Check required host tools and report anything missing                       |
| `make setup`          | Install toolchains, extract the disc, and configure CMake + Ninja           |
| `make sync`           | Align the initialized submodules with their recorded commits                |
| `make build`          | Build every image                                                           |
| `make check`          | Build all 428 code images and verify every SHA-1 against retail             |
| `make check-<image>`  | Check one image or one CMake check (for example `check-exe+slus_004_22`)    |
| `make match FUNC=...` | Compare one function against retail (`FUNC=exe/slus_004_22@0x8015C9CC`)     |
| `make archives`       | Repack every EMI archive with the built images in place                     |
| `make disc`           | Rebuild the full disc image and verify all 887 files and both tracks        |
| `make verify-disc`    | Check your disc dump and its extracted files against the manifest           |
| `make checksums`      | Verify every disc file and built image against `config/disc.toml`           |
| `make report`         | Write `build/report.json`, the status site input (needs `objdiff-cli`)      |
| `make test`           | Run the tool tests (`pytest`, from `setup --dev`)                           |
| `make native`         | Optional: build the game C natively; print what blocks the link             |
| `make format`         | Format C, Python, TOML, and Markdown (`CHECK=1` to verify only)             |
| `make gate`           | Run the full pre-push verification suite (commit first)                     |
| `make clean`          | Remove built objects, images, report, `build.ninja`, and `split-cache.json` |
| `make distclean`      | Also remove the CMake folder and `.venv`; keep disc and toolchains          |

`make setup`, `make archives`, and `make disc` use the included Python disc and EMI tools and the
US disc manifest in `config/disc.toml`. The disc rebuild replaces files at their retail sizes and
verifies every file, the CUE sheet, and both tracks. Set `BOF3_CLI` to use an external `bof3`
executable. Re-run `cmake -G Ninja -B build/cmake -S .` after adding or removing headers or markers.

## Two build modes

Game source files stay plain C89 without `#ifdef` clutter. All compiler and platform seams live in
the seam header folders (`include/platform/`, `include/hooks/`, `include/match/`, plus the thin
`include/types.h` facade):

- **`-DTARGET_PSX=1` (matching PS1 build):** GCC 2.7.2 PSX (`USE_ASM=1`, matching helpers active)
  reproduces all 428 retail PS1 binaries byte for byte.
- **`-DTARGET_PSX=0` (portable 64-bit build):** modern GCC, Clang, or MSVC (`USE_ASM=0`,
  `AVOID_UB=1`, matching helpers inert) builds for native 64-bit hosts without changing game source
  files. `cmake --build build/cmake --target native-smoke` compiles, links, and boots the standalone
  native smoke test.

See [portability](portability.md) for the memory, type, and `AVOID_UB` rules, and
[seams](seams.md) for the PS1 default and native-consumer form of each interface.

## What stays local

The repository contains no disc image, game executable, media, or SDK objects. Everything generated
lives under `build/`, `inputs/`, and `toolchains/`, which Git ignores. Never commit or share those
files ([third-party tools](../third_party/README.md)).
