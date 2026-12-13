#!/usr/bin/env python3
"""Fail when a named definition lacks the address breadcrumb that its symbol row calls for.

Every named function and global keeps its retail address in a comment on the line above its
definition: `/* func_80123456 */` for a function, `/* D_80123456 */` for data. A body compiled
into several images (a shared `.inc.c`) lists each image's address, `/* func_A (area001), func_B
(area002) */`, the image being the layout's folder name (`area104/14` when two layouts share it).
A name declared in a header and defined in no source (data and functions that only assembly
defines) keeps its breadcrumb above its first declaration. An address-named definition
(`func_80123456`) spells its address and needs none.

The address of a name is its non-alias row in the image tables of `config/symbols/` that compile
the file. A breadcrumb is right when its addresses are exactly those rows. A definition whose rows
cannot be found is listed as `norow` and not failed.

Usage: tools/checks/crumbs.py
       tools/checks/crumbs.py --tsv PATH   write every definition, its images, addresses and state
       tools/checks/crumbs.py --fix        write the missing and stale breadcrumbs
"""

from __future__ import annotations

import collections
import csv
import os
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from checks import linkage as cl
from checks import sources as check_sources
from harness import cparse as ctext

ADDRESS_NAME = re.compile(r"^[A-Za-z]+_[0-9A-F]{8}$")
CRUMB_WORD = re.compile(r"\b(func|D|jtbl)_([0-9A-F]{8})\b")
PURE = re.compile(
    r"/\*\s*(?:(?:func|D|jtbl)_[0-9A-F]{8}(?:\s*\([^()]*\))?\s*,?\s*)+\*/\s*$", re.S
)
ENTRY = re.compile(r"\b(func|D|jtbl)_([0-9A-F]{8})(?:\s*\(([^()]*)\))?")
ROW = re.compile(r"^(\w+)\s*=\s*\{([^\n]*)", re.M)
ADDR = re.compile(r"addr\s*=\s*0x([0-9A-Fa-f]+)")
INCLUDE = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)
WORDS = frozenset(
    "static extern inline INLINE STATIC MATCH NON_MATCHING FAKE_MATCH MATCH_FAKE const volatile".split()
)
KEYWORDS = frozenset("typedef struct union enum".split())


@dataclass(frozen=True)
class Stmt:
    """One top-level statement: where it starts, what it declares, and how."""

    file: str
    line: int  # first line of the statement
    name: str
    kind: str  # "func" or "data"
    body: bool  # a function with a body, a data object with storage, INCLUDE_ASM
    extern: bool
    asm: bool = False


@dataclass
class Item:
    stmt: Stmt
    images: list[str] = field(default_factory=list)
    want: dict[int, str] = field(default_factory=dict)  # address -> image
    found: set[int] = field(default_factory=set)
    state: str = ""
    images_at: list[tuple[int, str]] = field(default_factory=list)
    extra: set[int] = field(default_factory=set)


def top_statements(file: str, text: str) -> list[Stmt]:
    """Return the functions and data objects declared at the top level of a source's text."""
    from harness.cparse import strip_comments

    out: list[Stmt] = []
    text = strip_comments(cl.drop_dead(text))
    depth, parens, line, start, buf = 0, 0, 1, 0, []

    def finish(end: str) -> None:
        nonlocal start, buf
        head = re.sub(r"\s+", " ", "".join(buf)).strip()
        stmt = classify(file, start, head, end)
        if stmt:
            out.append(stmt)
        start, buf = 0, []

    for ch in text:
        if ch == "\n":
            line += 1
        # A PORT(...) declaration carries its own terminator inside the parentheses.
        if ch == "(":
            parens += 1
        elif ch == ")":
            parens = max(0, parens - 1)
        if depth == 0 and not start and not ch.isspace():
            start = line
        if ch == "{":
            depth += 1
            if depth == 1:
                buf.append("{")
        elif ch == "}":
            depth -= 1
            if depth == 0:
                buf.append("}")
                head = "".join(buf)
                if (
                    "=" not in head
                    and "(" in head
                    and re.search(
                        r"\)\s*(?:(?:__attribute__\s*\(\(.*?\)\)|ALIGN(?:ED)?\s*\([^)]*\))\s*)*\{\}$",
                        head,
                    )
                ):
                    finish("{")
        elif depth == 0:
            if ch == ";" and parens == 0:
                finish(";")
            else:
                buf.append(ch)
                # A PORT(<declaration>;) statement ends at its closing paren: the
                # declaration terminator is inside the parentheses.
                if (
                    ch == ")"
                    and parens == 0
                    and ";" in buf
                    and "".join(buf).lstrip().startswith("PORT(")
                ):
                    finish(";")
    return out


