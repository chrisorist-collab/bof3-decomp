/* scena17: one source file; the bytes show no boundary inside this image. */
#define FAKE_DECL_AREA_SCROLL_TARGET_VOLATILE
#include "scena17_00.h"
#include "hooks/viewport.h"
#include "shared/etc.h"

static void Scene_EndingDrawTopBar(void);
static void Scene_EndingDrawSnapshot(s32 semi, s32 color);
static bool Scene_UpdateEndingRoll(void);
/* func_801F8B10 */
static void Scene_EndingDrawIris(s32 scale, s32 shade);
/* func_801F8FAC */
static void Scene_EndingDrawEmblem(s32 x, s32 y, s32 color, u8 semi_trans);
static void Scene_RunSaveMenu(void);

/* func_801F7714 */
MATCH void Scene_RunFrame(void) {
    SYS_DISPATCH_BYTE(g_SceneEndingStartHandlers, SCENARIO_MODE);
}

/* func_801F7750 */
MATCH void Scene_EnterSaveArea(void) {
    GFX_PaletteReset();
    g_GfxPalettePending = 1;
    g_AreaDrawFlags     = AREA_DRAW_ALL_FLAGS;
    Game_RequestAreaChange(AREA_ID_END_GAME_SAVE, TO_COORD(182), TO_COORD(18) + COORD_HALF, FACING_LEFT);
    g_ScriptVarsReq.word = 0;
    g_ScenarioMode       = 1;
}

/* func_801F77B4 */
MATCH void Scene_EndingSaveSnapshot(void) {
    RECT rect;

    if (g_GameArea.area_id == AREA_ID_END_GAME_SAVE) {
        Game_SetScriptActive();
        Party_BattlersHide();
        g_AreaCameraAngle.vx = -0x2E4;
        g_AreaCameraAngle.vz = 0x12C;
        Area_ScrollAdvance(0x300);
        Camera_Update();
        Area_QueueActors();
        Area_SceneDraw();
        setRECT(&rect, 0, g_GfxBufferIndex * SCREEN_HEIGHT, SCREEN_WIDTH, SCREEN_HEIGHT);
        SetDrawMove(GFX_CURSOR(DR_MOVE), &rect, 0x2C0, 0);
        GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(DR_MOVE));
    }
    g_AreaDrawFlags = 0;
    SND_SetBankLayout(2);
    g_ScenarioState.mode              = 2;
    g_ScenarioState.staged_actor_slot = 1;
}

/* func_801F789C */
MATCH void Scene_EndingRunStage(void) {
    SYS_DISPATCH_BYTE(g_SceneEndingStageHandlers, g_ScenarioStagedActorSlot);
}

/* func_801F78D8 */
MATCH void Scene_EndingStageIdle(void) {
}

/* func_801F78E0 */
MATCH void Scene_EndingRunFlyover(void) {
    SYS_DISPATCH_BYTE(g_EndingFlyoverSteps, (s8)g_ScenarioState.step);
    Scene_EndingDrawTopBar();
}

/* func_801F7924 */
MATCH void Scene_EndingBeginFlyover(void) {
    s8* step;

    if (WINDOW_EFFECT_IDLE()) {
        g_AreaScrollTargetX = TO_COORD(176);
        g_AreaScrollTargetY = TO_COORD(19) + COORD_HALF;
        Area_InitMapRenderer();
        g_AreaSceneMode = 4;
        SND_BGMRequest(0x96);
        UI_ModeSet(UI_MODE_FADE_IN);
        Scene_EndingDrawSnapshot(0, 0x80);
        step = &g_ScenarioState.step;
        *step += 1;
    }
}

/* func_801F79AC */
MATCH void Scene_EndingWaitBGM(void) {
    if ((WINDOW_EFFECT_IDLE()) && (EMI_IsReady() != 0)) {
        g_ScenarioState.sub_step = 0x5A;
        g_ScenarioState.step += 1;
    }
    Scene_EndingDrawSnapshot(0, 0x80);
}

