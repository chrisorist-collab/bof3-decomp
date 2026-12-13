from __future__ import annotations

import shutil
from pathlib import Path

import pytest

from bof3.symbols import Entry
from bof3.symbols.sizes import (
    View,
    decide,
    element,
    gap,
    overlaps_next,
    probe,
    probe_text,
    read_probes,
)


def splat(name: str) -> bool:
    return name[0].isupper() or name in {"u8", "u16"}


def test_element_names_the_row_type_splat_takes() -> None:
    assert element("u16 (*)[1568]", splat) == ("u16", False)
    assert element("volatile u8 (*)[]") == ("u8", False)
    assert element("Thread *") == ("Thread", False)
    assert element("Actor **", splat) == ("Actor*", False)
    assert element("u8 *(*)[5]", splat) == (None, False)  # Splat has no `u8*` type
    assert element("void (*)(u8)") == (None, True)


def test_read_probes_maps_each_error_line_to_its_name() -> None:
    path = "/b/0.c"
    text = probe_text(Path("/src/u.c"), ["g_A", "g_B", "g_C"])
    assert text.splitlines()[2].startswith(
        "static ProbeSink_ probe_s0 = (char (*)[sizeof(g_A)])0;"
    )
    stderr = "\n".join(
        [
            f"{path}:3:19: error: initializing 'ProbeSink_' with an expression of incompatible type 'char (*)[8]'",
            f"{path}:4:19: error: initializing 'ProbeSink_' with an expression of incompatible type 'u16 (*)[4]'",
            f"{path}:5:46: error: invalid application of 'sizeof' to an incomplete type 'u8[]'",
            f"{path}:6:19: error: initializing 'ProbeSink_' with an expression of incompatible type 'u8 (*)[]'",
            f"{path}:7:46: error: use of undeclared identifier 'g_C'",
            f"{path}:8:20: error: use of undeclared identifier 'g_C'",
        ]
    )
    assert read_probes(stderr, path, ["g_A", "g_B", "g_C"]) == {
        "g_A": ("u16 (*)[4]", 8, True),
        "g_B": ("u8 (*)[]", None, False),
    }


def test_decide_prefers_the_owner_and_lets_an_incomplete_array_agree() -> None:
    views = [
        View(True, "a.c", "Callback (*)[3]", 12),
        View(True, "b.c", "Callback (*)[]", None),
        View(False, "c.c", "OverlayHeader *", 4),
    ]
    assert decide(views) == ("fill", "Callback", 12, "")
    assert (
        decide([View(True, "a.c", "u8 *", 1), View(True, "b.c", "u16 *", 2)]).verdict
        == "conflict"
    )
    assert decide([View(True, "a.c", "void (*)(void)", None)]).verdict == "function"


def test_gap_stops_at_the_next_row_or_the_image_end() -> None:
    rows = [Entry("A", 0x10), Entry("B", 0x14, alias=True), Entry("C", 0x20)]
    assert gap(rows, rows[0], 0x40) == 0x10
    assert gap(rows, rows[2], 0x40) == 0x20
    assert gap(rows, Entry("Z", 0x50), 0x40) is None
    assert overlaps_next(rows, rows[0], 0x14) == "C"
    assert overlaps_next(rows, rows[0], 0x10) is None


@pytest.mark.skipif(not shutil.which("clang"), reason="clang not installed")
def test_probe_never_borrows_a_similarly_named_arrays_size(tmp_path: Path) -> None:
    (tmp_path / "data.c").write_text("unsigned char D_801CD1D8[76];\n")
    rows = [("game", "D_801CD1B9"), ("game", "D_801CD1D8")]
    views = probe(tmp_path, tmp_path / "out", "clang", [("game", "data.c", rows)])
    assert rows[0] not in views
    assert views[rows[1]][0].size == 76
