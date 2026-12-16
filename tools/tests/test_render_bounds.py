"""Exercise the native field fade and shared menu palette bounds."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

HARNESS = """\
#include <assert.h>
#include "engine/game/00/game_00.h"

static ScratchPad scratch;
uptr TestAddress(unsigned long address) {
    assert(address == SCRATCH_PAD);
    return (uptr)&scratch;
}

static Actor actor, other;
Actor* g_CurrentActor = &actor;
PaletteFade g_PaletteFades[PALETTE_FADE_COUNT];
static int calls;
static void Start(void) { calls += 1; }
static void Update(void) { calls += 2; }
PORT(const) Callback g_GameFadeWhiteStepHandlers[2] = {Start, Update};
PORT(const) Callback g_GameFadeBlackStepHandlers[2] = {Start, Update};

void GFX_PaletteFreeFade(u8 slot) {
    assert(g_PaletteFades[slot].target == PALETTE_OWNER(&actor));
    g_PaletteFades[slot].flags = 0;
}

static void CheckFade(Callback dispatch, u8 flag) {
    static const u8 invalid_steps[] = {2, 255};
    unsigned int i;

    SELF_SET(&actor);
    for (i = 0; i < ARRAY_COUNT(invalid_steps); ++i) {
        actor.header.mode = ACTOR_MODE_FADE_WHITE;
        actor.vars[0] = ACTOR_MODE_WANDER;
        actor.interaction_flags = flag | ACTOR_INTERACTION_PENDING;
        actor.fade_slot = 0;
        g_PaletteFades[0].target = PALETTE_OWNER(i == 0 ? &actor : &other);
        g_PaletteFades[0].flags = PALETTE_FADE_ACTIVE;

        calls = 0;
        actor.vars[1] = 0;
        dispatch();
        actor.vars[1] = 1;
        dispatch();
        assert(calls == 3);

        actor.vars[1] = invalid_steps[i];
        dispatch();
        assert(calls == 3);
        assert(actor.header.mode == ACTOR_MODE_WANDER && actor.vars[1] == 0);
        assert(actor.interaction_flags == ACTOR_INTERACTION_PENDING);
        assert(g_PaletteFades[0].flags == (i == 0 ? 0 : PALETTE_FADE_ACTIVE));
    }
}

UvRect g_MenuClutStripCells[43] = {{0, 0, 32, 240}};
u8 g_MenuClutStripEntries[0x4C];
u8 g_MenuClutStripPalettes[4] = {0, 1, 2, 3};
static union { DR_MODE mode; SPRT sprite; } packet;
u8* g_GfxPrimCursor = (u8*)&packet;
static int modes, sprites;
static u16 last_clut;

u16 GetTPage(int tp, int abr, int x, int y) { return 0; }
u16 GetClut(int x, int y) { return x; }
void SetDrawMode(DR_MODE* p, int dfe, int dtd, int tpage, RECT* tw) {}
void SetSprt(SPRT* p) {}
void SetSemiTrans(void* p, int abe) {}
void GFX_AddPrim(u32 layer, u32 size) {
    assert(layer == GFX_LAYER_UI);
    if (size == sizeof(DR_MODE)) {
        ++modes;
    } else {
        assert(size == sizeof(SPRT));
        ++sprites;
        last_clut = packet.sprite.clut;
    }
}

int main(int argc, char** argv) {
    assert(argc == 2);
    if (argv[1][0] == 'w') {
        CheckFade(Game_FadeDispatchWhite, ACTOR_INTERACTION_FADE_WHITE);
    } else if (argv[1][0] == 'b') {
        CheckFade(Game_FadeDispatchBlack, ACTOR_INTERACTION_FADE_BLACK);
    } else {
        Menu_DrawClutStrip(0);
        assert(modes == 1 && sprites == 10 && last_clut == 48);
        Menu_DrawClutStrip(3);
        assert(modes == 2 && sprites == 20 && last_clut == 96);
        Menu_DrawClutStrip(4);
        Menu_DrawClutStrip(255);
        assert(modes == 4 && sprites == 20);
    }
    return 0;
}
"""


@pytest.mark.skipif(shutil.which("gcc") is None, reason="no host GCC")
def test_native_render_bounds(tmp_path: Path) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path)
    prelude = tmp_path / "scratch.h"
    prelude.write_text(
        "extern __UINTPTR_TYPE__ TestAddress(unsigned long);\n"
        "#define PSX_ADDR(address) TestAddress(address)\n"
    )
    harness = tmp_path / "harness.c"
    harness.write_text(HARNESS)
    exe = tmp_path / "render-bounds"
    cmd = [
        "gcc",
        "-std=gnu89",
        "-DTARGET_PSX=0",
        "-D_LANGUAGE_C",
        "-DLANGUAGE_C",
        "-funsigned-char",
        "-ffunction-sections",
        "-fdata-sections",
        "-Wl,--gc-sections",
        "-fsanitize=bounds",
        "-fno-sanitize-recover=bounds",
        "-Isrc",
        "-Iinclude",
        "-isystem",
        str(sdk),
        "-include",
        str(prelude),
        "src/engine/state/mode/game_fade.c",
        "src/overlays/menu/start/08/menu_equip_windows.c",
        str(harness),
        "-o",
        str(exe),
    ]
    build = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=False)
    assert build.returncode == 0, build.stderr
    failures = []
    for case in ("white", "black", "menu"):
        run = subprocess.run([exe, case], capture_output=True, text=True, check=False)
        if run.returncode != 0:
            failures.append(f"{case}: {run.stderr}")
    assert not failures, "\n".join(failures)