/* func_801F7A08 */
MATCH void Scene_EndingWaitThenPlayBGM(void) {
    u8* timer;

    timer = &g_ScenarioState.sub_step;
    *timer -= 1;
    if (*timer == 0) {
        SND_BGMPlay(0x96, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
        *timer = 30;
        g_ScenarioState.step += 1;
    }
    Scene_EndingDrawSnapshot(0, 0x80);
}

/* func_801F7A84 */
MATCH void Scene_EndingStartPan(void) {
    u8* timer;
    u8  count;

    timer  = &g_ScenarioState.sub_step;
    count  = *timer - 1;
    *timer = count;
    if (count == 0) {
        g_AreaScrollTargetX  = TO_COORD(148);
        g_AreaCameraSpeed    = 0x20;
        *timer               = 128;
        g_AreaCameraAngle.vx = -0x16A;
        g_AreaCameraAngle.vz = 512;
        g_AreaDrawFlags      = AREA_DRAW_ALL_FLAGS;
        g_ScenarioState.step = g_ScenarioState.step + 1;
    }
    Scene_EndingDrawSnapshot(0, 0x80);
}

/* func_801F7B20 */
MATCH void Scene_EndingFadeSnapshot(void) {
    u8* timer;

    timer = &g_ScenarioState.sub_step;
    *timer -= 1;
    Scene_EndingDrawSnapshot(1, *timer);
    if (*timer == 0) {
        g_ScenarioState.step += 1;
    }
}

/* func_801F7B88 */
MATCH void Scene_EndingPanApproach(void) {
    s8* step;

    if (!g_AreaCameraMoving) {
        step                = &g_ScenarioState.step;
        g_AreaScrollTargetX = TO_COORD(140);
        *step += 1;
    }
}

/* func_801F7BC0 */
MATCH void Scene_EndingTiltCamera(void) {
    s8* step;

    g_AreaCameraAngle.vx -= 5;
    if (g_AreaCameraMoving == 0) {
        step                = &g_ScenarioState.step;
        g_AreaScrollTargetX = TO_COORD(84);
        g_ScriptVars[3]     = 0xA;
        *step += 1;
    }
}

/* func_801F7C14 */
MATCH void Scene_EndingPanDunes(void) {
    s8* step;

    if (g_AreaCameraMoving == 0 && g_ScriptVars[3] == 0x14) {
        step                = &g_ScenarioState.step;
        g_AreaCameraSpeed   = 0x10;
        g_AreaScrollTargetX = TO_COORD(60);
        *step += 1;
    }
}

/* func_801F7C6C */
MATCH void Scene_EndingDropCamera(void) {
    s8* step;

    if (g_AreaCameraMoving == 0) {
        Area_ScrollAdvance(Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY));
        step                = &g_ScenarioState.step;
        g_AreaScrollTargetX = TO_COORD(46);
        *step += 1;
    } else if (g_FrameCount & 0x1) {
        g_AreaCameraHeight -= 1;
    }
}

/* The script counter is read and written through one materialized address (a0), so the increment store lands in the jump's delay slot; a direct g_ScenarioState.step += 1 reloads the address per access. */
/* func_801F7D08 */
MATCH void Scene_EndingRiseCamera(void) {
    s32 height;
    s8* step;

    if (g_AreaCameraMoving == 0) {
        Area_ScrollAdvance(Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY));
        g_AreaScrollTargetX = TO_COORD(38);
        g_AreaCameraHeightDelta =
            ((Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY) - g_AreaCameraHeight) / 128);
        step            = &g_ScenarioState.step;
        g_AreaSceneMode = 1;
        *step           = *step + 1;
        return;
    }
    height             = g_AreaCameraHeight;
    g_AreaCameraHeight = height + 2;
    if (!(g_FrameCount & 0x3)) {
        g_AreaCameraHeight = height + 3;
    }
}

/* func_801F7DF4 */
MATCH void Scene_EndingZoomDesert(void) {
    s8* state;

    if (g_AreaCameraMoving == 0) {
        Area_ScrollAdvance(Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY));
        state                   = &g_ScenarioState.step;
        g_AreaCameraSpeed       = 0x10;
        g_AreaScrollTargetX     = TO_COORD(25);
        g_AreaCameraHeightDelta = 0;
        (*state)++;
    } else {
        g_AreaCameraAngle.vx--;
        g_AreaCameraOffsetZ -= 6;
    }
}

/* func_801F7E9C */
MATCH void Scene_EndingClimbOverlook(void) {
    s8* step;

    if (g_AreaCameraMoving == 0) {
        step            = &g_ScenarioState.step;
        g_AreaSceneMode = 2;
        *step           = *step + 1;
    } else {
        g_AreaCameraHeight += 2;
        if ((u32)g_AreaCameraHeight >= 0x541) {
            g_AreaCameraHeight = 0x540;
        }
    }
}

