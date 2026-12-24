#!/usr/bin/env python3
"""Fail when an invented identifier in include/ or src/ carries an 8-digit hex address.

A name says what a thing is for the game, never where it lives. The default tool names are the
only identifiers allowed to hold an address: ``func_<ADDR>``, ``D_<ADDR>``, ``L<ADDR>``,
``jtbl_*``, ``jpt_*`` and ``s_gap_*``. Comments, strings and config/symbols/<image>.toml text are not
checked.

The check is a ratchet. ``config/kept/address_names.toml`` lists the offenders that exist today as
``<file><TAB><identifier>``. A name that is not on the list fails, and so does a listed entry
that no longer occurs, so the list only shrinks. Rename the identifier, then delete its line.

``--diff REF`` checks the lines a change adds. A new identifier must not use a word the
vocabulary rejects where another word is decided ([vocabulary](../docs/naming.md#vocabulary)),
and a parameter must be named. An identifier that already exists at ``REF`` is not a new name:
this check only stops new debt, the rename map clears the old. A file that changes must not gain a
``FIELD``/``SP_REF``/``SP`` use either, outside a draft body (a draft keeps the best form reached): the member of the record or of the scratchpad view is the
form to write, so those uses can only shrink (plan section AY). A rebuild that moves an existing
use changes no count, so it passes.

A layout row must not keep an address name its symbol has left. A ``c`` row fails when its unit
defines no C body under the row name and ``config/symbols/<image>.toml`` names its address; a ``bin``,
``.data`` or ``data`` row fails when its address has a named non-alias data symbol. ``--diff``
checks the images whose layout or symbol table the change touches; without it, every image.
``tools/build/symbol.py rename`` moves the row and the unit file.

A function takes the tag of the module it is linked in. ``config/naming_tags.toml`` lists each
folder's allowed tags; a function defined in a folder under that config whose prefix is not one of
that folder's tags fails (``Camera_Update`` in ``field/camera`` passes, ``Party_Load`` in
``emi/loader`` does not). No mismatch is listed: every one fails.

A change that names a ``func_<ADDR>`` keeps ``/* func_<ADDR> */`` above the named definition and each
declaration in the files it renames, and gives the address a row in its ``config/symbols/<image>.toml``;
``tools/build/symbol.py rename`` does both.

Usage: python3 tools/checks/names.py [--write]    (--write rewrites the baseline from the tree)
"""

from __future__ import annotations

import re
import sys
import tomllib
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.adapters.config import SPLIT, read_symbols
from bof3.adapters.git import cat_files, changed_files, git, ls_files, ok
from bof3.diff import added_lines as added_diff_lines
from bof3.diff import removed_lines, renames
from bof3.resolve.layout import target_of
from harness.cparse import mask as without_comments

BASELINE = Path("config/kept/address_names.toml")
TAGS_CONFIG = Path("config/naming_tags.toml")
ROOTS = ("include", "src")
SUFFIXES = (".c", ".h", ".inc")

TOKEN = re.compile(
    r"""
      (?P<skip>/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*'|^[ \t]*\#\s*include[^\n]*)
    | (?P<number>\b\d[\w.]*)
    | (?P<ident>[A-Za-z_]\w*)
    """,
    re.DOTALL | re.MULTILINE | re.VERBOSE,
)
ADDRESS = re.compile(r"[0-9A-Fa-f]{8}")
# The address names an identifier may hold (module docstring); they are not vocabulary.
ADDRESS_IDENT = re.compile(r"(?:D|func|jtbl|jpt|s_gap)_[0-9A-Fa-f]{8}")
DEFAULT = re.compile(r"(?:func|D)_[0-9A-F]{8}|L[0-9A-F]{8}|jtbl_\w*|jpt_\w*|s_gap_\w*")
UNNAMED = re.compile(r"arg[0-9]+")
OFFSET_MACRO = re.compile(r"\b(FIELD|SP_REF|SP)\s*\(")
OFFSET_DEFINITION = re.compile(r"^[ \t]*\#[ \t]*define[ \t]+(?:FIELD|SP_REF|SP)\b")
SKIP = re.compile(
    r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", re.DOTALL
)
WORD = re.compile(r"[A-Z]+(?=[A-Z][a-z])|[A-Z]?[a-z]+|[A-Z]+|[0-9]+")

