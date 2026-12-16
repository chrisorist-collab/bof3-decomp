"""The report scores an INCLUDE_ASM body as unmatched and a compiled body as matched."""

from __future__ import annotations

import os
import re
import struct
from pathlib import Path
from types import SimpleNamespace

import pytest

from build import objdiff_config

SUFFIX = ".NON_MATCHING"
#: `jr $ra; nop` and `jr $ra; addiu $v0, $zero, 1`, little-endian.
INCLUDE_BODY = struct.pack("<II", 0x03E00008, 0)
COMPILED_BODY = struct.pack("<II", 0x03E00008, 0x24020001)


def unit_object(
    path: Path,
    text: bytes = INCLUDE_BODY + COMPILED_BODY,
    entries: tuple[tuple[bytes, int, int], ...] = (
        (b"func_A", 0, 8),
        (b"func_A" + SUFFIX.encode(), 0, 8),
        (b"func_B", 8, 8),
    ),
) -> Path:
    """Write a minimal MIPS text object with sized function symbols."""
    names = [name for name, _, _ in entries]
    strings = b"\0" + b"\0".join(names) + b"\0"
    starts = [1 + sum(len(name) + 1 for name in names[:i]) for i in range(len(names))]
    symbols = struct.pack("<IIIBBH", 0, 0, 0, 0, 0, 0)
    for start, (_, value, size) in zip(starts, entries, strict=True):
        symbols += struct.pack("<IIIBBH", start, value, size, 0x12, 0, 1)
    shstrtab = b"\0.text\0.symtab\0.strtab\0.shstrtab\0"
    bodies = [b"", text, symbols, strings, shstrtab]
    offsets = []
    position = 52
    for body in bodies:
        offsets.append(position)
        position += len(body)
    names_at = [0, 1, 7, 15, 23]
    kinds = [0, 1, 2, 3, 3]
    sections = b"".join(
        struct.pack(
            "<10I",
            names_at[i],
            kinds[i],
            6 if i == 1 else 0,
            0,
            offsets[i],
            len(bodies[i]),
            3 if i == 2 else 0,
            1 if i == 2 else 0,
            4 if i == 1 else 1,
            16 if i == 2 else 0,
        )
        for i in range(len(bodies))
    )
    header = (
        b"\x7fELF\x01\x01\x01"
        + bytes(9)
        + struct.pack(
            "<HHIIIIIHHHHHH", 1, 8, 1, 0, 0, position, 0x1000, 52, 0, 0, 40, 5, 4
        )
    )
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(header + b"".join(bodies) + sections)
    return path


def project(tmp_path: Path) -> objdiff_config.Project:
    return objdiff_config.Project(tmp_path, tmp_path)


def test_an_include_asm_body_is_overwritten_and_a_compiled_body_is_kept(
    tmp_path: Path,
) -> None:
    built = unit_object(tmp_path / "src+unit.c.o")
    copy, unlifted = project(tmp_path).report_base(built)
    assert unlifted
    assert copy != built
    text = copy.read_bytes()[52:68]
    assert text[:8] != INCLUDE_BODY
    assert text[8:] == COMPILED_BODY
    assert built.read_bytes()[52:68] == INCLUDE_BODY + COMPILED_BODY


def test_a_unit_with_a_draft_is_not_marked_complete(tmp_path: Path) -> None:
    """A MATCH marker claims the unit, but a NON_MATCHING draft in it, or in a header it includes, does not."""
    shared = objdiff_config.Project(
        tmp_path,
        tmp_path,
        re.compile(r"^[ \t]*MATCH\b", re.M),
        re.compile(r"^NON_MATCHING\s", re.M),
    )
    (tmp_path / "Draft.h").write_text("NON_MATCHING void func_B(void) {}\n")
    whole = tmp_path / "whole.c"
    whole.write_text("MATCH void func_A(void) {}\n")
    drafted = tmp_path / "drafted.c"
    drafted.write_text(
        "MATCH void func_A(void) {}\n#ifdef NON_MATCHING\nNON_MATCHING void func_B(void) {}\n#endif\n"
    )
    shared_draft = tmp_path / "shared.c"
    shared_draft.write_text('MATCH void func_A(void) {}\n#include "Draft.h"\n')
    assert not shared.drafted(whole)
    assert shared.drafted(drafted)
    assert shared.drafted(shared_draft)