/* func_801F7F04 */
MATCH void Scene_EndingWaitWalk(void) {
    s8* step;

    if (g_ScriptVars[3] == 0x64) {
        step            = &g_ScenarioState.step;
        g_AreaSceneMode = 3;
        *step += 1;
    }
}

/* func_801F7F3C */
MATCH void Scene_EndingRiseSky(void) {
    s32 height;

    height             = g_AreaCameraHeight + 0x10;
    g_AreaCameraHeight = height;
    if (height >= 3265U) {
        g_ScenarioState.sub_step = 0xF;
        g_ScenarioState.step += 1;
    }
    g_AreaCameraRefreshCount = 2;
}

/* func_801F7F94 */
MATCH void Scene_EndingFadeSky(void) {
    u8* timer;
    u8  count;

    timer  = &g_ScenarioState.sub_step;
    count  = *timer - 1;
    *timer = count;
    if (count == 0) {
        UI_ModeSet(UI_MODE_LONG_FADE_OUT);
        g_ScenarioState.step = g_ScenarioState.step + 1;
    }
}

/* func_801F7FF0 */
MATCH void Scene_EndingEndFlyover(void) {
    u8* bgm;
    s8* stage;

    if (WINDOW_EFFECT_IDLE()) {
        bgm = &g_SaveData.snd_bgm_id;
        SND_SeqStop(g_BGMTracks[*bgm].sep_slot, g_BGMTracks[*bgm].sequence);
        stage                = &g_ScenarioStagedActorSlot;
        *bgm                 = 0xFF;
        g_AreaDrawFlags      = 0;
        g_AreaSceneMode      = 6;
        g_ScenarioState.step = 0;
        *stage               = *stage + 1;
    }
}

/* func_801F8088 */
MATCH void Scene_EndingRunCredits(void) {
    SYS_DISPATCH_BYTE(g_EndingCreditsSteps, (s8)g_ScenarioState.step);
    Scene_EndingDrawTopBar();
}

/* func_801F80CC */
MATCH void Scene_StartEndingXA(void) {
    s8* step;

    SND_XAStartStream(8, 1);
    step               = &g_ScenarioState.step;
    g_EndingRollLine   = 0;
    g_EndingRollScroll = 0;
    *step += 1;
}

/* func_801F8110 */
MATCH void Scene_WaitEndingXA(void) {
    u8  ready;
    s8* step;

    ready = Scene_UpdateEndingRoll();
    if ((u8)SND_XAIsIdle() && ready) {
        UI_ModeSet(UI_MODE_LONG_FADE_OUT);
        step  = &g_ScenarioState.step;
        *step = *step + 1;
    }
}

/* func_801F8170 */
MATCH void Scene_EndingRollRun(void) {
    s8* stage;

    if (WINDOW_EFFECT_IDLE()) {
        stage                = &g_ScenarioStagedActorSlot;
        g_ScenarioState.step = 0;
        *stage               = *stage + 1;
    } else {
        Scene_UpdateEndingRoll();
    }
}

