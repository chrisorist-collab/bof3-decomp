#!/usr/bin/env python3
"""Count readability debt in the C under ``src/`` and gate it on the files a change touches.

    tools/checks/quality.py                  one row per image directory, then the total
    tools/checks/quality.py --ledger  workaround counts by subsystem (--queue for files)
    tools/checks/quality.py --queue [-n 30]  files worst first, with the score and the metrics
    tools/checks/quality.py --diff BASE      compare BASE with ``--to`` (default HEAD); exit 1 when a
                                      touched file got worse in a gated metric or the
                                      debt table or workarounds ledger is stale
    tools/checks/quality.py --markdown       write docs/subsystems.md with a fresh debt table to build/subsystems.md
    tools/checks/quality.py --markdown --update   rewrite the table of docs/subsystems.md itself

Metrics, counted inside ``MATCH`` function bodies unless noted:

- ``addr``    matched functions still named ``func_<ADDR>``
- ``names``   ``D_<ADDR>``, ``unk_<hex>`` and ``FIELD(...)`` tokens: an offset access is an unnamed
              member, so turning one into an ``unk_<OFF>`` member keeps the count; the
              per-function ratchet also counts raw width casts and constant indexes into a
              byte-pointer local (``panel[0x10]``) the same way
- ``casts``   lines with a raw width cast: ``*(u8 *)p``, ``((u8 *)p)[n]``, ``(u8 *)p + 0x10`` (``long`` is a width too)
- ``harmful`` ``FAKE_REG``, ``FAKE_OPAQUE``, ``FAKE_USE``, ``FAKE_CLOBBER_*``
- ``literal_args`` bare integer literals passed to a parameter that takes an enum: the roles in
              ``ENUM_ARGS`` (callee to argument positions) plus any prototype whose parameter is an
              enum type; the name of the enum value goes there instead (``UI_ModeSet(UI_MODE_FADE_IN)``)
- ``packed``  ``u8``/``s8``/``u16``/``s16``/``u32``/``s32`` array initialisers (whole file) that hold four
              or more word-aligned values inside the retail address range (0x80000000-0x801FFFFF),
              bytes read as little-endian words: a pointer table typed as numbers; give each pointer
              its symbol (a ``Callback`` or pointer table)
- ``blocks``  bare ``do { ... } while (0)`` statements written in a body (a named statement macro's
              use is not one), each nest counted by its depth for review
- ``notes``   ``FAKE:`` notes (whole file)
- ``pasted``  functions with two or more statements whose name and body also stand in a ``.c``
              file of another image: one ``Name.h`` is the rule (docs/conventions.md, Shared bodies)
- ``twins``   the same, under another name; sharing needs one evidence name first (trended)

A body that is only local declarations and one statement-macro call is already the shared form, so
its copies count in neither ``pasted`` nor ``twins``.

The gate sums ``casts``, ``harmful`` and ``pasted`` over the touched files, so a body moved
between them nets to zero. ``addr`` and ``names`` compare functions, not totals, over the touched
files: ``names`` fails when a function present before and after (same name) holds more
placeholder tokens; ``addr`` fails when a body that was named before is now named ``func_<ADDR>``; an address-named
function that was already in a touched file under that name only moved.
A new ``MATCH`` body is exempt from both, since its first name and globals are the change's start.
``notes`` and ``twins`` are trended, not gated (``--gate`` changes the set). A file the change did
not touch never counts, so old debt never blocks. ``BASE`` is compared at its merge-base with
``--to``, so work that landed on ``BASE`` since the branch point never counts as a regression.

A commit message line ``Quality-Allowed: <path> <metric>`` accepts one metric rise in one file,
for a fake helper that is the best try after the plain forms failed (keep its ``FAKE:`` note).
"""

from __future__ import annotations

import sys
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

import argparse
import collections
import csv
import json
import re
from collections.abc import Iterable, Iterator
from pathlib import Path

from bof3.adapters.git import git, messages, tree_texts
from bof3.adapters.git import merge_base as branch_point
from bof3.core.paths import ROOT
from bof3.status.claims import MARKED_DEF_RE, MATCH
from harness.cparse import avoid_ub_guards, mask, matching_brace, normalize