# An acronym is written in capitals inside a name (docs/naming.md); a new name with the left side takes the right.
ACRONYMS = {
    "Ai": "AI",
    "Ap": "AP",
    "Bgm": "BGM",
    "Cd": "CD",
    "Hp": "HP",
    "Hud": "HUD",
    "Ot": "OT",
    "Rgb": "RGB",
    "Vab": "VAB",
    "Vram": "VRAM",
}

# One word per concept: a new name that uses a rejected word takes the decided word instead.
# See docs/naming.md#vocabulary. Only words with no second sense are here; data/work/record and
# the other nouns with a game sense are reviewed through the rename map.
REJECTED = {
    "array": "name a table for the plural of what its index selects",
    "table": "name a table for the plural of what its index selects",
    "proc": "name the action",
    "routine": "name the action; a table of functions is Handlers",
    "routines": "Handlers",
    "fn": "name the action",
    "cb": "name the action",
    "data": "the game noun",
    "info": "the game noun",
    "misc": "the game noun",
    "rec": "the game noun",
    "buf": "buffer",
    "idx": "index",
    "cnt": "count",
    "num": "count or id",
    "tmp": "temp, or the value it holds",
    "manager": "what it does",
    "controller": "what it does",
    "variant": "name what differs: a type, a mode or an index word",
    "helper": "what it does",
    "probe": "check, is or can for a verdict; the verb of the action otherwise",
    "primitive": "prim",
    "dst": "dest",
    "cur": "current",
    "ptr": "the pointee's game noun",
    "obj": "the object's game noun",
    "object": "the object's game noun",
    "ctrl": "the role it controls",
    "mgr": "the role it manages",
    "spr": "sprite",
    "chara": "character",
    "monster": "enemy",
    "goods": "item",
    "spell": "magic or ability",
    "fx": "effect",
    "render": "draw",
    "lookup": "find or get",
    "fetch": "load or get",
    "put": "set or write",
    "kill": "free",
    "destroy": "free or remove",
    "handle": "dispatch, run or update",
    "finish": "end",
    "store": "set or write",
    "kind": "type",
    "class": "type",
    "bits": "flags",
    "len": "length",
    "colour": "color",
    "amount": "count or value",
    "quantity": "count or value",
}

# A tag with one spelling per system; a new name with the left side takes the right side.
PREFIXES = (
    (re.compile(r"^World_"), "WorldMap_"),
    (re.compile(r"^Plchar"), "PlChar"),
    (re.compile(r"^PAD_"), "INPUT_"),
    (re.compile(r"^Mem_"), "SYS_"),
    (re.compile(r"^Matrix_"), "MATH_"),
    (re.compile(r"^Fish_"), "Fishing_"),
)


ALIAS_MACRO = re.compile(
    r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)[ \t]+((?:func|D)_[0-9A-Fa-f]{8})\b"
)
STRING_OR_BLOCK_COMMENT = re.compile(
    r'/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S
)
DEFINITION = re.compile(
    r"^(?:[A-Za-z_]\w*[ \t*]+)+\**([A-Z][A-Za-z0-9]*)_[A-Za-z0-9]\w*[ \t]*\([^;]*$",
    re.MULTILINE,
)
DEFINITION_NAME = re.compile(r"([A-Z][A-Za-z0-9]*_[A-Za-z0-9]\w*)[ \t]*\(")


def alias_macro(line: str) -> tuple[str, str] | None:
    """Return ``(macro_name, target)`` if ``line`` defines a ``func_``/``D_`` alias macro."""
    match = ALIAS_MACRO.match(line)
    return (match.group(1), match.group(2)) if match else None


def has_line_comment(line: str) -> bool:
    """True when ``line`` contains a C++ ``//`` comment outside strings and block comments."""
    cleaned = STRING_OR_BLOCK_COMMENT.sub(" ", line)
    return "//" in cleaned