/* func_801F81BC */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801F81F8 */
MATCH void Scene_EpilogueBegin(void) {
    /* FAKE: the two words size the frame like retail. */
    s32 unused[SCENA17_FRAME_PAD_WORDS];
    s8* step;

    g_AreaScrollTargetX = TO_COORD(37) + COORD_HALF;
    g_AreaScrollTargetY = TO_COORD(27);
    Area_InitMapRenderer();
    UI_ModeSet(UI_MODE_FADE_IN);
    SYS_ThreadWait(1);
    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
    SND_BGMPlay(0xA0, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
    step = &g_ScenarioState.step;
    *step += 1;
}

/* func_801F8274 */
MATCH void Scene_EpilogueWaitFade(void) {
    if (WINDOW_EFFECT_IDLE()) {
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step += 1;
    }
    Scene_EndingDrawIris(0, 0xFF);
}

/* func_801F82C0 */
MATCH void Scene_EpilogueOpenIris(void) {
    u8* timer;
    u8  value;

    timer  = &g_ScenarioState.sub_step;
    value  = *timer + 1;
    *timer = value;
    if (value == 50) {
        *timer = 150;
        g_ScenarioState.step += 1;
        Scene_EndingDrawIris(0x1F4, 0xFF);
    } else {
        Scene_EndingDrawIris(value * 10, 0xFF);
    }
}

/* func_801F833C */
MATCH void Scene_EpilogueHoldSprout(void) {
    u8* timer;

    timer = &g_ScenarioState.sub_step;
    *timer -= 1;
    if (*timer == 0) {
        g_ScriptVars[3] = 0x6E;
        g_ScenarioState.step += 1;
        *timer = 70;
    }
    Scene_EndingDrawIris(0x1F4, 0xFF);
}

/* func_801F83A8 */
MATCH void Scene_EpilogueWaitSprout(void) {
    u8* timer;
    u8  count;

    timer  = &g_ScenarioState.sub_step;
    count  = *timer - 1;
    *timer = count;
    if (count == 0) {
        g_ScenarioState.step = g_ScenarioState.step + 1;
    }
    Scene_EndingDrawIris(0x1F4, 0xFF);
}

/* func_801F8404 */
MATCH void Scene_EpilogueExpandIris(void) {
    u8* timer;
    u8  value;

    timer  = &g_ScenarioState.sub_step;
    value  = *timer + 2;
    *timer = value;
    if (value >= 0x46) {
        *timer = 0;
        g_ScenarioState.step += 1;
        Scene_EndingDrawIris(0x4B0, 0xFF);
    } else {
        Scene_EndingDrawIris(value * 10 + 0x1F4, 0xFF);
    }
}

/* func_801F8480 */
MATCH void Scene_EpilogueFadeIris(void) {
    u8* timer;
    u32 value;

    timer  = &g_ScenarioState.sub_step;
    value  = *timer + 2;
    *timer = value;
    if ((u8)value >= 127) {
        *timer = 0;
        g_ScenarioState.step += 1;
        Scene_EndingDrawIris(0x4B0, 0x80);
    } else {
        Scene_EndingDrawIris(0x4B0, (u8)~value);
    }
}

/* func_801F84F4 */
MATCH void Scene_EpilogueFadeEmblem(void) {
    u8* timer;
    u8  value;

    timer  = &g_ScenarioState.sub_step;
    value  = *timer + 1;
    *timer = value;
    if (value >= 128) {
        g_ScriptVars[3]      = 0x3C;
        *timer               = 30;
        g_EndingInputPressed = 0;
        g_ScenarioState.step += 1;
        EMI_ArchiveLoad(EMI_SLOT_ENDKANJI);
        Scene_EndingDrawEmblem(0xE0, 0xBE, 0x80, 1);
    } else {
        Scene_EndingDrawEmblem(0xE0, 0xBE, value, 1);
    }
    Scene_EndingDrawIris(0x4B0, 0x80);
}

/* func_801F8594 */
MATCH void Scene_EpilogueHoldEmblem(void) {
    u8* timer;
    u8* count;

    if (g_PadStates[0].pressed & PADRdown) {
        g_EndingInputPressed = 1;
    }
    if (EMI_IsReady() != 0) {
        timer = &g_ScenarioState.sub_step;
        *timer -= 1;
        if (*timer == 0) {
            count = &g_ScriptVars[3];
            *count -= 1;
            if (*count == 0) {
                g_ScenarioState.step += 1;
            } else {
                *timer = 30;
            }
        }
    }
    Scene_EndingDrawIris(0x4B0, 0x80);
    Scene_EndingDrawEmblem(0xE0, 0xBE, 0x80, 1);
}

/* func_801F8664 */
MATCH void Scene_EpilogueWaitExit(void) {
    s8* state;

    if ((g_PadStates[0].pressed & PADRdown) || g_EndingInputPressed != 0) {
        SND_StartDecrescendo(g_BGMTracks[g_SaveData.snd_bgm_id].sep_slot, g_BGMTracks[g_SaveData.snd_bgm_id].sequence,
                             BGM_CUE_LEVEL_DEFAULT, 16);
        UI_ModeSet(UI_MODE_LONG_FADE_OUT);
        state = &g_ScenarioState.step;
        (*state)++;
    }
    Scene_EndingDrawIris(0x4B0, 0x80);
    Scene_EndingDrawEmblem(0xE0, 0xBE, 0x80, 1);
}

/* func_801F8710 */
MATCH void Scene_EndingStopBGM(void) {
    s8* state;
    u8* bgm;

    if (WINDOW_EFFECT_IDLE()) {
        bgm = &g_SaveData.snd_bgm_id;
        SND_SeqStop(g_BGMTracks[*bgm].sep_slot, g_BGMTracks[*bgm].sequence);
        *bgm = GAME_NONE;
        SND_SetBankLayout(0);
        g_AreaDrawFlags = 0;
        MESSAGE_START_WAIT(MSG_SCENA17_001);
        state = &g_ScenarioState.step;
        (*state)++;
    }
    Scene_EndingDrawIris(0x4B0, 0x80);
    Scene_EndingDrawEmblem(0xE0, 0xBE, 0x80, 1);
}

/* func_801F87D0 */
MATCH void Scene_EndingStartFrontend(void) {
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        if (g_ScenarioState.sub_step == 0) {
            g_ScenarioState.step += 1;
            return;
        }
        SND_Exit();
        SYS_ThreadReplace(SYS_StartFrontend);
    }
}

