# Contributing to bof3-decomp

bof3-decomp is a 100%-matched decompilation of *Breath of Fire III* (US, PlayStation, `SLUS-00422`):
all 428 code images compile to the retail bytes and build cleanly as portable 64-bit C
(`-DTARGET_PSX=0`). A good contribution preserves every matched byte, improves clarity with retail
evidence, and passes `make gate`. Open an issue before a large structural change.

## Quickstart

With a retail US disc dump in `inputs/external/` ([sizes and hashes](inputs/README.md)):

```sh
git clone https://github.com/raulcorreia7/bof3-decomp.git && cd bof3-decomp
make setup
make check
```

Without a disc (docs, tools, naming, portable-C work):

```sh
git clone https://github.com/raulcorreia7/bof3-decomp.git && cd bof3-decomp
tools/setup.sh --dev --no-payloads --no-sdk
make test
```

Keep disc dumps, extracted data, and toolchain artifacts local (Git ignores them). See
[`tools/README.md`](tools/README.md) for the full command reference.

## Workflow

1. **Pick a target.** Browse open issues or run `tools/checks/quality.py --queue` to find
   readability debt. Check [naming](docs/naming.md) and [conventions](docs/conventions.md) before
   inventing names or types.
2. **Make the change.** Rename symbols via `tools/build/symbol.py rename` so symbol rows,
   breadcrumbs, and references update together. If you add or move a `.c` unit or header, re-run
   `cmake -G Ninja -B build/cmake -S .`. If you change symbol names or struct aliases, regenerate
   `exports/port_manifest.json` with `.venv/bin/python tools/build/port_manifest.py`.
3. **Verify and gate.** Run `make check-<image>` (with `/` written as `+`) and `make format gate`
   before pushing.
4. **Commit and open a PR.** Branch from `main` (or `enhanced` only for `bof3-enhanced` hook and
   widescreen seams; general fixes land on `main` first and merge into `enhanced`—see
   [branches](docs/branches.md)). Keep one topic
   per PR, commit as `type(scope): subject` without trailers or tool attribution, fill the
   [pull request template](.github/PULL_REQUEST_TEMPLATE.md) with retail evidence for new names or
   types, and add the `ci` label to trigger CI checks.

Never commit game data, extracted assets, executables, PsyQ objects, analysis databases, or build
output; update generated files through their generator.

## Release cadence

bof3-decomp is source-only and never tags or publishes releases. Accumulate matching changes on
`main` and sync them into downstream ports in substantial batched releases; avoid one-change port
releases unless urgent (security, data loss, or a critical regression). Keep versions and
changelogs coherent per repository.

## Questions and license

Ask in [Discussions](https://github.com/raulcorreia7/bof3-decomp/discussions) or open an
[issue](https://github.com/raulcorreia7/bof3-decomp/issues/new/choose). Security and conduct
reports: [SECURITY.md](SECURITY.md), [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md).

Source is released under [CC0 1.0](LICENSE); third-party components keep their own terms
([NOTICE](NOTICE)).

## Worktrees, branches, and engineering rules

- Work in your own topic branch and Git worktree, not a shared checkout of `main` or `enhanced`.
  Keep `third_party/bof3-decomp` copies inside ports read-only.
- Retail game fixes land through a pull request to `main` here first. After matching and review,
  forward-merge into `enhanced`, then sync into the Classic and Enhanced ports; never keep a
  retail-only fix downstream.
- Mods target Enhanced and base hook/mod work on `enhanced`; pack sources live in
  `bof3-modpacks` and public releases in `bof3-mods`.
- Keep boundaries explicit, interfaces shallow, modules small and cohesive, and subsystems
  composable and replaceable at named seams. Use explicit state machines/data tables for
  lifecycle, validate extension points, use simple domain names without unnecessary
  `Bof3`/`BOF3_` prefixes, and test observable behavior deterministically.
