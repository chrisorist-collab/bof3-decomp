/* scena01: scene modes. */
#include "hooks/viewport.h"
#include "scena01_00.h"

#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

static void Scene_DrawDragonBeam(s32 shade_arg);
static void Scene_DrawSunsetSky(s32 red, s32 green, s32 blue);
static void Scene_DrawSunsetGlow(void);

/* func_801F71C0 */
MATCH void Scene_DrawForestShadow(void) {
    POLY_G4* prim;

    AREA_DRAW_DIM_QUAD(3, 0);
}

/* func_801F729C */
MATCH void Scene_DrawSkyShade(void) {
    POLY_G4* prim;

    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_SUB, 0x140, 0) & HALF_MASK);
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT(), 0, HOOK_VIEWPORT_LEFT(), 100, HOOK_VIEWPORT_RIGHT(),
           100);
    prim->r1 = 0xC8;
    prim->r0 = 0xC8;
    prim->g1 = 0xC8;
    prim->g0 = 0xC8;
    prim->b1 = 0xC8;
    prim->b0 = 0xC8;
    prim->r3 = 0;
    prim->r2 = 0;
    prim->g3 = 0;
    prim->g2 = 0;
    prim->b3 = 0;
    prim->b2 = 0;
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G4));
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT,
                            GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_QUARTER, 0x140, 0x140) & HALF_MASK);
}

/* func_801F73B8 */
MATCH static void Scene_UpdateActorMode(void) {
    SYS_DISPATCH_TASK(g_SceneModeTasks, mode, g_Self);
}

/* func_801F73FC */
MATCH void Scene_InitDragonBeam(void) {
    Actor* work;
    s32    height;

    work = SELF(Actor);
    COORD_SET_INT(work->pos.x, 96);
    COORD_SET_INT(work->pos.y, 17);
    height = Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed);

    work = SELF(Actor);
    COORD_SET_INT(work->pos.z, height);
    work->screen_x = 0x180;
    work->screen_y = 0x500;
    work->timer    = 0;
    Area_ClearWorkColumn();

    SELF(Actor)->header.mode += 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
}

/* func_801F7480 */
MATCH void Scene_BrightenDragonBeam(void) {
    Scene_DrawDragonBeam(SELF(Actor)->timer);
    if ((g_FrameCount & 0x1) == 0) {
        Area_AddSpark();
    }
    Area_StepSparks();
    SELF(Actor)->timer = SELF(Actor)->timer + 4;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->timer       = 32;
        SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
    }
}

