#include "area105_13.h"

#define AREA105_TIDAL_CAVES_OUTSIDE_SETUP_STREAM_BYTES      148
#define AREA105_TIDAL_CAVES_OUTSIDE_SCRIPTS_COUNT           1
#define AREA105_TIDAL_CAVES_OUTSIDE_SCRIPTS_14_STREAM_BYTES 8
#define AREA105_TIDAL_CAVES_OUTSIDE_SCRIPTS_14_COUNT        2
#define AREA105_TIDAL_CAVES_OUTSIDE_SETUP_CHAIN_BYTES       76
#define AREA105_SETUP_LISTS_COUNT                           2

/* area105: one source file; the bytes show no boundary inside this image. */

/* func_801F2D9C */
static void Area_TideDrawQuads(s32 phase);

/* func_801F2C04 */
#include "overlays/area/shared/Area_RunStep.inc.c"

/* func_801F2C48 */
MATCH void Area_TideWaitScenarioProgress(void) {
    if (SCENARIO_PROGRESS == 0x20C) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        SELF(Actor)->header.step++;
    }
}

/* func_801F2C94 */
MATCH void Area_TideWaitSceneMode1(void) {
    if (g_AreaSceneMode == 1) {
        SELF(Actor)->header.step += 1;
        Area_TideDrawQuads(0);
    }
}

/* func_801F2CDC */
MATCH void Area_TideWaitSceneMode2(void) {
    if (g_AreaSceneMode == 2) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        SELF(Actor)->header.step++;
    }
    Area_TideDrawQuads(0);
}

/* func_801F2D38 */
MATCH void Area_TideAnimateAndClear(void) {
    SELF(Actor)->timer++;
    if (g_AreaSceneMode == 0) {
        Actor_Clear();
    }
    Area_TideDrawQuads(SELF(Actor)->timer);
}

/* Draws the three cell-row quads: the texture window, a semi-transparent quad a row, and the
 * final 0x100-wide window. */
/* func_801F2D9C */
MATCH static void Area_TideDrawQuads(s32 phase) {
    POLY_FT4* prim;
    RECT*     tw;
    s32       depth;
    s32       flag;
    s32       i;
    s32       x;
    s32       y;
    SVECTOR*  corner;

    tw = GFX_CURSOR(RECT);
    g_GfxPrimCursor += sizeof(RECT);
    tw->x = 0x60;
    tw->y = 0x10;
    tw->h = 0x10;
    tw->w = 0x10;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 704, 256), tw);
    GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(DR_MODE));

    corner = g_ScratchPadVectors;
    for (i = 0; i < 3; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        PSX_SET_SEMI_TRANSPARENT(prim);
        prim->tpage  = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_QUARTER, 704, 256);
        prim->clut   = getClut(96, 483);
        corner[0].vx = corner[2].vx = x = (phase * 4 + ((g_Area105CellRows[i].x - 0x80) << 7)) - 0x40;
        corner[1].vx                    = corner[3].vx =
            (phase * 4 + ((g_Area105CellRows[i].x + g_Area105CellRows[i].w - 0x81) << 7)) + 0x40;
        corner[0].vy = corner[1].vy = y = (phase * 4 + ((g_Area105CellRows[i].y - 0x80) << 7)) - 0x40;
        corner[2].vy                    = corner[3].vy =
            (phase * 4 + ((g_Area105CellRows[i].y + g_Area105CellRows[i].h - 0x81) << 7)) + 0x40;
        corner[0].vz = corner[1].vz = corner[2].vz = corner[3].vz = phase * 6 - 0x380;
        if (i == 2) {
            corner[0].vx = x + (phase << 3);
            corner[0].vy = y + (phase << 3);
        }
        setUV4(prim, 0, 0, (g_Area105CellRows[i].w << 4) - 1, 0, 0, (g_Area105CellRows[i].h << 4) - 1,
               (g_Area105CellRows[i].w << 4) - 1, (g_Area105CellRows[i].h << 4) - 1);
        PSX_SET_NEUTRAL_RGB(prim);
        RotTransPers4(corner, &corner[1], &corner[2], &corner[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2,
                      (s32*)&prim->x3, &depth, &flag);
        GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(POLY_FT4));
    }

    tw = GFX_CURSOR(RECT);
    g_GfxPrimCursor += sizeof(RECT);
    tw->x = 0;
    tw->y = 0;
    tw->h = 0x100;
    tw->w = 0x100;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 704, 256), tw);
    GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(DR_MODE));
}