METRICS = (
    "addr",
    "names",
    "casts",
    "harmful",
    "literal_args",
    "packed",
    "blocks",
    "notes",
    "twins",
    "pasted",
)
GATED = ("casts", "harmful", "pasted", "literal_args", "packed", "addr", "names")
PER_FUNCTION = ("addr", "names")
TOTALS = ("casts", "harmful", "pasted", "literal_args", "packed")
SUBSYSTEMS = (
    ("System", "src/engine/sys"),
    ("Input", "src/engine/input"),
    ("Disc", "src/engine/cd"),
    ("EMI", "src/engine/emi"),
    ("Graphics", "src/engine/gfx"),
    ("Sound", "src/engine/sound"),
    ("SDK", "src/engine/sdk"),
    ("Actor", "src/engine/actor"),
    ("Area engine", "src/engine/area"),
    ("Camera", "src/engine/camera"),
    ("World map", "src/engine/worldmap"),
    ("UI", "src/engine/ui"),
    ("Party", "src/engine/party"),
    ("Game state", "src/engine/state"),
    ("Engine images", "src/engine"),
    ("Logo", "src/logo"),
    ("Shared bodies", "src/shared"),
    ("Area", "src/overlays/area"),
    ("Battle", "src/overlays/battle"),
    ("Battle magic", "src/overlays/bmagic"),
    ("Boss", "src/overlays/boss"),
    ("Fairy Village", "src/overlays/commu"),
    ("Menu", "src/overlays/menu"),
    ("Player character", "src/overlays/plchar"),
    ("Scenario", "src/overlays/scenario"),
    ("Title", "src/overlays/title"),
)
SUBSYSTEMS_DOC = ROOT / "docs" / "subsystems.md"
TABLE_BEGIN = "<!-- quality:begin (tools/checks/quality.py --markdown) -->"
TABLE_END = "<!-- quality:end -->"
WEIGHT = {
    "addr": 1,
    "names": 1,
    "casts": 2,
    "harmful": 3,
    "literal_args": 1,
    "packed": 4,
    "blocks": 1,
    "notes": 1,
    "twins": 1,
    "pasted": 4,
}

PROTOTYPE = re.compile(r"^[A-Za-z_][\w\s*]*?\b(\w+)\s*\(([^()]*)\)\s*;", re.M)
PARAMS = re.compile(r"[^;{}]*\)\s*\{")
ADDR_NAME = re.compile(r"func_[0-9A-Fa-f]{8}")
PLACEHOLDER = re.compile(r"\b(?:D_[0-9A-Fa-f]{8}|unk_[0-9A-Fa-f]+|FIELD(?=\s*\())\b")
WIDTH = r"(?:volatile\s+)?(?:(?:u|s)(?:8|16|32)|(?:unsigned\s+)?long)\s*\*\s*"
RAW_CAST = re.compile(
    rf"\*\s*\(+\s*{WIDTH}\)"  # *(u8 *)p, *((u32 *)((u8 *)p + 4))
    rf"|\(\(\s*{WIDTH}\)[^()]*\)\s*\["  # ((u8 *)p)[n]
    rf"|\(\s*{WIDTH}\)\s*\w+\s*\+\s*(?:0x)?[0-9]"  # (u8 *)p + 0x10
)
# A byte-pointer local (`u8* panel`), whose constant indexes are unnamed members.
# A byte-pointer local, declared plainly or through a register pin (`FAKE_REG(u8*, p, "v0")`).
BYTE_LOCAL = re.compile(r"\b[us]8\s*\*\s*,?\s*(\w+)\s*[;=,)]")
# The pre-rename spellings stay in the pattern so a base revision counts the same helpers.
HARMFUL = re.compile(
    r"\b(?:FAKE_PIN_REG|FAKE_HIDE_VALUE|FAKE_KEEP_LIVE|FAKE_REG|FAKE_OPAQUE|FAKE_USE|FAKE_CLOBBER_\w+"
    r"|MATCH_FAKE_PIN|MATCH_REG|MATCH_FAKE_OPAQUE|MATCH_FAKE_USE|CLOBBER_\w+)\b"
)
# The removed FAKE_ORDER_LOCK spellings still count, so a base revision counts the same blocks.
ORDER_LOCK = re.compile(r"\bFAKE_ORDER_LOCK(?:_BEGIN)?\b")
BRACE = re.compile(r"\bdo\s*\{|\{|\}\s*while\s*\(\s*0\s*\)|\}")
NOTE = re.compile(r"FAKE:")
# A local declaration (`u8 i`, `Actor* actor = g_CurrentActor`) and a statement-macro call.
DECL = re.compile(
    r"(?!return\b|goto\b|case\b)(?:(?:const|volatile|static|register)\s+)*"
    r"[A-Za-z_]\w*[\s*]+\w+(?:\[[^\]]*\])?(?:\s*=.*)?",
    re.S,
)
MACRO_CALL = re.compile(r"[A-Z][A-Z0-9_]*\s*\(.*\)", re.S)


