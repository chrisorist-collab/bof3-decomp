#!/usr/bin/env python3
"""`check-prototypes`: every prototype names its parameters as its definition does (no disc, no compiler needed).

Sites, one per (file, function, class); the SDK headers in include/platform/psx/psyq/ are the library's own and are skipped:

- unnamed: a prototype or definition with a parameter that has no name.
- name-differs: a prototype whose parameter names are not those of the definition it declares (the definition's names
  are the truth; types that differ are check_sources' `signature_differs`).
- placeholder: a parameter called `argN`, `aN` or `param_N`, or `unused*` where the body reads it.
- empty-parens: a declaration written `f()`: unprototyped, so the caller promotes narrow arguments; write `(void)` or the
  full list. A definition written with empty parentheses is the same.

A site must be a row of config/kept/prototypes.toml (`file`, `name`, `kind`, `reason`). A site with no entry, an
entry with no reason and an entry for a site that no longer exists each fail the check, so the list only shrinks. A reason
that starts with `pending` marks a family not processed yet; the check lists those by family.
`--fix` rewrites prototypes from their definition (unnamed, name-differs, empty-parens); the build then decides per site.

Usage: tools/checks/prototypes.py [--list] [--count] [--fix [CLASS ...]]
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import Counter
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.core.paths import ROOT
from harness import cparse as ctext
from harness import cparse as decls
from harness.kept_toml import entries

KEPT = "config/kept/prototypes.toml"
CLASSES = ("unnamed", "name-differs", "placeholder", "empty-parens")
PLACEHOLDER = re.compile(r"^(?:arg\d+|a\d+|param_\d+)$")
NAMED_POINTER = re.compile(r"\(\s*\*\s*\w+\s*\)")
UNUSED = re.compile(r"^unused\w*$")
FAMILY = re.compile(r"^src/(?:overlays/)?([a-z0-9]+)(?:/|$)")
SKIP = ("include/platform/psx/psyq/",)

Site = tuple[str, str, str]


def family(path: str) -> str:
    """Return the family a file belongs to: its overlay or engine directory."""
    m = FAMILY.match(path)
    return m[1] if m else "other"


def _named(d: decls.Decl) -> list[tuple[str, str]]:
    return [(t, n) for t, n in d.params if t not in ("void", "...")]


def _body(tree: decls.Tree, d: decls.Decl, name: str) -> str:
    """Return the masked text of a definition's body, or an empty string."""
    text = tree.stripped[d.file]
    start = _locate(text, d, name)
    if start is None:
        return ""
    i = text.find("{", start[1])
    if i < 0:
        return ""
    end = decls.matching_brace(text, i)
    return text[i : end + 1] if end >= 0 else ""


def _locate(text: str, d: decls.Decl, name: str) -> tuple[int, int] | None:
    """Return the span of a declaration's parameter text (inside the parentheses) in the masked text."""
    offset = sum(len(x) + 1 for x in text.split("\n")[: d.line - 1])
    m = re.compile(r"\b" + re.escape(name) + r"\s*\(").search(text, offset)
    if not m:
        return None
    depth, i = 1, m.end()
    while i < len(text) and depth:
        depth += text[i] == "("
        depth -= text[i] == ")"
        i += 1
    return (m.end(), i - 1) if depth == 0 else None


def _raw(stripped: str, raw: str, pos: int) -> int:
    """Return the offset in the raw text of an offset in the stripped text (same lines and columns)."""
    line = stripped.count("\n", 0, pos)
    col = pos - (stripped.rfind("\n", 0, pos) + 1)
    starts = 0
    for _ in range(line):
        starts = raw.index("\n", starts) + 1
    return starts + col


def find(texts: dict[str, str]) -> tuple[dict[Site, str], decls.Tree]:
    """Return site -> first detail for a tree of files."""
    tree = decls.Tree({n: t for n, t in texts.items() if not n.startswith(SKIP)})
    views = tree.views()
    found: dict[Site, str] = {}

    def add(file: str, name: str, cls: str, detail: str) -> None:
        found.setdefault((file, name, cls), detail)

    for name, group in tree.decls.items():
        if name.isupper() or name == "__asm__" or name == "asm":
            continue
        defs = [d for d in group if d.kind == "def"]
        for d in group:
            if d.unspecified:
                add(d.file, name, "empty-parens", f"{d.ret} {name}()")
                continue
            params = _named(d)
            if any(not n and not NAMED_POINTER.search(t) for t, n in params):
                add(d.file, name, "unnamed", f"line {d.line}")
            for _, n in params:
                if PLACEHOLDER.match(n):
                    add(d.file, name, "placeholder", f"line {d.line}: {n}")
            if d.kind == "def":
                body = _body(tree, d, name)
                for _, n in params:
                    if UNUSED.match(n) and re.search(r"\b" + n + r"\b", body):
                        add(d.file, name, "placeholder", f"line {d.line}: {n} is read")
            elif defs:
                owner = _owner(d, defs, views)
                if owner and not owner.unspecified and _same_types(owner, d):
                    mine = [n for _, n in params]
                    theirs = [n for _, n in _named(owner)]
                    if all(mine) and mine != theirs:
                        add(
                            d.file,
                            name,
                            "name-differs",
                            f"line {d.line}: {mine} vs {theirs}",
                        )
    return found, tree


