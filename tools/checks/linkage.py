#!/usr/bin/env python3
"""Check and audit function linkage against declarations, definitions, and uses.

Usage: tools/checks/linkage.py [--count] [--tsv PATH] [--asm]
"""

from __future__ import annotations

import collections
import re
import sys
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.core.io import repo_layout
from checks import sources as check_sources
from harness import cparse
from harness.cparse import drop_dead

IDENT = re.compile(r"[A-Za-z_]\w*")
ROW = re.compile(r"^(\w+)\s*=\s*\{([^\n]*)", re.M)
ADDRESS = re.compile(r"(?:func|D|jtbl|jpt)_[0-9A-F]{8}")
INCLUDE_ASM = re.compile(r"\bINCLUDE_ASM\s*\(\s*(\w+)\s*\)")
BODIES: set[str] = set()

RULES = (
    "static-vs-header",
    "static-used-elsewhere",
    "proto-without-body",
    "no-prototype",
    "two-signatures",
    "header-body",
)
AUDITED = (
    "local-extern",
    "needs-extern",
    "duplicate-proto",
    "no-header-proto",
    "implicit-proto",
)
ACTIONS = (
    "local-extern",
    "header-static",
    "should-be-static",
    "needs-extern",
    "duplicate-proto",
    "no-header-proto",
    "implicit-proto",
)
COLUMNS = (
    "image",
    "file",
    "function",
    "uses_in_file",
    "uses_elsewhere",
    "linkage_now",
    "linkage_wanted",
    "prototype_location",
    "action",
)


def is_header(path: str) -> bool:
    return path.endswith(".h") and path not in BODIES


def marks(texts: dict[str, str], d: cparse.Decl) -> set[str]:
    """Return the storage words written on the declaration's line (or the line above it)."""
    lines = texts[d.file].split("\n")
    text = lines[d.line - 1]
    if re.match(r"\s*\w+\s*\(", text) and d.line > 1:
        text = lines[d.line - 2] + " " + text
    return set(re.findall(r"\b(static|extern|inline|INLINE)\b", text.split("(")[0]))


def image_of(root: Path) -> dict[str, str]:
    """Return unit path -> image id (`emi/etc/game/00`), from the Splat layouts."""
    found = {}
    for folder, (layout, names) in check_sources.images(root).items():
        image_id = layout.removeprefix("config/").removesuffix("/splat.yaml")
        for stem in names:
            found[f"src/{folder}/{stem}.c"] = image_id
    return found


def symbol_rows(root: Path) -> tuple[dict[str, set[str]], dict[str, set[str]]]:
    """Return (image -> symbol names, image -> borrowed alias names)."""
    rows: dict[str, set[str]] = {}
    borrowed: dict[str, set[str]] = {}
    for table in sorted((root / "config/symbols").glob("*.toml")):
        key = table.stem.replace("+", "/")
        found = ROW.findall(table.read_text(encoding="utf-8"))
        rows[key] = {n for n, _ in found}
        borrowed[key] = {n for n, rest in found if "alias = true" in rest}
    return rows, borrowed


def asm_references(
    root: Path, images: set[str], c_names: set[str], stems: set[str]
) -> dict[str, set[str]]:
    """Return image -> names referenced by split assembly without a C definition."""
    found: dict[str, set[str]] = {}
    for image in images:
        names: set[str] = set()
        for path in (root / "build/asm" / image).glob("*.s"):
            if path.stem in c_names or path.stem in stems:
                continue
            for line in path.read_text(errors="replace").split("\n"):
                if line.lstrip().startswith(
                    ("glabel", "endlabel", "nonmatching", "#", ".size", ".type")
                ):
                    continue
                names.update(IDENT.findall(line.split("#")[0]))
        found[image] = names
    return found


