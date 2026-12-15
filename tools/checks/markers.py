#!/usr/bin/env python3
"""Fail when a function definition in src/ does not carry exactly one status marker.

The rule is in include/match/match.h: every lifted function starts its definition with one
marker. ``MATCH`` marks a body that compiles in the default build. ``NON_MATCHING`` marks a
draft, which must sit under ``#ifdef NON_MATCHING`` with its ``INCLUDE_ASM`` in the ``#else``.
A hand-written assembly function (every function in ``asm/*/hand/`` and nowhere else) links its
assembly under ``#if USE_ASM`` and puts its plain (unmarked) C equivalent in the ``#else`` branch.
``--diff REF`` runs the same whole-tree marker scan and fails a new ``#ifdef NON_MATCHING`` draft:
every function is matched, so none may land.
Status markers never take a ``FAKE:`` note.
The one exception is a ``static inline`` helper in a header, which is not a lifted function. PsyQ
stubs such as ``__main`` carry ``MATCH`` like any other definition.

The scan tokenizes each file, so wrapped signatures, comments, strings and macro bodies do not
confuse it. A definition is a top-level ``{`` that follows a parameter list. Both branches of an
``#if`` count, since each defines the function for one build. A marker on anything that is not
a definition (for example ``MATCH INCLUDE_ASM(f);``) fails as well.

Usage: python3 tools/checks/markers.py [FILE...]    (default: every tracked src/**/*.c and *.h)
"""

from __future__ import annotations

import re
import sys
from dataclasses import dataclass
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.adapters.git import ls_files
from checks.names import added_lines

MARKERS = ("MATCH", "NON_MATCHING")
TOKEN = re.compile(
    r"""
      (?P<comment>/\*.*?\*/|//[^\n]*)
    | (?P<string>"(?:\\.|[^"\\\n])*")
    | (?P<char>'(?:\\.|[^'\\\n])*')
    | (?P<directive>^[ \t]*\#(?:\\\n|[^\n])*)
    | (?P<ident>[A-Za-z_]\w*)
    | (?P<number>\d[\w.]*)
    | (?P<space>[ \t\r]+|\n)
    | (?P<punct>.)
    """,
    re.DOTALL | re.MULTILINE | re.VERBOSE,
)


@dataclass(frozen=True)
class Violation:
    path: str
    line: int
    name: str
    problem: str

    def __str__(self) -> str:
        return f"{self.path}:{self.line}: {self.name}: {self.problem}"


def _switch(stack: list[tuple[str, bool]]) -> str:
    """The open switch the next token sits in: ``draft``, ``hand``, ``use_asm`` or ``plain``."""
    for guard, in_else in stack:
        if guard == "draft" and not in_else:
            return "draft"
        if guard == "use_asm":
            return "hand" if in_else else "use_asm"
    return "plain"


Head = list[tuple[str, int, str]]
ATTEMPT_COMMENT = re.compile(
    r"\b(?:NON_?MATCHING(?:\s|:)|first diff(?:erence|ering)?|\btried\b)", re.I
)
NON_MATCHING_GUARD = re.compile(r"defined\s*\(?\s*NON_MATCHING\s*\)?")


def _definition_problem(head: Head, markers: Head) -> str | None:
    """Why a definition's markers are wrong, or None."""
    guard = head[0][2] if head else "plain"
    if guard == "hand":
        if not markers:
            return None
        if len(markers) > 1:
            return f"{len(markers)} markers; a definition in `#else` of `#if USE_ASM` takes no marker"
        if markers[0][0] == "NON_MATCHING":
            return "NON_MATCHING outside `#ifdef NON_MATCHING`"
        return "MATCH inside `#if USE_ASM`"
    if len(markers) != 1:
        kind = "no marker" if not markers else f"{len(markers)} markers"
        return f"{kind}; a definition needs exactly one"
    marker, _, _ = head[0]
    if marker not in MARKERS:
        return "the marker must be the first token of the definition"
    if marker == "NON_MATCHING" and guard != "draft":
        return f"{marker} outside `#ifdef NON_MATCHING`"
    if marker == "MATCH" and guard == "use_asm":
        return "MATCH inside `#if USE_ASM`"
    if marker == "MATCH" and guard != "plain":
        return "MATCH inside a draft switch"
    return None