# Callee to the argument positions that take an enum, for the callees whose prototype still says
# an integer type. A role joins when its values have names; a prototype with an enum-typed
# parameter needs no entry.
ENUM_ARGS: dict[str, tuple[int, ...]] = {
    "Actor_SnapFacing": (0, 1, 2),  # Facing
    "Area_HeightReadStep": (2,),  # Facing
    "EMI_ArchiveLoadFamily": (1,),  # EMIFamily
    "EMI_PartyLoadArchives": (3,),  # EMIFamily
    "Game_RequestAreaChange": (0,),  # AreaId
    "func_8019FA28": (
        0,
    ),  # AreaId, the scenario overlays' spelling of Game_RequestAreaChange
    "Item_VitalAdd": (0,),  # VitalItemId
    "UI_SpriteDraw": (2,),  # UI_SPRITE_* ids (defines)
    "UI_ModeSet": (0,),  # UIMode
}

CALL = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
BARE_INT = re.compile(r"-?\s*(?:0[xX][0-9A-Fa-f]+|[0-9]+)[uUlL]*")
NOT_CALLS = frozenset({"if", "while", "for", "switch", "return", "sizeof"})


def call_args(body: str) -> Iterator[tuple[str, list[str]]]:
    """Yield ``(callee, arguments)`` for every call in comment-free ``body``, nested calls included."""
    for found in CALL.finditer(body):
        if found[1] in NOT_CALLS:
            continue
        args, depth, start = [], 1, found.end()
        for at in range(start, len(body)):
            ch = body[at]
            if ch in "([{":
                depth += 1
            elif ch in ")]}":
                depth -= 1
            if depth == 0 or (depth == 1 and ch == ","):
                args.append(body[start:at].strip())
                start = at + 1
            if depth == 0:
                break
        else:
            continue
        yield found[1], args


def literal_args(body: str, roles: dict[str, tuple[int, ...]]) -> int:
    """Return the bare integer literals that ``body`` passes at the enum positions in ``roles``."""
    return sum(
        bool(BARE_INT.fullmatch(args[pos]))
        for callee, args in call_args(body)
        for pos in roles.get(callee, ())
        if pos < len(args)
    )


def enum_roles(files: dict[str, str]) -> dict[str, tuple[int, ...]]:
    """Return ``ENUM_ARGS`` plus the callees that ``files`` declare with an enum-typed parameter."""
    enums = {
        m[1]
        for text in files.values()
        for m in re.finditer(r"typedef\s+enum\b[^{;]*\{[^}]*\}\s*(\w+)\s*;", text)
    }
    roles = {name: set(pos) for name, pos in ENUM_ARGS.items()}
    for text in files.values():
        for proto in PROTOTYPE.finditer(mask(text)):
            for at, param in enumerate(proto[2].split(",")):
                words = param.replace("const", " ").split()
                if len(words) >= 2 and words[0] in enums and "*" not in param:
                    roles.setdefault(proto[1], set()).add(at)
    return {name: tuple(sorted(pos)) for name, pos in roles.items()}


def bodies(text: str) -> Iterator[tuple[str, str]]:
    """Yield ``(name, body)`` for each ``MATCH`` definition in comment-free ``text``."""
    for found in MARKED_DEF_RE.finditer(text):
        opened = PARAMS.match(text, found.end())
        if found[1] != MATCH or not opened:
            continue
        end = matching_brace(text, opened.end() - 1)
        if end >= 0:
            yield found[2], text[opened.end() : end]


def block_depths(body: str) -> Iterator[int]:
    """Yield the depth of each outermost bare ``do { } while (0)`` block."""
    stack: list[
        tuple[bool, int, int]
    ] = []  # (opened by do, start, deepest bare level inside)
    found: list[tuple[int, int, int]] = []  # (start, end, level) of every bare block
    for tok in BRACE.finditer(body):
        if not tok.group().startswith("}"):
            stack.append((tok.group() != "{", tok.start(), 0))
            continue
        if not stack:
            continue
        is_do, at, inner = stack.pop()
        bare = is_do and tok.group() != "}"
        level = inner + bare
        if stack:
            stack[-1] = (*stack[-1][:2], max(stack[-1][2], level))
        if bare:
            found.append((at, tok.end(), level))
    for at, close, level in found:
        if any(a < at and close < c for a, c, _ in found):
            continue
        yield level


def macro_body(body: str) -> bool:
    """Return whether ``body`` is local declarations and one statement-macro call."""
    steps = [s.strip() for s in body.split(";") if s.strip()]
    rest = [s for s in steps if not DECL.fullmatch(s)]
    return len(rest) == 1 and bool(MACRO_CALL.fullmatch(rest[0]))