/* func_801F8844 */
MATCH void Scene_EndingOpenSaveMenu(void) {
    g_ScenarioStagedActorSlot = 0;
    g_ScenarioState.step      = 0;
    SYS_ThreadReplace(Scene_RunSaveMenu);
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

/* func_801F88BC */
MATCH s32 Scene_CheckNever(void) {
    return 0;
}

/* func_801F88C4 */
MATCH s8 Scene_Scenario17TestArriveTrigger(s32 x, s32 y) {
    return 0;
}

/* Scene_EndingDrawSnapshot */
/* func_801F88CC */
MATCH static void Scene_EndingDrawSnapshot(s32 semi, s32 color) {
    SPRT* sprite;
    TILE* tile;
    s32   tpage;
    s32   shade;

    if ((u8)semi != 0) {
        tpage = getTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_SUB, 704, 0);
        GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, tpage);
        tile = GFX_CURSOR(TILE);
        setTile(tile);
        PSX_SET_SEMI_TRANSPARENT(tile);
        shade = color * 2;
        setRGB0(tile, shade, shade, shade);
        tile->w = HOOK_VIEWPORT_WIDTH();
        setXY0(tile, HOOK_VIEWPORT_LEFT(), 0);
        tile->h = SCREEN_HEIGHT;
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(TILE));
    }
    tpage = getTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_ADD, 704, 0);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, tpage);
    sprite = GFX_CURSOR(SPRT);
    setSprt(sprite);
    SetSemiTrans(sprite, (u8)semi);
    sprite->w = 0x100;
    setXY0(sprite, 0, 0);
    sprite->h = 0xF0;
    setUV0(sprite, 0, 0);
    setRGB0(sprite, color, color, color);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(SPRT));
    tpage = getTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, tpage);
    sprite = GFX_CURSOR(SPRT);
    setSprt(sprite);
    SetSemiTrans(sprite, (u8)semi);
    setXY0(sprite, 0x100, 0);
    setWH(sprite, 0x40, 0xF0);
    setUV0(sprite, 0, 0);
    setRGB0(sprite, color, color, color);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(SPRT));
}