def _head_violation(
    path: str, head: Head, is_definition: bool, line: int
) -> Violation | None:
    """The marker problem of one declaration or definition head, or None when it is fine."""
    markers = [t for t in head if t[0] in MARKERS]
    if not markers and (not is_definition or any(t[0] == "inline" for t in head)):
        return None  # `static inline` helpers are not lifted functions
    where = markers[0][1] if markers else head[0][1] if head else line
    if not is_definition:
        return Violation(
            path,
            where,
            _head_text(head),
            "marker on something that is not a function definition",
        )
    problem = _definition_problem(head, markers)
    return Violation(path, where, _function_name(head), problem) if problem else None


def _comment_problem(comment: str, after: str) -> str | None:
    """Why a comment does not belong in the source, or None."""
    if re.match(r"[ \t]*\n[ \t]*INCLUDE_ASM\s*\(", after):
        return "comment above INCLUDE_ASM; drop it"
    if ATTEMPT_COMMENT.search(comment):
        return "attempt note in a comment; a function is matched"
    return None


def _apply_directive(directive: str, stack: list[tuple[str, bool]]) -> None:
    """Track the `#if` nesting and which branches are the draft or USE_ASM switch."""
    parsed = re.match(r"\s*#\s*(\w*)\s*(.*)", directive.replace("\\\n", " "), re.DOTALL)
    word, rest = parsed.groups() if parsed else ("", "")
    if word in ("if", "ifdef", "ifndef"):
        is_draft = (word == "ifdef" and rest.strip() == "NON_MATCHING") or (
            word == "if" and NON_MATCHING_GUARD.fullmatch(rest.strip())
        )
        is_use_asm = word == "if" and rest.strip() == "USE_ASM"
        stack.append(("draft" if is_draft else "use_asm" if is_use_asm else "", False))
    elif word == "else" and stack:
        stack[-1] = (stack[-1][0], True)
    elif word == "elif" and stack:
        stack[-1] = ("", True)
    elif word == "endif" and stack:
        stack.pop()


class _Scanner:
    """Walks the tokens of one file and collects the definition heads it finds."""

    def __init__(self, path: str) -> None:
        self.path = path
        self.found: list[Violation] = []
        self.hand_defs: list[tuple[int, str]] = []
        self.stack: list[tuple[str, bool]] = []
        self.head: Head = []
        self.depth = 0
        self.body_is_function = False
        self.kr_params = False

    def reset_head(self) -> None:
        self.head.clear()
        self.kr_params = False

    def judge(self, is_definition: bool, line: int) -> None:
        if (
            is_definition
            and self.head
            and self.head[0][2] == "hand"
            and not any(t[0] == "inline" for t in self.head)
        ):
            self.hand_defs.append((self.head[0][1], _function_name(self.head)))
        violation = _head_violation(self.path, self.head, is_definition, line)
        if violation:
            self.found.append(violation)

    def body_token(self, tok: str) -> None:
        """A token inside a braced body: track where the body ends."""
        if tok == "{":
            self.depth += 1
        elif tok == "}":
            self.depth -= 1
            if self.depth == 0 and self.body_is_function:
                self.body_is_function = False
                self.reset_head()

    def head_token(self, tok: str, line: int) -> None:
        """A token at the top level: a head token, or the `{`, `;` or `}` that ends it."""
        draft = _switch(self.stack)
        if tok == "{":
            if self.head and (self.head[-1][0] == ")" or self.kr_params):
                self.judge(True, line)
                self.body_is_function = True
            self.depth = 1
        elif tok == ";":
            if _starts_kr_params(self.head):
                self.head.append((tok, line, draft))
                self.kr_params = True
                return
            self.judge(False, line)
            self.reset_head()
        elif tok == "}":
            self.reset_head()
        else:
            self.head.append((tok, line, draft))


def _scan_text(text: str, path: str = "<text>") -> _Scanner:
    scan = _Scanner(path)
    line = 1
    for m in TOKEN.finditer(text):
        kind, tok = m.lastgroup, m.group()
        tok_line = line
        line += tok.count("\n")
        if kind == "comment":
            problem = _comment_problem(tok, text[m.end() :])
            if problem:
                scan.found.append(Violation(path, tok_line, "comment", problem))
        elif kind == "directive":
            _apply_directive(tok, scan.stack)
        elif kind in ("string", "char", "number", "space"):
            continue
        elif scan.depth > 0:
            scan.body_token(tok)
        else:
            scan.head_token(tok, tok_line)
    return scan