SCALAR_ARRAY = re.compile(
    r"\b(u8|s8|u16|s16|u32|s32)\s+(\w+)\s*\[[^\]]*\]\s*=\s*\{([^{}]*)\}", re.S
)
NUMBER = re.compile(r"-?\b(?:0[xX][0-9A-Fa-f]+|\d+)\b")
WIDTH_BYTES = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4}
RAM_LOW, RAM_HIGH = 0x80000000, 0x80200000


def packed_arrays(text: str) -> int:
    """Return the scalar arrays that hold four or more retail addresses read as aligned words."""
    found = 0
    for kind, name, items in SCALAR_ARRAY.findall(text):
        width = WIDTH_BYTES[kind]
        data = b"".join(
            (int(v, 0) & (256**width - 1)).to_bytes(width, "little")
            for v in NUMBER.findall(items)
        )
        named = re.fullmatch(r"D_([0-9A-F]{8})", name)
        start = (-int(named.group(1), 16)) % 4 if named else 0
        words = (
            int.from_bytes(data[i : i + 4], "little")
            for i in range(start, len(data) - 3, 4)
        )
        found += sum(RAM_LOW <= w < RAM_HIGH for w in words) >= 4
    return found


ADDR_TOKEN = re.compile(r"\b(?:D|func|jtbl)_[0-9A-F]{8}\b")


def shape(name: str, body: str) -> str:
    """Return the body with its own name, address names and spacing removed, the key twins share."""
    body = ADDR_TOKEN.sub("$A", body.replace(name, "@"))
    return re.sub(r"\s+", " ", body).strip()


def image_of(path: str) -> str:
    return path.rsplit("/", 1)[0] if "/" in path else "."


# Review candidates, not proof that removing a construct preserves bytes. Count source
# spellings once, including shared bodies and header aliases, before macro expansion.
LEDGER = "config/kept/workarounds.tsv"
CALL_CAST = r"\(\s*(?:\w+\s*\(\s*\*\s*\)\s*\([^()]*\)|CdlCB)\s*\)"
SITE_PATTERNS = {
    "gotos": r"\bgoto\s+\w+",
    "volatile": r"\b(?:volatile|FAKE_VOLATILE(?:_PTR)?|FAKE_DECL_\w+_VOLATILE)\b",
    "fences": r"\bFAKE_(?:BARRIER|ORDER_FENCE|CLOBBER)\b",
    "dummy": r"\bFAKE_STACK_PADS\b|^\s*(?:volatile\s+)?\w+[\t *]+(?:unused|dummy)\w*\s*(?=[;=\[])",
    "call_views": rf"\bFAKE_(?:CALL_\w+|NO_PROTO|OMIT_PROTO)\b|{CALL_CAST}",
    "call_casts": CALL_CAST,
    "avoid_ub": avoid_ub_guards,
    "aliases": r"\bFAKE_(?:ALIAS_DECL|EXTERN_VIEW|VIEW_REF)\b",
    "matching": r"\bFAKE\s*\(",
    "asm_stubs": r"\bINCLUDE_ASM\s*\(",
    "inline_asm": r"\b(?:asm|__asm__)\b",
    "pragmas": r"^\s*#\s*pragma\b|\b_Pragma\s*\(",
    "permuter": r"\b(?:PERM_\w+|PERMUTER_\w+|temp_[avst]\d+)\b",
    "scalar_casts": r"\(\s*(?:[us](?:8|16|32|64)|int|short|long|char)\s*\)",
    "ptr_views": rf"\(\s*{WIDTH}\)",
    "magic": r"(?:\bcase\s+|(?<![&|])[&|^]=?\s*)(?:0[xX][\da-fA-F]+|\d+)[uUlL]*\b",
}
LEDGER_METRICS = (
    *(key for key in METRICS if key != "notes"),
    *SITE_PATTERNS,
    "byte_offsets",
    "comma",
    "externs",
)
EXTERN = re.compile(r"\bextern\s+[^;{}]+;")


def comma_expressions(body: str) -> int:
    """Count commas in grouping parentheses, excluding calls, for headers and initializers."""
    stack = []
    previous = ""
    count = 0
    for token in re.findall(r"\w+|[^\s]", body):
        if token in "([{":
            group = previous in {"if", "while", "switch", "return"} or not (
                previous.isidentifier() or previous in {")", "]"}
            )
            stack.append(token == "(" and group)
        elif token in ")]}" and stack:
            stack.pop()
        elif token == "," and stack and stack[-1]:
            count += 1
        previous = token
    return count