/* func_801F8B10 */
MATCH static void Scene_EndingDrawIris(s32 scale, s32 shade) {
    SVECTOR  rot;
    SVECTOR  axis;
    MATRIX   mtx;
    s32      flag;
    s32      p;
    s32      sxy;
    POLY_G3* tri;
    POLY_F4* quad;
    u16      radius;
    s32      i;
    s32      a;
    s32      b;
    u8       col;
    s32      mode;

    radius = scale;
    col    = shade;
    PushMatrix();
    setVector(&axis, 0, 0, 0);
    setVector(&rot, (g_AreaScrollTargetX >> 9) - AREA_CELL_ORIGIN,
              (g_AreaScrollTargetCoordY.fixed >> 9) - AREA_CELL_ORIGIN,
              -Area_HeightSample(g_AreaScrollTargetCoordX.fixed, g_AreaScrollTargetY) / 2);
    RotTransMatrix(&rot, mtx, &flag);
    RotMatrix(&axis, &mtx);
    MulMatrix2(&g_CameraMatrix, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    mode = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 0, 0);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, mode);
    for (i = 0; i < 32; i++) {
        a                         = i << 7;
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[0].vz = 0;
        setVector(&g_ScratchPadVectors[1], (s16)FIXED_MUL(radius, rcos(a)), (s16)FIXED_MUL(radius, rsin(a)), 0);
        b = (i + 1) << 7;
        setVector(&g_ScratchPadVectors[2], (s16)FIXED_MUL(radius, rcos(b)), (s16)FIXED_MUL(radius, rsin(b)), 0);
        tri = GFX_CURSOR(POLY_G3);
        setPolyG3(tri);
        PSX_SET_SEMI_TRANSPARENT(tri);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&tri->x0,
                      (s32*)&tri->x1, (s32*)&tri->x2, &p, &sxy);
        setRGB0(tri, 0, 0, 0);
        setRGB1(tri, col, col, col);
        setRGB2(tri, col, col, col);
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G3));
        setVector(&g_ScratchPadVectors[0], 0, 0, 0);
        setVector(&g_ScratchPadVectors[1], (s16)((u32)(rcos(a) * 25) >> 6), (s16)((u32)(rsin(a) * 25) >> 6), 0);
        setVector(&g_ScratchPadVectors[2], (s16)((u32)(rcos(b) * 25) >> 6), (s16)((u32)(rsin(b) * 25) >> 6), 0);
        quad = GFX_CURSOR(POLY_F4);
        setPolyF4(quad);
        PSX_SET_SEMI_TRANSPARENT(quad);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&quad->x0,
                      (s32*)&quad->x2, (s32*)&quad->x3, &p, &sxy);
        quad->x0 = tri->x1;
        quad->x1 = tri->x2;
        quad->y0 = tri->y1;
        quad->y1 = tri->y2;
        setRGB0(quad, col, col, col);
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_F4));
    }
    PopMatrix();
}

/* func_801F8EF0 */
MATCH static void Scene_EndingDrawTopBar(void) {
    TILE* prim;
    s16   width;
    s16   height;

    width  = HOOK_VIEWPORT_WIDTH();
    height = 30;
    prim   = GFX_CURSOR(TILE);
    setTile(prim);
    setRGB0(prim, 0, 0, 0);
    setXY0(prim, HOOK_VIEWPORT_LEFT(), 0);
    setWH(prim, width, height);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));

    prim = GFX_CURSOR(TILE);
    setTile(prim);
    setRGB0(prim, 0, 0, 0);
    setXY0(prim, HOOK_VIEWPORT_LEFT(), 0xD2);
    setWH(prim, width, height);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* func_801F8FAC */
MATCH static void Scene_EndingDrawEmblem(s32 x, s32 y, s32 color, u8 semi_trans) {
    s32   tpage;
    SPRT* sprite;

    if (g_AreaDrawFlags == 0) {
        return;
    }
    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 832, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, tpage);
    sprite = GFX_CURSOR(SPRT);
    setSprt(sprite);
    SetSemiTrans(sprite, semi_trans);
    setWH(sprite, 64, 32);
    setXY0(sprite, x, y);
    setUV0(sprite, 0, 0);
    sprite->clut = getClut(0, 493);
    setRGB0(sprite, color, color, color);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(SPRT));
}

/* func_801F90BC */
MATCH static void Scene_CreditsDrawGlyph(s16 x, s16 y, u8 clut, u8 uv) {
    SPRT_16* prim;

    prim = GFX_CURSOR(SPRT_16);
    SetSprt16(prim);
    PSX_SET_NEUTRAL_RGB(prim);
    setXY0(prim, x, y);
    prim->clut = getClut(clut * 16, 494);
    setUV0(prim, (uv & 0xF) << 4, uv & 0xF0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT_16));
}

