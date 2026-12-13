"""Shared C source/header parser for all checks and analysis tools.

Provides comment/string masking, preprocessor stripping, top-level brace/statement
scanning, function/prototype/call extraction, include-graph traversal, and signature
comparison in one module so no checker re-implements C lexing.
"""

from __future__ import annotations

import collections
import os
import re
from bisect import bisect_left
from dataclasses import dataclass, field
from pathlib import Path

from bof3.adapters.git import ls_files

SOURCE_DIRS = ("src", "include")

_MASKED = re.compile(
    r"/\*.*?(?:\*/|\Z)|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"?|'(?:\\.|[^'\\\n])*'?", re.S
)
_NOT_NEWLINE = re.compile(r"[^\n]")
_KEYWORDS = frozenset(
    "if while for switch return sizeof else do case goto defined typeof __attribute__".split()
)
_TYPES = frozenset("void s8 s16 s32 u8 u16 u32 int char short long unsigned".split())
_QUALIFIERS = frozenset(("struct", "union", "enum", "unsigned", "signed", "const"))
_MARKERS = re.compile(
    r"\b(static|extern|inline|INLINE|STATIC|MATCH|NON_MATCHING|FAKE_MATCH|MATCH_FAKE)\b"
)
_HEAD = re.compile(
    r"\s*((?:[\w\s\*]+?)[\s\*])(\w+)\s*"
    r"\(([^;{}()]*(?:\([^()]*\)[^;{}()]*)*)\)\s*([;{])"
)
_BOUNDARY = re.compile(r"[;}]")
_BRACE = re.compile(r"[{}]")
_NON_SPACE = re.compile(r"\S")
_INCLUDE = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)


def tracked(root: Path, *paths: str) -> list[str]:
    """Return tracked repo-relative files under ``paths`` (default: C sources)."""
    return ls_files(*(paths or SOURCE_DIRS), root=root)


def tracked_c(root: Path) -> list[str]:
    return [name for name in tracked(root) if name.endswith((".c", ".h"))]


def read(root: Path, name: str) -> str:
    return (root / name).read_text(encoding="utf-8", errors="replace")


def mask(text: str) -> str:
    """Blank comments, strings, and character literals; newlines and length stay."""
    return _MASKED.sub(lambda m: _NOT_NEWLINE.sub(" ", m[0]), text)


def avoid_ub_guards(text: str) -> int:
    """Count conditional directives that test AVOID_UB, once per logical line."""
    joined = text.replace("\\\n", "")
    if "AVOID_UB" not in joined:
        return 0
    pattern = r"^[ \t]*#[ \t]*(?:if|elif)(?:n?def)?\b.*\bAVOID_UB\b"
    return len(re.findall(pattern, mask(joined), re.M))


def drop_dead(text: str) -> str:
    """Blank every ``#if 0`` block, keeping line numbers."""
    out, depth, dead = [], 0, 0
    for line in text.split("\n"):
        word = re.match(r"\s*#\s*(if|ifdef|ifndef|else|endif)\b\s*(\S*)", line)
        if word:
            if word[1] == "else":
                if dead == depth:
                    dead = 0
                out.append("")
                continue
            if word[1] == "endif":
                depth -= 1
                if dead and depth < dead:
                    dead = 0
                    out.append("")
                    continue
            else:
                depth += 1
                if not dead and word[1] == "if" and word[2] == "0":
                    dead = depth
        out.append("" if dead else line)
    return "\n".join(out)


def strip_comments(text: str) -> str:
    """Blank comments, ``extern "C"`` wrappers, and preprocessor lines; keep line numbers."""
    if re.search(r'extern\s+"C"\s*\{', text):
        text = re.sub(r'extern\s+"C"\s*\{', "", text)
        end = text.rfind("\n}")
        if end >= 0:
            text = text[:end] + text[end + 2 :]
    text = mask(text)
    out, continued = [], False
    for line in text.split("\n"):
        if continued or line.lstrip().startswith("#"):
            continued = line.rstrip().endswith("\\")
            out.append("")
        else:
            out.append(line)
    return "\n".join(out)


def normalize(text: str) -> str:
    return re.sub(r"\s+", " ", re.sub(r"\s*\*\s*", "*", text)).strip()


def split_args(params: str) -> list[str]:
    """Split a parameter or argument list at top-level commas; ``void`` and empty give ``[]``."""
    params = params.strip()
    if params in ("", "void"):
        return []
    parts, depth, current = [], 0, ""
    for ch in params:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append(current.strip())
            current = ""
        else:
            current += ch
    parts.append(current.strip())
    return parts