def check_text(text: str, path: str = "<text>") -> list[Violation]:
    return _scan_text(text, path).found


def _starts_kr_params(head: list[tuple[str, int, str]]) -> bool:
    """True for ``name(a, b) type a;``: an old-style definition whose parameter types follow."""
    toks = [t[0] for t in head]
    if "(" not in toks or "=" in toks:
        return False
    open_i = toks.index("(")
    if open_i > 0 and toks[open_i - 1] in ("FAKE", "PORT", "ALIGNED"):
        return False
    close = toks.index(")") if ")" in toks else -1
    names = toks[open_i + 1 : close]
    if close < 0 or close == len(toks) - 1 or not names or names == ["void"]:
        return False
    if not re.fullmatch(r"[A-Za-z_]\w*", toks[close + 1]):
        return False
    return all(t == "," or re.fullmatch(r"[A-Za-z_]\w*", t) for t in names)


def _head_text(head: list[tuple[str, int, str]]) -> str:
    return " ".join(t[0] for t in head)[:60]


def _function_name(head: list[tuple[str, int, str]]) -> str:
    for i, (tok, _, _) in enumerate(head):
        if tok == "(" and i > 0:
            return head[i - 1][0]
    return "(unnamed)"


def tracked_sources() -> list[str]:
    return ls_files("src/*.c", "src/*.h")


def hand_names(hand_file: str) -> set[str]:
    """The names a hand file answers to: its stem and each symbol it exports."""
    path = Path(hand_file)
    text = path.read_text(errors="ignore") if path.exists() else ""
    return {path.stem, *re.findall(r"^\s*\.globl\s+(\w+)", text, re.M)}


def check_hand_units(hand_files: list[str], sources: dict[str, str]) -> list[Violation]:
    """Every asm/*/hand/ function needs a plain C model in `#else` of `#if USE_ASM`, and nothing else may have one."""
    names = {f: hand_names(f) for f in hand_files}
    hand = set().union(*names.values())
    marked: set[str] = set()
    found: list[Violation] = []
    for path, text in sources.items():
        for line, name in _scan_text(text, path).hand_defs:
            marked.add(name)
            if name not in hand:
                found.append(
                    Violation(
                        path,
                        line,
                        name,
                        "C model in `#else` of `#if USE_ASM` with no asm/*/hand/ file",
                    )
                )
    for name in sorted(Path(f).stem for f, n in names.items() if not n & marked):
        found.append(
            Violation(
                "asm/hand",
                1,
                name,
                "hand-written assembly without `#if USE_ASM` C model",
            )
        )
    return found


def tracked_hand_files() -> list[str]:
    return ls_files("asm/**/hand/*.s")


def marker_problems(paths: list[str], whole_tree: bool) -> list[Violation]:
    """Print and return every definition in `paths` without exactly one marker."""
    sources = {p: Path(p).read_text(encoding="utf-8", errors="ignore") for p in paths}
    problems: list[Violation] = []
    if whole_tree:
        problems += check_hand_units(tracked_hand_files(), sources)
    for path, text in sources.items():
        problems += check_text(text, path)
    for problem in problems:
        print(problem, file=sys.stderr)
    if problems:
        print(
            f"check-markers: {len(problems)} definition(s) without exactly one marker",
            file=sys.stderr,
        )
    return problems


def main(argv: list[str]) -> int:
    if argv and argv[0] in ("-h", "--help"):
        print(__doc__.strip())
        return 0
    if argv and argv[0] == "--diff":
        if len(argv) != 2:
            print("usage: python3 tools/checks/markers.py --diff REF", file=sys.stderr)
            return 2
        bad = 1 if marker_problems(tracked_sources(), whole_tree=True) else 0
        for path, line, text in added_lines(argv[1]):
            if re.match(r"\s*#\s*if(?:def)?\s+NON_MATCHING\b", text):
                print(
                    f"{path}:{line}: a draft cannot land: every function is matched",
                    file=sys.stderr,
                )
                bad = 1
        if bad:
            print(
                f"check-markers: markers or drafts fail against {argv[1]}",
                file=sys.stderr,
            )
            return 1
        print(
            f"check-markers: every definition carries one marker; no draft landed "
            f"against {argv[1]}"
        )
        return 0
    paths = argv or tracked_sources()
    problems = marker_problems(paths, whole_tree=not argv)
    if problems:
        return 1
    print(f"check-markers: {len(paths)} files, every definition carries one marker")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