/* func_801F752C */
MATCH void Scene_HoldDragonBeam(void) {
    Scene_DrawDragonBeam(0xFF);
    if ((g_FrameCount & 0x1) == 0) {
        Area_AddSpark();
    }
    Area_StepSparks();
    if (--SELF(Actor)->timer == 0) {
        SELF(Actor)->timer = 252;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F75C8 */
MATCH void Scene_FadeDragonBeam(void) {
    Scene_DrawDragonBeam(SELF(Actor)->timer);
    Area_StepSparks();
    SELF(Actor)->timer = SELF(Actor)->timer - 4;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
    }
}

/* func_801F7644 */
MATCH void Scene_ClearDragonBeam(void) {
    if (!(Area_StepSparks() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* func_801F7678 */
MATCH static void Scene_DrawDragonBeam(s32 shade_arg) {
    DVECTOR  last_inner;
    DVECTOR  last_outer;
    DVECTOR  inner;
    DVECTOR  outer;
    s32      point[VEC3_AXIS_COUNT];
    MATRIX   matrix;
    u8       camera[SCENA01_CAMERA_WORK_BYTES];
    POLY_G4* prim;
    s32      angle;
    u32      shade;
    u32      color;
    u32      level;
    u8       i;

    Camera_SetMatrix(&matrix);
    angle    = 0;
    point[0] = SELF(Actor)->pos.x.fixed + (((s16)SELF(Actor)->screen_x * rcos(0)) >> 4);
    point[1] = SELF(Actor)->pos.y.fixed + (((s16)SELF(Actor)->screen_x * rsin(0)) >> 4);
    point[2] = SELF(Actor)->pos.z.fixed;
    Camera_ProjectPoint(point, &inner);
    point[2] = SELF(Actor)->pos.z.fixed + TO_COORD(SELF(Actor)->screen_y);
    Camera_ProjectPoint(point, &outer);
    shade = ((g_FrameCount & 1) << 2) | 0x40;
    for (i = 0; i < AREA_RING_POINTS; i++) {
        last_inner = inner;
        last_outer = outer;
        angle += AREA_RING_ANGLE_STEP;
        point[0] = SELF(Actor)->pos.x.fixed + (((s16)SELF(Actor)->screen_x * rcos((u16)angle)) >> 4);
        point[1] = SELF(Actor)->pos.y.fixed + (((s16)SELF(Actor)->screen_x * rsin((u16)angle)) >> 4);
        point[2] = SELF(Actor)->pos.z.fixed;
        Camera_ProjectPoint(point, &inner);
        point[2] = SELF(Actor)->pos.z.fixed + TO_COORD(SELF(Actor)->screen_y);
        Camera_ProjectPoint(point, &outer);

        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y),
                    NULL);
        Area_CellAddPrim(point[0], point[1], 0, sizeof(DR_MODE));
        prim = GFX_BeginPolyG4(1);
        setXY4(prim, last_inner.vx, last_inner.vy, last_outer.vx, last_outer.vy, inner.vx, inner.vy, outer.vx,
               outer.vy);
        level = shade_arg & BYTE_MASK;
        color = level * (shade & BYTE_MASK) >> 8;
        setRGB0(prim, color, color, color);
        setRGB1(prim, color, color, color);
        if ((u8)(i - 4) >= 8) {
            shade += 8;
        } else {
            shade -= 8;
        }
        level = shade_arg & BYTE_MASK;
        color = level * (shade & BYTE_MASK) >> 8;
        setRGB2(prim, color, color, color);
        setRGB3(prim, color, color, color);
        Area_CellAddPrim(point[0], point[1], 0, sizeof(POLY_G4));
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y),
                    NULL);
        Area_CellAddPrim(point[0], point[1], 0, sizeof(DR_MODE));
    }
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawSparkCell.inc.c"

#include "shared/Area_ClearWorkColumn.inc.c"

#include "shared/Area_AddSpark.inc.c"

#include "shared/Area_StepSparks.inc.c"

/* func_801F7D04 */
MATCH void Scene_UpdateGlausSunset(void) {
    s16 screen_x;
    u16 next_x;
    s32 red;
    s32 blue;

    switch (g_AreaSceneMode) {
        case 0:
            break;
        case 1:
            SELF(Actor)->screen_x = 0;
            Scene_DrawSunsetSky(64, 90, 255);
            break;
        case 2:
            screen_x = SELF(Actor)->screen_x;
            if (screen_x < 191) {
                next_x                = screen_x + 1;
                SELF(Actor)->screen_x = next_x;
            }
            red  = (s16)SELF(Actor)->screen_x;
            blue = 255 - red * 2;
            red += 64;
            CLAMP_MIN(blue, 0);
            Scene_DrawSunsetSky(red, 90, blue);
            Scene_DrawSunsetGlow();
            break;
    }
}

/* func_801F7DCC */
MATCH static void Scene_DrawSunsetSky(s32 red, s32 green, s32 blue) {
    POLY_G4* prim;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BACKDROP, tpage);
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    setXY4(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT() - 1, 0, HOOK_VIEWPORT_LEFT(), SCREEN_HEIGHT - 1,
           HOOK_VIEWPORT_RIGHT() - 1, SCREEN_HEIGHT - 1);
    setRGB0(prim, prim->r1 = red, prim->g1 = green, prim->b1 = blue);
    setRGB2(prim, prim->r3 = 0, prim->g3 = 0, prim->b3 = 0);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G4));
}