def folder_tags(text: str) -> dict[str, set[str]]:
    """Map each source folder to the tags ``config/naming_tags.toml`` allows."""
    data = tomllib.loads(text)
    folders: dict[str, set[str]] = {
        str(folder): {str(tag) for tag in tags}
        for folder, tags in data.get("folders", {}).items()
    }
    area_base = folders.get("src/overlays/area", set())
    for entry in data.get("area_ranges", []):
        tags = {str(tag) for tag in entry.get("tags", [])} | area_base
        for number in range(int(entry["start"]), int(entry["end"]) + 1):
            folders[f"src/overlays/area/area{number:03d}"] = set(tags)
    return folders


def tag_mismatches(text: str, path: str, folders: dict[str, set[str]]) -> set[str]:
    """Names ``text`` defines whose tag the folder of ``path`` does not allow."""
    folder = path.rsplit("/", 1)[0]
    while folder and folder not in folders:
        folder = folder.rsplit("/", 1)[0] if "/" in folder else ""
    if not folder:
        return set()
    allowed = folders[folder]
    found = set()
    for line in without_comments(text).splitlines():
        if not DEFINITION.match(line):
            continue
        name = DEFINITION_NAME.search(line)
        if name and name.group(1).split("_", 1)[0] not in allowed:
            found.add(name.group(1))
    return found


def tag_entries() -> set[str]:
    """Every ``<file><TAB><name>`` of a function whose prefix its folder's config entry does not allow."""
    if not TAGS_CONFIG.is_file():
        return set()
    folders = folder_tags(TAGS_CONFIG.read_text(encoding="utf-8"))
    entries = set()
    for path in ls_files("src"):
        if path.endswith((".c", ".h")):
            entries |= {
                f"{path}\t{name}"
                for name in tag_mismatches(worktree_text(path), path, folders)
            }
    return entries


def check_tags() -> bool:
    """Print each tag mismatch; True when any was found."""
    new = tag_entries()
    for entry in sorted(new):
        path, name = entry.split("\t", 1)
        print(
            f"{path}: {name}: the prefix is not a tag of this folder "
            f"({TAGS_CONFIG}); rename it or move the file",
            file=sys.stderr,
        )
    return bool(new)


LAYOUT_ROW = re.compile(r"(?:func|D|data)_([0-9A-F]{8})$")
SYMBOL_ROW = re.compile(r"\s*([A-Za-z_]\w*)\s*=\s*\{")
UNIT_KINDS = ("c", "asm")
DATA_KINDS = ("bin", ".data", "data")


def layout_images(ref: str | None) -> list[str]:
    """The images whose layout or symbol table a change touches; every image without a ref."""
    if ref is None:
        return sorted(
            target_of(path)
            for path in Path("config").rglob("splat.yaml")
            if target_of(path)
        )
    changed = changed_files(f"{ref}...HEAD", "--", "config")
    images = {
        name[len("config/") : -len("/splat.yaml")]
        for name in changed
        if name.endswith("/splat.yaml")
    }
    images.update(added_symbol_images(ref))
    return sorted(images)


def added_symbol_images(ref: str) -> set[str]:
    """The images whose table a change gives a new row."""
    diff = git("diff", "-U0", f"{ref}...HEAD", "--", SPLIT, check=False)
    added = {
        match.group(1)
        for row in diff.splitlines()
        if row.startswith("+") and not row.startswith("+++")
        for match in [SYMBOL_ROW.match(row[1:])]
        if match
    }
    if not added:
        return set()
    tables = read_symbols(Path())
    return {
        image
        for image, rows in tables.items()
        if isinstance(rows, dict) and added & rows.keys()
    }


def _stale_message(
    splat: Path, boundary, image: str, named: dict, claims, source_folder
) -> str | None:
    """The message for one layout row that keeps a stale address name, or None."""
    match = LAYOUT_ROW.fullmatch(boundary.name or "")
    if not match or boundary.kind not in UNIT_KINDS + DATA_KINDS:
        return None
    address = int(match.group(1), 16)
    entry = named.get(address)
    if entry is None:
        return None
    if boundary.kind in UNIT_KINDS:
        unit = Path("src") / source_folder(image) / f"{boundary.name}.c"
        if not unit.is_file() or boundary.name in claims.c_definitions(unit):
            return None
    elif entry.type in ("func", "Callback"):
        return None
    return (
        f"{splat}: [{boundary.file_start:#x}, {boundary.kind}, {boundary.name}]: "
        f"the row keeps the address name of 0x{address:08X}, "
        f"which {entry.name} names"
    )