def _file_row(
    path: str,
    text: str,
    seen: dict[str, list[tuple[str, str]]],
    roles: dict[str, tuple[int, ...]],
    externs: set[str],
) -> dict[str, int]:
    """Return the metrics of one file; its function shapes are added to ``seen``."""
    clean = mask(text)
    row = dict.fromkeys(METRICS, 0)
    for key, pattern in SITE_PATTERNS.items():
        row[key] = (
            pattern(text)
            if callable(pattern)
            else len(re.findall(pattern, clean, re.M))
        )
    row["byte_offsets"] = 0
    row["comma"] = 0
    row["externs"] = 0
    for declaration in EXTERN.findall(clean):
        signature = normalize(declaration)
        row["externs"] += signature in externs
        externs.add(signature)
    row["funcs"] = 0
    row["lines"] = 0
    row["notes"] = len(NOTE.findall(text))
    row["packed"] = packed_arrays(clean)
    for name, body in bodies(clean):
        row["byte_offsets"] += byte_offsets(body)
        if "," in body:
            row["comma"] += comma_expressions(body)
        row["funcs"] += 1
        row["lines"] += body.count("\n")
        row["addr"] += bool(ADDR_NAME.fullmatch(name))
        row["names"] += len(PLACEHOLDER.findall(body))
        row["casts"] += sum(bool(RAW_CAST.search(line)) for line in body.split("\n"))
        row["harmful"] += len(HARMFUL.findall(body))
        row["literal_args"] += literal_args(body, roles)
        row["blocks"] += len(ORDER_LOCK.findall(body)) + sum(block_depths(body))
        if (
            path.endswith(".c")
            and not path.endswith(".inc.c")
            and body.count(";") >= 2
            and not macro_body(body)
        ):
            seen[shape(name, body)].append((path, name))
    return row


def scan(files: dict[str, str]) -> dict[str, dict[str, int]]:
    """Return the metrics of each file in ``files`` (path to text)."""
    seen: dict[str, list[tuple[str, str]]] = collections.defaultdict(list)
    roles = enum_roles({p: t for p, t in files.items() if p.endswith(".h")})
    externs: set[str] = set()
    rows = {
        path: _file_row(path, files[path], seen, roles, externs)
        for path in sorted(files)
    }
    for members in seen.values():
        if len({image_of(p) for p, _ in members}) < 2:
            continue
        for path, name in members:
            peers = {image_of(p) for p, n in members if n == name}
            rows[path]["pasted" if len(peers) > 1 else "twins"] += 1
    return rows


def work_files(root: Path = ROOT) -> dict[str, str]:
    return {
        str(p.relative_to(root)): p.read_text(encoding="utf-8", errors="ignore")
        for p in sorted((root / "src").rglob("*"))
        if p.suffix in (".c", ".h")
    }


def rev_files(rev: str) -> dict[str, str]:
    """Return every C file under ``src/`` at Git revision ``rev`` (``WORK`` is the tree)."""
    if rev == "WORK":
        return work_files()
    return tree_texts(rev, "src", root=ROOT)


def merge_base(base: str, to: str) -> str:
    return branch_point(base, "HEAD" if to == "WORK" else to, root=ROOT, fallback=base)


def touched(base: str, to: str) -> set[str]:
    """Return the paths that differ between ``base`` and ``to``; a renamed file lists both paths,
    so its metrics move with it.
    """
    return set(
        git(
            "diff",
            "--name-only",
            "--no-renames",
            base,
            *([] if to == "WORK" else [to]),
            root=ROOT,
        ).split()
    )


ALLOWED = re.compile(r"^Quality-Allowed:\s*(\S+)\s+(\w+)", re.M)


def allowed(base: str, to: str) -> set[tuple[str, str]]:
    """Return the ``(path, metric)`` pairs that commits between ``base`` and ``to`` accept."""
    log = messages(base, "HEAD" if to == "WORK" else to, root=ROOT, check=False)
    return set(ALLOWED.findall(log))


def worse(
    old: dict[str, dict[str, int]],
    new: dict[str, dict[str, int]],
    changed: Iterable[str],
    gate: Iterable[str] = TOTALS,
) -> list[str]:
    """Return one line per touched file whose gated metric rose, for each metric whose total
    over the touched files rose; a body moved between touched files nets to zero.
    """
    paths = sorted(set(changed) & (old.keys() | new.keys()))
    lines = []
    for metric in gate:
        before = {p: old.get(p, {}).get(metric, 0) for p in paths}
        after = {p: new.get(p, {}).get(metric, 0) for p in paths}
        if sum(after.values()) > sum(before.values()):
            lines += [
                f"{p}: {metric} {before[p]} -> {after[p]}"
                for p in paths
                if after[p] > before[p]
            ]
    return lines


