# bof3-decomp

[![ci](https://github.com/raulcorreia7/bof3-decomp/actions/workflows/ci.yml/badge.svg)](https://github.com/raulcorreia7/bof3-decomp/actions/workflows/ci.yml)
[![License: CC0 1.0](https://img.shields.io/badge/license-CC0--1.0-blue.svg)](LICENSE)

A byte-matching decompilation of *Breath of Fire III* (US, PlayStation, `SLUS-00422`). Every game
function is written in readable C89 that compiles to the original retail machine code with the
period compiler (GCC 2.7.2 PSX with `maspsx`).

## Current status

- **428 / 428** code images reproduce the retail PlayStation binaries byte for byte.
- **0** remaining code-overlay `bin` subsegments.
- Every translation unit also compiles cleanly as portable 64-bit C (`-DTARGET_PSX=0`), powering the
  native PC port available from [bof3-downloads](https://github.com/raulcorreia7/bof3-downloads).

Each function is addressed as `TARGET@0xADDRESS`, for example `exe/slus_004_22@0x8014AA04`. Two
targets can share the same address for unrelated functions.

## Build and verification flow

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

## Two build modes: `TARGET_PSX=1` vs `TARGET_PSX=0`

Game source files stay plain C89 without `#ifdef` clutter. All compiler and platform seams live in
three headers (`include/psx/mem.h`, `include/types.h`, and `include/match/match.h`):

- **`-DTARGET_PSX=1` (matching PS1 build):** Compiles with GCC 2.7.2 PSX (`USE_ASM=1`, matching
  helpers active) to reproduce all 428 retail PS1 binaries byte for byte.
- **`-DTARGET_PSX=0` (portable 64-bit build):** Compiles with modern GCC or Clang (`USE_ASM=0`,
  `AVOID_UB=1` enabled automatically, matching helpers inert) for native 64-bit hosts without
  modifying game source files.

See [docs/portability.md](docs/portability.md) for the memory, type, and `AVOID_UB` rules.

## Requirements

- **OS:** Linux `x86_64` (use WSL2 on Windows).
- **Host tools:** `git`, `curl`, `tar`, `unzip`, `7z`, Python 3.12+,
  [`uv`](https://docs.astral.sh/uv/), a C compiler, CMake 3.24+, and
  [`dprint`](https://dprint.dev/) for Markdown/TOML/JSON formatting. Run `make doctor` (or
  `tools/setup.sh --check`) to see what is missing.
- **Game disc:** Your own dump of the US PlayStation release (`SLUS-00422`): a `.cue` sheet and two
  `.bin` tracks placed in `inputs/external/` ([sizes and hashes](inputs/README.md)).

`make setup` downloads GCC 2.7.2 PSX, `maspsx`, MIPS binutils, and PsyQ 3.7 (each verified by
SHA-256) and installs pinned Ninja, `clang-format`, and `ruff` into `.venv`. Without a disc, you
can still edit code or docs and run the disc-free checks ([Contributing](CONTRIBUTING.md#quickstart)).

## Commands

`make help` lists every target. Each target is a thin wrapper over CMake + Ninja or a script in
`tools/` (`cmake --build build/cmake --target <name>` works without `make`):

| Command               | What it does                                                            |
| --------------------- | ----------------------------------------------------------------------- |
| `make doctor`         | Check required host tools and report anything missing                   |
| `make setup`          | Install toolchains, extract the disc, and configure CMake + Ninja       |
| `make sync`           | Align the initialized submodules with their recorded commits            |
| `make check`          | Build all 428 code images and verify every SHA-1 against retail         |
| `make check-<image>`  | Build and verify one image (for example `make check-exe+slus_004_22`)   |
| `make match FUNC=...` | Compare one function against retail (`FUNC=exe/slus_004_22@0x8015C9CC`) |
| `make archives`       | Repack every EMI archive with the built images in place                 |
| `make disc`           | Rebuild the full disc image and verify all 887 files and both tracks    |
| `make checksums`      | Verify every disc file and built image against `config/disc.toml`       |
| `make test`           | Run Python tool tests via `ctest`                                       |
| `make native`         | Optional: build the game C natively; print what blocks the link         |
| `make format`         | Format C, Python, TOML, and Markdown (`CHECK=1` to verify only)         |
| `make gate`           | Run the full pre-push verification suite                                |

`make setup`, `make archives`, and `make disc` use the included Python disc and EMI tools.
They use the US disc manifest under `config/disc.toml`. The disc rebuild replaces files at their
retail sizes and verifies every file, the CUE sheet, and both tracks. Set `BOF3_CLI` to use an
external `bof3` executable. Re-run `cmake -G Ninja -B build/cmake -S .` after adding or removing
headers or markers.

The repository contains no disc image, game executable, media, or SDK objects. Everything generated
lives under `build/`, `inputs/`, and `toolchains/`, which Git ignores. Never commit or share those
files ([third-party tools](third_party/README.md)).

## Next steps

- [Contributing](CONTRIBUTING.md#workflow): quickstart, workflow, and opening a pull request.
- [Documentation index](docs/README.md): toolchain, matching, naming, layout, portability, and
  subsystems.
- [Tools reference](tools/README.md): routine commands and CMake targets.

## License

[CC0 1.0](LICENSE) for contributor-written code, to the extent contributors own the rights. *Breath
of Fire III* belongs to Capcom; this project claims no rights over Capcom's code, data, or marks.
The PsyQ headers in `include/psyq/` are Sony's, included unmodified for interoperability. See
[NOTICE](NOTICE).