def classify(file: str, line: int, head: str, end: str) -> Stmt | None:
    asm = re.fullmatch(r"INCLUDE_ASM\s*\(\s*(\w+)\s*\)", head)
    if asm:
        return Stmt(file, line, asm[1], "func", True, False, asm=True)
    if not head or head.startswith(("typedef", "#")):
        return None
    cut = head.split("=")[0] if "=" in head else head
    cut = re.sub(r"__attribute__\s*\(\(.*?\)\)", " ", cut)
    cut = re.sub(r"\bALIGN(?:ED)?\s*\([^)]*\)", " ", cut)
    cut = re.sub(r"\b(?:FAKE|PORT)\s*\([^)]*\)", " ", cut)
    words = set(re.findall(r"\b\w+\b", cut.split("(")[0]))
    extern = "extern" in words
    brace = "{}" in cut
    after_brace = cut.rsplit("{}", 1)[1] if brace else ""
    cut = re.sub(r"\{\}", " ", cut)
    pointer = re.search(r"\(\s*\*\s*(\w+)\s*\)", cut)
    if pointer and "=" in head or (pointer and re.search(r"\)\s*\(", cut)):
        return Stmt(file, line, pointer[1], "data", end != ";" or not extern, extern)
    call = re.search(r"\b([A-Za-z_]\w*)\s*\(", cut)
    if call:
        before = re.sub(rf"\b(?:{'|'.join(WORDS)})\b", " ", cut[: call.start()])
        if not before.strip():
            return None
        return Stmt(file, line, call[1], "func", end == "{", extern)
    tokens = [
        t
        for t in re.findall(r"[A-Za-z_]\w*", re.sub(r"\[[^\]]*\]", " ", cut))
        if t not in WORDS
    ]
    if len(tokens) < 2 or (tokens[0] in KEYWORDS and len(tokens) < 3 and not brace):
        return None
    if tokens[0] in KEYWORDS and brace and "=" not in head:
        tail = [
            t
            for t in re.findall(
                r"[A-Za-z_]\w*", re.sub(r"\[[^\]]*\]", " ", after_brace)
            )
            if t not in WORDS
        ]
        if not tail:
            return None
    return Stmt(file, line, tokens[-1], "data", not extern, extern)


def unique(found: list[Stmt]) -> list[Stmt]:
    """Drop a forward declaration of an object the file defines later, and a second body of a name."""
    last = {s.name: s for s in found if s.kind == "data" and s.body and not s.extern}
    c_funcs = {s.name for s in found if s.kind == "func" and s.body and not s.asm}
    seen: set[str] = set()
    out = []
    for s in found:
        if s.kind == "data" and s.body and not s.extern and last[s.name] is not s:
            continue
        if s.asm and s.name in c_funcs:
            continue
        if s.kind == "func" and s.body and s.name in seen:
            continue
        if s.body:
            seen.add(s.name)
        out.append(s)
    return out


