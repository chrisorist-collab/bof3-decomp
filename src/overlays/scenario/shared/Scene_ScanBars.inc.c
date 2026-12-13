#include "hooks/viewport.h"

/* Draws one scan bar as two semi-transparent gradient quads across the screen above and below its line. */
/* Scene_DrawScanBar (sce15ef2, sce15ef3) */
/* func_801D1414 (sce15ef2), func_801D2424 (sce15ef3) */
MATCH static void Scene_DrawScanBar(ScanBar* bar) {
    POLY_G4* poly;
    u8       parity;
    /* FAKE: the retail frame holds 0x10 bytes no statement explains. */
    FAKE_STACK_PADS(u8, 0x10);

    parity = g_FrameCount & 1;
    poly   = (POLY_G4*)g_GfxPrimCursor;
    SetPolyG4(poly);
    SetSemiTrans(poly, 0);
    setXY4(poly, HOOK_VIEWPORT_LEFT(), bar->y - bar->half_height - parity, HOOK_VIEWPORT_RIGHT(),
           bar->y - bar->half_height - parity, HOOK_VIEWPORT_LEFT(), bar->y, HOOK_VIEWPORT_RIGHT(), bar->y);
    setRGB0(poly, 0, 0, 0);
    setRGB1(poly, 0, 0, 0);
    setRGB2(poly, 128, 0, 0);
    setRGB3(poly, 128, 0, 0);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G4));

    poly = (POLY_G4*)g_GfxPrimCursor;
    SetPolyG4(poly);
    SetSemiTrans(poly, 0);
    setXY4(poly, HOOK_VIEWPORT_LEFT(), bar->y, HOOK_VIEWPORT_RIGHT(), bar->y, HOOK_VIEWPORT_LEFT(),
           bar->y + (bar->half_height + parity), HOOK_VIEWPORT_RIGHT(), bar->y + (bar->half_height + parity));
    setRGB0(poly, 128, 0, 0);
    setRGB1(poly, 128, 0, 0);
    setRGB2(poly, 0, 0, 0);
    setRGB3(poly, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G4));
}

/* Clears every scan bar. */
/* func_801D15B0 (sce15ef2), func_801D25C0 (sce15ef3) */
MATCH static void Scene_ClearScanBars(void) {
    s32      index;
    ScanBar* bar;

    bar   = g_ScanBars;
    index = 0;
    do {
        bar->in_use = 0;
        index += 1;
        bar += 1;
    } while ((u32)(index & BYTE_MASK) < SCAN_BAR_COUNT);
}

/* Starts the first free scan bar. */
/* func_801D15DC (sce15ef2), func_801D25EC (sce15ef3) */
MATCH static void Scene_ClaimScanBar(void) {
    s32      index;
    ScanBar* bar;

    bar   = g_ScanBars;
    index = 0;
    do {
        if (bar->in_use == 0) {
            bar->in_use = 1;
            bar->state  = 0;
            return;
        }
        index += 1;
        bar += 1;
    } while ((u32)(index & BYTE_MASK) < SCAN_BAR_COUNT);
}

/* Steps each scan bar through its claim, rise and fall states, and returns whether one is live. */
/* Scene_UpdateScanBars (sce15ef2, sce15ef3) */
/* func_801D1624 (sce15ef2), func_801D2634 (sce15ef3) */
MATCH static u8 Scene_UpdateScanBars(s32 y) {
    MATRIX   matrix;
    ScanBar* bar;
    u8       live;
    u8       i;

    live = 0;
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BACKDROP, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    Camera_SetMatrix(&matrix);
    bar = g_ScanBars;
    i   = 0;
    do {
        if (bar->in_use != 0) {
            live = 1;
            switch (bar->state) {
                case 0:
                    bar->unk_01      = 4;
                    bar->half_height = 4;
                    bar->y           = y;
                    bar->state += 1;
                    break;
                case 1:
                    bar->state += 1;
                    break;
                case 2:
                    bar->y -= 8;
                    if (bar->y < 0) {
                        bar->in_use = 0;
                    }
                    break;
            }
            if (bar->state != 0) {
                Scene_DrawScanBar(bar);
            }
        }
        bar += 1;
        i += 1;
    } while (i < SCAN_BAR_COUNT);
    return live;
}
