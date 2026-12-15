"""Tests for tools/checks/magic_values.py."""

from __future__ import annotations

from collections import Counter

from checks import magic_values


def test_exempt_data_table_paths() -> None:
    for path in (
        "src/engine/game/00/data.c",
        "src/overlays/area/area030/04/data_801E31E0.c",
        "src/overlays/commu/commu01/07/overlay_data_3.c",
        "src/overlays/battle/battle/03/battle_data.c",
        "src/overlays/area/area001/13/D_801F0000.c",
        "src/overlays/area/area001/13/foo_Data.c",
        "include/menu/gameui.h",
        "src/overlays/commu/commu03/06/commu03_06.h",
    ):
        assert magic_values.is_exempt_path(path), path

    for path in (
        "src/overlays/commu/commu03/06/fairy_scene.c",
        "src/overlays/menu/shared/Menu_DrawEquipmentRows.inc.c",
        "src/engine/ui/text/ui_window_draw.c",
    ):
        assert not magic_values.is_exempt_path(path), path


def test_detects_all_magic_categories() -> None:
    source = """
    void draw(s16 x, s16 y, u8 tick, s32 idx) {
        s32 timer = 0x1E;
        s32 slide = (tick & BYTE_MASK) * 0x32;
        FAKE_NO_PROTO(UI_WindowDraw)(x, y, 0xDC, 0x6E, 0xF0, 0);
        UI_WindowDrawOutline(x + 8, y + 8, 0xCA, 0x5E, 0);
        UI_TextDraw(x + 0x14, y + 0x17, 2, TEXT_LENGTH_MAX,
                    MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, idx + 0x271));
        UI_WindowWaitEffect(0x10);
    }
    """
    hits = sorted(magic_values.violations(source, "src/test.c"))
    assert hits == [
        "fake-no-proto:src/test.c:UI_WindowDraw",
        "frame-hex:src/test.c:UI_WindowWaitEffect=0x10",
        "frame-hex:src/test.c:timer=0x1E",
        "raw-msg-offset:src/test.c:0x271",
        "step-mul-hex:src/test.c:tick*0x32",
        "ui-hex-coord:src/test.c:UI_TextDraw[0]=0x14",
        "ui-hex-coord:src/test.c:UI_TextDraw[1]=0x17",
        "ui-hex-coord:src/test.c:UI_WindowDrawOutline[2]=0xCA",
        "ui-hex-coord:src/test.c:UI_WindowDrawOutline[3]=0x5E",
        "ui-hex-coord:src/test.c:UI_WindowDraw[2]=0xDC",
        "ui-hex-coord:src/test.c:UI_WindowDraw[3]=0x6E",
        "ui-text-color:src/test.c:UI_TextDraw[2]=2",
        "ui-window-style:src/test.c:UI_WindowDrawOutline[4]=0",
        "ui-window-style:src/test.c:UI_WindowDraw[4]=0xF0",
    ]


def test_accepts_clean_named_and_decimal_code() -> None:
    source = """
    void draw(s16 x, s16 y, u8 tick, s32 idx) {
        /* UI_WindowDraw(0x10, 0x20, 0x30, 0x40, 0, 0); */
        s32 timer = 30;
        u8 sentinel = 0xFF;
        s32 wait_timer = 0xFF;
        s32 slide = (tick & BYTE_MASK) * 50;
        UI_WindowDraw(x & 0xFFFE, y, 220, 110, UI_WINDOW_OPEN_ALL, 0);
        UI_WindowDrawOutline(x + 8, y + 8, 202, 94, UI_WINDOW_OUTLINE_PLAIN);
        UI_TextDraw(x + 20, y + 23, UI_TEXT_HIGHLIGHT, TEXT_LENGTH_MAX,
                    MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, MSG_BASE + RANDOM_MASK(0x3F)));
        UI_TextDraw(x, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                    MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, 0));
    }
    """
    assert magic_values.violations(source, "src/clean.c") == []


def test_baseline_ratchet_enforces_exact_match(tmp_path, monkeypatch) -> None:
    baseline = tmp_path / magic_values.BASELINE_REL
    baseline.parent.mkdir(parents=True)
    baseline.write_text("fake-no-proto:src/a.c:UI_WindowDraw\n", encoding="utf-8")
    monkeypatch.setattr(magic_values, "ROOT", tmp_path)

    for count, expected in ((0, 1), (1, 0), (2, 1)):
        monkeypatch.setattr(
            magic_values,
            "scan",
            lambda _root, n=count: Counter(
                {"fake-no-proto:src/a.c:UI_WindowDraw": n} if n else {}
            ),
        )
        assert magic_values.main([]) == expected