def stale_rows(images: list[str]) -> list[str]:
    """One message per layout row that keeps an address name its symbol no longer uses."""
    from bof3.link import symbols
    from bof3.resolve.ids import source_folder
    from bof3.resolve.layout import parse_splat_layout, splat_facts
    from bof3.status import claims

    if not images:
        return []
    tables = symbols.load(Path("."))
    messages = []
    for image in images:
        splat = Path("config") / image / "splat.yaml"
        if not splat.is_file():
            continue
        try:
            layout = parse_splat_layout(splat, splat_facts(splat).load_address)
        except (OSError, ValueError, ImportError):
            continue
        named = {
            entry.addr: entry
            for entry in tables.get(image, ())
            if not entry.alias and not symbols.ADDRESS_NAME.match(entry.name)
        }
        for boundary in layout.boundaries:
            message = _stale_message(
                splat, boundary, image, named, claims, source_folder
            )
            if message:
                messages.append(message)
    return messages


def split_words(name: str) -> list[str]:
    return [token.lower() for chunk in name.split("_") for token in WORD.findall(chunk)]


def rejected_reason(name: str) -> str | None:
    """Why a new identifier breaks the vocabulary, or ``None`` when it follows it."""
    # The helpers of include/match/match.h, include/hooks/, and provenance tags are contract keywords.
    if (
        name.startswith(("FAKE_", "HOOK_"))
        or name in ("PORT_HELPER", "FIX_HELPER", "SEAM_HELPER", "MOD_HELPER")
        or ADDRESS_IDENT.fullmatch(name)
    ):
        return None
    for pattern, replacement in PREFIXES:
        if pattern.search(name):
            return f"the system tag is {replacement}"
    for chunk in name.split("_"):
        for word in WORD.findall(chunk):
            if word in ACRONYMS:
                return f"an acronym is written in capitals: {ACRONYMS[word]}"
    for word in split_words(name):
        if word in REJECTED:
            return REJECTED[word]
    return None


def rejected_names(text: str) -> set[str]:
    return {
        m.group()
        for m in TOKEN.finditer(text)
        if m.lastgroup == "ident"
        and not ADDRESS.fullmatch(m.group())
        and rejected_reason(m.group()) is not None
    }


def in_ref(ref: str, name: str) -> bool:
    return ok("grep", "-q", "-w", "-F", "-e", name, ref, "--", ".")


def unnamed_parameters(text: str) -> set[str]:
    return {
        m.group()
        for m in TOKEN.finditer(text)
        if m.lastgroup == "ident" and UNNAMED.fullmatch(m.group())
    }


def offset_macros(text: str) -> set[str]:
    """``FIELD``, ``SP_REF`` and ``SP`` uses in code; comments and strings are skipped."""
    if OFFSET_DEFINITION.match(text):
        return set()
    return {m.group(1) for m in OFFSET_MACRO.finditer(SKIP.sub(" ", text))}


DRAFT_BRANCH = re.compile(
    r"^[ \t]*#[ \t]*ifdef[ \t]+NON_MATCHING\b.*?(?=^[ \t]*#[ \t]*(?:else|endif))",
    re.S | re.M,
)


def without_drafts(text: str) -> str:
    return DRAFT_BRANCH.sub(lambda m: "\n" * m.group().count("\n"), text)


def macro_counts(text: str) -> dict[str, int]:
    """``FIELD``/``SP_REF``/``SP`` uses in code, per macro name."""
    counts: dict[str, int] = {}
    for match in OFFSET_MACRO.finditer(SKIP.sub(" ", without_drafts(text))):
        counts[match.group(1)] = counts.get(match.group(1), 0) + 1
    return counts