def functions(
    files: dict[str, str], paths: Iterable[str]
) -> dict[tuple[str, str], tuple[int, str, bool]]:
    """Return ``(path, name) -> (placeholder tokens, body shape, is func_<ADDR>)`` for the ``MATCH``
    functions in ``paths``; a name repeated in one file keeps the worst copy.
    """
    out: dict[tuple[str, str], tuple[int, str, bool]] = {}
    for path in sorted(set(paths) & files.keys()):
        for name, body in bodies(mask(files[path])):
            prior = out.get((path, name), (0, "", False))
            out[path, name] = (
                max(unnamed(body), prior[0]),
                shape(name, body),
                bool(ADDR_NAME.fullmatch(name)),
            )
    return out


def unnamed(body: str) -> int:
    """Return the unnamed accesses in ``body``: placeholder tokens, raw width casts and constant
    indexes into a byte-pointer local, so a byte view turned into an ``unk_<OFF>`` member keeps
    the count.
    """
    return (
        len(PLACEHOLDER.findall(body))
        + len(RAW_CAST.findall(body))
        + byte_offsets(body)
    )


def byte_offsets(body: str) -> int:
    """Count constant indices into byte-pointer locals."""
    return sum(
        len(re.findall(rf"\b{name}\s*\[\s*(?:0x[0-9A-Fa-f]+|[0-9]+)\s*\]", body))
        for name in set(BYTE_LOCAL.findall(body))
    )


def ratchet(
    old: dict[str, str],
    new: dict[str, str],
    changed: Iterable[str],
    gate: Iterable[str] = PER_FUNCTION,
) -> list[str]:
    """Return one line per function that got worse in the touched files."""
    changed = list(changed)
    before, after = functions(old, changed), functions(new, changed)
    named = {sh for _, sh, addr in before.values() if not addr}
    gone = {
        name
        for _, name in before.keys() - after.keys()
        if not ADDR_NAME.fullmatch(name)
    }
    lines = []
    for (path, name), (tokens, _, _) in sorted(after.items()):
        prior = before[path, name][0] if (path, name) in before else None
        if prior is None and name in gone:
            prior = max(
                (v[0] for (_, n), v in before.items() if n == name), default=None
            )
        if "names" in gate and prior is not None and tokens > prior:
            lines.append(f"{name}: names {prior} -> {tokens}")
    kept = {name for _, name in before}
    for (_, name), (_, sh, addr) in sorted(after.items()):
        if "addr" in gate and addr and name not in kept and sh in named:
            lines.append(f"{name}: addr named -> func_<ADDR>")
    return lines


def score(row: dict[str, int]) -> int:
    return sum(WEIGHT[m] * row[m] for m in METRICS)


def totals(
    rows: dict[str, dict[str, int]], metrics: tuple[str, ...] = METRICS
) -> dict[str, int]:
    """Return the sum of every column over ``rows``."""
    out = collections.Counter()
    for row in rows.values():
        out.update(row)
    return {k: out[k] for k in (*metrics, "funcs", "lines")}


def by_image(rows: dict[str, dict[str, int]]) -> dict[str, dict[str, int]]:
    """Merge the file rows into one row per directory."""
    grouped: dict[str, dict[str, dict[str, int]]] = collections.defaultdict(dict)
    for path, row in rows.items():
        grouped[image_of(path)][path] = row
    return {image: totals(members) for image, members in grouped.items()}


def by_subsystem(
    rows: dict[str, dict[str, int]], metrics: tuple[str, ...] = METRICS
) -> dict[str, dict[str, int]]:
    """Merge the file rows into one row per subsystem of docs/subsystems.md."""
    grouped: dict[str, dict[str, dict[str, int]]] = collections.defaultdict(dict)
    for path, row in rows.items():
        name = next(
            (n for n, prefix in SUBSYSTEMS if path.startswith(prefix + "/")), "Other"
        )
        grouped[name][path] = row
    return {name: totals(members, metrics) for name, members in grouped.items()}


def ledger_text(rows: dict[str, dict[str, int]], *, files: bool = False) -> str:
    """Emit stable TSV, retaining zero columns to expose the first new occurrence."""
    groups = rows if files else by_subsystem(rows, LEDGER_METRICS)
    lines = ["\t".join(("file" if files else "subsystem", *LEDGER_METRICS))]
    for key, row in sorted(groups.items()):
        lines.append("\t".join([key, *(str(row[k]) for k in LEDGER_METRICS)]))
    return "\n".join(lines) + "\n"