def split_param(param: str) -> tuple[str, str]:
    """Split one parameter into ``(type, name)``; the name is empty when absent."""
    if param == "...":
        return ("...", "")
    pointer = re.match(r"^(.*)\(\s*\*\s*(\w+)\s*\)(.*)$", param, re.S)
    match = re.match(r"^(.*?)(\w+)((?:\[[^\]]*\])*)$", param, re.S)
    if not match or not match.group(1).strip() or match.group(1).strip() in _QUALIFIERS:
        return (normalize(param), "")
    if pointer:
        return (
            normalize(pointer.group(1) + "(*)" + pointer.group(3)),
            pointer.group(2),
        )
    return (normalize(match.group(1) + match.group(3)), match.group(2))


def matching_brace(masked: str, open_idx: int) -> int:
    """Return the index of the ``}`` matching ``{`` at ``open_idx``, or ``-1``."""
    depth = 0
    for m in _BRACE.finditer(masked, open_idx):
        depth += 1 if m[0] == "{" else -1
        if depth == 0:
            return m.start()
    return -1


def top_level(text: str) -> tuple[str, list[tuple[int, int]]]:
    """Return ``text`` with every top-level brace body emptied (lines kept) and the spans."""
    spans: list[tuple[int, int]] = []
    depth, start = 0, 0
    for m in _BRACE.finditer(text):
        if m[0] == "{":
            if depth == 0:
                start = m.start()
            depth += 1
        else:
            depth -= 1
            if depth == 0:
                spans.append((start, m.start()))
    parts, pos = [], 0
    for a, b in spans:
        parts.append(text[pos : a + 1])
        parts.append("\n" * text.count("\n", a + 1, b))
        pos = b
    parts.append(text[pos:])
    return "".join(parts), spans


def heads(top: str) -> list[re.Match[str]]:
    """Return declaration head matches in ``top`` (output of ``top_level``)."""
    found: list[re.Match[str]] = []
    end = 0
    for start in [0, *(m.end() for m in _BOUNDARY.finditer(top))]:
        if start < end:
            continue
        text = _NON_SPACE.search(top, start)
        if text is None:
            break
        m = _HEAD.match(top, max(start, text.start() - 2))
        if m is not None:
            found.append(m)
            end = m.end()
    return found


def comment_above(lines: list[str], line_1based: int) -> str:
    """Return the contiguous comment block immediately above ``line_1based``."""
    i = line_1based - 2
    collected: list[str] = []
    while i >= 0:
        s = lines[i].strip()
        if not s:
            if collected:
                break
            i -= 1
            continue
        if s.startswith(("//", "/*", "*")) or s.endswith("*/"):
            collected.append(lines[i])
            i -= 1
            continue
        break
    return "\n".join(reversed(collected))


@dataclass(frozen=True, slots=True)
class Decl:
    """A prototype (``kind == "proto"``) or a definition (``"def"``)."""

    kind: str
    file: str
    line: int
    ret: str
    params: tuple[tuple[str, str], ...]
    unspecified: bool


@dataclass(frozen=True, slots=True)
class Call:
    """A call inside a function body."""

    name: str
    file: str
    line: int
    before: str


@dataclass(frozen=True, slots=True)
class Problem:
    """One prototype that disagrees with its owner."""

    kind: str
    name: str
    file: str
    line: int
    detail: str