/* func_801F3140 */
MATCH static void Area_StartGeneFoundEvent(void) {
    Scene_StartEvent(0x2C, 0);
    g_SaveData.scene_event.selection = 9;
}

/* func_801F3180 */
MATCH void Area_TideRunBlockEvent(void) {
    s8* state;

    state = &g_SaveData.scene_event.step;
    switch (*state) {
        case 0:
            MESSAGE_START_WAIT(MSG_AREA105_TIDE_BLOCKS_PATH);
            *state = 1;
            return;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                *state                      = 0;
            }
            return;
    }
}

/* func_801F3210 */
MATCH s32 Area_TideCheckBlockedStep(s32 x, s32 y) {
    u32 facing;

    if (g_ScenarioState.scenario_id < SCENARIO_JUNK_TOWN) {
        if (g_GameCellType == 0) {
            facing                      = g_Game.members[0].facing;
            g_ScratchPad.cells.bytes[0] = g_Game.members[0].facing;
            if (facing >= 2U) {
                if (facing != FACING_UP_RIGHT) {
                    if (FIX_INT(y) >= 30) {
                        Scene_StartEvent(0x3D, 0);
                        return 1;
                    }
                    return 0;
                }
                return 0;
            }
        }
        return 0;
    }
    return 0;
}

/* func_801F32B0 */
MATCH void Area_TideInitEntryFlag(void) {
    if (g_GameLastAreaId == AREA_ID_RHAPALA_WORLD_MAP) {
        if (g_GameCellType == 0) {
            SYS_SetFlag(g_SaveData.scene_event_flags, 79);
        }
        if (g_GameCellType == 1) {
            SYS_ClearFlag(g_SaveData.scene_event_flags, 79);
        }
    }
}

/* D_801F3320 */
PORT(const)
Callback g_AreaStepHandlers[AREA105_STEP_HANDLER_COUNT] = {Area_TideWaitScenarioProgress, Area_TideWaitSceneMode1,
                                                           Area_TideWaitSceneMode2, Area_TideAnimateAndClear};

/* D_801F3330 */
u8 g_AreaTidalCavesOutsideSetupStream[AREA105_TIDAL_CAVES_OUTSIDE_SETUP_STREAM_BYTES] ALIGNED(4) = {
    0x0D, 0x17, 0x0A, 0x10, 0x0D, 0x27, 0x0A, 0x0A, 0x07, 0x27, 0x06, 0x0A, 0x08, 0x22, 0x6A, 0x00, 0x00, 0x2C, 0x80,
    0x06, 0x01, 0x02, 0x07, 0x00, 0x09, 0x2F, 0x6A, 0x00, 0x00, 0x2C, 0x80, 0x12, 0x01, 0x02, 0x07, 0x00, 0x3E, 0x18,
    0x6A, 0x00, 0x00, 0x61, 0x80, 0x43, 0x01, 0x02, 0x07, 0x00, 0x09, 0x0D, 0x57, 0x00, 0x00, 0x3D, 0x00, 0x20, 0x00,
    0x03, 0x04, 0x00, 0x3C, 0x2F, 0x57, 0x00, 0x00, 0x3D, 0x00, 0x26, 0x00, 0x04, 0x04, 0x00, 0xF0, 0x08, 0x00, 0x10,
    0x00, 0x21, 0x00, 0x03, 0x03, 0x05, 0x07, 0x05, 0x1B, 0x06, 0x00, 0x00, 0x08, 0x80, 0x00, 0xF0, 0x00, 0x0A, 0xF1,
    0x02, 0x35, 0xE0, 0x18, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFE, 0xFE, 0xFE, 0xF1, 0x10, 0x09, 0x00, 0x02, 0x79, 0x00,
    0x03, 0x03, 0x00, 0x3C, 0x00, 0x23, 0x04, 0x02, 0x00, 0x48, 0xC0, 0x01, 0x00, 0xFE, 0x90, 0x00, 0x4B, 0x00, 0x00,
    0x09, 0x00, 0x29, 0x57, 0x0D, 0x01, 0x00, 0x00, 0xFF, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00};
