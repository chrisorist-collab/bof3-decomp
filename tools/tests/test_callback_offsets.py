"""Magic dispatches stay in bounds and callback tables target functions."""

import re
import tomllib

from bof3.core.paths import ROOT
from harness.cparse import mask, strip_comments


def test_magic_callback_offsets() -> None:
    root = ROOT / "src/overlays/bmagic"
    failures = []
    for overlay in sorted(root.glob("magic*/*")):
        raw = "\n".join(path.read_text() for path in overlay.glob("*.[ch]"))
        for shared in re.findall(
            r'#include "overlays/bmagic/shared/(.*?\.inc\.c)"', raw
        ):
            raw += "\n" + (root / "shared" / shared).read_text()
        masked = mask(raw)
        source = strip_comments(raw)
        constants = dict(re.findall(r"#\s*define\s+(\w+)\s+(\d+)\b", masked))
        bounds = dict(re.findall(r"\bCallback\s+(\w+)\[(\w+)\]", source))
        for name, offset in re.findall(r"\b(\w+Handlers)\s*\+\s*(\d+)", source):
            bound = bounds.get(name, "")
            size = constants.get(bound, bound)
            if not size.isdecimal() or int(offset) >= int(size):
                failures.append(f"{overlay.parent.name}: {name}[{bound}] + {offset}")
    assert not failures, "\n".join(failures)


def test_callback_tables_target_functions() -> None:
    data_symbols = set()
    for path in (ROOT / "config/symbols").glob("*.toml"):
        for section in tomllib.loads(path.read_text()).values():
            if not isinstance(section, dict):
                continue
            for name, row in section.items():
                if isinstance(row, dict) and row.get("type") != "func":
                    data_symbols.add(name)

    failures = []
    arrays = re.compile(
        r"\bCallback\s+(\w+)\s*\[[^\]]*\]\s*(?:ALIGNED\([^)]*\)\s*)?=\s*\{(.*?)\}\s*;",
        re.S,
    )
    for path in sorted((ROOT / "src").rglob("*.c")):
        source = strip_comments(path.read_text())
        for match in arrays.finditer(source):
            name, body = match.groups()
            for target in re.findall(r"\b[A-Za-z_]\w*\b", body):
                if target in data_symbols:
                    failures.append(
                        f"{path.relative_to(ROOT)}: {name} references data symbol {target}"
                    )
    assert not failures, "\n".join(failures)
