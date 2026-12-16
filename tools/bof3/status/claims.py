"""What an authored file claims about the unit it is named for."""

from __future__ import annotations

import re
from collections.abc import Mapping
from dataclasses import dataclass
from functools import cache
from pathlib import Path
from types import MappingProxyType

MATCH = "MATCH"
NON_MATCHING = "NON_MATCHING"

# Horizontal-only leading whitespace, so a blank line above the marker is not part of it.
MARKER_RE = re.compile(rf"^[ \t]*({MATCH}|{NON_MATCHING})\b", re.MULTILINE)
FUNC_RE = re.compile(r"\bfunc_([0-9A-Fa-f]{8})\b")
#: The name a marker line defines: the first identifier followed by `(`.
DEFINED_NAME_RE = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
NO_NAMES: Mapping[str, int] = MappingProxyType({})
INCLUDE_ASM_RE = re.compile(
    r"^[ \t]*(?:#\s*else[ \t]*)?(?:MATCH[ \t]+)?INCLUDE_ASM\s*"
    r"\(\s*(?:[^,()]+,\s*)?func_(?P<address>[0-9A-Fa-f]{8})\s*\)",
    re.MULTILINE,
)

#: A draft starts with `NON_MATCHING`; the rest of the line names the function.
DRAFT_RE = re.compile(r"^NON_MATCHING\s", re.MULTILINE)
DRAFT_BYTES = re.compile(rb"^NON_MATCHING\s", re.MULTILINE)

QUOTE_INCLUDE_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"', re.MULTILINE)


@cache
def _own(path: Path) -> tuple[str, tuple[Path, ...]]:
    """Return one file's text and the quoted includes the compiler finds (`-I` file dir, src, include)."""
    text = path.read_text(encoding="utf-8", errors="replace")
    roots = [path.parent]
    for ancestor in path.parents:
        if ancestor.name == "src":
            roots += [ancestor, ancestor.parent / "include"]
    found = []
    for name in QUOTE_INCLUDE_RE.findall(text):
        hit = next((r / name for r in roots if (r / name).is_file()), None)
        if hit is not None:
            found.append(hit.resolve())
    return text, tuple(found)


def _closure(path: Path) -> list[Path]:
    """Return the file and every header it includes, once each, in include order."""
    seen: set[Path] = set()
    pending = [path.resolve()]
    order = []
    while pending:
        current = pending.pop(0)
        if current in seen:
            continue
        seen.add(current)
        order.append(current)
        pending.extend(_own(current)[1])
    return order


def source_text(path: Path) -> str:
    """Return the file's text followed by the text of every header it includes, once each."""
    return "\n".join(_own(current)[0] for current in _closure(path))


TYPE_OF_CLAIM = {MATCH: "matching", NON_MATCHING: "non_matching"}


@dataclass(frozen=True, slots=True)
class Marker:
    """One source marker, resolved against the requested function address."""

    claim_type: str | None
    foreign: int | None
    claim: str | None
    path: Path


@cache
def _own_marker_lines(path: Path) -> tuple[tuple[str, str], ...]:
    """Return each marker's claim and line in one file's own text."""
    text = _own(path)[0]
    lines = []
    for match in MARKER_RE.finditer(text):
        end = text.find("\n", match.start())
        lines.append(
            (match.group(1), text[match.start() : end if end >= 0 else len(text)])
        )
    return tuple(lines)


def _marker_lines(path: Path) -> list[tuple[str, str]]:
    return [line for current in _closure(path) for line in _own_marker_lines(current)]


def read(path: Path, unit_address: int, names: Mapping[str, int] = NO_NAMES) -> Marker:
    """Read the marker for `unit_address`, preserving single-marker files."""
    found = [
        (claim, _named_address(line, names)) for claim, line in _marker_lines(path)
    ]
    if not found:
        return Marker(claim_type=None, foreign=None, claim=None, path=path)
    for claim, named in found:
        if named == unit_address:
            return Marker(
                claim_type=TYPE_OF_CLAIM[claim], foreign=None, claim=claim, path=path
            )
    if len(found) == 1 and found[0][1] is None:
        claim, _ = found[0]
        return Marker(
            claim_type=TYPE_OF_CLAIM[claim], foreign=None, claim=claim, path=path
        )
    claim, foreign = found[0]
    return Marker(claim_type=None, foreign=foreign, claim=claim, path=path)