def changed_paths(ref: str) -> list[str]:
    return changed_files("--diff-filter=d", f"{ref}...HEAD", "--", *ROOTS)


def renamed_from(ref: str) -> dict[str, str]:
    return renames(
        git("diff", "--name-status", "-M", f"{ref}...HEAD", "--", *ROOTS, check=False)
    )


def base_text(ref: str, path: str) -> str:
    return cat_files(ref, [path])[path]


def added_lines(ref: str):
    """Yield (path, line, text) for each line a change adds under include/ or src/.

    A line the change also removes elsewhere moved with its function (a file folded into
    another), so it is not new.
    """
    diff = git("diff", "-U0", f"{ref}...HEAD", "--", *ROOTS, check=False)
    moved = {text.strip() for text in removed_lines(diff)}
    for path, line, text in added_diff_lines(diff):
        if text.strip() not in moved:
            yield path, line, text


def offenders(text: str) -> set[str]:
    """Identifiers in ``text`` that hold an address and are not a default tool name."""
    found = set()
    for m in TOKEN.finditer(text):
        if m.lastgroup != "ident":
            continue
        name = m.group()
        run = ADDRESS.search(name)
        if (
            run
            and any(c.isdigit() for c in run.group())
            and not DEFAULT.fullmatch(name)
        ):
            found.add(name)
    return found


def moved_paths() -> dict[str, str]:
    """Map each path a staged or unstaged rename moved to the path that holds it now."""
    moved: dict[str, str] = {}
    for staged in ([], ["--cached"]):
        out = git("diff", "--name-status", "-M", "-z", *staged, check=False)
        fields = out.split("\0")
        index = 0
        while index < len(fields) and fields[index]:
            status = fields[index]
            if status.startswith(("R", "C")):
                moved[fields[index + 1]] = fields[index + 2]
                index += 3
            else:
                index += 2
    return moved


def worktree_text(path: str) -> str:
    """Return a path's text; a path a rename moved reads the file that holds it now."""
    moved: dict[str, str] | None = None
    while not Path(path).is_file():
        moved = moved_paths() if moved is None else moved
        if path not in moved:
            break
        path = moved[path]
    if Path(path).is_file():
        return Path(path).read_text(encoding="utf-8", errors="replace")
    return base_text("HEAD", path)


def fold_moves(new: set[str], gone: set[str]) -> tuple[set[str], set[str]]:
    """Pair an identifier moved between files of one folder, so a rename keeps its debt."""
    left_new, left_gone = set(new), set(gone)
    for entry in sorted(gone):
        path, name = entry.split("\t", 1)
        folder = path.rsplit("/", 1)[0]
        for candidate in sorted(left_new):
            moved_path, moved_name = candidate.split("\t", 1)
            if moved_name == name and moved_path.rsplit("/", 1)[0] == folder:
                left_gone.discard(entry)
                left_new.discard(candidate)
                break
    return left_new, left_gone


def tree_entries() -> set[str]:
    files = ls_files(*ROOTS)
    entries = set()
    for path in files:
        if path.endswith(SUFFIXES):
            text = worktree_text(path)
            entries |= {f"{path}\t{name}" for name in offenders(text)}
    return entries


def baseline_entries() -> set[str]:
    if not BASELINE.is_file():
        return set()
    rows = tomllib.loads(BASELINE.read_text(encoding="utf-8")).get("kept", [])
    return {f"{row['file']}\t{row['name']}" for row in rows}