def ledger_rises(
    before: dict[str, dict[str, int]], after: dict[str, dict[str, int]]
) -> list[str]:
    """A decrease cannot pay for a new workaround in another subsystem or class."""
    return [
        f"{group}: {key} {prior} -> {count}"
        for group, row in sorted(after.items())
        for key in LEDGER_METRICS
        if (count := row.get(key, 0)) > (prior := before.get(group, {}).get(key, 0))
    ]


def ledger_gate(base: str, to: str, old: dict, new: dict) -> list[str]:
    """Check the committed ceilings and ratchet against the merge base even between refreshes."""
    previous = git("show", f"{base}:{LEDGER}", root=ROOT, check=False)
    if to == "WORK":
        path = ROOT / LEDGER
        current = path.read_text() if path.is_file() else ""
    else:
        current = git("show", f"{to}:{LEDGER}", root=ROOT, check=False)
    if not current:
        return [f"{LEDGER}: missing"] if new or previous else []
    if current != previous and current != ledger_text(new):
        return [f"{LEDGER}: regenerate with tools/checks/quality.py --ledger"]
    limits = {}
    for row in csv.DictReader(current.splitlines(), delimiter="\t"):
        group = row.pop("subsystem")
        limits[group] = {key: int(value) for key, value in row.items()}
    actual = by_subsystem(new, LEDGER_METRICS)
    hits = ledger_rises(limits, actual)
    if previous:
        hits.extend(ledger_rises(by_subsystem(old, LEDGER_METRICS), actual))
    return sorted(set(hits))


def markdown_table(rows: dict[str, dict[str, int]]) -> str:
    """Return the debt table of docs/subsystems.md, one row per subsystem, then the total."""
    cols = ("funcs", "addr", "names", "casts", "harmful", "twins", "pasted")
    heads = (
        "Matched functions",
        "`addr`",
        "`names`",
        "`casts`",
        "`harmful`",
        "`twins`",
        "`pasted`",
    )
    groups = by_subsystem(rows)
    order = [n for n, _ in SUBSYSTEMS if n in groups] + (
        ["Other"] if "Other" in groups else []
    )
    body = [[name, *(str(groups[name][c]) for c in cols)] for name in order]
    total = totals(rows)
    body.append(["Total", *(str(total[c]) for c in cols)])
    table = [["Subsystem", *heads], *body]
    width = [max(len(r[i]) for r in table) for i in range(len(heads) + 1)]
    lines = [
        "| "
        + " | ".join(
            (cell.ljust(width[i]) if i == 0 else cell.rjust(width[i]))
            for i, cell in enumerate(r)
        )
        + " |"
        for r in table
    ]
    rule = ["-" * width[0], *("-" * (w - 1) + ":" for w in width[1:])]
    lines.insert(1, "| " + " | ".join(rule) + " |")
    return "\n".join(lines)


def markdown_document(source: str, rows: dict[str, dict[str, int]]) -> str:
    """Return ``source`` with the fresh debt table between its markers."""
    head, marker, rest = source.partition(TABLE_BEGIN)
    _, end, tail = rest.partition(TABLE_END)
    if not marker or not end:
        raise ValueError("missing quality table markers")
    return f"{head}{TABLE_BEGIN}\n\n{markdown_table(rows)}\n\n{TABLE_END}{tail}"


def write_markdown(source: Path, target: Path, rows: dict[str, dict[str, int]]) -> bool:
    """Write ``source`` with a fresh table between its markers to ``target``; return True when it differs."""
    text = source.read_text()
    try:
        new = markdown_document(text, rows)
    except ValueError:
        raise SystemExit(
            f"quality: {source} lacks the {TABLE_BEGIN} / {TABLE_END} markers"
        ) from None
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(new)
    return new != text


def freshness_problems(
    ledger: str, document: str, rows: dict[str, dict[str, int]]
) -> list[str]:
    """Return one line per stale generated artifact against ``rows``."""
    found = []
    if ledger != ledger_text(rows):
        found.append(
            f"{LEDGER}: stale; regenerate with tools/checks/quality.py --ledger > {LEDGER}"
        )
    try:
        document_current = markdown_document(document, rows)
    except ValueError:
        document_current = None
    if document != document_current:
        found.append(
            "docs/subsystems.md: stale; run tools/checks/quality.py --markdown --update"
        )
    return found


def revision_text(to: str, path: str) -> str:
    """Return a repository file at ``to`` (or the working tree), empty when absent."""
    if to == "WORK":
        file = ROOT / path
        return file.read_text(encoding="utf-8") if file.is_file() else ""
    return git("show", f"{to}:{path}", root=ROOT, check=False)


