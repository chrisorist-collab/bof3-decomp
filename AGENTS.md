# Agent rules

bof3-decomp is a 1:1 byte-matching decompilation of *Breath of Fire III* (US, PS1, `SLUS-00422`):
all 428 code images compile to the retail bytes (`TARGET_PSX=1`) and build as portable 64-bit C
(`TARGET_PSX=0`). Preserve every matched function's bytes.

## Branches

| Branch     | Role                                                                   | Consumer                         |
| ---------- | ---------------------------------------------------------------------- | -------------------------------- |
| `main`     | 1:1 matching PS1 C + native-portability baseline                       | `bof3-classic`, release matching |
| `enhanced` | `main` + minimal hook, widescreen, and QoL seams (`config/hooks.toml`) | `bof3-enhanced` only             |

- Land matching, portability, UB, header, build, and shared-doc fixes on `main` first.
- Keep `enhanced` limited to hook, widescreen, and enhanced-only seams; integrate `main` into
  `enhanced` with `git merge`, never rebase.
- **Continuous dogfooding:** `main` is continuously dogfooded by `bof3-classic`, and `enhanced`
  (forward-merged from `main` with minimal mod/port unblock seams) is continuously dogfooded by
  `bof3-enhanced`. Every change must verify **both** `MATCHING=1` (428/428 PS1 retail SHA-1
  byte-match) and `!MATCHING` (native 64-bit build and smoke tests) before landing.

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
- **Domain-focused comments:** Comments and docstrings explain **what** a function, symbol, or
  invariant means in game-domain terms (and **why** when non-obvious); never restate **how** the
  code executes line by line.

## Bug fixes (Boy Scout Rule)

- When fixing a bug or issue in decomp, search the game code and engine for the same pattern or
  root cause and fix every affected occurrence systematically. Add or keep regression coverage,
  and verify 428/428 PS1 matching (`MATCHING=1`) plus native/parity tests (`!MATCHING`).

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

## Verification

Commit changes first (the gate compares commits), then run:

- Full gate (with US disc): `make gate` (runs `tools/pre_push.sh`, all checks in `tools/gate.txt`).
- Single image byte check: `make check-<image>` (with `/` written as `+`).
- Disc-free setup and checks: `tools/setup.sh --dev --no-payloads --no-sdk`, then
  `cmake --build build/cmake --target native-smoke`, `make test`, and `tools/pre_push.sh`.
- Formatting: `make format` (`CHECK=1` to verify only).

## References

- Matching: [docs/matching.md](docs/matching.md)
- Portability and seams: [docs/portability.md](docs/portability.md), [docs/seams.md](docs/seams.md)
- Tool and gate index: [tools/README.md](tools/README.md)

## Workspace, branches, and mods

- Work in your own topic branch and worktree; never edit a shared `main` or `enhanced` checkout
  as a workspace. Keep `third_party/bof3-decomp` checkouts embedded in ports read-only.
- Mods target Enhanced: base hook, widescreen, and mod seams on `enhanced`; keep retail game
  fixes on `main` first and forward-merge `main` into `enhanced` before ports sync.
- Follow [CONTRIBUTING.md](CONTRIBUTING.md) for engineering rules and checks.
