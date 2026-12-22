#include "area196_13.h"

/* area196: one source file; the bytes show no boundary inside this image. */

#define AREA196_SHADE_COUNT 2
#define AREA196_SIZE_COUNT  2

#define COPY_XY(dst, src)   (LOWU(dst) = LOWU(src))

static void Area_DrawRingCone(s32 tint);
static void Area_RingScrollTexture(void);

/* func_801F2C04 */
#include "overlays/area/shared/Area_RunStep.inc.c"

/* func_801F2C48 */
MATCH void Area_RingStart(void) {
    SELF(Actor)->timer   = 0;
    SELF(Actor)->counter = 0;
    SELF(Actor)->header.step += 1;
    Area_DrawRingCone(0);
    Area_RingScrollTexture();
}

/* func_801F2CA4 */
MATCH static void Area_RingWaitCue(void) {
    if (g_AreaSceneMode == 1) {
        SELF(Actor)->header.step += 1;
    }
    Area_DrawRingCone(0);
}

/* func_801F2CF0 */
MATCH static void Area_RingRise(void) {
    u8 timer;

    if (g_AreaSceneMode == 2) {
        SELF(Actor)->header.step += 1;
    }
    timer = SELF(Actor)->timer;
    if (timer < 32U) {
        SELF(Actor)->timer = timer + 1;
    }
    Area_DrawRingCone(32 - SELF(Actor)->timer);
    SELF(Actor)->counter += 1;
    SELF(Actor)->counter &= 0x3F;
    Area_RingScrollTexture();
}

/* func_801F2DB0 */
MATCH static void Area_RingHold(void) {
    if (g_AreaSceneMode == 3) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
    Area_DrawRingCone(0);
    SELF(Actor)->counter = SELF(Actor)->counter + 2;
    SELF(Actor)->counter = SELF(Actor)->counter & 0x3F;
    Area_RingScrollTexture();
}