def test_a_split_asm_source_absent_from_the_link_map_has_no_unit(
    tmp_path: Path,
) -> None:
    """Only a split asm object the image links earns a unit; a leftover one does not."""
    target = "emi/world04/area176/13"
    split = tmp_path / "build/asm" / target
    split.mkdir(parents=True)
    (split / "func_801F3328.s").write_text("")
    (split / "func_801F3329.s").write_text("")
    link_map = tmp_path / "build/cmake" / f"{target.replace('/', '+')}.map"
    link_map.parent.mkdir(parents=True)
    link_map.write_text("LOAD asm+emi+world04+area176+13+func_801F3329.s.o\n")
    project = SimpleNamespace(
        root=tmp_path,
        build_dir=tmp_path / "build/cmake",
        func_address=objdiff_config.FUNC_ADDRESS,
        assemble=lambda sources, output: output,
    )
    units = objdiff_config._unlifted_units(project, {"id": target}, set(), set())
    assert [unit["name"] for unit in units] == [f"{target}/func_801F3329"]


@pytest.mark.parametrize(
    "image,entry,extra,expected",
    [
        (
            "emi/etc/commu02/08",
            0x801D92F4,
            (),
            {"func_801D92F4": "Party_FindJoinedCharacter"},
        ),
        ("emi/etc/commu02/09", 0x801D92F4, (), {}),
        ("emi/etc/commu02/08", 0x801D92F8, (), {}),
        ("emi/etc/commu02/08", 0x801D92F4, ((b"other_entry", 4, 4),), {}),
        ("emi/etc/commu02/08", 0x801D92F4, ((b"alias", 0, 0x54),), {}),
    ],
    ids=[
        "verified owner",
        "different image",
        "wrong address",
        "overlapping span",
        "ambiguous entry",
    ],
)
def test_report_pairs_only_the_linked_unit_span(
    tmp_path: Path,
    image: str,
    entry: int,
    extra: tuple[tuple[bytes, int, int], ...],
    expected: dict[str, str],
) -> None:
    p = project(tmp_path)
    relative = Path("overlays/commu/commu02/08/794.c")
    source = p.root / "src" / relative
    source.parent.mkdir(parents=True)
    source.write_text(
        "MATCH unsigned char Party_FindJoinedCharacter(unsigned char arg) {}\n"
    )
    linked_name = objdiff_config.source_object(relative)
    body = bytes(0x54)
    linked = unit_object(
        p.build_dir / linked_name, body, ((b"Party_FindJoinedCharacter", 0, 0x54),)
    )
    target = unit_object(
        p.build_dir / "target.o", body, ((b"func_801D92F4", 0, 0x54), *extra)
    )
    (p.build_dir / f"{image.replace('/', '+')}.map").write_text(
        f" .text 0x801d92f4 0x54 {linked_name}\n"
        f"        {entry:#x} Party_FindJoinedCharacter\n"
    )

    assert (
        objdiff_config._report_aliases(p, image, source, relative, linked, target)
        == expected
    )


@pytest.mark.parametrize(
    "relative, model",
    [
        ("engine/cd/lz77/LZ77_DecodeBegin.c", "LZ77_DecodeBegin"),
        ("engine/cd/lz77/LZ77_DecodeStep.c", "LZ77_DecodeStep"),
        ("engine/slus/LZ77_CopyBytes.c", "LZ77_CopyBytes"),
    ],
)
def test_hand_lz77_units_use_hand_asm(
    tmp_path: Path, relative: str, model: str
) -> None:
    p = project(tmp_path)
    image = "exe/slus_004_22"
    source = p.root / "src" / relative
    source.parent.mkdir(parents=True)
    hand = p.root / "asm" / image / "hand" / f"{model}.s"
    hand.parent.mkdir(parents=True)
    split = p.root / "build/asm" / image / f"{source.stem}.s"
    split.parent.mkdir(parents=True)
    split.touch()

    source.write_text(
        f"#if USE_ASM\nINCLUDE_ASM({model});\n#else\nvoid {model}(void) {{}}\n#endif\n"
    )
    assert p.source_asm(image, source) == ([split], "game")
    hand.touch()
    assert p.source_asm(image, source) == ([hand], "hand-asm")


