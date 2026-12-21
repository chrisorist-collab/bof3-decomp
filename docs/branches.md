# Branch model (`main` and `enhanced`)

`bof3-decomp` maintains two long-lived branches. Both compile all 428 PS1 code images to exact retail
bytes (`TARGET_PSX=1`, `make check`) and build cleanly as portable 64-bit C (`TARGET_PSX=0`,
`native-smoke`).

| Branch     | Role                                                                   | Downstream consumers             |
| ---------- | ---------------------------------------------------------------------- | -------------------------------- |
| `main`     | 1:1 matching PS1 C, naming, types, UB/portability fixes, shared docs   | `bof3-classic`, release matching |
| `enhanced` | `main` + minimal hook, widescreen, and QoL seams (`config/hooks.toml`) | `bof3-enhanced`                  |

## Responsibilities

### `main`

`main` is the canonical, minimal, retail-faithful baseline. Land all general work here first:

- **Decompilation and readability:** naming `func_80*` functions, `D_80*` globals, and `unk_*`
  struct fields; removing `FAKE_*` workarounds and raw width casts while preserving 100% SHA-1
  byte match.
- **Types and headers:** struct layouts, `ASSERT_SIZE`/`ASSERT_OFFSET` checks, `include/` cleanup,
  and regenerated `exports/port_manifest.json`.
- **Portability and UB:** cross-OS CMake/header fixes (Linux, macOS, Windows MSVC/MinGW/Clang),
  64-bit pointer-width safety, strict-aliasing fixes, and guarded retail defects (`AVOID_UB` +
  `config/kept/portability.toml`).
- **Build, tooling, and shared docs:** `Makefile`, `CMakeLists.txt`, `cmake/`, `tools/`, and
  shared documentation under `docs/`.

Do not land `bof3-enhanced`-only gameplay hooks, widescreen extensions, or QoL seams directly on
`main`.

### `enhanced`

`enhanced` tracks `main` and carries only the minimal opt-in compile-time seams needed by
`bof3-enhanced` (mod hooks in `include/hooks/mods.h`, `include/hooks/text.h` and `config/hooks.toml`,
widescreen culling/layout seams, and QoL hooks). Every seam on `enhanced` must remain inert when
`TARGET_PSX=1` (`MATCHING=1`) so `enhanced` stays 100% byte-matching with retail.

## Dogfooding `main` into `enhanced`

Whenever changes land on `main`, integrate them forward into `enhanced` with a merge commit—never
rebase `enhanced` onto `main`, and never cherry-pick around the merge history:

```sh
git fetch origin
git checkout -b merge/main-into-enhanced origin/enhanced
git merge origin/main
```

1. Resolve any conflicts in favor of keeping `main`'s cleanups/renames while preserving
   `enhanced`'s hook/widescreen seams (update seam call sites to use the new symbol names).
2. Regenerate any derived manifests if symbol names or hooks changed:
   - `.venv/bin/python tools/build/port_manifest.py`
3. Verify the full gate on the merged branch:
   - `make format`
   - `make gate` (428/428 PS1 SHA-1 checks, `native-smoke`, `quality.py`, `portability.py`, and
     tool tests)
4. Push the merge branch and open a PR targeting `enhanced` with the `ci` label, wait for CI to
   pass, and merge it.