def _named_address(line: str, names: Mapping[str, int] = NO_NAMES) -> int | None:
    match = FUNC_RE.search(line)
    if match:
        return int(match.group(1), 16)
    defined = DEFINED_NAME_RE.search(line)
    return names.get(defined.group(1)) if defined else None


def function_claims(
    text: str, names: Mapping[str, int] = NO_NAMES
) -> dict[int, str | None]:
    """Map marked definitions and assembly includes to their function addresses."""
    found = {}
    for marker in MARKER_RE.finditer(text):
        end = text.find("\n", marker.start())
        line = text[marker.start() : end if end >= 0 else len(text)]
        address = _named_address(line, names)
        if address is not None:
            found.setdefault(address, TYPE_OF_CLAIM[marker.group(1)])
    for include in INCLUDE_ASM_RE.finditer(text):
        address = int(include["address"], 16)
        found.setdefault(address, None)
    return found


DEFINITION_RE = re.compile(
    r"^[A-Za-z_][^;{}()=\n]*\bfunc_(?P<address>[0-9A-Fa-f]{8})\s*\([^;{}]*\)\s*\{",
    re.MULTILINE,
)


def function_addresses(text: str, names: Mapping[str, int] = NO_NAMES) -> set[int]:
    """Addresses of every function a file defines, claims, or includes as assembly."""
    found = set(function_claims(text, names))
    found.update(int(m["address"], 16) for m in DEFINITION_RE.finditer(text))
    return found


#: A function definition under a status marker: group 1 the marker, group 2 its name.
MARKED_DEF_RE = re.compile(
    r"^[ \t]*(MATCH|NON_MATCHING)\b[^;{}()]*?\b([A-Za-z_]\w*)\s*\(", re.MULTILINE
)
ASM_DEFINITION_RE = re.compile(
    r"^[ \t]*(?:#\s*else[ \t]*)?(?:MATCH[ \t]+)?INCLUDE_ASM\s*\(\s*"
    r"(?:[^,()]+,\s*)?([A-Za-z_]\w*)\s*\)",
    re.MULTILINE,
)


def unit_definitions(path: Path) -> set[str]:
    """Return the function names a unit defines, the quoted headers it includes followed."""
    text = source_text(path)
    return c_definitions(path) | {
        match.group(1) for match in ASM_DEFINITION_RE.finditer(text)
    }


_PP_DIRECTIVE_RE = re.compile(r"^[ \t]*#[ \t]*(if|ifdef|ifndef|elif|else|endif)\b(.*)$")
_NON_MATCHING_COND_RE = re.compile(
    r"^\s*(?:HOOK_PROVIDER_ENABLED(?:\s*!=\s*0)?|!\s*MATCHING|MATCHING\s*==\s*0)\s*(?:/\*.*\*/\s*)?$"
)


def _strip_non_matching_branches(text: str) -> str:
    """Drop `#if HOOK_PROVIDER_ENABLED` / `#if !MATCHING` branches that are excluded from MATCHING=1 builds."""
    out: list[str] = []
    # Each stack frame is (skip_this_branch, flip_on_else).
    stack: list[tuple[bool, bool]] = []
    for line in text.splitlines(keepends=True):
        m = _PP_DIRECTIVE_RE.match(line)
        if m:
            kind, cond = m.group(1), m.group(2)
            if kind == "if":
                non_matching = bool(_NON_MATCHING_COND_RE.match(cond))
                stack.append((non_matching, non_matching))
            elif kind in ("ifdef", "ifndef"):
                stack.append((False, False))
            elif kind == "elif" and stack:
                _, had_flip = stack[-1]
                non_matching = bool(_NON_MATCHING_COND_RE.match(cond))
                stack[-1] = (non_matching, had_flip or non_matching)
            elif kind == "else" and stack:
                skip, flip = stack[-1]
                stack[-1] = ((not skip) if flip else False, False)
            elif kind == "endif" and stack:
                stack.pop()
            out.append(line)
            continue
        if not any(skip for skip, _ in stack):
            out.append(line)
    return "".join(out)


def marked_names(text: str, *markers: str, matching_only: bool = False) -> list[str]:
    """Names of the functions defined under `markers` (default: both), in source order."""
    if matching_only:
        text = _strip_non_matching_branches(text)
    return [
        m[2]
        for m in MARKED_DEF_RE.finditer(text)
        if m[1] in (markers or (MATCH, NON_MATCHING))
    ]


def c_definitions(path: Path) -> set[str]:
    return set(marked_names(source_text(path)))