/* D_801F33C4 */
u8* g_AreaTidalCavesOutsideScripts[AREA105_TIDAL_CAVES_OUTSIDE_SCRIPTS_COUNT] = {
    (u8*)g_AreaTidalCavesOutsideSetupStream + 0x90};
/* D_801F33C8 */
u8 g_AreaTidalCavesOutsideScripts14Stream[AREA105_TIDAL_CAVES_OUTSIDE_SCRIPTS_14_STREAM_BYTES] ALIGNED(4) = {
    0xC3, 0x00, 0x00, 0x00, 0x8C, 0x91, 0x9F, 0xEF};
/* D_801F33D0 */
u8* g_AreaTidalCavesOutsideScripts14[AREA105_TIDAL_CAVES_OUTSIDE_SCRIPTS_14_COUNT] = {
    (u8*)g_AreaTidalCavesOutsideScripts14Stream, (u8*)g_AreaTidalCavesOutsideScripts14Stream + 0x4};
/* D_801F33D8 */
u8 g_AreaTidalCavesOutsideSetupChain[AREA105_TIDAL_CAVES_OUTSIDE_SETUP_CHAIN_BYTES] ALIGNED(4) = {
    0xF4, 0x00, 0xF6, 0x07, 0xD0, 0x00, 0x00, 0x01, 0xF8, 0xF6, 0x0A, 0xF1, 0x02, 0x35, 0xD0, 0x00, 0x00, 0x02, 0xFD,
    0xF1, 0x0C, 0x4F, 0xD0, 0x00, 0x00, 0x03, 0xFD, 0xD0, 0x00, 0x00, 0x02, 0xFE, 0xFE, 0xF8, 0xF7, 0xD0, 0x00, 0x00,
    0x02, 0xF8, 0xF5, 0xFF, 0x00, 0x00, 0xF1, 0x0B, 0x07, 0xF1, 0x0B, 0x00, 0xD0, 0x00, 0x20, 0xF8, 0xFD, 0xD0, 0x00,
    0x20, 0xF9, 0xD0, 0x08, 0x80, 0x24, 0xFE, 0xFD, 0xD0, 0x00, 0x20, 0xF9, 0xD0, 0x08, 0x80, 0x24, 0xFE, 0xFF, 0x00};
u8* g_AreaSetupLists[AREA105_SETUP_LISTS_COUNT] = {g_AreaTidalCavesOutsideSetupChain,
                                                   g_AreaTidalCavesOutsideSetupChain + 0x2C};

/* D_801F342C */
AreaLoad g_AreaLoad = {
    g_AreaTidalCavesOutsideSetupStream + 0x48,
    g_AreaSetupLists,
    &g_AreaLoad,
    NULL,
    g_AreaTidalCavesOutsideScripts,
    g_AreaTidalCavesOutsideScripts14,
    &g_AreaTidalCavesOutsideScripts14[1],
    NULL,
    g_AreaTidalCavesOutsideSetupStream + 0xC,
    NULL,
    NULL,
    NULL,
    4,
    0,
    0,
    0,
    NULL,
    NULL,
    NULL,
    Area_TideInitEntryFlag,
};