/* func_801F7EDC */
MATCH static void Scene_DrawSunsetGlow(void) {
    POLY_F4* prim;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT, tpage);
    prim = GFX_CURSOR(POLY_F4);
    SetPolyF4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXYWH(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_WIDTH(), SCREEN_HEIGHT);
    setRGB0(prim, (s16)SELF(Actor)->screen_x / 8, 0, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_F4));
}

/* func_801F7FC4 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RunFrame.inc.c"

/* func_801F8000 */
MATCH void Scene_EnterCedarWoods(void) {
    Scene_RunScenario(0);
    Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_BEFORE_NUE, TO_COORD(87), TO_COORD(4), FACING_LEFT);
    *g_Scenario1Flags    = 0;
    g_ScriptVarsReq.word = 0;
    g_ScenarioMode       = 1;
}

/* func_801F8050 */
MATCH static void Scene_EnterCedarRegion(void) {
    s32  phase;
    u32* scene_flags;
    u8*  flags_byte;

    if (g_GameAreaId == AREA_ID_MCNEIL) {
        phase = g_ScriptVars[2];
        if (phase != 1) {
            if (phase < 2 && phase == 0) {
                if (!SYS_TestFlag(g_SceneFlags, 0x3A)) {
                    SND_BGMRequest(0);
                    while (!EMI_IsReady()) {
                        SYS_ThreadWait(1);
                    }
                    SCRIPT_VARS_CLEAR_ALL();
                    g_AreaDrawFlags          = 0;
                    g_ScenarioState.sub_step = 0;
                    g_ScenarioState.step     = 0xD;
                }
            }
        } else {
            if (!SYS_TestFlag(g_SceneFlags, 0x3A)) {
                g_AreaCameraRefreshCount = 2;
                g_AreaCameraOffsetZ += 0xA00;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_CEDAR_WOODS_HOUSE) {
        switch (g_ScriptVars[2]) {
            case 0:
                if (!SYS_TestFlag(g_SceneFlags, 0x15)) {
                    g_ScriptVars[0]          = 0;
                    g_AreaDrawFlags          = 0;
                    g_ScenarioState.sub_step = 0;
                    g_ScenarioState.step     = 0xC;
                    g_GameFlags |= 7;
                }
                break;
            case 1:
                SND_BGMRequest(8);
                while (!EMI_IsReady()) {
                    SYS_ThreadWait(1);
                }
                break;
            case 2:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                g_GameFlags ^= 7;
                break;
            case 5:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
            case 4:
                g_ScenarioState.sub_step = 3;
                g_ScriptVars[0]          = 0;
                g_ScenarioState.step     = 0x10;
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_MCNEIL_BEFORE_NUE) {
        if (!SYS_TestFlag(g_SceneFlags, 0x19)) {
            Game_SetScriptActive();
            g_ScriptVars[0]          = 0;
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0xB;
        }
    }
    if (g_GameAreaId == AREA_ID_CEDAR_WOODS_BUNYAN_BEFORE_NUE) {
        switch (g_ScriptVars[2]) {
            case 0:
            case 1:
                break;
            case 2:
                if (!SYS_TestFlag(g_SceneFlags, 6)) {
                    g_ScenarioState.sub_step = 0;
                    g_ScenarioState.step     = 6;
                    g_GameFlags |= 6;
                }
                break;
            case 3:
                if (!SYS_TestFlag(g_SceneFlags, 5)) {
                    SND_SeqStop(0, 0);
                    g_ScenarioState.sub_step = 0xA;
                    g_ScenarioState.step     = 6;
                }
                break;
            case 4:
                SCRIPT_VARS_CLEAR_ALL();
                g_ScenarioState.timer = 0;
                SND_SeqStop(0, 0);
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_CEDAR_WOODS_BEFORE_NUE) {
        if (!SYS_TestFlag(g_SceneFlags, 0)) {
            if (g_ScriptVars[2] == 0) {
                g_AreaDrawFlags = 0;
                Game_SetScriptActive();
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 1;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_CEDAR_WOODS_HOUSE_BEFORE_NUE) {
        switch (g_ScriptVars[2]) {
            case 0:
                if (!SYS_TestFlag(g_SceneFlags, 1)) {
                    g_AreaDrawFlags      = AREA_DRAW_ALL_FLAGS;
                    g_ScenarioState.step = 2;
                }
                break;
            case 3:
            case 4:
                g_ScenarioState.step = 7;
                g_GameFlags |= 2;
                break;
            case 7:
                if (!SYS_TestFlag(g_SceneFlags, 1)) {
                    g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
                    if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags = ACTOR_FLAG_IN_USE;
                        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type         = 0x12;
                    }
                    g_ScenarioState.step = 2;
                }
                break;
            case 8:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_FARM) {
        {
            u8* script_phase = &g_ScriptVars[2];

            if (*script_phase == 1) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            }
            if (SYS_TestFlag(g_SceneFlags, 0x3C) && !SYS_TestFlag(g_SceneFlags, 0x3E) && g_GameCellType == 1) {
                g_AreaDrawFlags = 0;
                Game_SetScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScriptVars[1]          = 0;
                *script_phase            = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0xE;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_FARM_BEFORE_NUE) {
        {
            u8* script_phase = &g_ScriptVars[2];

            if (*script_phase == 0) {
                if (!SYS_TestFlag(g_SceneFlags, 0x1B)) {
                    g_ScriptVars[0] = 0;
                    g_ScriptVars[1] = 0;
                    *script_phase   = 0;
                    g_ScriptVars[3] = 0;
                    SCENARIO_RETURN_TO_START();
                } else if (!SYS_TestFlag(g_SceneFlags, 0x1C)) {
                    scene_flags     = g_SceneFlags;
                    g_ScriptVars[0] = 0;
                    g_ScriptVars[1] = 0;
                    *script_phase   = 0;
                    g_ScriptVars[3] = 0;
                    SYS_SetFlag(scene_flags, 0x1C);
                    Scene_RunScenario(1);
                    g_AreaCameraRefreshCount = 2;
                    g_AreaCameraOffsetZ += 0xB80;
                }
            }
        }
    }
    if (g_GameAreaId == AREA_ID_MCNEIL_MANOR_AREA_BEFORE_NUE) {
        SCRIPT_VARS_CLEAR_ALL();
        SCENARIO_RETURN_TO_START();
    }
    if (g_GameAreaId == AREA_ID_NUE_CAVE) {
        if (!SYS_TestFlag(g_SceneFlags, 0xB)) {
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 9;
            SYS_SetFlag(g_SceneFlags, 0xB);
        } else if (!SYS_TestFlag(g_SceneFlags, 0xC)) {
            g_ScenarioState.sub_step = 3;
            g_ScenarioState.step     = 9;
        } else if (!SYS_TestFlag(g_SceneFlags, 0xD)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 8;
            g_ScenarioState.step     = 9;
            SYS_SetFlag(g_SceneFlags, 0xD);
        } else if (!SYS_TestFlag(g_SceneFlags, 0xF)) {
            g_ScenarioState.sub_step = 9;
            g_ScenarioState.step     = 9;
        } else if (!SYS_TestFlag(g_SceneFlags, 0x10)) {
            g_ScenarioState.sub_step = 0x11;
            g_ScenarioState.step     = 9;
        }
    }
    if (g_GameAreaId == AREA_ID_MOUNT_GLAUS) {
        switch (g_ScriptVars[2]) {
            case 0:
                if (!SYS_TestFlag(g_SceneFlags, 9)) {
                    SCRIPT_VARS_CLEAR_ALL();
                    g_ScenarioState.sub_step = 0;
                    g_ScenarioState.step     = 8;
                }
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 0xA)) {
                    SND_SeqStop(0, 0);
                    g_ScenarioState.sub_step = 0x13;
                    g_ScenarioState.step     = 8;
                }
                break;
            case 2:
                if (!SYS_TestFlag(g_SceneFlags, 0xA)) {
                    g_ScenarioState.sub_step = 0x37;
                    g_ScenarioState.step     = 8;
                }
                break;
            case 3:
                g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
                if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type         = 0x11;
                    Scene_RunScenario(2);
                }
                break;
            case 4:
                if (!SYS_TestFlag(g_SceneFlags, 0x39)) {
                    flags_byte = &g_ScenarioState.flags_01;
                    *flags_byte &= 0xFE;
                    Area_BundleRunOpcodes();
                    Area_CellSetPalette(0x49, 0xC);
                    g_AreaDrawFlags = 0;
                    SYS_SetFlag(g_SceneFlags, 0x39);
                    SYS_SetFlag(g_SceneFlags, 0x3F);
                }
                break;
            case 5:
                g_ScriptVars[0] = 0;
                break;
            case 7:
                g_ScenarioState.sub_step = 0x37;
                g_ScenarioState.step     = 8;
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_YRAAL_WORLD_MAP_BEFORE_NUE || g_GameAreaId == AREA_ID_YRAAL_WORLD_MAP) {
        SCRIPT_VARS_CLEAR_ALL();
        g_ScenarioState.step     = 0;
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.timer    = 0;
    }
    g_ScenarioState.mode = 2;
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F8AA0 */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801F8ADC */
MATCH void Scene_ModeIdle(void) {
}

/* func_801F8AE4 */
MATCH void Scene_RunWoodsArrival(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScriptVars[0] == 1) {
                g_ScriptVars[1]          = 1;
                g_ScriptVars[2]          = 1;
                g_ScenarioState.sub_step = 1;
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_BEFORE_NUE, 0x470000, 0x1D0000, FACING_RIGHT);
            }
            break;
        case 1:
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] == 0x1E) {
                SYS_SetFlag(g_SceneFlags, 0);
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                SCENARIO_RETURN_TO_START();
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_BEFORE_NUE, 0x2B0000, 0x200000, FACING_RIGHT);
            }
            break;
    }
}