def _prepare(
    texts: dict[str, str], tree: cparse.Tree | None
) -> tuple[
    dict[str, str], cparse.Tree, list[str], dict[str, set[str]], dict[str, list[str]]
]:
    if tree is None:
        texts = {n: drop_dead(t) for n, t in texts.items()}
        tree = cparse.Tree(texts)
    BODIES.clear()
    for found_decls in tree.decls.values():
        for d in found_decls:
            if (
                d.kind == "def"
                and "/shared/" in d.file
                and not ({"inline", "INLINE"} & marks(texts, d))
            ):
                BODIES.add(d.file)
    units = sorted(n for n in texts if n.endswith(".c") and not n.endswith(".inc.c"))
    closure = {u: tree.closure(u) for u in units}
    units_including: dict[str, list[str]] = collections.defaultdict(list)
    for u in units:
        for f in closure[u]:
            units_including[f].append(u)
    return texts, tree, units, closure, units_including


def classify(
    texts: dict[str, str],
    rows: dict[str, set[str]],
    borrowed: dict[str, set[str]],
    images: dict[str, str],
    asm_root: Path | None = None,
    tree: cparse.Tree | None = None,
) -> list[dict[str, str]]:
    """Return one audit row per function."""
    texts, tree, units, closure, units_including = _prepare(texts, tree)
    body = {u: sorted(f for f in closure[u] if not is_header(f)) for u in units}
    count = {}
    for u in units:
        c: collections.Counter[str] = collections.Counter()
        for f in body[u]:
            c.update(IDENT.findall(tree.stripped[f]))
        count[u] = c
    macro_names = {
        f: set(
            IDENT.findall(
                " ".join(
                    re.findall(r"^[ \t]*#[ \t]*define[^\n]*(?:\\\n[^\n]*)*", t, re.M)
                )
            )
        )
        for f, t in texts.items()
        if is_header(f)
    }
    defined_in: dict[str, set[str]] = collections.defaultdict(set)
    for name, found in tree.decls.items():
        for d in found:
            if d.kind == "def":
                defined_in[name].update(units_including.get(d.file, ()))
    table_users: dict[str, set[str]] = collections.defaultdict(set)
    for image, names in rows.items():
        for n in names:
            table_users[n].add(image)
    c_names = {n for n, f in tree.decls.items() if any(d.kind == "def" for d in f)}
    stems = {Path(u).stem for u in units}
    asm = (
        asm_references(asm_root, set(images.values()), c_names, stems)
        if asm_root
        else {}
    )
    out = []
    for name, found in sorted(tree.decls.items()):
        if name in tree.macros:
            continue
        defs = [d for d in found if d.kind == "def" and not is_header(d.file)]
        if not defs or any(d.file.endswith(".inc.c") for d in defs):
            continue
        d = defs[0]
        if d.file in BODIES:
            continue
        owners = sorted(u for u in units if d.file in closure[u])
        if not owners:
            continue
        home = images.get(owners[0], "")
        found_marks = marks(texts, d)
        seen = set().union(*(closure[u] for u in owners))
        same = {u for u in units if images.get(u) == home}
        protos = [
            p
            for p in found
            if p.kind == "proto"
            and (p.file in seen or p.file in {b for u in same for b in body[u]})
        ]
        header_protos = sorted({p.file for p in protos if is_header(p.file)})
        c_protos = sorted({p.file for p in protos if not is_header(p.file)})
        decl_in_body = sum(1 for x in found if x.file in body[owners[0]])
        in_file = max(0, count[owners[0]][name] - decl_in_body)
        users = sorted(
            u
            for u in units
            if u in same
            and u not in owners
            and count[u][name]
            and u not in defined_in[name]
        )
        macro_use = any(
            name in macro_names.get(h, ())
            for u in same
            if u not in owners
            for h in closure[u]
        )
        abroad = sorted(
            u
            for u in units
            if u not in same and count[u][name] and u not in defined_in[name]
        )
        own_images = {images.get(u) for u in defined_in[name]}
        rows_using = sorted(k for k in table_users.get(name, ()) if k not in own_images)
        by_alias = [k for k in rows_using if name in borrowed.get(k, ())]
        c_elsewhere = len(users) + macro_use + len(by_alias)
        asm_reached = (
            len(rows_using) - len(by_alias) + (name in asm.get(home, ())) + len(abroad)
        )
        now = "static" if "static" in found_marks else "extern"
        wanted = "extern" if c_elsewhere else ("static" if in_file else "extern")
        stray = [f for f in c_protos if f not in {x.file for x in defs}]
        if stray:
            action = "local-extern"
        elif now == "extern" and not c_elsewhere and in_file and not asm_reached:
            action = "should-be-static"
        elif now == "extern" and not c_elsewhere and header_protos:
            action = "unused-export"
        elif now == "extern" and not c_elsewhere and asm_reached:
            action = "asm-reached"
        elif now == "extern" and not c_elsewhere:
            action = "unreferenced"
        elif now == "static" and c_elsewhere:
            action = "needs-extern"
        elif now == "static" and header_protos:
            action = "header-static"
        elif any(
            len({p.file for p in protos if is_header(p.file) and p.file in closure[u]})
            > 1
            for u in owners
        ):
            action = "duplicate-proto"
        elif (users or macro_use) and not header_protos:
            action = "no-header-proto"
        elif any(p.unspecified for p in protos if p.params == () and is_header(p.file)):
            action = "implicit-proto"
        else:
            action = "ok"
        out.append(
            {
                "image": home,
                "file": d.file,
                "function": name,
                "uses_in_file": str(in_file),
                "uses_elsewhere": str(c_elsewhere + asm_reached),
                "linkage_now": now,
                "linkage_wanted": wanted,
                "prototype_location": ",".join(header_protos + stray) or "-",
                "action": action,
            }
        )
    return out