def comment_above(lines: list[str], line: int) -> tuple[int, int, str] | None:
    """Return (first, last, text) of the comment that ends on the line above `line` (1-based)."""
    last = line - 2
    if last < 0 or not lines[last].rstrip().endswith("*/"):
        return None
    first = last
    while first >= 0 and "/*" not in lines[first]:
        first -= 1
    if first < 0:
        return None
    return first, last, "\n".join(lines[first : last + 1])


def tables(root: Path) -> dict[str, dict[str, tuple[int, bool]]]:
    """Return image -> name -> (address, alias) from config/symbols."""
    found: dict[str, dict[str, tuple[int, bool]]] = {}
    for table in sorted((root / "config/symbols").glob("*.toml")):
        rows = {}
        for name, rest in ROW.findall(table.read_text(encoding="utf-8")):
            addr = ADDR.search(rest)
            if addr:
                rows[name] = (int(addr[1], 16), "alias = true" in rest)
        found[table.stem.replace("+", "/")] = rows
    return found


def tag_of(image: str, taken: dict[str, int]) -> str:
    parts = image.split("/")
    stem = parts[2] if parts[0] == "emi" else parts[1].split("_")[0]
    if taken[stem] > 1 and parts[0] == "emi":
        return f"{stem}/{parts[3]}"
    return stem


def include_graph(texts: dict[str, str]) -> dict[str, list[str]]:
    known = set(texts)
    graph = {}
    for name, text in texts.items():
        found = []
        for m in INCLUDE.finditer(text):
            for base in (
                os.path.dirname(name),
                "src",
                "include",
                "include/platform/psx/psyq",
            ):
                cand = os.path.normpath(os.path.join(base, m[1]))
                if cand in known:
                    found.append(cand)
                    break
        graph[name] = found
    return graph


def layout_units(root: Path) -> list[tuple[str, str]]:
    """Return (unit path, image id) for every source row of every Splat layout."""
    from bof3.resolve.layout import read_splat, source_stem

    found = []
    for splat in sorted(root.glob("config/**/splat.yaml")):
        document = read_splat(splat)[1]
        src = document.get("options", {}).get("src_path")
        if not src:
            continue
        image = (
            splat.relative_to(root)
            .as_posix()
            .removeprefix("config/")
            .removesuffix("/splat.yaml")
        )
        for name in check_sources.layout_names(document):
            found.append((source_stem(src, name) + ".c", image))
    return found


def file_images(
    texts: dict[str, str], unit_image: list[tuple[str, str]]
) -> dict[str, set[str]]:
    """Return file -> the images whose units include it (a unit counts as including itself)."""
    graph = include_graph(texts)
    found: dict[str, set[str]] = collections.defaultdict(set)
    for unit, image in unit_image:
        if unit not in texts:
            continue
        seen, stack = {unit}, [unit]
        while stack:
            for inc in graph.get(stack.pop(), ()):
                if inc not in seen:
                    seen.add(inc)
                    stack.append(inc)
        for f in seen:
            found[f].add(image)
    return found