/* func_801F2E48 */
MATCH static void Area_RingFade(void) {
    u8* shade0;
    u8* shade1;
    u8* shade2;
    u8* shade3;
    u8* end;
    s32 timer;
    u8  actor;

    SELF(Actor)->timer += 1;
    shade3 = g_AreaDesertManmoRingShades + 3;
    shade2 = shade3 - 1;
    shade1 = shade3 - 2;
    shade0 = shade3 - 3;
    end    = shade3 + 9;

    do {
        if (*shade0 == 0) {
            shade3++;
            shade2++;
            shade1++;
            shade0++;
            continue;
        }
        if ((u8)(*shade0 -= 2) >= 0x61) {
            break;
        }
        if ((u8)(*shade1 -= 2) >= 0x61) {
            break;
        }
        if ((u8)(*shade2 -= 2) >= 0x61) {
            break;
        }
        *shade3 -= 2;
        break;
    } while ((sptr)shade3 < (sptr)end);

    timer = SELF(Actor)->timer;
    actor = 0x60;
    if (timer < 97) {
        actor = timer;
    }
    Area_DrawRingCone(actor);
    SELF(Actor)->counter += 4;
    SELF(Actor)->counter &= 0x3F;
    Area_RingScrollTexture();

    if (g_AreaDesertManmoRingShades[8] == 0) {
        SELF(Actor)->timer = 96;
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F2FC4 */
MATCH static void Area_RingClose(void) {
    SELF(Actor)->timer -= 4;
    if (SELF(Actor)->timer == 0) {
        Actor_Clear();
    }
    Area_DrawRingCone(SELF(Actor)->timer);
}

/* Draws the current actor's spinning cone: sixteen rotated copies of a tapered ring of twisted gouraud quads, each with a back quad, and two depth-scaled sprites per copy. */
/* func_801F3030 */
MATCH static void Area_DrawRingCone(s32 tint) {
    s32       row;
    s32       i;
    s32       size;
    s32       angle;
    POLY_GT4* quad;
    POLY_GT4* back;
    s32       p;
    s32       flag;

    /* The scratchpad screen pair: the actor's projected x and y at +0x00, the projected rim point at +0x0C. */
    row                    = 0;
    g_ScratchPad.screen[0] = (SELF(PartyMember)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN;
    g_ScratchPad.screen[1] = (SELF(PartyMember)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN;

    for (; row < 16; row++) {
        for (i = 7; i >= 0; i--) {
            quad = GFX_CURSOR(POLY_GT4);
            SetPolyGT4(quad);
            PSX_SET_SEMI_TRANSPARENT(quad);
            g_ScratchPadVectors[0].vx =
                (u16)g_ScratchPad.screen[0] + (rsin(row << 8) >> 8) * g_AreaDesertManmoRingRadii[i];
            g_ScratchPadVectors[0].vy =
                (u16)g_ScratchPad.screen[1] + (rcos(row << 8) >> 8) * g_AreaDesertManmoRingRadii[i];
            g_ScratchPadVectors[0].vz = -(g_AreaDesertManmoRingHeights[i] << 5);
            g_ScratchPadVectors[1].vx =
                (u16)g_ScratchPad.screen[0] + (rsin((row + 1) << 8) >> 8) * g_AreaDesertManmoRingRadii[i];
            g_ScratchPadVectors[1].vy =
                (u16)g_ScratchPad.screen[1] + (rcos((row + 1) << 8) >> 8) * g_AreaDesertManmoRingRadii[i];
            g_ScratchPadVectors[1].vz = -(g_AreaDesertManmoRingHeights[i] << 5);
            g_ScratchPadVectors[2].vx =
                (u16)g_ScratchPad.screen[0] + (rsin(row << 8) >> 8) * g_AreaDesertManmoRingRadii[i + 1];
            g_ScratchPadVectors[2].vy =
                (u16)g_ScratchPad.screen[1] + (rcos(row << 8) >> 8) * g_AreaDesertManmoRingRadii[i + 1];
            g_ScratchPadVectors[2].vz = -(g_AreaDesertManmoRingHeights[i + 1] << 5);
            g_ScratchPadVectors[3].vx =
                (u16)g_ScratchPad.screen[0] + (rsin((row + 1) << 8) >> 8) * g_AreaDesertManmoRingRadii[i + 1];
            g_ScratchPadVectors[3].vy =
                (u16)g_ScratchPad.screen[1] + (rcos((row + 1) << 8) >> 8) * g_AreaDesertManmoRingRadii[i + 1];
            g_ScratchPadVectors[3].vz = -(g_AreaDesertManmoRingHeights[i + 1] << 5);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&quad->x0, (s32*)&quad->x1, (s32*)&quad->x2, (s32*)&quad->x3,
                          &p, &flag);
            setUV4(quad, 0xB0, 0x20, 0xCF, 0x20, 0xB0, 0x3F, 0xCF, 0x3F);
            quad->tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_SUB, 320, 256);
            quad->clut  = getClut(0, 485);
            setRGB0(quad, g_AreaDesertManmoRingShades[i], g_AreaDesertManmoRingShades[i],
                    g_AreaDesertManmoRingShades[i]);
            setRGB1(quad, g_AreaDesertManmoRingShades[i], g_AreaDesertManmoRingShades[i],
                    g_AreaDesertManmoRingShades[i]);
            setRGB2(quad, g_AreaDesertManmoRingShades[i + 1], g_AreaDesertManmoRingShades[i + 1],
                    g_AreaDesertManmoRingShades[i + 1]);
            setRGB3(quad, g_AreaDesertManmoRingShades[i + 1], g_AreaDesertManmoRingShades[i + 1],
                    g_AreaDesertManmoRingShades[i + 1]);
            Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed,
                             (s8)g_AreaDesertManmoCopyDepths[row], sizeof(POLY_GT4));

            /* The back quad reuses the projected corners and texture with its own palette and blend mode. */
            back = GFX_CURSOR(POLY_GT4);
            SetPolyGT4(back);
            SetShadeTex(back, 0);
            PSX_SET_SEMI_TRANSPARENT(back);
            COPY_XY(back->x0, quad->x0);
            COPY_XY(back->x1, quad->x1);
            COPY_XY(back->x2, quad->x2);
            COPY_XY(back->x3, quad->x3);
            setUV4(back, 0xB0, 0x20, 0xCF, 0x20, 0xB0, 0x3F, 0xCF, 0x3F);
            back->tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
            back->clut  = getClut(0, 484);
            setRGB0(back, g_AreaDesertManmoRingShades[i], g_AreaDesertManmoRingShades[i],
                    g_AreaDesertManmoRingShades[i]);
            setRGB1(back, g_AreaDesertManmoRingShades[i], g_AreaDesertManmoRingShades[i],
                    g_AreaDesertManmoRingShades[i]);
            setRGB2(back, g_AreaDesertManmoRingShades[i + 1], g_AreaDesertManmoRingShades[i + 1],
                    g_AreaDesertManmoRingShades[i + 1]);
            setRGB3(back, g_AreaDesertManmoRingShades[i + 1], g_AreaDesertManmoRingShades[i + 1],
                    g_AreaDesertManmoRingShades[i + 1]);
            {
                Coord x = {SELF(PartyMember)->pos.x.fixed};
                Coord y = {SELF(PartyMember)->pos.y.fixed};

                Area_CellAddPrim(x.fixed, y.fixed, (s8)g_AreaDesertManmoCopyDepths[row], sizeof(POLY_GT4));
            }
        }

        /* Two sprites ride the rim of the copy, their size scaled by the camera depth. */
        for (i = 0; i < 2; i++) {
            angle = (row << 8) + (i << 7);
            g_ScratchPadVectors[2].vx =
                (u16)g_ScratchPad.screen[0] + (rsin(angle) >> 8) * g_AreaDesertManmoRingRadii[8];
            g_ScratchPadVectors[2].vy =
                (u16)g_ScratchPad.screen[1] + (rcos(angle) >> 8) * g_AreaDesertManmoRingRadii[8];
            g_ScratchPadVectors[2].vz = -(g_AreaDesertManmoRingHeights[8] << 5);
            RotTransPers(&g_ScratchPadVectors[2], (s32*)&g_ScratchPad.rim_screen.word, &p, &flag);
            size = (abs(3 - ((g_FrameCount + row / 2) & 7)) + 0x10) * 0x1194;
            size = size / (g_AreaCameraOffsetZ + 0x1194) + (i << 3);
            quad = GFX_CURSOR(POLY_GT4);
            SetPolyFT4(((POLY_FT4*)quad));
            SetShadeTex(((POLY_FT4*)quad), 0);
            setXY4(((POLY_FT4*)quad), (u16)g_ScratchPad.rim_screen.xy[0] - size,
                   (u16)g_ScratchPad.rim_screen.xy[1] - size, (u16)g_ScratchPad.rim_screen.xy[0] + size,
                   (u16)g_ScratchPad.rim_screen.xy[1] - size, (u16)g_ScratchPad.rim_screen.xy[0] - size,
                   (u16)g_ScratchPad.rim_screen.xy[1] + size, (u16)g_ScratchPad.rim_screen.xy[0] + size,
                   (u16)g_ScratchPad.rim_screen.xy[1] + size);
            PSX_SET_SEMI_TRANSPARENT(((POLY_FT4*)quad));
            setUV4(((POLY_FT4*)quad), 0xE0, 0x30, 0xFF, 0x30, 0xE0, 0x4F, 0xFF, 0x4F);
            ((POLY_FT4*)quad)->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
            setRGB0(((POLY_FT4*)quad), tint, tint, tint / 2);
            ((POLY_FT4*)quad)->clut = getClut(160, 483);
            Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed,
                             (s8)(g_AreaDesertManmoCopyDepths[row] + 1), sizeof(POLY_FT4));
        }
    }
}