def analyze(
    texts: dict[str, str],
    rows: dict[str, set[str]],
    borrowed: dict[str, set[str]],
    images: dict[str, str],
    tree: cparse.Tree | None = None,
) -> dict[str, list[str]]:
    """Return hits for each linkage rule."""
    texts, tree, units, closure, units_including = _prepare(texts, tree)
    named_in_rows = set().union(*rows.values()) if rows else set()
    asm_names = {m for n in units for m in INCLUDE_ASM.findall(texts[n])}
    found: dict[str, list[str]] = {rule: [] for rule in RULES}
    where = lambda d: f"{d.file}:{d.line}"  # noqa: E731
    info = {}
    defs_by_file: dict[str, set[str]] = collections.defaultdict(set)
    for name, found_decls in tree.decls.items():
        info[name] = [(d, marks(texts, d)) for d in found_decls]
        for d in found_decls:
            if d.kind == "def":
                defs_by_file[d.file].add(name)
    body_files = {u: {f for f in closure[u] if not is_header(f)} for u in units}
    refs = {
        u: {n for f in body_files[u] for n in IDENT.findall(tree.stripped[f])}
        for u in units
    }
    unit_defs = {
        u: {n for f in closure[u] if f in defs_by_file for n in defs_by_file[f]}
        for u in units
    }
    public: dict[str, set[str]] = collections.defaultdict(set)
    for name, L in info.items():
        for d, m in L:
            if d.kind == "def" and "static" not in m:
                public[images.get(d.file, "")].add(name)
    for name, L in sorted(info.items()):
        defs = [(d, m) for d, m in L if d.kind == "def"]
        protos = [(d, m) for d, m in L if d.kind == "proto"]
        header_protos = [(d, m) for d, m in protos if is_header(d.file)]
        for p, m in header_protos:
            if "static" in m and not ({"inline", "INLINE"} & m):
                found[RULES[0]].append(
                    f"{where(p)}: {name}: static prototype in a header"
                )
            elif "static" not in m:
                for u in units_including.get(p.file, ()):
                    hit = next(
                        (
                            d
                            for d, dm in defs
                            if "static" in dm
                            and d.file in closure[u]
                            and not is_header(d.file)
                        ),
                        None,
                    )
                    if hit is not None:
                        found[RULES[0]].append(
                            f"{where(hit)}: {name}: static, declared extern in {p.file}"
                        )
                        break
        for d, m in defs:
            if "static" not in m or is_header(d.file):
                continue
            owners = set(units_including.get(d.file, ()))
            elsewhere = sorted(
                u
                for u in units
                if u not in owners
                and name in refs[u]
                and name not in unit_defs[u]
                and name not in public[images.get(u, "")]
            )
            homes = {images.get(o, "") for o in owners}
            defined_in = {images.get(u, "") for u in units if name in unit_defs[u]}
            tables = sorted(
                k
                for k, v in borrowed.items()
                if name in v and k not in homes | defined_in
            )
            if elsewhere or tables:
                use = elsewhere[0] if elsewhere else f"the symbol table of {tables[0]}"
                found[RULES[1]].append(f"{where(d)}: {name}: static, used by {use}")
        if name in tree.macros or name == "__asm__":
            continue
        if (
            not ADDRESS.fullmatch(name)
            and header_protos
            and not defs
            and name not in asm_names
            and name not in named_in_rows
        ):
            for p, m in header_protos:
                if (
                    not p.file.startswith("include/platform/psx/psyq/")
                    and "static" not in m
                ):
                    found[RULES[2]].append(
                        f"{where(p)}: {name}: no definition, no asm, no symbol row"
                    )
        shapes = {}
        for p, _ in header_protos:
            if p.unspecified:
                continue
            if shapes and not any(
                p.file in closure[u]
                and any(q.file in closure[u] for q in shapes.values())
                for u in units
            ):
                continue
            shapes.setdefault((p.ret, tuple(t for t, _ in p.params if t != "void")), p)
        if len(shapes) > 1:
            first, *rest = shapes.values()
            for p in rest:
                found[RULES[4]].append(
                    f"{where(p)}: {name}: differs from {where(first)}"
                )
        for d, m in defs:
            if is_header(d.file) and not ({"inline", "INLINE", "static"} & m):
                found[RULES[5]].append(f"{where(d)}: {name}: function body in a header")
    reported = set()
    for call in tree.calls:
        if is_header(call.file):
            continue
        name = call.name
        L = info.get(name)
        if not L or (call.file, name) in reported:
            continue
        if not any(
            d.file.startswith("src/") or d.file.startswith("include/") for d, _ in L
        ):
            continue
        for u in units_including.get(call.file, ()):
            if name in unit_defs[u]:
                continue
            seen = [
                (d, m)
                for d, m in L
                if d.file in closure[u] and (is_header(d.file) or d.file == u)
            ]
            if any(is_header(d.file) for d, _ in seen):
                continue
            if (
                not any(d.kind == "def" for d, _ in L)
                and name not in asm_names
                and name not in named_in_rows
            ):
                continue
            reported.add((call.file, name))
            how = "only an extern in the .c" if seen else "no prototype"
            found[RULES[3]].append(f"{call.file}:{call.line}: {name}: {how}")
            break
    return found