def _report_new_names(ref: str) -> bool:
    """Print each added unnamed parameter, rejected name, alias macro, and // comment."""
    bad = False
    seen: set[str] = set()
    for path, line, text in added_lines(ref):
        for name in unnamed_parameters(text):
            print(
                f"{path}:{line}: {name}: an unnamed parameter; rename it to what it holds",
                file=sys.stderr,
            )
            bad = True
        if not path.startswith("include/platform/psx/psyq"):
            if has_line_comment(text):
                print(
                    f"{path}:{line}: '//' comment is not C89; use /* ... */",
                    file=sys.stderr,
                )
                bad = True
            alias = alias_macro(text)
            if alias is not None:
                macro_name, target = alias
                print(
                    f"{path}:{line}: #define {macro_name} {target}: alias macro for an address name; "
                    "rename the symbol with tools/build/symbol.py rename instead",
                    file=sys.stderr,
                )
                bad = True
        if path.startswith(
            (
                "include/platform/psx/",
                "include/platform/mem.h",
                "include/platform/sdk.h",
            )
        ):
            continue
        if path == "include/common/util.h":
            continue  # the generic helpers may name arrays and bits directly
        for name in rejected_names(text):
            if name in seen or in_ref(ref, name):
                continue
            seen.add(name)
            print(
                f"{path}:{line}: {name}: {rejected_reason(name)} (new name)",
                file=sys.stderr,
            )
            bad = True
    return bad


def _report_new_offsets(ref: str) -> bool:
    """Print each file that gained offset-macro accesses; True when any did."""
    bad = False
    moved = renamed_from(ref)
    grown: dict[str, dict[str, int]] = {}
    texts: dict[str, str] = {}
    for path in changed_paths(ref):
        before = macro_counts(base_text(ref, moved.get(path, path)))
        texts[path] = without_drafts(worktree_text(path))
        after = macro_counts(texts[path])
        grown[path] = {
            name: after.get(name, 0) - before.get(name, 0)
            for name in set(after) | set(before)
        }
    for path in changed_files("--diff-filter=D", f"{ref}...HEAD", "--", *ROOTS):
        texts[path] = ""
        grown[path] = {
            name: -count for name, count in macro_counts(base_text(ref, path)).items()
        }
    # An access a file lost to another file of the change moved with its code: it is not new.
    freed: dict[tuple[str, str], int] = {}
    for counts in grown.values():
        for name, delta in counts.items():
            if delta < 0:
                key = ("", name)
                freed[key] = freed.get(key, 0) - delta
    for path, counts in grown.items():
        after_text = texts[path]
        for name, extra in sorted(counts.items()):
            if extra > 0:
                key = ("", name)
                used = min(extra, freed.get(key, 0))
                freed[key] = freed.get(key, 0) - used
                extra -= used
            if extra <= 0:
                continue
            where = [
                f"{path}:{number}"
                for number, text in enumerate(after_text.splitlines(), 1)
                if name in offset_macros(text)
            ]
            print(
                f"{where[0]}: {name}(): {extra} new offset access(es); "
                "write the member of the record or of the scratchpad view",
                file=sys.stderr,
            )
            bad = True
    return bad


ADDRESS_DECL = re.compile(
    r"^(?:MATCH\s+|NON_MATCHING\s+)?[A-Za-z_][\w\s*]*?\bfunc_([0-9A-F]{8})\s*\("
)


def renamed_addresses(ref: str) -> list[tuple[str, str, str, bool]]:
    """(path, address name, new name, is a definition) for each line a change renames in place.

    A definition or declaration line that loses ``func_<ADDR>`` and gains the same line under another
    name in the same file is a rename; a line that only goes away is not.
    """
    moved = {old: new for new, old in renamed_from(ref).items()}
    diff = git("diff", "-U0", f"{ref}...HEAD", "--", *ROOTS, check=False)
    hunks: list[tuple[str, list[str], list[str]]] = []
    path = ""
    for row in diff.splitlines():
        if row.startswith("--- a/"):
            path = moved.get(row[6:], row[6:])
        elif row.startswith("+++ b/"):
            path = row[6:]
        elif row.startswith("@@"):
            hunks.append((path, [], []))
        elif (
            hunks
            and row.startswith("-")
            and not row.startswith("---")
            and ADDRESS_DECL.match(row[1:])
        ):
            hunks[-1][1].append(" ".join(row[1:].split()))
        elif hunks and row.startswith("+") and not row.startswith("+++"):
            hunks[-1][2].append(" ".join(row[1:].split()))
    found = []
    for path, removed, added in hunks:
        unchanged = set(removed) & set(added)
        removed = [ln for ln in removed if ln not in unchanged]
        added = [ln for ln in added if ln not in unchanged]
        for line in removed:
            old = "func_" + ADDRESS_DECL.match(line).group(1)
            shape = re.compile(re.escape(line).replace(old, r"([A-Za-z_]\w*)", 1))
            for i, new in enumerate(added):
                match = shape.fullmatch(new)
                if match and match.group(1) != old:
                    found.append(
                        (path, old, match.group(1), not line.rstrip().endswith(";"))
                    )
                    del added[i]
                    break
    return found


