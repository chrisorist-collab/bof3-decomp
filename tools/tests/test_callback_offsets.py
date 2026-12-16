"""Each magic dispatch must start inside the callback array it indexes."""

import re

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