/* func_801F9160 */
MATCH static void Scene_CreditsDrawLogo(s16 x, s16 y) {
    SPRT* prim;

    prim = GFX_CURSOR(SPRT);
    SetSprt(prim);
    PSX_SET_NEUTRAL_RGB(prim);
    prim->clut = getClut(80, 494);
    setXY0(prim, x, y);
    setUV0(prim, 0, 0x40);
    setWH(prim, 0x58, 0x12);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801F91F0 */
MATCH static void Scene_DrawEndingRollLine(s16 x, s16 y, u8* text) {
    u8  color;
    u8  glyph;
    s32 tpage;
    s32 index;
    s32 t;

    color = 0;
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, 256);
    GFX_ADD_DRAW_MODE(tpage);
    while (*text != 0) {
        switch (*text) {
            case '!':
                text++;
                color = *text - '0';
                break;
            case '#':
                text++;
                index = *text + 4;
                glyph = index;
                Scene_CreditsDrawGlyph(x, y, color, glyph);
                x += g_EndingGlyphWidth[glyph];
                break;
            case ' ':
                x += 12;
                break;
            case '@':
                Scene_CreditsDrawLogo(x, y);
                x += 0x58;
                break;
            default:
                t = *text - 0x41;
                if ((u8)t < 26) {
                    index = t;
                } else {
                    index = *text - 0x47;
                }
                glyph = index;
                Scene_CreditsDrawGlyph(x, y, color, glyph);
                x += g_EndingGlyphWidth[glyph];
                break;
        }
        text++;
    }
}

/* func_801F938C */
MATCH static bool Scene_UpdateEndingRoll(void) {
    s32 i;
    u8* text;

    for (i = 0; i < 16; i++) {
        text = g_EndingRollText[g_EndingRollLine + i];
        if (text != (u8*)-1 && text != NULL) {
            Scene_DrawEndingRollLine(16, i * 22 - g_EndingRollScroll, text);
        }
    }
    if (g_EndingRollText[g_EndingRollLine] != (u8*)-1) {
        g_EndingRollScroll += 1;
        if (g_EndingRollScroll == 22) {
            g_EndingRollScroll = 0;
            g_EndingRollLine += 1;
        }
        return 0;
    }
    return 1;
}

/* func_801F9490 */
MATCH static void Scene_RunSaveMenu(void) {
    g_GameEntrySubstate = 0;
    SYS_ClearCurrentThread();
    UI_PanelResetTasks();
    while (1) {
        SYS_DISPATCH_BYTE(g_SceneSaveMenuStepHandlers, g_GameEntrySubstate);
        SYS_ThreadWait(1);
    }
}

/* func_801F9504 */
MATCH void Scene_EnterSaveMenu(void) {
    s32  i;
    u16* substate;

    SYS_SetFlag(g_SaveData.scene_event_flags, 146);
    for (i = 9; i < 23; i++) {
        SYS_ClearFlag(g_Scenario2Flags + 0x68, i);
    }
    Char_RebuildPartyStats();
    g_GameArea.area_id = AREA_ID_DRAGNIER_SURFACE;
    Game_ClearScriptActive();
    g_Game.members[0].pos.x.fixed             = TO_COORD(15);
    g_Game.members[0].facing                  = FACING_RIGHT;
    g_SaveData.snd_bgm_id                     = 0x6F;
    g_ScenarioState.scenario_id               = SCENARIO_MYRIA_STATION;
    g_MenuFontParam                           = -2;
    g_Game.members[0].pos.y.fixed             = TO_COORD_HALF(33);
    g_ScenarioStagedActorSlot                 = 0;
    g_ScenarioState.step                      = 0;
    g_ScenarioState.sub_step                  = 0;
    g_MenuStep.step                           = 0;
    g_ShopScreenType                          = 1;
    g_ShopStockParam                          = 0;
    g_SysThreads[0].tail.game_entry.pad_29[3] = 1;
    EMI_ArchiveLoad(EMI_SLOT_SHOP);
    while (EMI_IsReady() == 0) {
        SYS_ThreadWait(1);
    }
    GFX_PaletteCopy(1);
    GFX_PaletteCopy(2);
    g_GfxPalettePending = 1;
    substate            = &g_GameEntrySubstate;
    *substate += 1;
}

/* func_801F9654 */
MATCH void Scene_UpdateSaveMenu(void) {
    UI_PanelUpdateTasks();
    Menu_DispatchScreen();
}

/* func_801F967C */
MATCH void Scene_ExitToTitle(void) {
    g_ScriptVars[0] = 0;
    g_ScriptVars[1] = 0;
    g_ScriptVars[2] = 0;
    g_ScriptVars[3] = 0;
    SND_Exit();
    SYS_ThreadReplace(SYS_StartFrontend);
}

/* func_801F96CC */
MATCH s8 Scene_Scenario17TestStepTrigger(s32 x, s32 y) {
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_SetPartyRyuYoungTeepoRei.inc.c"

/* func_801F9720 */
MATCH void Scene_DispatchIdle(void) {
}