def test_symbols_mtime_is_scoped_to_target_link_owners(tmp_path: Path) -> None:
    """Editing an unrelated overlay symbol table does not bump another target's mtime."""
    objdiff_config._symbols_mtime.cache_clear()
    (tmp_path / "config/symbols").mkdir(parents=True)
    (tmp_path / "config/link.toml").write_text(
        '[links]\n"emi/etc/shop/00" = ["exe/slus_004_22"]\n'
        '"emi/etc/bate/00" = ["exe/slus_004_22"]\n',
        encoding="utf-8",
    )
    for target in ("emi/etc/shop/00", "emi/etc/bate/00"):
        splat = tmp_path / "config" / target / "splat.yaml"
        splat.parent.mkdir(parents=True, exist_ok=True)
        splat.write_text("segments: []\n", encoding="utf-8")
    slus = tmp_path / "config/symbols/exe+slus_004_22.toml"
    shop = tmp_path / "config/symbols/emi+etc+shop+00.toml"
    bate = tmp_path / "config/symbols/emi+etc+bate+00.toml"
    for path in (slus, shop, bate):
        path.write_text("", encoding="utf-8")
    os.utime(slus, (1000.0, 1000.0))
    os.utime(shop, (1000.0, 1000.0))
    os.utime(bate, (2000.0, 2000.0))
    os.utime(tmp_path / "config/link.toml", (1000.0, 1000.0))

    assert objdiff_config._symbols_mtime(tmp_path, "emi/etc/shop/00") == 1000.0
    assert objdiff_config._symbols_mtime(tmp_path, "emi/etc/bate/00") == 2000.0