def lost_breadcrumbs(ref: str) -> list[str]:
    """Messages for each renamed address name whose comment or symbol row a change dropped."""
    messages = []
    renamed = renamed_addresses(ref)
    tables = read_symbols(Path()) if renamed else {}
    rows = {
        key for table in tables.values() if isinstance(table, dict) for key in table
    }
    for path, old, new, definition in renamed:
        if not re.search(rf"/\*\s*{old}\s*\*/", worktree_text(path)):
            messages.append(
                f"{path}: {new} lost its address comment; keep /* {old} */ above it"
            )
        if definition and new not in rows:
            messages.append(
                f"{path}: {new} has no row in config/symbols/<image>.toml; tools/build/symbol.py rename writes it"
            )
    return messages


def check_diff(ref: str, *, run_tags: bool = True) -> int:
    """Check the names a change adds against ``ref``."""
    bad = _report_new_names(ref)
    bad = _report_new_offsets(ref) or bad
    if run_tags:
        bad = check_tags() or bad
    for message in stale_rows(layout_images(ref)) + lost_breadcrumbs(ref):
        print(message, file=sys.stderr)
        bad = True
    if bad:
        print(f"check-names: names against {ref}", file=sys.stderr)
        return 1
    print(
        f"check-names: no new rejected names, unnamed parameters, offset accesses "
        f"or layout rows against {ref}"
    )
    return 0


def write_baseline(now: set[str]) -> int:
    """Rewrite the baseline file with the current entries."""
    lines = [
        "# Identifiers that still carry an address (file, name). tools/checks/names.py only lets this shrink.\n"
    ]
    for entry in sorted(now):
        path, name = entry.split("\t", 1)
        lines.append(f'\n[[kept]]\nfile = "{path}"\nname = "{name}"\n')
    BASELINE.parent.mkdir(parents=True, exist_ok=True)
    BASELINE.write_text("".join(lines), encoding="utf-8")
    print(f"check-names: wrote {len(now)} entries to {BASELINE}")
    return 0


def check_baseline(now: set[str]) -> int:
    """Check that the address names only shrink against the baseline."""
    base = baseline_entries()
    new, gone = fold_moves(now - base, base - now)
    new, gone = sorted(new), sorted(gone)
    for entry in new:
        print(
            f"{entry.replace(chr(9), ': ')}: a name must not carry an address",
            file=sys.stderr,
        )
    for entry in gone:
        print(
            f"{BASELINE}: {entry.replace(chr(9), ': ')} no longer exists; delete the line",
            file=sys.stderr,
        )
    rows = stale_rows(layout_images(None))
    for message in rows:
        print(message, file=sys.stderr)
    if check_tags():
        return 1
    if new or gone or rows:
        print(
            f"check-names: {len(new)} new, {len(gone)} stale, "
            f"{len(rows)} layout rows with an address name",
            file=sys.stderr,
        )
        return 1
    print(f"check-names: no new address names ({len(base)} left to rename)")
    return 0


def main(argv: list[str]) -> int:
    if argv and argv[0] in ("-h", "--help"):
        print(__doc__.strip())
        return 0
    if argv and argv[0] == "--diff":
        run_tags = True
        rest = argv[1:]
        if "--no-tags" in rest:
            run_tags = False
            rest = [a for a in rest if a != "--no-tags"]
        if len(rest) != 1:
            print(
                "usage: python3 tools/checks/names.py --diff REF [--no-tags]",
                file=sys.stderr,
            )
            return 2
        return check_diff(rest[0], run_tags=run_tags)
    now = tree_entries()
    if argv == ["--write"]:
        return write_baseline(now)
    return check_baseline(now)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