def inventory(
    texts: dict[str, str],
    rows: dict[str, dict[str, tuple[int, bool]]],
    unit_image: list[tuple[str, str]],
) -> tuple[list[Item], list[tuple[str, int, int, str, bool]]]:
    """Return one Item per definition that needs a breadcrumb, and the breadcrumbs above nothing."""
    images = file_images(texts, unit_image)
    stmts = {
        f: top_statements(f, t) for f, t in texts.items() if f.endswith((".c", ".h"))
    }
    defined = {
        s.name for found in stmts.values() for s in found if s.body and not s.extern
    }
    owners: dict[str, list[tuple[str, int, tuple[int, bool]]]] = (
        collections.defaultdict(list)
    )
    for image, table in rows.items():
        for name, row in table.items():
            if not row[1]:
                owners[name].append((image, row[0], row))
    tagimages = tag_images(rows)
    items: list[Item] = []
    first_decl: set[str] = set()
    for file in sorted(stmts):
        lines = texts[file].split("\n")
        for s in unique(stmts[file]):
            if s.extern or not s.body:
                if (
                    s.name in defined
                    or s.name in first_decl
                    or ADDRESS_NAME.match(s.name)
                ):
                    continue
                if not file.endswith(".h"):
                    continue
                if not any(not row[1] for _, _, row in owners.get(s.name, ())):
                    continue
                first_decl.add(s.name)
                mine = [o for o in owners[s.name] if o[0] in images.get(file, ())]
                at = [(a, i) for i, a, _ in mine or owners[s.name]]
            else:
                if ADDRESS_NAME.match(s.name):
                    continue
                at = []
                for image in sorted(images.get(file, ())):
                    row = rows.get(image, {}).get(s.name)
                    if row and not row[1]:
                        at.append((row[0], image))
            want = dict(at)
            item = Item(s, sorted(set(want.values())), want)
            item.images_at = at
            above = comment_above(lines, s.line)
            if above:
                item.found = {int(m[2], 16) for m in CRUMB_WORD.finditer(above[2])}
            if (
                s.kind == "func"
                and above
                and PURE.fullmatch(above[2])
                and (file.endswith(".inc.c") or "/shared/" in file)
            ):
                item.extra = (
                    set(item.found)
                    - set(want)
                    - contradicted(s.name, above[2], rows, tagimages)
                )
            if not want:
                item.state = "norow"
            elif item.found >= set(want) and (
                not PURE.fullmatch(above[2]) or item.found <= item.extra | set(want)
            ):
                item.state = "ok"
            elif item.found:
                item.state = (
                    "stale" if above and PURE.fullmatch(above[2]) else "missing"
                )
            else:
                item.state = "missing"
            items.append(item)
    covered = {(a, i) for it in items for a, i in it.images_at}
    orphans = []
    for file in sorted(stmts):
        text = texts[file]
        starts = {s.line for s in stmts[file]}
        for m in re.finditer(r"^[ \t]*(/\*(?:(?!\*/).)*\*/)[ \t]*$", text, re.S | re.M):
            body = m[1]
            if not PURE.fullmatch(body):
                continue
            first = text.count("\n", 0, m.start(1)) + 1
            last = first + body.count("\n")
            if last + 1 in starts:
                continue
            mine = images.get(file, ())
            held = all(
                any((int(a[2], 16), i) in covered for i in mine)
                if mine
                else any(x[0] == int(a[2], 16) for x in covered)
                for a in CRUMB_WORD.finditer(body)
            )
            orphans.append((file, first, last, body.replace("\n", " "), held))
    return items, orphans


def tag_images(rows) -> dict[str, set[str]]:
    stems = stem_counts(rows)
    found: dict[str, set[str]] = collections.defaultdict(set)
    for image in rows:
        found[tag_of(image, stems)].add(image)
    return found


def contradicted(name: str, text: str, rows, tagimages) -> set[int]:
    """Return the addresses of a breadcrumb whose image has a row of this name at another address."""
    bad = set()
    for m in ENTRY.finditer(text):
        addr = int(m[2], 16)
        for tag in (t.strip() for t in (m[3] or "").split(",")):
            for image in tagimages.get(tag, ()):
                row = rows[image].get(name)
                if row and not row[1] and row[0] != addr:
                    bad.add(addr)
    return bad


def form(tags: dict[int, list[str]], kind: str) -> str:
    """Return the breadcrumb of the addresses, each with the images that have it."""
    prefix = "func" if kind == "func" else "D"
    if len(tags) == 1:
        (addr,) = tags
        return f"/* {prefix}_{addr:08X} */"
    parts = [
        f"{prefix}_{a:08X}" + (f" ({', '.join(t)})" if t else "")
        for a, t in sorted(tags.items())
    ]
    return "/* " + ", ".join(parts) + " */"


def load(root: Path):
    texts = {
        n: ctext.read(root, n)
        for n in ctext.tracked_c(root)
        if not n.startswith("include/platform/psx/psyq")
    }
    return texts, tables(root), layout_units(root)