/* func_801F3850 */
MATCH static void Area_RingScrollTexture(void) {
    RECT rect;

    setRECT(&rect, 424, 320 - (SELF(Actor)->counter >> 1), 16, 32);
    SetDrawMove(GFX_CURSOR(DR_MOVE), &rect, 0x198, 0x120);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(DR_MOVE));
}

/* Draws the band of light the step sweeps: four full-texture quads per column, two columns, under
 * a draw mode whose texture window grows with the sweep. */
/* func_801F38C0 */
MATCH void Area_DesertManmoDrawSweep(void) {
    RECT*     window;
    POLY_FT4* prim;
    s32       shade[AREA196_SHADE_COUNT];
    s32       size[AREA196_SIZE_COUNT];
    s32       i;

    if (g_AreaSceneMode == 0) {
        return;
    }
    shade[0] = (0x80 - abs(0x80 - SELF(Actor)->timer)) >> 1;
    if (abs(0x80 - SELF(Actor)->timer) >= 0x41) {
        shade[1] = 0x80 - abs(0x80 - SELF(Actor)->timer);
    } else {
        shade[1] = ((rcos((SELF(Actor)->timer - 0x40) << 5) >> 7) + 0x60) >> 1;
    }
    size[0] = -(SELF(Actor)->timer & 0x3F);
    size[1] = -((SELF(Actor)->timer << 1) & 0x3F);

    for (i = 0; i < 2; i++) {
        window          = GFX_CURSOR(RECT);
        g_GfxPrimCursor = (u8*)(window + 1);
        window->x       = 0;
        window->y       = 0;
        window->h       = 0x40;
        window->w       = 0x40;
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 448, 256), window);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(DR_MODE));

        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY4(prim, -0x80 - size[i], size[i] - 0x80, 0x80 - size[i], size[i] - 0x80, -0x80 - size[i], size[i] + 0x80,
               0x80 - size[i], size[i] + 0x80);
        setUV4(prim, 0, 0, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF);
        setRGB0(prim, shade[i], shade[i], shade[i]);
        prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_QUARTER, 704, 256);
        prim->clut  = getClut(0, 483);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_FT4));

        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY4(prim, 0x80 - size[i], size[i] - 0x80, 0x180 - size[i], size[i] - 0x80, 0x80 - size[i], size[i] + 0x80,
               0x180 - size[i], size[i] + 0x80);
        setUV4(prim, 0, 0, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF);
        setRGB0(prim, shade[i], shade[i], shade[i]);
        prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_QUARTER, 704, 256);
        prim->clut  = getClut(0, 483);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_FT4));

        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY4(prim, -0x80 - size[i], size[i] + 0x80, 0x80 - size[i], size[i] + 0x80, -0x80 - size[i], size[i] + 0x180,
               0x80 - size[i], size[i] + 0x180);
        setUV4(prim, 0, 0, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF);
        setRGB0(prim, shade[i], shade[i], shade[i]);
        prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_QUARTER, 704, 256);
        prim->clut  = getClut(0, 483);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_FT4));

        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY4(prim, 0x80 - size[i], size[i] + 0x80, 0x180 - size[i], size[i] + 0x80, 0x80 - size[i], size[i] + 0x180,
               0x180 - size[i], size[i] + 0x180);
        setUV4(prim, 0, 0, 0xFF, 0, 0, 0xFF, 0xFF, 0xFF);
        setRGB0(prim, shade[i], shade[i], shade[i]);
        prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_QUARTER, 704, 256);
        prim->clut  = getClut(0, 483);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_FT4));

        window          = GFX_CURSOR(RECT);
        g_GfxPrimCursor = (u8*)(window + 1);
        window->x       = 0;
        window->y       = 0;
        window->h       = 0x100;
        window->w       = 0x100;
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 448, 256), window);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(DR_MODE));
    }
    SELF(Actor)->timer += 4;
    if (SELF(Actor)->timer == 0) {
        Actor_Clear();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageShowPartySlot0.inc.c"

/* func_801F4054 */
#include "overlays/area/shared/Area_ShowPartyMessage1.inc.c"

/* func_801F4118 */
MATCH void Area_SetSceneMode1(void) {
    g_AreaSceneMode = 1;
}

/* D_801F412C */
u8 g_AreaDesertManmoRingShades[AREA196_RING_SHADE_COUNT] ALIGNED(4) = {0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
                                                                       0x80, 0x80, 0x80, 0x80, 0x80, 0x80};

/* D_801F4138 */
PORT(const)
Callback g_AreaStepHandlers[AREA196_STEP_HANDLER_COUNT] = {Area_RingStart, Area_RingWaitCue, Area_RingRise,
                                                           Area_RingHold,  Area_RingFade,    Area_RingClose};

/* D_801F4150 */
u8 g_AreaDesertManmoRingRadii[AREA196_RING_RADII_COUNT] ALIGNED(4)    = {0x00, 0x05, 0x0B, 0x10, 0x14, 0x17,
                                                                         0x19, 0x1C, 0x20, 0x24, 0x00, 0x00};
/* D_801F415C */
u8 g_AreaDesertManmoRingHeights[AREA196_RING_HEIGHT_COUNT] ALIGNED(4) = {0x13, 0x12, 0x11, 0x10, 0x0E, 0x0C,
                                                                         0x09, 0x07, 0x05, 0x04, 0x00, 0x00};
/* D_801F4168 */
u8 g_AreaDesertManmoCopyDepths[AREA196_COPY_DEPTH_COUNT] ALIGNED(4) = {0x06, 0x07, 0x08, 0x07, 0x06, 0x05, 0x04, 0x03,
                                                                       0x02, 0x01, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05};
static u8 s_AreaDesertManmoExits[AREA196_EXIT_BYTES] ALIGNED(4)     = {0x09, 0x08, 0x17, 0x00, 0x00, 0x4A,
                                                                       0x80, 0x41, 0x00, 0x01, 0x07, 0x00};
static u8 s_AreaDesertManmoSetupStream[AREA196_SETUP_STREAM_BYTES] ALIGNED(4) = {
    0xF0, 0x00, 0x0E, 0xF1, 0x02, 0x04, 0x70, 0x00, 0x30, 0x01, 0x01, 0x05, 0x11, 0x05, 0x16, 0x04, 0x02, 0x00,
    0x88, 0xFF, 0xFF, 0x01, 0x00, 0xE0, 0x18, 0x00, 0x11, 0x00, 0x17, 0x59, 0xFE, 0xFE, 0xF0, 0x00, 0x0F, 0xF0,
    0x02, 0x09, 0xF1, 0x02, 0x0A, 0xE0, 0x18, 0x00, 0x00, 0x00, 0x00, 0x66, 0xFE, 0xFE, 0xFE, 0xFF};
static u8 s_AreaDesertManmoScriptStream[AREA196_SCRIPT_STREAM_BYTES] ALIGNED(4) = {0xFF, 0x00, 0x00, 0x00, 0xF4, 0x01,
                                                                                   0x00, 0x00, 0xFF, 0x00, 0x00, 0x00};
/* D_801F41C4 */
void*     g_AreaDesertManmoScripts[AREA196_SCRIPT_COUNT] ALIGNED(4) = {(void*)s_AreaDesertManmoScriptStream,
                                                                       (void*)(s_AreaDesertManmoScriptStream + 0x4)};
/* D_801F41CC */
u8        g_AreaDesertManmoScripts14Stream[AREA196_SCRIPTS14_STREAM_BYTES] ALIGNED(4) = {
    0x33, 0x07, 0x80, 0x80, 0x00, 0x01, 0x02, 0x00, 0x01, 0x07, 0x03, 0x00, 0x0D, 0x29, 0x80, 0x16, 0x80, 0x48, 0xE8,
    0x02, 0x4E, 0x4E, 0x64, 0x53, 0xE4, 0x53, 0x63, 0x53, 0xE4, 0x53, 0x02, 0xF8, 0x01, 0xDE, 0x00, 0xD9, 0xA2, 0xA1,
    0x03, 0xF2, 0x07, 0x18, 0xA2, 0xA1, 0x05, 0x8C, 0x92, 0x9F, 0xA2, 0xA1, 0x07, 0x8C, 0x94, 0x9F, 0xA2, 0xA1, 0x09,
    0x8C, 0x91, 0x9F, 0xFF, 0x00, 0x00, 0x00, 0xA0, 0x00, 0x0D, 0x2B, 0x80, 0x15, 0x80, 0x48, 0xE8, 0x02, 0x4E, 0x4E,
    0xA1, 0x01, 0x64, 0x57, 0xE4, 0x57, 0x63, 0x57, 0xE4, 0x57, 0x02, 0xF8, 0x01, 0xA2, 0xA1, 0x03, 0xF2, 0x07, 0x18,
    0xA1, 0x05, 0x8C, 0x92, 0x9F, 0xA1, 0x07, 0x8C, 0x94, 0x9F, 0xA1, 0x09, 0x8C, 0x91, 0x9F, 0xFF, 0x00, 0x0D, 0x2B,
    0x80, 0x17, 0x80, 0x48, 0xE8, 0x02, 0x4E, 0x4E, 0xA1, 0x02, 0x64, 0x57, 0xE4, 0x57, 0x63, 0x57, 0xE4, 0x57, 0x02,
    0xF8, 0x01, 0xA1, 0x03, 0xF2, 0x07, 0x18, 0xA1, 0x05, 0x8C, 0x92, 0x9F, 0xA1, 0x07, 0x8C, 0x94, 0x9F, 0xA1, 0x09,
    0x8C, 0x91, 0x9F, 0xFF, 0xA0, 0x00, 0xEB, 0xDA, 0xE3, 0x0A, 0xDE, 0x02, 0x5F, 0x5F, 0xE3, 0x0B, 0xA2, 0xFF, 0x00,
    0x00, 0x50, 0xE8, 0x02, 0x4E, 0x4E, 0xA1, 0x02, 0xF2, 0x07, 0x1E, 0xDE, 0x01, 0xD9, 0xA2, 0xEF, 0x00};
/* D_801F4288 */
u8* g_AreaDesertManmoScripts14[AREA196_SCRIPTS14_COUNT] = {
    (u8*)g_AreaDesertManmoScripts14Stream,        (u8*)g_AreaDesertManmoScripts14Stream + 0x8,
    (u8*)g_AreaDesertManmoScripts14Stream + 0xC,  (u8*)g_AreaDesertManmoScripts14Stream + 0x40,
    (u8*)g_AreaDesertManmoScripts14Stream + 0x70, (u8*)g_AreaDesertManmoScripts14Stream + 0x9C,
    (u8*)g_AreaDesertManmoScripts14Stream + 0xAC};
/* D_801F42A4 */
PORT(const)
Callback g_AreaDesertManmoAreaScripts[AREA196_AREA_SCRIPT_COUNT] ALIGNED(4) = {
    (Callback)UI_MessageShowParty, (Callback)Area_ShowPartyMessage1, (Callback)Area_SetSceneMode1};
/* D_801F42B0 */
AreaLoad g_AreaLoad = {
    s_AreaDesertManmoSetupStream,
    NULL,
    g_AreaDesertManmoAreaScripts,
    NULL,
    g_AreaDesertManmoScripts,
    g_AreaDesertManmoScripts14,
    &g_AreaDesertManmoScripts14[2],
    &g_AreaDesertManmoScripts14[6],
    s_AreaDesertManmoExits,
    NULL,
    NULL,
    NULL,
    0,
    0,
    0,
    0,
    NULL,
    NULL,
    g_AreaDesertManmoAreaScripts,
    NULL,
};
/* D_801F42F4 */
PartyMemberMessages g_PartyMemberMessages[AREA196_PARTY_MSG_COUNT] ALIGNED(4) = {
    {{0x05, 0x08, 0x04, 0x02}, {1, 2, 3, 4}},
    {{0x02, 0x04, 0x08, 0x05}, {5, 6, 7, 8}}
};