@dataclass
class Tree:
    """Declarations, definitions, calls, and include graph of a set of C files."""

    texts: dict[str, str]
    decls: dict[str, list[Decl]] = field(
        default_factory=lambda: collections.defaultdict(list)
    )
    calls: list[Call] = field(default_factory=list)
    stripped: dict[str, str] = field(default_factory=dict)
    includes: dict[str, list[str]] = field(default_factory=dict)
    macros: set[str] = field(default_factory=set)
    variables: set[str] = field(default_factory=set)

    def __post_init__(self) -> None:
        for name in sorted(self.texts):
            self._read(name)
        self._includes()

    def _includes(self) -> None:
        known = set(self.texts)
        for name, text in self.texts.items():
            found = []
            for m in _INCLUDE.finditer(text):
                for base in (
                    os.path.dirname(name),
                    "src",
                    "include",
                    "include/platform/psx/psyq",
                ):
                    candidate = os.path.normpath(os.path.join(base, m.group(1)))
                    if candidate in known:
                        found.append(candidate)
                        break
            self.includes[name] = found

    def _read(self, name: str) -> None:
        text = strip_comments(self.texts[name])
        self.stripped[name] = text
        top, spans = top_level(text)
        newlines = [m.start() for m in re.finditer("\n", text)]
        for m in heads(top):
            ret, fname, params, end = m.groups()
            ret = ret.strip()
            if fname in _KEYWORDS or "=" in ret or ret.split()[-1:] == ["return"]:
                continue
            if re.search(r"\btypedef\b", ret):
                continue
            line = top.count("\n", 0, m.start(2)) + 1
            self.decls[fname].append(
                Decl(
                    "def" if end == "{" else "proto",
                    name,
                    line,
                    normalize(_MARKERS.sub("", ret)),
                    tuple(split_param(p) for p in split_args(params)),
                    params.strip() == "",
                )
            )
        for a, b in spans:
            body = text[a : b + 1]
            for m in re.finditer(r"(?<![\w.>])(\w+)\s*\(", body):
                callee = m.group(1)
                if callee in _KEYWORDS or callee in _TYPES:
                    continue
                self.calls.append(
                    Call(
                        callee,
                        name,
                        bisect_left(newlines, a + m.start()) + 1,
                        body[max(0, m.start() - 12) : m.start()],
                    )
                )
        for m in re.finditer(r"^\s*#\s*define\s+(\w+)", self.texts[name], re.M):
            self.macros.add(m.group(1))
        for m in re.finditer(r"\(\s*\*\s*(\w+)\s*\)", text):
            self.variables.add(m.group(1))
        for m in re.finditer(r"[\s\*](\w+)\s*(?:=|\[)", text):
            self.variables.add(m.group(1))

    def kind(self, name: str, kind: str) -> list[Decl]:
        return [d for d in self.decls.get(name, ()) if d.kind == kind]

    def views(self) -> dict[str, list[set[str]]]:
        """Return what each file sees, once per unit that compiles it."""
        included_by: dict[str, list[str]] = collections.defaultdict(list)
        for name, found in self.includes.items():
            for inc in found:
                included_by[inc].append(name)
        closures: dict[str, set[str]] = {}

        def units(name: str) -> set[str]:
            seen, stack, found = {name}, [name], set()
            while stack:
                current = stack.pop()
                if current.endswith(".c") and not current.endswith(".inc.c"):
                    found.add(current)
                for parent in included_by.get(current, ()):
                    if parent not in seen:
                        seen.add(parent)
                        stack.append(parent)
            return found

        result = {}
        for name in self.texts:
            result[name] = []
            for root in sorted(units(name) or {name}):
                if root not in closures:
                    closures[root] = self.closure(root)
                result[name].append(closures[root])
        return result

    def closure(self, name: str) -> set[str]:
        """Return ``name`` and every file it includes, directly or not."""
        seen, stack = {name}, [name]
        while stack:
            for inc in self.includes.get(stack.pop(), ()):
                if inc not in seen:
                    seen.add(inc)
                    stack.append(inc)
        return seen


def signature_rows(tree: Tree) -> list[Problem]:
    """Return prototypes that disagree with their owning definition."""
    views = tree.views()
    visible: dict[str, set[str]] = {}
    rows: list[Problem] = []
    for name, found in tree.decls.items():
        defs = [d for d in found if d.kind == "def"]
        if not defs:
            continue
        for p in (d for d in found if d.kind == "proto"):
            if p.file not in visible:
                visible[p.file] = set().union(*views[p.file])
            sees = visible[p.file]
            owners = [d for d in defs if _owns(d, p, sees)]
            if (
                not owners
                or any(_same_signature(d, p) for d in owners)
                or _kept(tree, p)
            ):
                continue
            owner = owners[0]
            rows.append(
                Problem(
                    "signature_differs",
                    name,
                    p.file,
                    p.line,
                    f"{_shape(p)} vs {_shape(owner)} ({owner.file})",
                )
            )
    return sorted(rows, key=lambda r: (r.file, r.line, r.name))


def _shape(d: Decl) -> str:
    if d.unspecified:
        return f"{d.ret}()"
    return f"{d.ret}({', '.join(t for t, _ in d.params)})"


def _image(path: str) -> str:
    return "/".join(path.split("/")[:5]) if path.startswith("src/overlays/") else ""


def _owns(d: Decl, p: Decl, sees: set[str]) -> bool:
    return (
        d.file in sees
        or d.file.startswith("src/engine/")
        or bool(_image(p.file) and _image(d.file) == _image(p.file))
    )


def _same_signature(d: Decl, p: Decl) -> bool:
    if d.ret != p.ret:
        return False
    if p.unspecified or d.unspecified:
        return True
    types = lambda x: [t for t, _ in x.params if t != "void"]  # noqa: E731
    return types(d) == types(p)


def _kept(tree: Tree, p: Decl) -> bool:
    lines = tree.texts[p.file].split("\n")
    return any("sig-kept:" in line for line in lines[max(0, p.line - 3) : p.line])
