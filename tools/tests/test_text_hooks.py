"""Exercise the native renderer with aliased slots, an insert and a two-byte glyph."""

import re
import shutil
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers
from checks.names import tag_mismatches

PROBE = r"""
#include <assert.h>
static unsigned int table[16];
#define PSX_ADDR(addr) ((uptr)table + ((addr) - RESOURCE_TABLE_BASE))
#define HOOK_VALUE(id, ...) test_##id(__VA_ARGS__)
#define HOOK_EVENT(id, ...) test_##id(__VA_ARGS__)
#include "engine/slus/slus.h"
#include "hooks/mods.h"

GameAreaState g_GameArea;
GameState g_Game;
SaveData g_SaveData;
u8 g_TextVariables[16][32];
const u8 g_NumberRowShades[32] = {0};
const u8 g_TextRowShades[20] = {0};
u16 g_UITextCursorX, g_UITextCursorY, g_UITextLineStartX;
u8 g_UITextCursorStyle;
static SPRT sprite;
u8* g_GfxPrimCursor = (u8*)&sprite;
static int draws, sprites, slots, inserts;
static const u8* token;

s32 GetGraphType(void) { return 0; }
void SetDrawMode(DR_MODE* p, int a, int b, int c, RECT* r) {}
void SetLineF2(LINE_F2* p) {}
void SetSemiTrans(void* p, int abe) {}
void SetSprt(SPRT* p) {}
void SetSprt8(SPRT_8* p) {}
void GFX_AddPrim(u32 layer, u32 size) {
    if (size == sizeof(SPRT)) {
        assert(sprite.x0 == 15 && sprite.y0 == 21);
        sprites++;
    }
}

static int test_HOOK_TEXT_GET(const u8* source, int family, int group, int slot, int area) {
    assert(area == 17);
    if (family == HOOK_TEXT_SHARED) {
        assert(source == (u8*)table + 24 && group == 2 && slot == slots);
        slots++;
    } else {
        assert(family == HOOK_TEXT_FIXED && group == HOOK_TEXT_VARIABLE);
        assert(source == g_TextVariables[1] && slot == 1);
        inserts++;
    }
    return 1; /* Observational even if the provider returns nonzero. */
}

static int test_HOOK_TEXT_WRAP(int value, int x, int y, int left, int style, const u8* source) {
    assert(!value && left == 10 && y == 21 && x == left + draws * 5);
    token = source;
    return *source == STRING_NUM;
}

static int test_HOOK_TEXT_ADVANCE(int width, int glyph, int style, const u8* source) {
    assert(width == 8 && token == source);
    return 5;
}

static int test_HOOK_TEXT_DRAW(int x, int y, int glyph, int style, int palette, const u8* source, int layer) {
    assert(source == token && layer == GFX_LAYER_UI && palette == 0);
    if (draws == 3) {
        assert(glyph == 9 && style == HOOK_TEXT_NUMBER && *token == STRING_NUM);
        assert(x == 10 && y == 34);
    } else {
        assert(style == HOOK_TEXT_NORMAL && y == 21 && x == 10 + draws * 5);
        assert(glyph == (draws == 0 ? 'A' : draws == 1 ? 'B' : STRING_SPACE));
        if (draws == 1) assert(source == g_TextVariables[1]);
    }
    draws++;
    return glyph != 'B' && glyph != STRING_SPACE;
}

#include "engine/ui/message/ui_message_get_text.c"
#include "engine/ui/text/ui_text_draw.c"
#include "engine/ui/text/ui_window_line.c"

int main(void) {
    u8 text[] = {'A', STRING_VAR, 1, STRING_SPACE, STRING_NUM, 9, STRING_END};
    g_GameAreaId = 17;
    table[2] = 16;
    ((u16*)table)[8] = ((u16*)table)[9] = 8;
    assert(UI_MessageGetText(0x8000) == (u8*)table + 24);
    assert(UI_MessageGetText(0x8001) == (u8*)table + 24);
    assert(slots == 2);
    g_TextVariables[1][0] = 'B';
    assert(UI_TextDrawAt(10, 20, text) == text + sizeof(text));
    assert(draws == 4 && sprites == 1 && inserts == 1);
    assert(g_UITextCursorX == 42 && g_UITextCursorY == 21);
    return 0;
}
"""


@pytest.mark.skipif(not shutil.which("cc"), reason="requires a host C compiler")
def test_text_hooks_preserve_script_and_apply_layout_to_fallback(
    tmp_path: Path,
) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    source = tmp_path / "text.c"
    source.write_text(PROBE)
    exe = tmp_path / "text"
    subprocess.run(
        [
            "cc",
            "-std=gnu90",
            "-O1",
            "-D_LANGUAGE_C",
            "-DLANGUAGE_C",
            "-DTARGET_PSX=0",
            f"-I{ROOT / 'include'}",
            f"-I{ROOT / 'src'}",
            "-isystem",
            str(sdk),
            str(source),
            "-o",
            str(exe),
        ],
        check=True,
    )
    subprocess.run([str(exe)], check=True)


def test_only_draw_adapters_use_the_hook_tag() -> None:
    """Every HOOK definition in the text module must have a retail UI entry point."""
    folder = "src/engine/ui/text"
    header = (ROOT / "include/hooks/text.h").read_text()
    adapters = set(
        re.findall(r"^[ \t]*#\s*define\s+(HOOK_\w+)\(.*?\)\s+UI_\w+\(", header, re.M)
    )
    definitions = set()
    for path in (ROOT / folder).glob("*.c"):
        definitions.update(
            tag_mismatches(
                path.read_text(), str(path.relative_to(ROOT)), {folder: {"UI"}}
            )
        )
    assert definitions == adapters