def freshness_gate(to: str, rows: dict[str, dict[str, int]]) -> list[str]:
    """Check the committed generated artifacts at ``to`` are current."""
    return freshness_problems(
        revision_text(to, LEDGER),
        revision_text(to, SUBSYSTEMS_DOC.relative_to(ROOT).as_posix()),
        rows,
    )


def ranked(
    rows: dict[str, dict[str, int]], limit: int
) -> list[tuple[str, dict[str, int]]]:
    """Return the scored rows worst first."""
    ordered = sorted(rows.items(), key=lambda kv: (-score(kv[1]), kv[0]))
    return [(key, row) for key, row in ordered[:limit] if score(row)]


def queue_rows(rows: dict[str, dict[str, int]], limit: int) -> list[dict]:
    return [
        {"file": key, "score": score(row), **{c: row[c] for c in ("funcs", *METRICS)}}
        for key, row in ranked(rows, limit)
    ]


def table(rows: dict[str, dict[str, int]], limit: int, label: str) -> str:
    """Return the rows worst first as aligned text."""
    cols = ("funcs", *METRICS)
    out = [f"{'score':>6} " + " ".join(f"{c:>7}" for c in cols) + f"  {label}"]
    for key, row in ranked(rows, limit):
        out.append(
            f"{score(row):>6} " + " ".join(f"{row[c]:>7}" for c in cols) + f"  {key}"
        )
    return "\n".join(out)


def build_parser() -> argparse.ArgumentParser:
    """Return the command-line parser."""
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument(
        "--diff", metavar="BASE", help="gate touched files against BASE"
    )
    parser.add_argument("--to", default="HEAD", help="revision to gate, or WORK (HEAD)")
    parser.add_argument(
        "--ledger", action="store_true", help="print workaround counts as TSV"
    )
    parser.add_argument("--queue", action="store_true", help="list files worst first")
    parser.add_argument(
        "--jsonl", action="store_true", help="with --queue: one JSON object per line"
    )
    parser.add_argument(
        "--markdown",
        action="store_true",
        help="write docs/subsystems.md with a fresh table to build/subsystems.md",
    )
    parser.add_argument(
        "--update",
        action="store_true",
        help="with --markdown: rewrite docs/subsystems.md",
    )
    parser.add_argument("-n", type=int, default=30, help="rows to show (30)")
    parser.add_argument(
        "--gate", default=",".join(GATED), help="metrics the gate checks"
    )
    return parser


def run_gate(args: argparse.Namespace, parser: argparse.ArgumentParser) -> int:
    """Fail when a file touched since ``--diff`` got worse on a gated metric."""
    gate = [m for m in args.gate.split(",") if m]
    bad = [m for m in gate if m not in METRICS]
    if bad:
        parser.error(f"unknown metric: {', '.join(bad)}")
    base = merge_base(args.diff, args.to)
    old_files, new_files = rev_files(base), rev_files(args.to)
    changed = touched(base, args.to)
    accepted = allowed(base, args.to)
    # The metrics are counted once per revision; the gate reads them per metric.
    old_rows, new_rows = scan(old_files), scan(new_files)
    found = ledger_gate(base, args.to, old_rows, new_rows)
    found += freshness_gate(args.to, new_rows)
    for metric in gate:
        left = {p for p in changed if (p, metric) not in accepted}
        if metric in PER_FUNCTION:
            found += ratchet(old_files, new_files, left, [metric])
        else:
            found += worse(old_rows, new_rows, left, [metric])
    for line in found:
        print(line)
    if found:
        print(f"quality: {len(found)} failures against {args.diff}")
        return 1
    print(f"quality: no touched file got worse against {args.diff}")
    return 0


def main(argv: list[str] | None = None) -> int:
    """Run one report, queue or gate."""
    parser = build_parser()
    args = parser.parse_args(argv)
    if args.diff:
        return run_gate(args, parser)
    rows = scan(rev_files("WORK"))
    if args.ledger:
        print(ledger_text(rows, files=args.queue), end="")
        return 0
    if args.markdown:
        target = SUBSYSTEMS_DOC if args.update else ROOT / "build" / "subsystems.md"
        changed = write_markdown(SUBSYSTEMS_DOC, target, rows)
        print(
            f"quality: {target.relative_to(ROOT)} written, "
            f"docs/subsystems.md {'is stale' if changed else 'is current'}"
        )
        return 0
    if args.queue:
        if args.jsonl:
            for row in queue_rows(rows, args.n):
                print(json.dumps(row, ensure_ascii=False))
        else:
            print(table(rows, args.n, "file"))
        return 0
    print(table(by_image(rows), 10**6, "directory"))
    total = totals(rows)
    print("total  " + " ".join(f"{m}={total[m]}" for m in ("funcs", *METRICS)))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