def stem_counts(rows) -> collections.Counter[str]:
    seen: dict[str, set[str]] = collections.defaultdict(set)
    for image in rows:
        parts = image.split("/")
        seen[parts[2] if parts[0] == "emi" else parts[1].split("_")[0]].add(image)
    return collections.Counter({k: len(v) for k, v in seen.items()})


def fix(texts, items, rows) -> dict[str, str]:
    """Return the new text of every file whose breadcrumbs change."""
    stems = stem_counts(rows)
    edits: dict[str, list[tuple[int, int, str]]] = collections.defaultdict(list)
    for it in items:
        if it.state not in ("missing", "stale"):
            continue
        s = it.stmt
        lines = texts[s.file].split("\n")
        above = comment_above(lines, s.line)
        tags: dict[int, list[str]] = collections.defaultdict(list)
        for addr, image in it.images_at:
            tags[addr].append(tag_of(image, stems))
        if above and PURE.fullmatch(above[2]):
            for m in ENTRY.finditer(above[2]):
                addr = int(m[2], 16)
                if addr not in tags and addr in it.found & it.extra:
                    tags[addr] = [
                        t.strip() for t in (m[3] or "").split(",") if t.strip()
                    ]
        crumb = form(tags, s.kind)
        if it.state == "stale" and above:
            edits[s.file].append((above[0], above[1], crumb))
        else:
            edits[s.file].append((s.line - 1, s.line - 2, crumb))
    out = {}
    for file, found in edits.items():
        lines = texts[file].split("\n")
        for first, last, crumb in sorted(
            found, key=lambda e: (e[0], e[1]), reverse=True
        ):
            lines[first : last + 1] = [crumb]
        out[file] = "\n".join(lines)
    return out


def judge(items: list[Item]) -> list[str]:
    problems = []
    for i in items:
        if i.state in ("missing", "stale"):
            problems.append(
                f"{i.stmt.file}:{i.stmt.line}: {i.state} breadcrumb for {i.stmt.name} "
                f"(row: {', '.join(f'{a:08X}' for a in sorted(i.want))}); run tools/checks/crumbs.py --fix"
            )
    return problems


def main(argv: list[str]) -> int:
    if argv[1:2] in (["-h"], ["--help"]):
        print(__doc__.strip())
        return 0
    root = Path.cwd()
    texts, rows, unit_image = load(root)
    items, orphans = inventory(texts, rows, unit_image)
    if argv[1:2] == ["--tsv"]:
        stems = stem_counts(rows)
        with open(argv[2], "w", encoding="utf-8", newline="") as fh:
            w = csv.writer(fh, delimiter="\t")
            w.writerow(
                ["name", "kind", "where", "images", "addresses", "found", "state"]
            )
            for i in items:
                w.writerow(
                    [
                        i.stmt.name,
                        i.stmt.kind,
                        f"{i.stmt.file}:{i.stmt.line}",
                        ",".join(tag_of(x, stems) for x in i.images),
                        ",".join(f"{a:08X}" for a in sorted(i.want)),
                        ",".join(f"{a:08X}" for a in sorted(i.found)),
                        i.state,
                    ]
                )
            for file, line, _, body, held in orphans:
                w.writerow(
                    [
                        body,
                        "",
                        f"{file}:{line}",
                        "",
                        "",
                        "",
                        "orphan-covered" if held else "orphan",
                    ]
                )
        return 0
    if argv[1:2] == ["--fix"]:
        for file, text in fix(texts, items, rows).items():
            (root / file).write_text(text, encoding="utf-8")
        return 0
    problems = judge(items)
    for p in problems:
        print(f"check-crumbs: {p}")
    if problems:
        return 1
    counts = collections.Counter(i.state for i in items)
    print(
        f"check-crumbs: ok ({counts['ok']} breadcrumbs, {counts['norow']} without a symbol row)"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