/* func_801F8C0C */
MATCH void Scene_RunWakingCabin(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScriptVars[0] == 2) {
                g_ScriptVars[1]          = 1;
                g_ScenarioState.sub_step = 1;
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_BEFORE_NUE, TO_COORD(0x52), TO_COORD(0x23),
                                       FACING_RIGHT);
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 4) {
                g_ScriptVars[1]          = 2;
                g_ScenarioState.sub_step = 2;
                SND_SeqStop(0, 0);
                SND_BGMPlay(0xE, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_GameFlags |= 0x80;
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_BEFORE_NUE, TO_COORD(0x4F), TO_COORD(5), FACING_RIGHT);
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 0xA) {
                g_ScriptVars[1]          = 3;
                g_ScriptVars[2]          = 7;
                g_ScenarioState.sub_step = 3;
                SND_SeqStop(0, 1);
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_BEFORE_NUE, TO_COORD(0x60), TO_COORD(0x12),
                                       FACING_RIGHT);
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 1) {
                UI_ModeSet(UI_MODE_LONG_WHITE_OUT);
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (WINDOW_EFFECT_IDLE()) {
                UI_ModeSet(UI_MODE_LONG_WHITE_IN);
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags = 0;
                g_ScenarioState.sub_step                                  = 8;
            }
            break;
        case 8:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScriptVars[0]          = 2;
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (g_ScriptVars[0] == 3) {
                g_ScriptVars[1]          = 4;
                g_ScriptVars[2]          = 0;
                g_ScenarioState.sub_step = 0xA;
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_BEFORE_NUE, TO_COORD(0x5F), TO_COORD(0x31),
                                       FACING_RIGHT);
            }
            break;
        case 10:
            if (g_ScriptVars[0] == 1) {
                g_ScriptVars[1]          = 5;
                g_ScenarioState.sub_step = 0xB;
                g_GameFlags ^= 0x80;
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_BEFORE_NUE, TO_COORD(0x4F), TO_COORD(5),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            }
            break;
        case 11:
            if (g_ScriptVars[0] == 1 && g_AreaCameraMoving == 0) {
                SYS_SetFlag(g_SceneFlags, 1);
                Game_ClearScriptActive();
                g_GameFlags |= 0x60;
                SCRIPT_VARS_CLEAR_ALL();
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* func_801F8F34 */
MATCH void Scene_RunYraallAmbush(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            Area_ScrollStartRoute(0);
            Scene_SetupParty(0);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            g_AreaCameraRefreshCount = 2;
            g_AreaCameraOffsetZ += 0x20;
            if (++g_ScriptVars[3] < 0x50) {
                break;
            }
            g_AreaCameraOffsetZ      = 0xA00;
            g_AreaCameraRefreshCount = 2;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] != 0x1F) {
                break;
            }
            g_AreaCameraRefreshCount = 2;
            g_AreaCameraOffsetZ -= 0x20;
            if (++g_ScriptVars[3] < 0x50) {
                break;
            }
            g_AreaCameraOffsetZ      = 0;
            g_AreaCameraRefreshCount = 2;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (g_ScriptVars[0] != 0x28) {
                break;
            }
            UI_CursorDraw(210, 60, 0);
            if (g_PadStates[0].pressed == 0) {
                break;
            }
            g_ScriptVars[0]          = 0x29;
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (g_ScriptVars[0] != 0x2A) {
                break;
            }
            if (g_AreaCameraMoving != 0) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 2);
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            break;
        case 10:
            Scene_SetupParty(1);
            Area_ScrollStartRoute(5);
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            g_AreaScrollTargetX      = 0x210000;
            g_AreaCameraSpeed        = 0x20;
            g_ScenarioState.sub_step = 0xC;
            g_AreaScrollTargetY      = g_Game.members[0].pos.y.fixed;
            break;
        case 12:
            if (g_AreaCameraMoving != 0) {
                break;
            }
            g_ScriptVars[0]          = 2;
            g_ScenarioState.sub_step = 0xD;
            break;
        case 13:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            g_AreaScrollTargetX         = 0x160000;
            g_AreaCameraSpeed           = 0x20;
            g_AreaScrollTargetY         = g_Game.members[0].pos.y.fixed;
            g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
            if (g_ScratchPad.cells.bytes[0] == GAME_NONE) {
                break;
            }
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x1CE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x26E;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x14;
            g_ScenarioState.sub_step                                    = 0xE;
            break;
        case 14:
            if (g_AreaCameraMoving != 0) {
                break;
            }
            g_ScriptVars[0]          = 4;
            g_ScenarioState.sub_step = 0x11;
            break;
        case 17:
            if (g_ScriptVars[0] != 0xA) {
                break;
            }
            SND_BGMPlay(0x14, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 0x12;
            break;
        case 18:
            if (g_ScriptVars[0] != 0xB) {
                break;
            }
            g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
            if (g_ScratchPad.cells.bytes[0] == GAME_NONE) {
                break;
            }
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x14;
            g_ScenarioState.sub_step                                    = 0x13;
            break;
        case 19:
            if (g_ScriptVars[0] != 0x10) {
                break;
            }
            g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
            if (g_ScratchPad.cells.bytes[0] == GAME_NONE) {
                break;
            }
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x35A;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x14;
            g_ScenarioState.sub_step                                    = 0x14;
            break;
        case 20:
            if (g_ScriptVars[0] != 0x18) {
                break;
            }
            SND_SeqStop(0, 1);
            SND_BGMPlay(0x13, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
            if (g_ScratchPad.cells.bytes[0] == GAME_NONE) {
                break;
            }
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x14;
            g_ScenarioState.sub_step                                    = 0x15;
            g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
            break;
        case 21:
            if (g_SpawnedActors[g_ScriptVars[3]].header.flags != 0) {
                break;
            }
            g_ScriptVars[3]          = 0;
            g_ScriptVars[0]          = 0x19;
            g_ScenarioState.sub_step = 0x16;
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            break;
        case 22:
            if (g_ScriptVars[0] != 0x22) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 3);
            g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            Game_ClearScriptActive();
            SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
            SCENARIO_RETURN_TO_START();
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F986C */
MATCH void Scene_ModeIdleSlot4(void) {
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6D08[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* D_801FE29C */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_EnterCedarWoods, Scene_EnterCedarRegion,
                                                            Scene_ModeRun};