def test_assemble_sidecar_skips_rebuild_when_referenced_symbols_unchanged(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """A newer symbol table skips reassembly when the unit's referenced symbols keep their addresses."""
    p = project(tmp_path)
    src = tmp_path / "unit.s"
    src.write_text("nop\n", encoding="utf-8")
    os.utime(src, (1000.0, 1000.0))
    out = tmp_path / "build/unit.o"

    calls: list[str] = []

    def fake_assemble(self, source: Path, output: Path, definitions=()):
        calls.append("assemble")
        output.write_bytes(b"ELF")

    def fake_resolve(self, source: Path, output: Path, readable: dict[str, int]):
        calls.append("resolve")
        return {"g_Used": readable.get("g_Used")}

    def fake_strip(self, source: Path, output: Path):
        calls.append("strip")

    monkeypatch.setattr(objdiff_config.Project, "_assemble", fake_assemble)
    monkeypatch.setattr(objdiff_config.Project, "_resolve_data", fake_resolve)
    monkeypatch.setattr(objdiff_config.Project, "_strip", fake_strip)

    p.assemble([src], out, readable={"g_Used": 0x80100000}, symbols_mtime=1500.0)
    assert calls == ["assemble", "resolve", "strip"]
    os.utime(out, (1500.0, 1500.0))

    # Newer symbol table, same address for g_Used -> sidecar skips reassembly.
    calls.clear()
    p.assemble(
        [src],
        out,
        readable={"g_Used": 0x80100000, "g_Unrelated": 0x80200000},
        symbols_mtime=2000.0,
    )
    assert calls == []

    # Address of g_Used changes -> must reassemble.
    os.utime(out, (2000.0, 2000.0))
    p.assemble([src], out, readable={"g_Used": 0x80100004}, symbols_mtime=2500.0)
    assert calls == ["assemble", "resolve", "strip"]


def test_a_match_marker_scored_under_100_is_a_disagreement(tmp_path: Path) -> None:
    """The published count is the functions scored at 100%; each MATCH marker must be one."""
    (tmp_path / "src").mkdir()
    (tmp_path / "src" / "a.c").write_text(
        "    MATCH void f(void) {}\nMATCH\n    static void g(void) {}\n"
    )
    unit = {
        "name": "img/a",
        "metadata": {"progress_categories": ["game"], "source_path": "a.c"},
        "functions": [
            {"name": "f", "fuzzy_match_percent": 100.0},
            {"name": "g", "fuzzy_match_percent": 90.9},
        ],
    }
    (found,) = objdiff_config.disagreements(tmp_path, {"units": [unit]})
    assert "img/a: 2 MATCH" in found
    assert "1 at 100%" in found
    assert "below 100%: g" in found
    unit["functions"][1]["fuzzy_match_percent"] = 100.0
    assert objdiff_config.disagreements(tmp_path, {"units": [unit]}) == []


def test_a_game_unit_without_a_source_is_not_compared(tmp_path: Path) -> None:
    """Reviewed asm with no C source has no markers and no source_path."""
    unit = {
        "name": "img/func_80178804",
        "metadata": {"progress_categories": ["game"], "complete": False},
    }
    assert objdiff_config.disagreements(tmp_path, {"units": [unit]}) == []


def test_disagreements_skips_hook_provider_enabled_wrappers(tmp_path: Path) -> None:
    """Wrappers guarded by `#if HOOK_PROVIDER_ENABLED` are excluded from MATCHING=1 counts."""
    (tmp_path / "src").mkdir()
    (tmp_path / "src" / "text.c").write_text(
        "#if HOOK_PROVIDER_ENABLED\n"
        "MATCH void UI_TextDraw(void) {}\n"
        "#endif\n"
        "MATCH void HOOK_TextDrawCell(void) {}\n"
    )
    unit = {
        "name": "exe/slus_004_22/ui_text_draw",
        "metadata": {"progress_categories": ["game"], "source_path": "text.c"},
        "functions": [
            {"name": "UI_TextDraw", "fuzzy_match_percent": 100.0},
        ],
    }
    assert objdiff_config.disagreements(tmp_path, {"units": [unit]}) == []


def test_sdk_source_pair_requires_the_selected_member(tmp_path: Path) -> None:
    p = project(tmp_path)
    image = "exe/test"
    (tmp_path / "config").mkdir()
    (tmp_path / objdiff_config.LIBRARY_UNITS).touch()
    (tmp_path / "image.bin").write_bytes(COMPILED_BODY)
    row = {"id": f"{image}@0x1000", "symbol": "leaf", "size": 8, "object": "lib/leaf.o"}
    target = {"binary": "image.bin", "load_address": 0x1000, "outside_sources": []}
    filename = "src+engine+sdk+leaf.c.o"
    unit_object(tmp_path / filename, COMPILED_BODY, ((b"leaf", 0, 8),))
    unit_object(
        tmp_path / "objdiff/sdk/exe/test/00001000.o", COMPILED_BODY, ((b"leaf", 0, 8),)
    )
    name = f"{image}/leaf"

    # A stale C object must not count after restoring the SDK provider.
    [unit], info = objdiff_config._sdk_units(p, [row], {image: target})
    assert "base_path" not in unit
    assert info[name]["linkage"] == "object"

    source = tmp_path / "src/engine/sdk/leaf.c"
    source.parent.mkdir(parents=True)
    source.write_text("MATCH int leaf(void) { return 1; }\n")
    target["outside_sources"] = ["src/engine/sdk/leaf.c"]
    split = tmp_path / "build/asm/exe/test/leaf.s"
    split.parent.mkdir(parents=True)
    split.touch()
    (tmp_path / "config/symbols").mkdir()
    (tmp_path / "config/symbols/exe+test.toml").touch()
    unit_object(
        tmp_path / "objdiff/target/engine/sdk/leaf.o", COMPILED_BODY, ((b"leaf", 0, 8),)
    )
    with pytest.raises(SystemExit, match="expected leaf at 0x1000"):
        objdiff_config._sdk_units(p, [row], {image: target})
    (tmp_path / "exe+test.map").write_text(
        f" .text 0x1000 0x8 {filename}\n        0x1000 leaf\n"
    )
    [unit], info = objdiff_config._sdk_units(p, [row], {image: target})
    assert unit["target_path"] == "objdiff/target/engine/sdk/leaf.o"
    assert unit["base_path"] == filename
    assert unit["metadata"]["progress_categories"] == ["sdk"]
    assert unit["metadata"]["source_path"] == "engine/sdk/leaf.c"
    assert info[name] == {"library": "lib", "member": "leaf", "linkage": "matching-c"}
