#!/usr/bin/env python3
"""Rename a symbol everywhere it lives, or fill the type and size of data rows.

tools/build/symbol.py rename OLD NEW [--image IMAGE...] [--local | --scope PATH...] [--source TEXT]
                       [--type T] [--size N] [--dry-run]
tools/build/symbol.py sizes [--write] [--clang CLANG] [--report FILE]
"""

from __future__ import annotations

import sys
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

import argparse
import json
import subprocess
from collections import defaultdict

from bof3.adapters.cli import run_main
from bof3.errors import SymbolError
from bof3.symbols import symtab
from bof3.symbols.context import Context
from bof3.symbols.rename import RenameRequest, rename
from bof3.symbols.sizes import (
    INFERRED,
    Decision,
    coverage,
    decide,
    gap,
    overlaps_next,
    probe,
)


def _rename(ctx: Context, args: argparse.Namespace) -> int:
    done = rename(ctx, RenameRequest(
        args.old, args.new, args.image, args.local, args.scope, args.source, args.type, args.size, args.dry_run,
    ))  # fmt: skip
    if done.applied:
        print(f"renamed {args.old} -> {args.new} in {len(done.files)} files")
    else:
        print("\n".join(done.files))
    return 0


def _splat_type(name: str) -> bool:
    """Return whether Splat takes ``name`` as a row type: its own types, the disassembler's, or a capital."""
    from spimdisasm.common import gKnownTypes
    from splat.util.symbols import splat_sym_types

    return name[0].isupper() or name in splat_sym_types or name in gKnownTypes


def _ranges(root: Path) -> dict[str, tuple[int, int]]:
    """Return each image's ``(load, end)`` address from its layout."""
    from bof3.resolve.layout import read_splat
    from bof3.resolve.registry import load_target_manifests
    from build.emit_images import layout_rows

    ranges = {}
    for target, manifest in load_target_manifests(root).items():
        rows = layout_rows(read_splat(root / manifest.splat)[1])
        ranges[target] = (rows[0][0], rows[-1][0])
    return ranges


def _sizes(ctx: Context, args: argparse.Namespace) -> int:
    from bof3.adapters.config import symbol_files
    from bof3.link.symbols import link_owners, load
    from build.emit_units import rows as unit_rows

    root = ctx.root
    tables = load(root)
    before = coverage(tables)
    wanted = {
        image: [
            e
            for e in rows
            if e.type != "func"
            and (
                not e.type or not e.size or INFERRED in e.source or e.type == "Callback"
            )
        ]
        for image, rows in tables.items()
    }
    jobs = []
    for image, unit, _ in unit_rows(root):
        rows = {}
        for owner in link_owners(root, image):
            for e in wanted.get(owner, ()):
                rows.setdefault(e.name, owner)
        jobs.append((image, unit, [(owner, name) for name, owner in rows.items()]))
    views = probe(root, root / "build" / "symbol-sizes", args.clang, jobs)
    ranges = _ranges(root)
    changes: dict[str, dict[str, dict]] = defaultdict(dict)
    outcome: dict[str, list[str]] = defaultdict(list)
    for image, rows in wanted.items():
        load_at, end = ranges[image]
        for e in rows:
            found = views.get((image, e.name))
            d = (
                decide(found, _splat_type)
                if found
                else Decision("unknown", why="no C declares it")
            )
            if d.verdict in ("function", "conflict"):
                outcome[d.verdict].append(f"{image} {e.name}: {d.why}")
                continue
            if e.size and d.size and d.size != e.size:
                outcome["size differs"].append(
                    f"{image} {e.name}: row 0x{e.size:X}, C 0x{d.size:X}"
                )
                continue
            change = {
                "type": None if e.type else d.type,
                "size": None if e.size else d.size,
            }
            if not e.size and not d.size and not e.alias:
                bytes_ = gap(tables[image], e, end) if e.addr >= load_at else None
                if bytes_:
                    change["size"] = bytes_
                    change["source"] = f"{e.source} {INFERRED}".strip()
                else:
                    outcome["unknown"].append(
                        f"{image} {e.name}: {d.why or 'outside its image'}"
                    )
            if (
                change["size"]
                and not e.alias
                and (hit := overlaps_next(tables[image], e, change["size"]))
            ):
                outcome["overlaps"].append(
                    f"{image} {e.name}: 0x{change['size']:X} bytes reach {hit}"
                )
                change["size"] = None
                change.pop("source", None)
            if any(change.values()):
                changes[image][e.name] = change
    if args.write:
        for path in symbol_files(root):
            text = original = path.read_text(encoding="utf-8")
            for image in symtab_images(text):
                for name, change in changes.get(image, {}).items():
                    text = symtab.update_row(text, image, name, **change) or text
            if text != original:
                path.write_text(text, encoding="utf-8")
    after = coverage(load(root)) if args.write else None
    print(f"data rows before: {before}")
    if after:
        print(f"data rows after:  {after}")
    print(f"rows changed: {sum(map(len, changes.values()))}")
    for verdict, items in sorted(outcome.items()):
        print(f"{verdict}: {len(items)}")
    if args.report:
        args.report.write_text(
            json.dumps(outcome, indent=1, sort_keys=True) + "\n", encoding="utf-8"
        )
    return 0


def symtab_images(text: str) -> list[str]:
    """Return the image ids of the tables in one symbols file."""
    return [line[2:-2] for line in text.split("\n") if line.startswith('["')]


def main(argv: list[str] | None = None, ctx: Context | None = None) -> int:
    """Run one verb."""
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    verbs = parser.add_subparsers(dest="verb", required=True)
    sub = verbs.add_parser("rename", help="rename a function or global")
    sub.add_argument("old")
    sub.add_argument("new")
    sub.add_argument(
        "--image",
        action="append",
        help="a symbols.toml table, such as emi/battle/battle/03; repeat it per image",
    )
    sub.add_argument(
        "--local",
        action="store_true",
        help="only this image's src/ and config/ folders",
    )
    sub.add_argument("--scope", nargs="+", help="only these paths")
    sub.add_argument("--source", help="a description (required for an address name)")
    sub.add_argument("--type")
    sub.add_argument("--size")
    sub.add_argument(
        "--dry-run", action="store_true", help="list the files; change nothing"
    )
    sub.set_defaults(run=_rename)
    sub = verbs.add_parser(
        "sizes",
        help="fill the type and size of data rows from the C, then the address gaps",
    )
    sub.add_argument("--write", action="store_true", help="write config/symbols")
    sub.add_argument("--clang", default="clang", help="a Clang with the mipsel target")
    sub.add_argument("--report", type=Path, help="write each list of rows left as JSON")
    sub.set_defaults(run=_sizes)
    args = parser.parse_args(argv)
    try:
        return args.run(ctx or Context(), args)
    except (symtab.SymtabError, OSError) as error:
        raise SymbolError(f"symbol: {error}") from None
    except subprocess.CalledProcessError as error:
        raise SymbolError(
            f"symbol: {error.stderr.strip() if error.stderr else error}"
        ) from None


if __name__ == "__main__":
    raise SystemExit(run_main(main))