def _owner(
    p: decls.Decl, defs: list[decls.Decl], views: dict[str, list[set[str]]]
) -> decls.Decl | None:
    sees = set().union(*views[p.file])
    owners = [d for d in defs if decls._owns(d, p, sees)]
    shapes = {tuple(d.params) for d in owners}
    return owners[0] if owners and len(shapes) == 1 else None


def _same_types(d: decls.Decl, p: decls.Decl) -> bool:
    return d.ret == p.ret and [t for t, _ in _named(d)] == [t for t, _ in _named(p)]


def kept_rows(text: str) -> tuple[dict[Site, str], list[str]]:
    """Return site -> reason and the entries that name no reason."""
    rows, bad = entries(text, KEPT, ("file", "kind", "reason"))
    return {
        (r["file"], r.get("name", "-"), r["kind"]): r["reason"].strip() for r in rows
    }, bad


def judge(found: dict[Site, str], kept_text: str) -> tuple[list[str], list[str]]:
    """Return the hits and the notes: each site needs a kept row that says why."""
    kept, hits = kept_rows(kept_text)
    pending: Counter[str] = Counter()
    held: Counter[str] = Counter()
    for site, detail in sorted(found.items()):
        file, name, cls = site
        if site not in kept:
            hits.append(f"{file}: {name}: {cls}: {detail}")
        elif kept[site].startswith("pending"):
            pending[family(file)] += 1
        else:
            held[family(file)] += 1
    for file, name, cls in sorted(set(kept) - set(found)):
        hits.append(f"{KEPT}: stale row: {file} {name} {cls} no longer a site")
    notes = [f"kept {n}: {c} sites" for n, c in sorted(held.items())]
    notes += [f"pending {n}: {c} sites" for n, c in sorted(pending.items())]
    return hits, notes


def fix(
    texts: dict[str, str], classes: tuple[str, ...], skip: frozenset[str] = frozenset()
) -> dict[str, str]:
    """Return the changed files: prototypes rewritten with their definition's parameter list."""
    found, tree = find(texts)
    views = tree.views()
    edits: dict[str, list[tuple[int, int, str]]] = {}
    for (file, name, cls), _ in sorted(found.items()):
        if cls not in classes or cls == "placeholder" or name in skip:
            continue
        group = tree.decls[name]
        defs = [d for d in group if d.kind == "def"]
        for p in (d for d in group if d.kind == "proto" and d.file == file):
            owner = _owner(p, defs, views)
            if not owner or owner.unspecified and not p.unspecified:
                continue
            if cls != "empty-parens" and not _same_types(owner, p):
                continue
            if cls == "empty-parens" and (p.ret != owner.ret or not p.unspecified):
                continue
            span = _locate(tree.stripped[file], p, name)
            dspan = _locate(tree.stripped[owner.file], owner, name)
            if not span or not dspan:
                continue
            a = _raw(tree.stripped[owner.file], texts[owner.file], dspan[0])
            b = _raw(tree.stripped[owner.file], texts[owner.file], dspan[1])
            new = texts[owner.file][a:b].strip()
            new = re.sub(r"\s*\n\s*", " ", new) or "void"
            lo = _raw(tree.stripped[file], texts[file], span[0])
            hi = _raw(tree.stripped[file], texts[file], span[1])
            edits.setdefault(file, []).append((lo, hi, new))
    out = {}
    for file, spans in edits.items():
        text = texts[file]
        for a, b, new in sorted(set(spans), reverse=True):
            text = text[:a] + new + text[b:]
        if text != texts[file]:
            out[file] = text
    return out


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--list", action="store_true", help="print every site as a row")
    parser.add_argument(
        "--count", action="store_true", help="print the sites by family and class"
    )
    parser.add_argument(
        "--fix",
        nargs="*",
        metavar="CLASS",
        help="rewrite prototypes from their definition",
    )
    parser.add_argument(
        "--skip", default="", help="comma-separated functions --fix leaves as they are"
    )
    args = parser.parse_args()
    texts = {n: ctext.read(ROOT, n) for n in ctext.tracked_c(ROOT)}
    if args.fix is not None:
        changed = fix(
            texts,
            tuple(args.fix) or ("unnamed", "name-differs", "empty-parens"),
            frozenset(args.skip.split(",")),
        )
        for file, text in changed.items():
            Path(ROOT / file).write_text(text, encoding="utf-8")
        print(f"check-prototypes: rewrote {len(changed)} files")
        return 0
    found, _ = find(texts)
    if args.list:
        for (file, name, cls), detail in sorted(found.items()):
            print(f"{file}\t{name}\t{cls}\t{detail}")
        return 0
    if args.count:
        by = Counter((cls, family(f)) for f, _, cls in found)
        for (cls, fam), n in sorted(by.items()):
            print(f"{cls}\t{fam}\t{n}")
        return 0
    path = ROOT / KEPT
    hits, notes = judge(
        found, path.read_text(encoding="utf-8") if path.is_file() else ""
    )
    for note in notes:
        print(f"check-prototypes: {note}")
    for hit in hits:
        print(f"check-prototypes: {hit}", file=sys.stderr)
    print(f"check-prototypes: {len(found)} sites; {len(hits)} faults")
    return 1 if hits else 0


if __name__ == "__main__":
    sys.exit(main())