def audited(rows: list[dict[str, str]]) -> dict[str, list[str]]:
    """Return hits of the per-function audit rules."""
    found: dict[str, list[str]] = {rule: [] for rule in AUDITED}
    for r in rows:
        if r["action"] in AUDITED:
            found[r["action"]].append(
                f"{r['file']}: {r['function']}: {r['action']}, prototypes {r['prototype_location']}"
            )
    return found


def main() -> int:
    args = sys.argv[1:]
    if args[:1] in (["-h"], ["--help"]):
        print(__doc__.strip())
        return 0
    root = repo_layout().root
    texts = {n: drop_dead(cparse.read(root, n)) for n in cparse.tracked_c(root)}
    rows, borrowed = symbol_rows(root)
    images = image_of(root)
    tree = cparse.Tree(texts)
    audit_rows = classify(
        texts, rows, borrowed, images, root if "--asm" in args else None, tree=tree
    )
    if "--tsv" in args:
        path = Path(args[args.index("--tsv") + 1])
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(
            "\t".join(COLUMNS)
            + "\n"
            + "".join("\t".join(r[c] for c in COLUMNS) + "\n" for r in audit_rows)
        )
        return 0
    found = analyze(texts, rows, borrowed, images, tree=tree)
    found.update(audited(audit_rows))
    if "--count" in args:
        for rule in found:
            print(f"{rule}\t{len(found[rule])}")
        return 0
    total = 0
    for rule in found:
        for line in sorted(set(found[rule])):
            print(f"{rule}: {line}", file=sys.stderr)
            total += 1
    return 1 if total else 0


if __name__ == "__main__":
    sys.exit(main())
