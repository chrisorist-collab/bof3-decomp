# Tools

Every routine task is one command from the repository root. `<image>` is a target id with `/` written
as `+`. The CMake targets run as `cmake --build <build-dir> --target <name>`.

## Tasks

- Set up: `tools/setup.sh --dev` (`--matching`, `--no-payloads`, `--no-sdk`, `--check`)
- Check the disc, extracted files, images: `tools/build/disc.py verify`
- Build and check every image: `cmake --build build/cmake --target check`
- Check one image: `cmake --build build/cmake --target check-<image>`
- List every image's C sources with no disc: `tools/build/emit_units.py [--output FILE]`
- Describe every image with no disc: `tools/build/emit_images.py --output-dir DIR`
- Export or verify the port manifest: `tools/build/port_manifest.py --check`
- Run every check before a push: `cmake --build build/cmake --target pre-push` ([pre-push](#pre-push))
- Compare one function with retail: `tools/match.sh <target>@0x<ADDR>`
- Rename a function or global everywhere: `tools/build/symbol.py rename OLD NEW` ([naming](../docs/naming.md))
- Generate or check the message-id header: `tools/build/message_ids.py` (`--check`, `--rewrite`, `--seed`, `--list`)
- Count readability debt, gate touched files: `tools/checks/quality.py`, `--queue`, `--diff BASE`, `--markdown [--update]`
- Check, list or write address breadcrumbs: `tools/checks/crumbs.py`, `--tsv PATH`, `--fix`
- Check function linkage: `tools/checks/linkage.py [--count]`
- Check plain-C compilation and symbol rows (PSX compiler): `python3 tools/checks/psx_plain.py <build-dir>/plain-flags.txt`
- Check 32-bit host compilation and signature hazards: `tools/checks/host_c32.py [--list] [--count]`
- Check prototype parameter names: `tools/checks/prototypes.py [--list] [--count] [--fix CLASS --skip NAMES]`
- Format: `cmake --build build/cmake --target format` (or `tools/format.sh`)
- Write the progress report: `cmake --build build/cmake --target report`
- Set up a worktree for parallel work: `tools/worktree.sh --from <checkout> [--dir <dir>] <branch>`

### Matching workarounds

Run `tools/checks/quality.py --ledger` for subsystem totals or add `--queue` for individual files.
The quality gate compares each subsystem and column with both `config/kept/workarounds.tsv` and
the merge base once it has a ledger, and rejects a stale `docs/subsystems.md` table or
`config/kept/workarounds.tsv`. Refresh after reductions with
`tools/checks/quality.py --ledger > config/kept/workarounds.tsv` and
`tools/checks/quality.py --markdown --update`. Refreshing cannot excuse a rise.

Counts flag source patterns for review. Only a byte comparison establishes necessity. The existing
quality metrics count matched bodies. Additional columns scan masked C and headers under `src/`.
`call_views` includes matching call helpers and the explicit function pointer casts in `call_casts`.
`magic` counts numeric case labels and bit masks. `externs` counts repeated declarations after the
first in path order. `comma` and `byte_offsets` count grouped comma expressions and constant indices
into byte-pointer locals in matched bodies. Columns overlap.

## Pre-push

`pre_push.sh [BASE_REF]` (CMake target `pre-push`) runs the checks in `tools/gate.txt`, one line each,
and keeps the logs in `build/pre-push/`. Commit first: the checks compare commits, so a tree with
uncommitted changes fails before any check runs. `BASE_REF` defaults to the newest of `public/main`,
`origin/main` and `main`.

| Check           | Fails when                                                                               | Needs    |
| --------------- | ---------------------------------------------------------------------------------------- | -------- |
| `check`         | an image differs from its retail SHA-1                                                   | disc     |
| `check-headers` | a public header does not compile alone                                                   | compiler |
| `objdiff`       | a unit has no compiled object, or the objdiff project cannot be written                  | disc     |
| `native`        | the native host program fails to compile, link, or boot to the first frame boundary      | none     |
| `psx-plain`     | a source does not build as plain C or references a symbol with no row or definition      | compiler |
| `check-tree`    | an added line breaks source-tree rules (asm labels, raw addresses, guards, K&R, enums, `.c` externs) | none     |
| `check-format`  | C, Python, TOML, Markdown or shell scripts fail formatting, type-checking or ShellCheck  | none     |
| `test`          | a tool test fails                                                                        | none     |
| `markers`       | a definition in `src/` lacks one status marker, or a change adds a `NON_MATCHING` draft  | none     |
| `names`         | a new name carries an 8-digit address, a baseline name is gone, or `argN` is added       | none     |
| `linkage`       | a function's `static`/extern linkage or header prototype disagrees with its uses         | none     |
| `host-c32`      | a source fails host 32-bit C compilation or has an unkept signature hazard warning       | compiler |
| `prototypes`    | a prototype omits/mismatches parameter names or uses `f()` without a kept row            | none     |
| `portability`   | a platform `#if`, dialect syntax, or raw address appears outside the seam headers        | none     |
| `crumbs`        | a named definition lacks its `/* func_ADDR */` or `/* D_ADDR */` breadcrumb              | none     |
| `addrs`         | a symbol address recorded on `main` is removed                                           | none     |
| `kept`          | a named helper, define, global, type, member or function is lost or degraded             | none     |
| `matches`       | a `MATCH` function at base is no longer inside `MATCH` C; prints the count at HEAD        | none     |
| `quality`       | a touched file gains casts, fake helpers, `func_`/`D_` names or pasted bodies            | none     |
| `order`          | declarations or symbols in a changed file are out of their recorded order                | none     |
| `include-layers` | a public header includes a higher/peer layer or a format header declares state/code      | none     |
| `message-ids`    | `include/menu/message_ids.h` is stale or a message id is missing from `messages.def`     | none     |
| `port-manifest` | `exports/port_manifest.json` is stale relative to the committed config and sources        | none     |
| `alias-offsets`    | a host interior alias in `include/match/bss_aliases.h` lands at the wrong retail byte offset, or a host `extern` names a fixed-arena or save-image address no image defines | none     |
| `array-sizes`      | a game array has a new empty or literal bound, or a converted dimension remains in `tools/build/array_sizes_exempt.txt` | none |
| `layout-ownership` | a gated image has an unowned data/BSS gap, overlap, or missing symbol size                 | none     |
| `magic-values`     | a non-data C source gains a hex UI coord/frame/step literal, raw UI style/color, raw message offset, or `FAKE_NO_PROTO`, or keeps a stale `config/kept/magic_values.txt` row | none |
| `struct-audit`     | a change adds an unused/duplicate/single-use wrapper type, contiguous loose scalar run, flat `[N][2]` array, or LP64 layout hazard, or keeps a stale `config/kept/struct_audit.txt` row | none |
| `port-seams`       | a source uses a multi-statement/braced inline `PORT(...)`/`FIX(...)` block or an untagged non-retail helper function | none     |
| `branch-hygiene`   | a `HOOK_PROVIDER_ENABLED` guard lacks `#else`, a `HOOK_*` macro call omits `hooks/*.h`, or (`--diff`) `enhanced` drifts outside the seam allowlist | none     |

## Layout

- `tools/harness/`: generic PS1 decompilation build, C-parsing, DMPSX, Splat, and link-script harness.
- `tools/bof3/`: BOF3-specific domain models (EMI/disc catalog, target manifests, layouts, symbols, status, diff report).
- `tools/build/`: build-time, manifest, and developer CLI entrypoints called by CMake and `Makefile`.
- `tools/checks/`: gate and quality checkers listed in `tools/gate.txt`.
- `tools/tests/`: unit tests run by `pytest`.
- `tools/*.sh`: shell entrypoints (`pre_push.sh`, `format.sh`, `setup.sh`, `match.sh`, `worktree.sh`, `check_tree.sh`, `check_configured.sh`, `fetch_verified.sh`, `psyq.sh`).
