"""The rows of ``config/symbols/``: parse the document, validate each row, reject overlaps."""

from __future__ import annotations

import re
import tomllib
from typing import Any, NamedTuple

from bof3.core.paths import CONFIG

SPLIT = f"{CONFIG}/symbols"

_NAME = re.compile(r"^[A-Za-z_]\w*$")
_TYPE = re.compile(r"^[A-Za-z_][\w*]*$")
_KEYS = ("addr", "type", "size", "source", "alias", "field")
#: Built-in symbol types spimdisasm accepts in Splat symbol files (plus any capitalized custom type).
_SPLAT_TYPES = frozenset(
    "func label alabel jtbl jtbl_label asciz char char* String Char Vec3f "
    "u8 s8 vu8 vs8 u16 s16 vu16 vs16 u32 s32 vu32 vs32 u64 s64 vu64 vs64 f32 f64".split()
)


class LinkError(Exception):
    """A symbol cannot be handled for certain; the message states the fix."""


class Entry(NamedTuple):
    """One table row."""

    name: str
    addr: int
    type: str = ""
    size: int = 0
    source: str = ""
    alias: bool = False
    field: str = ""

    @property
    def attributes(self) -> str:
        """The Splat attribute text of the row (no evidence, no link-only marks)."""
        parts = []
        if self.type and (self.type in _SPLAT_TYPES or self.type[0].isupper()):
            parts.append(f"type:{self.type}")
        if self.size:
            parts.append(f"size:0x{self.size:X}")
        return " ".join(parts)

    @property
    def address(self) -> int:
        return self.addr

    @property
    def comment(self) -> str:
        """The row comment: attributes, alias and source."""
        parts = [self.attributes]
        if self.alias:
            parts.append("alias:true")
        if self.source:
            parts.append(f'source="{self.source}"')
        return " ".join(p for p in parts if p)


def _entry(target: str, name: str, value: object) -> Entry:
    def bad(problem: str, fix: str) -> LinkError:
        return LinkError(f"{SPLIT} [{target}] {name}: {problem}. {fix}")

    if not _NAME.match(name):
        raise bad("the name is not a C identifier", "Rename the row.")
    if not isinstance(value, dict):
        raise bad(
            "the row is not an inline table", f"Write `{name} = {{ addr = 0x... }}`."
        )
    unknown = sorted(set(value) - set(_KEYS))
    if unknown:
        raise bad(f"unknown key {unknown[0]!r}", f"Use only {', '.join(_KEYS)}.")
    addr = value.get("addr")
    if (
        not isinstance(addr, int)
        or isinstance(addr, bool)
        or not 0 <= addr <= 0xFFFFFFFF
    ):
        raise bad(
            "`addr` is missing or not a 32-bit integer", "Write `addr = 0x8015DF18`."
        )
    size = value.get("size", 0)
    if not isinstance(size, int) or isinstance(size, bool) or size < 0:
        raise bad("`size` is not a byte count", "Write `size = 0x10`.")
    type_ = value.get("type", "")
    if not isinstance(type_, str) or (type_ and not _TYPE.match(type_)):
        raise bad("`type` is not one word", 'Write `type = "func"` or a C type name.')
    source = value.get("source", "")
    if not isinstance(source, str) or '"' in source or "\n" in source:
        raise bad(
            "`source` is not a one-line string without quotes", "Reword the evidence."
        )
    alias = value.get("alias", False)
    if not isinstance(alias, bool):
        raise bad("`alias` is not true or false", "Write `alias = true`.")
    field = value.get("field", "")
    if not isinstance(field, str) or '"' in field or "\n" in field:
        raise bad(
            "`field` is not a one-line C field expression",
            'Write `field = "g_UIPanelTasks[0].pos.vx"`.',
        )
    return Entry(name, addr, type_, size, source, alias, field)


def overlaps(target: str, entries: list[Entry]) -> list[str]:
    """Return a message per row whose range overlaps an earlier row without a recorded reason."""
    problems = []
    ordered = sorted(entries, key=lambda e: e.addr)
    reach = 0
    holder = None
    for entry in ordered:
        if entry.alias:
            continue
        if holder is not None and entry.addr < reach:
            problems.append(
                f"{SPLIT} [{target}] {entry.name} (0x{entry.addr:08X}) overlaps {holder.name} "
                f"(0x{holder.addr:08X}+0x{max(holder.size, 1):X}). Fix an address or size, or "
                "mark the second name `alias = true` (a link-only name)."
            )
        end = entry.addr + max(entry.size, 1)
        if holder is None or end >= reach:
            reach, holder = end, entry
    return problems


def parse(text: str) -> dict[str, Any]:
    """Parse a ``symbols.toml`` document; a bad one is a :class:`LinkError`."""
    try:
        return tomllib.loads(text)
    except tomllib.TOMLDecodeError as error:
        raise LinkError(f"{SPLIT}: {error}. Fix the line named above.") from None


def table_entries(target: str, rows: dict[str, Any]) -> list[Entry]:
    return [_entry(target, name, value) for name, value in rows.items()]
