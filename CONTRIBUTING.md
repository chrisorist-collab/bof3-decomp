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

1. **Pick a target.** Run `tools/build/symbol.py refs` to find high-impact unnamed symbols, or
   browse open issues. Check [naming](docs/naming.md) and [conventions](docs/conventions.md) before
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

## Questions and license

Ask in [Discussions](https://github.com/raulcorreia7/bof3-decomp/discussions) or open an
[issue](https://github.com/raulcorreia7/bof3-decomp/issues/new/choose). Security and conduct
reports: [SECURITY.md](SECURITY.md), [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md).

Source is released under [CC0 1.0](LICENSE); third-party components keep their own terms
([NOTICE](NOTICE)).
