"""Unit tests for tools/build/port_manifest.py (live manifest freshness is checked by the port-manifest gate)."""

from __future__ import annotations

import json
from pathlib import Path

import pytest

from bof3.core.io import repo_layout
from build.port_manifest import (
    _check_c_field_paths,
    _external_func_imports,
    _image_ptr_aliases,
    format_manifest,
)

ROOT = Path(repo_layout().root)


def test_external_func_imports_extracts_strips_comments_and_sorts_refs(
    tmp_path: Path,
) -> None:
    unit = tmp_path / "src/battle_03.c"
    unit.parent.mkdir(parents=True)
    unit.write_text(
        "/* func_800C1800 breadcrumb should be ignored */\n"
        "// func_800C1808 line comment should be ignored\n"
        "Callback t[] = { func_800C18FC, func_800C1804, func_800C18FC, func_800C9999 };\n"
    )
    providers = {
        0x800C1800: ["emi/boss/boss001/13"],
        0x800C1804: ["emi/boss/boss002/16", "emi/boss/boss008/16"],
        0x800C1808: ["emi/boss/boss002/16"],
        0x800C18FC: ["emi/boss/boss004/13", "emi/boss/boss037/16"],
    }

    got = _external_func_imports(
        tmp_path,
        {
            "id": "emi/battle/battle/03",
            "funcs": [],
            "units": [{"file": "src/battle_03.c"}],
        },
        providers,
    )
    assert got == [
        [0x800C1804, "func_800C1804", ["emi/boss/boss002/16", "emi/boss/boss008/16"]],
        [0x800C18FC, "func_800C18FC", ["emi/boss/boss004/13", "emi/boss/boss037/16"]],
    ]


def test_format_manifest_is_multiline_deterministic_and_roundtrips() -> None:
    sample = {
        "schema": 1,
        "sdk_names": ["DrawPrim", "SetSprt"],
        "aliases": {"0x80146888": {"symbol": "g_Actors", "addr": 0x80146888}},
        "code_trampolines": {"0x801D2F9C": ["emi/etc/start/08"]},
        "grown_struct_layouts": {"g_Actors": {"type": "Actor[34]", "size": 34 * 0x98}},
        "images": [
            {
                "id": "emi/world00/area000/13",
                "disc_id": "BIN/WORLD00/AREA000.EMI#13",
                "load": 0x801F2C00,
                "module_id": 52,
                "code": [0x801F2C00, 0x801F3000],
                "funcs": [[0x801F2C04, 0x20, "Area_DoNothing"]],
                "data": [[0x801F2C00, "g_AreaModuleId", 4]],
                "imports": [[0x80146888, "g_Actors"]],
                "units": ["src/overlays/area/area000/13/overlay_header.c"],
                "subsegments": [[0x801F2C00, ".data", "overlay_header"]],
                "ptr_aliases": [],
            }
        ],
    }
    rendered = format_manifest(sample)
    assert rendered.endswith("\n")
    assert rendered.count("\n") > 15
    assert json.loads(rendered) == sample
    assert format_manifest(json.loads(rendered)) == rendered


def test_c_field_paths_catches_removed_struct_member() -> None:
    bad_layout = {
        "g_Game": {
            "type": "GameState",
            "fields": [[0x3DC, "pad_3DC[0]"]],
        }
    }
    errors = _check_c_field_paths(ROOT, bad_layout, {})
    assert errors and any("pad_3DC" in line for line in errors)


def test_data_only_area_layouts_cover_entire_payload() -> None:
    manifest = json.loads((ROOT / "exports/port_manifest.json").read_text())
    areas = [
        image
        for image in manifest["images"]
        if image["id"].startswith("emi/world") and image["units"] and not image["funcs"]
    ]
    assert areas
    for image in areas:
        start, end = image["code"]
        rows = image["data"]
        assert rows[0] == [start, "g_AreaModuleId", 4], image["id"]
        assert rows[-1] == [end - 0x44, "g_AreaLoad", 0x44], image["id"]
        cursor = start
        for address, name, size in rows:
            assert address == cursor and size > 0, (image["id"], name)
            cursor += size
        assert cursor == end, image["id"]


def test_pointer_alias_bounds(tmp_path: Path) -> None:
    (tmp_path / "area.c").write_text("static Callback handlers[4] = {a, b, c, d};")
    units: list[dict[str, object]] = [{"file": "area.c"}]
    data: list[list[int | str]] = [[0x1000, "handlers", 16], [0x1008, "tail", 8]]
    assert _image_ptr_aliases(tmp_path, units, data, []) == [
        [0x1008, "tail", "handlers", 2]
    ]
    data[1][2] = 12
    with pytest.raises(ValueError, match="tail extends past"):
        _image_ptr_aliases(tmp_path, units, data, [])
    data[0][2] = 20
    with pytest.raises(ValueError, match="handlers exceeds"):
        _image_ptr_aliases(tmp_path, units, data, [])
