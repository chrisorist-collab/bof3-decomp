/* scena00: scene modes. */
#include "scena00_00.h"
#include "platform/seams.h"

static void Scene_TraceGreyLineDraw(void);
#include "menu/save_data.h"

static void Scene_TraceGreyLineDraw(void);

static void Scene_ExpandFourthRay(void);

static void Scene_InitHoistCable(void);
static void Scene_DrawHoistCable(void);
static void Scene_ChapterFadeStart(void);
static void Scene_ChapterFadeIn(void);
static void Scene_ChapterFadeHold(void);
static void Scene_ChapterFadeOut(void);
static void Scene_InitFuseLine(void);
static void Scene_ClearActor(void);
static void Scene_TraceLinesDraw(void);
static void Scene_InitCrystalBlades(void);
static void Scene_ExpandFirstRay(void);
static void Scene_ExpandSecondRay(void);
static void Scene_ExpandThirdRay(void);
static void Scene_ExpandFifthRay(void);
static void Scene_ExpandSixthRay(void);
static void Scene_ExpandSeventhRay(void);
static void Scene_ExpandEighthRay(void);
static void Scene_BladesSpin(void);
static void Scene_InitSteamPuff(void);
static void Scene_DriftSteamLeft(void);
static void Scene_RiseSteamPuff(void);
static void Scene_PlaceWorldSteam(void);
static void Scene_RiseWorldSteam(void);
static void Scene_RunFrame(void);
static void Scene_ModeStart(void);
static void Scene_ModeEnterArea(void);
static void Scene_ModeRun(void);
static void Scene_ModeIdle(void);
static void Scene_ModeIdleSlot1(void);
static void Scene_RunMinePrologue(void);
static void Scene_RunTitleRailcar(void);
static void Scene_RunMineBlast(void);
static void Scene_DrawLine(volatile SceneLinePoint to, volatile SceneLinePoint from, RGBU8 color);
static void Scene_DrawTriangle(s32 size, s32 angle_x, s32 angle_y, s32 angle_z);
static void Scene_BladesDraw(void);
static void Scene_DrawSteamPuff(void);
static void Scene_DrawTetherCable(void);
static void Scene_EnterMineWorker(void);
static void Scene_EnterMineWhelp(void);

/* D_801FC980 */
PORT(const)
Callback g_SceneActorModeHandlers[SCENE_ACTOR_MODE_HANDLER_COUNT] = {
    Scene_InitHoistCable,
    Scene_DrawHoistCable,
};
/* D_801FC988 */
PORT(const)
Callback g_SceneActorStepHandlers[SCENE_ACTOR_STEP_HANDLER_COUNT] = {
    Scene_ChapterFadeStart, Scene_ChapterFadeIn, Scene_ChapterFadeHold, Scene_ChapterFadeHold, Scene_ChapterFadeOut,
};
/* D_801FC99C */
PORT(const)
Callback g_SceneFuseStepHandlers[SCENA00_FUSE_STEP_HANDLERS_COUNT] = {
    Scene_InitFuseLine,
    Scene_TraceGreyLineDraw,
    Scene_TraceLinesDraw,
    Scene_ClearActor,
};
/* D_801FC9AC */
PORT(const)
Callback g_SceneBladesStepHandlers[SCENA00_BLADES_STEP_HANDLERS_COUNT] = {
    Scene_InitCrystalBlades, Scene_ExpandFirstRay, Scene_ExpandSecondRay,  Scene_ExpandThirdRay,  Scene_ExpandFourthRay,
    Scene_ExpandFifthRay,    Scene_ExpandSixthRay, Scene_ExpandSeventhRay, Scene_ExpandEighthRay, Scene_BladesSpin,
};
/* D_801FC9D4 */
PORT(const)
Callback g_SceneSteamModeHandlers[SCENA00_STEAM_MODE_HANDLERS_COUNT] = {
    Scene_InitSteamPuff, Scene_DriftSteamLeft, Scene_RiseSteamPuff, Scene_PlaceWorldSteam, Scene_RiseWorldSteam,
};
s8               g_SceneSteamOffset[SCENA00_STEAM_OFFSET_COUNT]  = {0x0C, (s8)0xC8, 0, 0};
/* D_801FC9EC */
s8               g_SceneSteamDriftY[SCENA00_STEAM_DRIFT_Y_COUNT] = {-2, -1, -1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 1};
/* D_801FC9FC */
ScenarioHandlers g_Scenario00Handlers                            = {
    Scene_RunFrame, Scene_DispatchActor, Scene_TestStepTrigger, Scene_SkipMineTrigger, NULL,
};
/* D_801FCA10 */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {
    Scene_ModeStart,
    Scene_ModeEnterArea,
    Scene_ModeRun,
};
/* D_801FCA1C */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] = {
    Scene_ModeIdle,          Scene_ModeIdleSlot1,     Scene_RunMinePrologue, Scene_RunTitleRailcar,
    Scene_RunMineBlast,      Scene_RunWhelpAwakening, Scene_RunWhelpEscape,  Scene_RunWhelpCapture,
    Scene_BeginMineBreakout, Scene_EnterCageDock,     Scene_RattleTrainCage, Scene_RunCageEscape,
};
/* D_801FCA4C */
u8 g_SceneQuakeOffsets[SCENA00_QUAKE_OFFSETS_COUNT]       = {0xFF, 0x00, 0x01, 0x00, 0xFF, 0x00, 0x01, 0x00,
                                                             0xFF, 0x00, 0x01, 0x00, 0xFF, 0x00, 0x01, 0x00};
/* D_801FCA5C */
u8 g_SceneWhelpRoomSteps[SCENA00_WHELP_ROOM_STEPS_COUNT]  = {0x0A, 0x32, 0x14, 0x32, 0x1E, 0x00, 0x00, 0x00};
SceneCagePadDir g_SceneCagePadPairs[SCENE_CAGE_PAD_COUNT] = {
    {0x00, 0x00},
    {0x01, 0x00},
    {0x01, 0x02},
    {0x01, 0x01},
    {0x01, 0x04},
    {0x00, 0x00},
    {0x01, 0x03},
    {0x00, 0x00},
    {0x01, 0x06},
    {0x01, 0x07},
    {0x00, 0x00},
    {0x00, 0x00},
    {0x01, 0x05},
    {0x00, 0x00},
    {0x00, 0x00},
    {0x00, 0x00},
};

/* func_801F6DC0 */
MATCH static void Scene_UpdateActorMode(void) {
    g_SceneActorModeHandlers[SELF(Actor)->header.mode]();
}

/* func_801F6E04 */
MATCH static void Scene_InitHoistCable(void) {
    SceneEffect* work;
    s8*          value;
    u32          index;

    work  = SELF(SceneEffect);
    index = work->channel_18;
    value = g_PartyActors[Seam_PartyActorSlot(index, PARTY_ACTOR_COUNT)].range_54.table;

    work->step           = 1;
    work->range_54.table = value;
}

/* func_801F6E48 */
MATCH static void Scene_DrawHoistCable(void) {
    u8*          work;
    SceneEffect* work_cell;
    Actor*       adopted;
    u8*          prim;
    POLY_FT4*    poly;
    s32          origin[VEC3_AXIS_COUNT];
    SVECTOR      projection;
    s32          depth;
    s32          flag;
    u16          x;
    u16          x2;
    u16          y;

    work      = SELF(u8);
    prim      = g_GfxPrimCursor;
    work_cell = (SceneEffect*)work;
    adopted   = &g_PartyActors[Seam_PartyActorSlot(work_cell->channel_18, PARTY_ACTOR_COUNT)];

    work_cell->pos.x       = adopted->pos.x.fixed;
    work_cell->pos.y       = adopted->pos.y.fixed;
    work_cell->pos.z.fixed = adopted->pos.z.fixed;
    g_GfxPrimCursor        = prim + 8;
    SELF_SET(adopted);
    ((RECT*)prim)->x = 0;
    ((RECT*)prim)->y = 240;
    setWH(((RECT*)prim), 16, 16);
    SetTexWindow((DR_TWIN*)(prim + 8), (RECT*)prim);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0x11, sizeof(DR_TWIN));

    poly = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(poly);

    Area_GetRoutePointOffset(origin, work_cell->channel_1C);

    setVector(&projection, ((origin[0] + SELF(Actor)->pos.x.fixed) >> 9) - AREA_CELL_ORIGIN,
              ((origin[1] + SELF(Actor)->pos.y.fixed) >> 9) - AREA_CELL_ORIGIN,
              -(origin[2] + COORD_INT(SELF(Actor)->pos.z)) / 2);

    work_cell->projected = RotTransPers(&projection, (s32*)&poly->x0, &depth, &flag);

    y        = poly->y0;
    x        = poly->x0;
    poly->y1 = 0;
    poly->y0 = 0;
    SELF_SET(work);
    x2       = poly->x0;
    poly->x1 = x + 8;
    poly->x3 = x + 8;
    poly->x0 = x2 - 8;
    poly->x2 = x2 - 8;
    poly->y3 = y;
    poly->y2 = y;
    setClut(poly, 176, STAGE_PALETTE_Y + 3);
    poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 704, 256);

    setUV4(poly, 0, (g_FrameCount >> 2) & 0x15, 16, (g_FrameCount >> 2) & 0x15, 0,
           ((g_FrameCount >> 2) & 0x15) + poly->y2, 16, ((g_FrameCount >> 2) & 0x15) + poly->y2);

    PSX_SET_NEUTRAL_RGB(poly);

    SetShadeTex(poly, 1);

    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0x11, sizeof(POLY_FT4));

    prim             = g_GfxPrimCursor;
    g_GfxPrimCursor  = prim + 8;
    ((RECT*)prim)->x = 0;
    ((RECT*)prim)->y = 0;
    setWH(((RECT*)prim), 256, 256);
    SetTexWindow((DR_TWIN*)(prim + 8), (RECT*)prim);

    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0x11, sizeof(DR_TWIN));
}

/* func_801F70F0 */
MATCH void Scene_RunActorStep(void) {
    SceneEffect* work;

    work = SELF(SceneEffect);
    g_SceneActorStepHandlers[work->step]();
}

/* func_801F7134 */
MATCH static void Scene_ChapterFadeDraw(s32 chapter_id) {
    SPRT* prim;
    s32   tpage;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_SUB, 832, 256);
    GFX_ADD_LAYER_DRAW_MODE(SELF(Actor)->draw_layer, tpage);

    prim = GFX_CURSOR(SPRT);
    SetSprt(prim);
    setXY0(prim, 32, 32);
    setUV0(prim, 0, 32);
    setWH(prim, 256, 1768);
    prim->clut = getClut(0, 490);
    setRGB0(prim, SELF(Actor)->tint.rgb.r, SELF(Actor)->tint.rgb.g, SELF(Actor)->tint.rgb.b);
    SetShadeTex(prim, 0);
    SetSemiTrans(prim, chapter_id & BYTE_MASK);
    GFX_AddPrim(SELF(Actor)->draw_layer, sizeof(SPRT));
}

#define SCENE_CHAPTER_FADE_INIT_TICKS 240 /* overwritten with HOLD_TICKS once color.r reaches 0x80 */
#define SCENE_CHAPTER_FADE_HOLD_TICKS 255

/* func_801F7264 */
MATCH static void Scene_ChapterFadeStart(void) {
    ACTOR_INIT_SCREEN_FADE(SCENE_CHAPTER_FADE_INIT_TICKS);
}

/* func_801F72A0 */
MATCH static void Scene_ChapterFadeIn(void) {
    SceneEffect* work;

    Scene_ChapterFadeDraw(1);

    SELF(Actor)->tint.rgb.r += 2;
    SELF(Actor)->tint.rgb.g += 2;
    SELF(Actor)->tint.rgb.b += 2;

    work = SELF(SceneEffect);
    if (work->color.r == 0x80) {
        g_ScriptVarsReq.byte = 0x14;
        work->step           = 2;
        SELF(Actor)->timer   = SCENE_CHAPTER_FADE_HOLD_TICKS;
    }
}

/* func_801F7350 */
MATCH static void Scene_ChapterFadeHold(void) {
    u8* work;
    u8  timer;

    Scene_ChapterFadeDraw(1);

    work  = SELF(u8);
    timer = work[9];
    if (timer == 0) {
        work[1]++;
        work = SELF(u8);
    }
    work[9] = timer ? timer - 1 : 0xFF;
}

/* func_801F73A8 */
MATCH static void Scene_ChapterFadeOut(void) {
    SceneEffect* work;

    Scene_ChapterFadeDraw(1);

    work = SELF(SceneEffect);
    work->color.r -= 2;
    work = SELF(SceneEffect);
    work->color.g -= 2;
    work = SELF(SceneEffect);
    work->color.b -= 2;

    work = SELF(SceneEffect);
    if (work->color.r == 0) {
        work->counter_09 = 0;
        Actor_Clear();
    }
}

/* func_801F7440 */
MATCH static void Scene_UpdateFuseStep(void) {
    SceneEffect* work;

    work = SELF(SceneEffect);
    g_SceneFuseStepHandlers[work->step]();
}

/* func_801F7484 */
MATCH static void Scene_InitFuseLine(void) {
    s16 distance;

    SELF(SceneEffect)->pos.x            = TO_COORD(11);
    SELF(SceneEffect)->pos.y            = TO_COORD(15) + COORD_HALF;
    distance                            = Area_HeightSample(SELF(SceneEffect)->pos.x, TO_COORD(15) + COORD_HALF);
    COORD_INT(SELF(SceneEffect)->pos.z) = distance;
    SELF(SceneEffect)->ot_index         = 5;
    SELF(SceneEffect)->step             = 1;
}

/* Draws the forward scenario line from the active work point toward the actor point in 0x8000 steps. */
/* func_801F74EC */
MATCH static void Scene_TraceGreyLineDraw(void) {
    SceneEffect*   work;
    Actor*         actor;
    SceneLinePoint point;
    SceneLinePoint next;
    SceneLinePoint actor_point;
    RGBU8          color;
    s16            stop;

    work                = SELF(SceneEffect);
    color               = g_SceneFuseLineColor;
    actor               = (Actor*)&g_Actors[work->channel_06];
    point.x             = work->pos.x;
    next.x              = point.x;
    point.y             = work->pos.y;
    next.y              = point.y;
    point.z             = work->pos.z;
    next.z              = point.z;
    actor_point.x       = actor->pos.x.fixed;
    actor_point.y       = actor->pos.y.fixed;
    actor_point.z.fixed = actor->pos.z.fixed;
    stop                = 1;
    do {
        next.x = point.x;
        next.y = point.y + 0x8000;
        if (actor_point.y < next.y) {
            next.y = actor_point.y;
            next.z = actor_point.z;
            stop   = 0;
        } else {
            COORD_INT(next.z) = Area_HeightSample(point.x, next.y);
        }
        Scene_DrawLine(next, point, color);
        point = next;
    } while (stop);

    if (g_ScriptVars[2] == 0x32) {
        SELF(SceneEffect)->step = 2;
    }
}

/* Draws the scenario line forward from the active point to the actor point in 0x8000 steps, then back from the far corner to the actor point. */
/* func_801F7670 */
MATCH static void Scene_TraceLinesDraw(void) {
    FAKE_STACK_PADS(u8, 8);
    SceneEffect*   work;
    Actor*         actor;
    SceneLinePoint point;
    SceneLinePoint next;
    SceneLinePoint actor_point;
    RGBU8          color;
    s16            stop;

    work                = SELF(SceneEffect);
    color               = g_SceneFuseLineColor;
    actor               = (Actor*)&g_Actors[work->channel_06];
    point.x             = work->pos.x;
    point.y             = work->pos.y;
    point.z             = work->pos.z;
    actor_point.x       = actor->pos.x.fixed;
    actor_point.y       = actor->pos.y.fixed;
    actor_point.z.fixed = actor->pos.z.fixed;
    stop                = 1;
    do {
        next.x = point.x;
        next.y = point.y + 0x8000;
        if (actor_point.y < next.y) {
            next.y = actor_point.y;
            next.z = actor_point.z;
            stop   = 0;
        } else {
            COORD_INT(next.z) = Area_HeightSample(point.x, next.y);
        }
        Scene_DrawLine(next, point, color);
        point = next;
    } while (stop);

    point.x            = TO_COORD(11);
    point.y            = TO_COORD(19) + COORD_HALF;
    COORD_INT(point.z) = Area_HeightSample(TO_COORD(11), TO_COORD(19) + COORD_HALF);
    color.r            = 0x30;
    color.g            = 0x30;
    color.b            = 0x30;
    stop               = 1;
    do {
        next.x = point.x;
        next.y = point.y - COORD_HALF;
        if (next.y < actor_point.y) {
            next.y = actor_point.y;
            next.z = actor_point.z;
            stop   = 0;
        } else {
            COORD_INT(next.z) = Area_HeightSample(point.x, next.y);
        }
        Scene_DrawLine(point, next, color);
        point = next;
    } while (stop);

    if (g_ScriptVars[2] == 0x34) {
        SELF(SceneEffect)->step = 3;
    }
}

/* func_801F78CC */
MATCH static void Scene_ClearActor(void) {
    Actor_Clear();
}

/* Draws the scenario line between two transformed points with the given color and appends one LINE_F2 primitive. */
/* func_801F78EC */
MATCH static void Scene_DrawLine(volatile SceneLinePoint to, volatile SceneLinePoint from, RGBU8 color) {
    LINE_F2* prim;
    SVECTOR  vec;
    s32      p;
    s32      flag;
    Coord*   point_z;

    prim = GFX_CURSOR(LINE_F2);
    SetLineF2(prim);

    vec.vx  = ((from.x >> 9) - AREA_CELL_ORIGIN);
    vec.vy  = ((from.y >> 9) - AREA_CELL_ORIGIN);
    point_z = (Coord*)&from.z;
    vec.vz  = (-point_z->part.integer / 2);
    RotTransPers(&vec, (s32*)&prim->x0, &p, &flag);

    vec.vx  = ((to.x >> 9) - AREA_CELL_ORIGIN);
    vec.vy  = ((to.y >> 9) - AREA_CELL_ORIGIN);
    point_z = (Coord*)&to.z;
    vec.vz  = (-point_z->part.integer / 2);
    RotTransPers(&vec, (s32*)&prim->x1, &p, &flag);

    setRGB0(prim, color.r, color.g, color.b);

    GFX_AddPrim((u8)SELF(SceneEffect)->ot_index, sizeof(*prim));
}

/* func_801F7A18 */
MATCH static void Scene_UpdateBladesStep(void) {
    SceneEffect* work;

    work = SELF(SceneEffect);
    g_SceneBladesStepHandlers[work->step]();
}

/* func_801F7A5C */
MATCH static void Scene_InitCrystalBlades(void) {
    SceneEffect* work_pos;
    SceneEffect* work_tail;
    SceneEffect* work_state;

    work_pos                   = SELF(SceneEffect);
    work_pos->pos.x            = TO_COORD(99) + COORD_HALF;
    work_pos->pos.y            = TO_COORD(13);
    COORD_INT(work_pos->pos.z) = 0x300;
    work_pos->counter_09       = 0x78;
    work_tail                  = SELF(SceneEffect);
    work_pos->angle.x          = 0;
    work_pos->angle.y          = 0;
    work_pos->angle.z          = 0;
    LOB(work_tail->color.b)    = -1;
    LOB(work_tail->color.g)    = -1;
    LOB(work_tail->color.r)    = -1;
    work_state                 = SELF(SceneEffect);
    work_state->counter_0C     = 1;
    work_state->counter_10     = 0;
    work_state->channel_20     = 0;
    work_state->channel_1C     = 0;
    work_state->channel_18     = 0;
    work_state->channel_0A     = 0;
    work_state->channel_0B     = 0;
    work_state->channel_08     = 0;
    work_state->channel_07     = 0;
    work_state->channel_06     = 0;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
    SELF(SceneEffect)->step = 1;
}

/* func_801F7B0C */
MATCH static void Scene_ExpandFirstRay(void) {
    s32          step;
    SceneEffect* work;

    Scene_DrawTriangle(SELF(SceneEffect)->channel_18, 0x200, 0, 0);
    work             = SELF(SceneEffect);
    step             = work->channel_18 + 8;
    work->channel_18 = step;
    if (step == 96) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
        SELF(SceneEffect)->step = 2;
    }
}

/* func_801F7B80 */
MATCH static void Scene_ExpandSecondRay(void) {
    s32          channel;
    SceneEffect* work;

    Scene_DrawTriangle(SELF(SceneEffect)->channel_18, 0x200, 0, 0);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_1C, 0x71, 0, 0x8E3);
    work             = SELF(SceneEffect);
    channel          = work->channel_1C + 0x10;
    work->channel_1C = channel;
    if (channel == 0x20) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
    }
    if (SELF(SceneEffect)->channel_1C == 0xA0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
        SELF(SceneEffect)->step = 3;
    }
}

/* func_801F7C34 */
MATCH static void Scene_ExpandThirdRay(void) {
    SceneEffect* work;

    Scene_DrawTriangle(SELF(SceneEffect)->channel_18, 0x200, 0, 0);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_1C, 0x71, 0, 0x8E3);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_0B, 0x155, 0, 0x200);
    work             = SELF(SceneEffect);
    work->channel_0B = (work->channel_0B + 0x10);
    if (SELF(SceneEffect)->channel_0B == 0x60) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
        SELF(SceneEffect)->step = 4;
    }
}

/* func_801F7CF0 */
MATCH static void Scene_ExpandFourthRay(void) {
    SceneEffect* work;

    Scene_DrawTriangle(SELF(SceneEffect)->channel_18, 0x200, 0, 0);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_1C, 0x71, 0, 0x8E3);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_0B, 0x155, 0, 0x200);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_08, 0xE3, 0, 0xE38);
    work             = SELF(SceneEffect);
    work->channel_08 = (work->channel_08 + 8);
    if (SELF(SceneEffect)->channel_08 == 0x60) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
        SELF(SceneEffect)->step = 5;
    }
}

/* func_801F7DC8 */
MATCH static void Scene_ExpandFifthRay(void) {
    SceneEffect* work;

    Scene_DrawTriangle(SELF(SceneEffect)->channel_18, 0x200, 0, 0);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_1C, 0x71, 0, 0x8E3);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_0B, 0x155, 0, 0x200);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_08, 0xE3, 0, 0xE38);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_0A, 0x31C, 0, 0x555);
    work             = SELF(SceneEffect);
    work->channel_0A = (work->channel_0A + 8);
    if (SELF(SceneEffect)->channel_0A == 0x10) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
    }
    if (SELF(SceneEffect)->channel_0A == 0x60) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
        SELF(SceneEffect)->step = 6;
    }
}

/* func_801F7EE0 */
MATCH static void Scene_ExpandSixthRay(void) {
    SceneEffect* work;

    Scene_DrawTriangle(SELF(SceneEffect)->channel_18, 0x200, 0, 0);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_1C, 0x71, 0, 0x8E3);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_0B, 0x155, 0, 0x200);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_08, 0xE3, 0, 0xE38);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_0A, 0x31C, 0, 0x555);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_06, 0x238, 0, 0xAAA);
    work             = SELF(SceneEffect);
    work->channel_06 = (work->channel_06 + 8);
    if (SELF(SceneEffect)->channel_06 == 0x10) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
    }
    if (SELF(SceneEffect)->channel_06 == 0x60) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
        SELF(SceneEffect)->step = 7;
    }
}

/* func_801F8014 */
MATCH static void Scene_ExpandSeventhRay(void) {
    SceneEffect* work;

    Scene_DrawTriangle(SELF(SceneEffect)->channel_18, 0x200, 0, 0);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_1C, 0x71, 0, 0x8E3);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_0B, 0x155, 0, 0x200);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_08, 0xE3, 0, 0xE38);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_0A, 0x31C, 0, 0x555);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_06, 0x238, 0, 0xAAA);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_07, 0, 0, 0x71C);
    work             = SELF(SceneEffect);
    work->channel_07 = (work->channel_07 + 8);
    if (SELF(SceneEffect)->channel_07 == 0x60) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
        SELF(SceneEffect)->step = 8;
    }
}

/* func_801F8140 */
MATCH static void Scene_ExpandEighthRay(void) {
    s32          channel;
    SceneEffect* work;

    Scene_DrawTriangle(SELF(SceneEffect)->channel_18, 0x200, 0, 0);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_1C, 0x71, 0, 0x8E3);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_0B, 0x155, 0, 0x200);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_08, 0xE3, 0, 0xE38);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_0A, 0x31C, 0, 0x555);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_06, 0x238, 0, 0xAAA);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_07, 0, 0, 0x71C);
    Scene_DrawTriangle(SELF(SceneEffect)->channel_20, 0, 0, 0xC00);
    work             = SELF(SceneEffect);
    channel          = work->channel_20 + 8;
    work->channel_20 = channel;
    if (channel == 0x10) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
    }
    if (SELF(SceneEffect)->channel_20 == 0x60) {
        u8* counter;

        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        counter = &g_ScriptVarsReq.byte;
        (*counter) += 1;
        SELF(SceneEffect)->step = 9;
    }
}

/* func_801F82B4 */
MATCH static void Scene_BladesSpin(void) {
    if (SELF(Actor)->timer != 0) {
        Scene_BladesDraw();

        if (SELF(SceneEffect)->counter_0C < 0x80) {
            SELF(SceneEffect)->counter_0C += 4;
        }

        if (SELF(SceneEffect)->counter_10 < 0xB6) {
            SELF(SceneEffect)->counter_10 += 2;
        } else {
            SELF(SceneEffect)->counter_10 = 0xB6;
        }

        SELF(Actor)->timer--;
    } else {
        Actor_Clear();
    }
}

/* func_801F8360 */
MATCH static void Scene_BladesDraw(void) {
    MATRIX       matrix;
    SVECTOR      v[SCENA00_HEX_VERTEX_COUNT];
    s32          depth;
    s32          flag;
    s32          angle;
    s32          size;
    s32          v2x;
    s32          v2y;
    s16          i;
    s8           shade;
    SceneEffect* work;
    POLY_G3*     prim;

    work          = SELF(SceneEffect);
    work->angle.z = DEG(work->counter_09);
    angle         = work->counter_10;
    size          = work->counter_0C;

    v2x = (u32)(size * rcos(angle)) >> 8;
    v2y = (u32)(size * rsin(angle)) >> 8;

    setVector(&v[0], 0, 0, 0);
    setVector(&v[1], size << 4, 0, 0);
    setVector(&v[2], v2x, v2y, 0);

    v2x = (u32)(size * rcos(172)) >> 8;
    v2y = (u32)(size * rsin(172)) >> 8;

    setVector(&v[3], 0, 0, 0);
    setVector(&v[4], size << 4, 0, 0);
    setVector(&v[5], v2x, v2y, 0);

    i = 0;
    do {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PushMatrix();
        Actor_BuildTransformMatrix(&matrix);
        Camera_ApplyMatrix(&matrix);
        if (i & 0x1) {
            RotTransPers3(&v[0], &v[1], &v[2], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        } else {
            RotTransPers3(&v[3], &v[4], &v[5], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        }
        shade = -(SELF(Actor)->timer << 1);
        setRGB0(prim, SELF(Actor)->tint.rgb.r, SELF(Actor)->tint.rgb.g, SELF(Actor)->tint.rgb.b);
        setRGB1(prim, shade, shade, shade);
        setRGB2(prim, shade, shade, shade);
        PSX_SET_SEMI_TRANSPARENT(prim);
        GFX_AddPrim(SELF(Actor)->draw_layer, sizeof(POLY_G3));
        PopMatrix();
        i = i + 1;
        SELF(SceneEffect)->angle.z += 170;
    } while (i < 24);
}

/* The cell is a volatile pointer so every read of it stays its own load, as in the shipped image. */

/* Scene_DrawTriangle saves the active effect's rotation across a triangle draw; Actor_BuildTransformMatrix passes the three angles to RotMatrix. */
typedef struct SceneRotation {
    Angle3          angle;
    ActorVoiceFlags voice_flags; /* 0x0C */
} SceneRotation;

ASSERT_SIZE(SceneRotation, 0x10);
ASSERT_OFFSET(SceneRotation, angle, 0x00);

/* func_801F85A8 */
MATCH static void Scene_DrawTriangle(s32 size, s32 angle_x, s32 angle_y, s32 angle_z) {
    MATRIX        matrix;
    SVECTOR       v[SCENA00_TRI_VERTEX_COUNT];
    SceneRotation saved;
    s32           depth;
    s32           flag;
    SceneEffect*  work;
    POLY_G3*      prim;
    s32           v2x;
    s32           v2y;

    saved         = *(SceneRotation*)&SELF(Actor)->angle.x;
    work          = SELF(SceneEffect);
    work->angle.x = angle_x;
    work->angle.y = angle_y;
    work->angle.z = angle_z;

    v2x = (u32)(size * rcos(SCN_TRI_APEX_ANGLE)) >> 8;
    v2y = (u32)(size * rsin(SCN_TRI_APEX_ANGLE)) >> 8;

    prim = GFX_CURSOR(POLY_G3);

    setVector(&v[0], 0, 0, 0);
    setVector(&v[1], size << 4, 0, 0);
    setVector(&v[2], v2x, v2y, 0);

    SetPolyG3(prim);
    PushMatrix();
    Actor_BuildTransformMatrix(&matrix);
    Camera_ApplyMatrix(&matrix);
    RotTransPers3(&v[0], &v[1], &v[2], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
    setRGB0(prim, SCN_TRI_SHADE_V0, SCN_TRI_SHADE_V0, SCN_TRI_SHADE_V0);
    setRGB1(prim, SCN_TRI_SHADE_V1, SCN_TRI_SHADE_V1, SCN_TRI_SHADE_V1);
    setRGB2(prim, SCN_TRI_SHADE_V2, SCN_TRI_SHADE_V2, SCN_TRI_SHADE_V2);
    PSX_SET_SEMI_TRANSPARENT(prim);
    GFX_AddPrim(SELF(Actor)->draw_layer, sizeof(POLY_G3));
    PopMatrix();

    *(SceneRotation*)&SELF(Actor)->angle.x = saved;
}

/* func_801F8748 */
MATCH static void Scene_UpdateSteamMode(void) {
    g_SceneSteamModeHandlers[SELF(Actor)->header.mode]();
}

/* func_801F878C */
MATCH static void Scene_InitSteamPuff(void) {
    SceneEffect* work;
    SceneEffect* tail;
    SceneEffect* late;

    work                          = SELF(SceneEffect);
    LOH(work->origin.x)           = (g_PartyActors[0].screen_x + g_SceneSteamOffset[0]);
    work->origin.y                = (g_PartyActors[0].screen_y + g_SceneSteamOffset[1]);
    work->counter_09              = 0;
    SELF(SceneEffect)->channel_06 = 0x20;
    tail                          = SELF(SceneEffect);
    LOB(tail->color.b)            = -0x80;
    LOB(tail->color.g)            = -0x80;
    LOB(tail->color.r)            = -0x80;
    Scene_DrawSteamPuff();
    late       = SELF(SceneEffect);
    late->step = late->channel_07;
}

/* func_801F882C */
MATCH static void Scene_DriftSteamLeft(void) {
    SceneEffect* work;
    SceneEffect* tail;
    s8           shade;

    work = SELF(SceneEffect);
    work->origin.x -= 4;
#ifdef AVOID_UB
    /* Retail ticks 65 times (shade -128..0 by 2); on the final tick counter_09 == 64 overruns
     * g_SceneSteamDriftY[16] into g_Scenario00Handlers right before Actor_Clear() discards it. */
    if ((work->counter_09 >> 2) < (s32)ARRAY_COUNT(g_SceneSteamDriftY)) {
        work->origin.y += g_SceneSteamDriftY[work->counter_09 >> 2];
    }
#else
    work->origin.y += g_SceneSteamDriftY[work->counter_09 >> 2];
#endif
    shade = LOB(work->color.r);

    if (shade != 0) {
        work->color.r = shade - 2;
        tail          = SELF(SceneEffect);
        tail->color.b -= 2;
        tail = SELF(SceneEffect);
        tail->color.g -= 2;
        tail = SELF(SceneEffect);
        tail->counter_09 += 1;
        tail = SELF(SceneEffect);
        if ((tail->counter_09 & 0x3) == 0) {
            tail->channel_06 += 1;
        }
        Scene_DrawSteamPuff();
    } else {
        Actor_Clear();
    }
}

/* func_801F8930 */
MATCH static void Scene_RiseSteamPuff(void) {
    SceneEffect* work;
    SceneEffect* tail;
    s8           shade;

    work = SELF(SceneEffect);
    work->origin.y -= 2;
    shade = LOB(work->color.r);

    if (shade != 0) {
        work->color.r = shade - 4;
        tail          = SELF(SceneEffect);
        tail->color.b -= 4;
        tail = SELF(SceneEffect);
        tail->color.g -= 4;
        tail = SELF(SceneEffect);
        if ((tail->counter_09 & 0x7) == 0) {
            tail->channel_06 += 1;
        }
        Scene_DrawSteamPuff();
    } else {
        Actor_Clear();
    }
}

/* func_801F89F0 */
MATCH static void Scene_PlaceWorldSteam(void) {
    s32          deltas[VEC3_AXIS_COUNT];
    SceneEffect* update_work;
    SceneEffect* setup_work;

    setup_work              = SELF(SceneEffect);
    setup_work->pos.x       = g_PartyActors[0].pos.x.fixed;
    setup_work->pos.y       = g_AreaFocus.y.fixed;
    setup_work->pos.z.fixed = g_PartyActors[0].pos.z.fixed;
    setup_work->angle.x     = g_PartyActors[0].angle.x;
    setup_work->angle.y     = g_PartyActors[0].angle.y;
    setup_work->angle.z     = g_PartyActors[0].angle.z;
    Area_GetRoutePointOffset(deltas, LOBU(setup_work->channel_1C));
    update_work                   = SELF(SceneEffect);
    update_work->pos.x            = (update_work->pos.x + deltas[0]);
    update_work->pos.y            = (update_work->pos.y + deltas[1]);
    COORD_INT(update_work->pos.z) = (COORD_INT(update_work->pos.z) + deltas[2]);
    update_work->step             = (update_work->step + 1);
}

/* func_801F8AB8 */
MATCH static void Scene_RiseWorldSteam(void) {
    DVECTOR*     screen;
    SceneEffect* work;
    SceneEffect* tail;
    SceneEffect* current;
    s8           shade;
    s32          point[VEC3_AXIS_COUNT];

    screen = (DVECTOR*)g_ScratchPad.screen;
    work   = SELF(SceneEffect);
    COORD_INT(work->pos.z) += 0x20;
    point[0] = work->pos.x;
    point[1] = work->pos.y;
    point[2] = work->pos.z.fixed;
    Camera_ProjectPoint(point, screen);

    current           = SELF(SceneEffect);
    current->origin.x = (u16)screen->vx;
    current->origin.y = (u16)screen->vy;
    shade             = LOB(current->color.r);

    if (shade != 0) {
        current->color.r = shade - 4;
        tail             = SELF(SceneEffect);
        tail->color.b -= 4;
        tail = SELF(SceneEffect);
        tail->color.g -= 4;
        tail = SELF(SceneEffect);
        if ((tail->counter_09 & 0x7) == 0) {
            tail->channel_06 += 1;
        }
        Scene_DrawSteamPuff();
    } else {
        Actor_Clear();
    }
}

/* func_801F8BCC */
MATCH static void Scene_DrawSteamPuff(void) {
    POLY_FT4* prim;
    u8        half;

    prim = GFX_CURSOR(POLY_FT4);
    half = SELF(SceneEffect)->channel_06 >> 1;
    SetPolyFT4(prim);
    setXYWH(prim, SELF(SceneEffect)->origin.x - half, SELF(SceneEffect)->origin.y - half, SELF(SceneEffect)->channel_06,
            SELF(SceneEffect)->channel_06);
    setUVWH(prim, 0xE0, 0x30, 0x1F, 0x20);
    setRGB0(prim, SELF(SceneEffect)->color.r, SELF(SceneEffect)->color.g, SELF(SceneEffect)->color.b);
    setClut(prim, 160, STAGE_PALETTE_Y + 3);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
    SetShadeTex(prim, 0);
    PSX_SET_SEMI_TRANSPARENT(prim);
    if (g_AreaDrawFlags != 0) {
        GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_FT4));
    }
}

/* func_801F8D70 */
MATCH void Scene_UpdateTetherCable(void) {
    Scene_DrawTetherCable();
}

/* func_801F8D90 */
MATCH static void Scene_DrawTetherCable(void) {
    u8*          work;
    SceneEffect* work_cell;
    Actor*       first;
    Actor*       second;
    u8*          prim;
    POLY_FT4*    poly;
    s32          origin[VEC3_AXIS_COUNT];
    SVECTOR      projection;
    s32          depth;
    s32          flag;

    work      = SELF(u8);
    prim      = g_GfxPrimCursor;
    work_cell = (SceneEffect*)work;
    first     = &g_PartyActors[Seam_PartyActorSlot(work_cell->counter_0C, PARTY_ACTOR_COUNT)];

    work_cell->pos.x       = first->pos.x.fixed;
    work_cell->pos.y       = first->pos.y.fixed;
    work_cell->pos.z.fixed = first->pos.z.fixed;
    g_GfxPrimCursor        = prim + 8;
    SELF_SET(first);
    ((RECT*)prim)->x = 0;
    ((RECT*)prim)->y = 240;
    setWH(((RECT*)prim), 16, 16);
    SetTexWindow((DR_TWIN*)(prim + 8), (RECT*)prim);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0x11, sizeof(DR_TWIN));

    poly = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(poly);

    Area_GetRoutePointOffset(origin, work[0x10]);

    setVector(&projection, ((origin[0] + SELF(Actor)->pos.x.fixed) >> 9) - AREA_CELL_ORIGIN,
              ((origin[1] + SELF(Actor)->pos.y.fixed) >> 9) - AREA_CELL_ORIGIN,
              -(origin[2] + COORD_INT(SELF(Actor)->pos.z)) / 2);

    work_cell->projected = RotTransPers(&projection, (s32*)&poly->x0, &depth, &flag);

    poly->x1 = poly->x0 + 8;
    poly->x0 = poly->x0 - 8;
    poly->y1 = poly->y0;

    second = &g_PartyActors[Seam_PartyActorSlot(work_cell->channel_18, PARTY_ACTOR_COUNT)];
    SELF_SET(second);
    Area_GetRoutePointOffset(origin, work[0x1C]);

    setVector(&projection, ((origin[0] + SELF(Actor)->pos.x.fixed) >> 9) - AREA_CELL_ORIGIN,
              ((origin[1] + SELF(Actor)->pos.y.fixed) >> 9) - AREA_CELL_ORIGIN,
              -(origin[2] + COORD_INT(SELF(Actor)->pos.z)) / 2);

    work_cell->projected = RotTransPers(&projection, (s32*)&poly->x2, &depth, &flag);

    poly->x3 = poly->x2 + 8;
    poly->x2 = poly->x2 - 8;
    poly->y3 = poly->y2;
    SELF_SET(work);

    setClut(poly, 176, STAGE_PALETTE_Y + 3);
    poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 704, 256);

    setUV4(poly, 0, (g_FrameCount >> 2) & 0x15, 16, (g_FrameCount >> 2) & 0x15, 0,
           ((g_FrameCount >> 2) & 0x15) + abs(poly->y2 - poly->y0), 16,
           ((g_FrameCount >> 2) & 0x15) + abs(poly->y2 - poly->y0));

    PSX_SET_NEUTRAL_RGB(poly);

    SetShadeTex(poly, 1);

    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0x11, sizeof(POLY_FT4));

    prim             = g_GfxPrimCursor;
    g_GfxPrimCursor  = prim + 8;
    ((RECT*)prim)->x = 0;
    ((RECT*)prim)->y = 0;
    setWH(((RECT*)prim), 256, 256);
    SetTexWindow((DR_TWIN*)(prim + 8), (RECT*)prim);

    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0x11, sizeof(DR_TWIN));
}

/* func_801F913C */
MATCH void Scene_RunFrame(void) {
    SYS_DISPATCH_BYTE(g_SceneFrameHandlers, g_ScenarioMode);
}

/* func_801F9178 */
MATCH static void Scene_ModeStart(void) {
    volatile u16* state;
    u8(*table)[4];
    u8 i;
    u8 j;

    Scene_RunScenario(0);
    Game_RequestAreaChange(AREA_ID_DAUNA_MINE_WHELP, TO_COORD(99), TO_COORD(12), FACING_RIGHT);
    /* FAKE: place loop init early. */
    i                        = 0;
    state                    = &g_SaveData.area_id;
    table                    = (u8(*)[4])((u8*)state + 0xC04);
    *state                   = 0x18;
    g_SaveEntryX             = TO_COORD(99);
    g_SaveEntryY             = TO_COORD(12);
    g_SaveEntryFacing        = FACING_RIGHT;
    g_ScenarioState.step     = 5;
    g_ScenarioState.sub_step = 0;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 4; j++) {
            table[i][j] = 0xFF;
        }
    }
    for (i = 0; i < 12; i++) {
        u8(*combos)[4] = GENE_COMBO_ROWS;
        for (j = 0; j < 4; j++) {
            combos[i][j] = 0xFF;
        }
    }
    g_GameFlags |= GAME_FLAG_MENU_LOCK;
    while (EMI_IsReady() == 0) {
        SYS_ThreadWait(1U);
    }
    g_ScriptVarsReq.word = 0;
    g_ScenarioMode       = 1;
}

/* func_801F92DC */
MATCH static void Scene_ModeEnterArea(void) {
    s32  actor_slot;
    s8   next_state;
    u16  selection;
    u16* state0;
    u16* state3;
    u8   slot;

    selection = g_GameAreaId;
    if (selection == 1) {
        Scene_SetupParty(0U);
        if (g_ScriptVars[2] == 0) {
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            actor_slot                  = slot & BYTE_MASK;
            if (actor_slot != GAME_NONE) {
                g_SpawnedActors[actor_slot].header.flags                = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type       = 0x10;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].counter_18 = 2;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].counter_1C = 2;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].vx         = 3;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].selection  = selection;
            }
            state0  = &g_AreaCameraAngle.vz;
            *state0 = *state0 - 0x155;
            goto next_step;
        }
        if (g_ScriptVars[2] == 3) {
            g_PartyActors[3].args[0]     = selection;
            g_PartyActors[3].args[1]     = 4;
            g_PartyActors[3].header.mode = 7;
            state3                       = &g_AreaCameraAngle.vz;
            *state3                      = *state3 + 0x155;
        next_step:
            if (g_ScriptVars[2] != 3) {
                goto after_check;
            }
        } else {
        after_check:
            g_ScriptVars[2]          = 0;
            g_ScenarioState.sub_step = 0;
        }
        g_ScenarioState.step = 0xA;
    }
    Scene_EnterMineWorker();
    if (g_GameAreaId == AREA_ID_DAUNA_MINE_INTRO) {
        if (SYS_TestFlag(g_SceneFlags, 0) == 0) {
            g_AreaDrawFlags = 0;
            SYS_SetFlag(g_SceneFlags, 0U);
            Game_SetScriptActive();
            g_ScenarioState.step = 2;
        }
        if (g_GameCellType == 2) {
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Party_BattlersHide();
        }
    }
    Scene_EnterMineWhelp();
    if (g_GameAreaId == AREA_ID_NO_TEXT_25) {
        g_Actors[0].args[0]      = 2;
        g_Actors[0].args[1]      = 2;
        g_PartyActors[2].args[0] = 1;
        g_PartyActors[2].args[1] = 3;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
        g_ScenarioState.step  = 0xB;
        g_ScenarioState.timer = 20;
        g_AreaDrawFlags       = 0;
    }
    if (g_GameAreaId == AREA_ID_TITLE_INTRO) {
        g_AreaCameraAngle.vx = 256;
        g_AreaCameraAngle.vz = 0;
        g_AreaCameraAngle.vy = 0;
        g_AreaCameraOffsetZ  = 0x100;
        if (SYS_TestFlag(g_SceneFlags, 1) == 0) {
            g_AreaDrawFlags = 0;
            SYS_SetFlag(g_SceneFlags, 1U);
            next_state = 3;
        } else {
            Scene_SetupParty(0U);
            next_state = 9;
        }
        g_ScenarioState.step = next_state;
    }
    g_ScenarioMode = 2;
}

/* func_801F9644 */
MATCH static void Scene_EnterMineWorker(void) {
    s16* timer;
    s32  slot;
    u8   id;

    if (g_GameAreaId == AREA_ID_DAUNA_MINE_WORKER) {
        if (SYS_TestFlag(g_SceneFlags, 2) == 0) {
            g_ScriptVarsReq.word = 0;
            Area_ScrollAdvance(768);
            Area_ScrollStartRoute(0);
            timer                       = &g_AreaCameraAngle.vx;
            *timer                      = (*timer + 0xAA);
            id                          = Actor_FindFreeSpawned();
            slot                        = id & BYTE_MASK;
            g_ScratchPad.cells.bytes[0] = id;
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = *timer - 170;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x40;
            }
            Party_BattlersHide();
            COORD_SET_INT(g_Game.members[0].pos.x, 51);
            COORD_SET_INT(g_Game.members[0].pos.y, 64);
            SYS_SetFlag(g_SceneFlags, 2U);
            return;
        }
        if (SYS_TestFlag(g_SceneFlags, 10) == 0) {
            SYS_SetFlag(g_SceneFlags, 10U);
            Scene_SetupParty(0U);
            g_AreaScrollTargetX            = TO_COORD(38);
            g_AreaScrollTargetCoordY.fixed = TO_COORD(27) + COORD_HALF;
        }
    }
}

/* func_801F9868 */
MATCH static void Scene_EnterMineWhelp(void) {
    s32 slot;
    u8  i;
    u8  free_slot;

    if (g_GameAreaId == AREA_ID_DAUNA_MINE_WHELP) {
        switch (g_GameCellType) {
            case 1:
                if (SYS_TestFlag(g_SceneFlags, 3) == 0) {
                    SND_BGMRequest(3);
                    while (EMI_IsReady() == 0) {
                        SYS_ThreadWait(1U);
                    }
                    g_AreaDrawFlags      = AREA_DRAW_ALL_FLAGS;
                    g_ScriptVarsReq.word = 0;
                    SYS_SetFlag(g_SceneFlags, 3U);
                    Area_ScrollAdvance(1152);
                    g_AreaCameraOffsetZ  = 0x480;
                    g_AreaCameraAngle.vz = 848;
                    Scene_SetupParty(0U);
                    Area_ScrollStartRoute(0);
                    free_slot                   = Actor_FindFreeSpawned();
                    slot                        = free_slot & BYTE_MASK;
                    g_ScratchPad.cells.bytes[0] = free_slot;
                    if (slot != GAME_NONE) {
                        g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 512;
                        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x90;
                        return;
                    }
                } else {
                    u16* pal1;
                    u16* pal2;

                    i    = 0;
                    pal1 = g_AreaPaletteArena[3];
                    pal2 = g_AreaPaletteCopy[3];
                    for (; i < 16; i++) {
                        pal1[i + 0x40] = pal1[i + 0x50];
                        pal2[i + 0x40] = pal2[i + 0x50];
                    }
                    g_GfxPalettePending = 1;
                    if (SYS_TestFlag(g_SceneFlags, 5) == 0) {
                        g_AreaDrawFlags      = AREA_DRAW_ALL_FLAGS;
                        g_ScriptVarsReq.word = 0;
                        Scene_SetupParty(1U);
                        return;
                    }
                    Game_ClearScriptActive();
                    return;
                }
                break;
            case 0:
                g_ScriptVarsReq.word = 0;
                if (SYS_TestFlag(g_SceneFlags, 6) == 0) {
                    g_ScenarioState.step     = 8;
                    g_ScenarioState.sub_step = 0;
                }
                break;
            case 2:
                if (SYS_TestFlag(g_SceneFlags, 8) == 0) {
                    g_ScriptVarsReq.word     = 0;
                    g_ScenarioState.step     = 6;
                    g_ScenarioState.sub_step = 0;
                }
                break;
            case 4:
                if (SYS_TestFlag(g_SceneFlags, 9) == 0) {
                    g_ScriptVarsReq.word     = 0;
                    g_ScenarioState.step     = 6;
                    g_ScenarioState.sub_step = 0;
                }
                break;
        }
    }
}

/* func_801F9B98 */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801F9BD4 */
MATCH static void Scene_ModeIdle(void) {
}

/* func_801F9BDC */
MATCH static void Scene_ModeIdleSlot1(void) {
}

/* PsyQ master volume: the left and right channel levels (SPU_VOL_MAIN_L/R). */

/* func_801F9BE4 */
MATCH static void Scene_RunMinePrologue(void) {
    u16* counter;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            SsSetMVol(0, 0);
            MESSAGE_START_WAIT(MSG_SCENA00_016);
            SND_BGMPlay(6, 0x5A, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.timer    = 0;
            g_ScenarioState.sub_step = 1;
            g_GameFlags |= 0x80;
            break;

        case 1:
            counter = &g_ScenarioState.timer;
            SsSetMVol(*counter, *counter);
            if (*counter < 124) {
                *counter = *counter + 1;
            }
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            SsSetMVol(0x7F, 0x7F);
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Game_SetScriptActive();
            Party_BattlersHide();
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScriptVars[3]          = 1;
            *counter                 = 0;
            g_ScenarioState.sub_step = 2;
            break;

        case 2:
            if (g_ScriptVars[3] != 0x54) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 3;
            break;

        case 3:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA00_017, 4);
            break;

        case 4:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_RequestAreaChange(AREA_ID_DAUNA_MINE_INTRO, TO_COORD(68), TO_COORD(8), FACING_DOWN);
            g_ScenarioState.sub_step = 5;
            break;

        case 5:
            if (g_GameCellType != 2) {
                break;
            }
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 6;
            break;

        case 6:
            if (g_ScriptVars[2] != 0x23) {
                break;
            }
            g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
            if ((g_ScratchPad.cells.bytes[0] & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx + 384;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x60;
            }
            g_ScenarioState.sub_step = 7;
            break;

        case 7:
            if (g_ScriptVars[3] != 0x60) {
                break;
            }
            Game_RequestAreaChange(AREA_ID_TITLE_INTRO, TO_COORD(7), TO_COORD(20), FACING_UP_LEFT);
            g_GameRequestType = GAME_NONE;
            SND_BGMFadeOut(6, 0x5A, 0x40);
            g_ScenarioState.step     = 3;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* func_801F9FB8 */
MATCH static void Scene_RunTitleRailcar(void) {
    u8* state;
    u8  id;

    state = &g_ScenarioState.sub_step;
    switch (*state) {
        case 0:
            if (g_ScriptVars[2] == 0x30) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                id                          = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = id;
                if ((id & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[id].header.flags                            = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx + 448;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0xFF;
                }
                *state = 1;
            }
            break;

        case 1:
            if (g_ScriptVars[2] == 0x35) {
                *state = 2;
            } else if (g_AreaCameraY == 0x4400) {
                g_AreaCameraY = 0x6200;
                g_AreaTileOriginY -= 0x1E;
                g_AreaScrollTargetCoordY.fixed += TO_COORD(-30);
                g_AreaFocus.y.fixed += TO_COORD(-30);
                g_PartyPos.y.fixed += TO_COORD(-30);
                Area_CellRefreshGrid();
            }
            break;

        case 2:
            g_ScriptVars[2] = 0x37;
            *state          = 3;
            break;

        case 3:
            if (g_ScriptVars[2] == 0x38) {
                SND_BGMPlay(2, BGM_CUE_LEVEL_DEFAULT, 0x20);
                Game_RequestAreaChange(AREA_ID_DAUNA_MINE_WORKER, TO_COORD(52), TO_COORD(67), FACING_RIGHT);
                g_ScenarioState.step = 4;
                *state               = 0;
            }
            break;
    }
}

/* func_801FA27C */
MATCH static void Scene_RunMineBlast(void) {
    u8 id;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            SCENARIO_MESSAGE_WAIT(MSG_SCENA00_001, 1);
            break;

        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 2;
            break;

        case 2:
            if (g_ScriptVarsReq.byte != 3) {
                break;
            }
            SCENARIO_MESSAGE_WAIT(MSG_SCENA00_002, 3);
            break;

        case 3:
            if (g_ScriptVarsReq.byte != 4) {
                break;
            }
            MESSAGE_START_WAIT(MSG_SCENA00_003);
            g_ScenarioState.timer    = 304;
            g_ScenarioState.sub_step = 4;
            break;
        case 4: {
            u16* counter;
            u16  count;

            counter = &g_ScenarioState.timer;
            count   = *counter;
            if (count != 0) {
                count--;
                *counter            = count;
                g_AreaCameraOffsetZ = (((304 - count) * 0x57943u) >> 16);
                break;
            }
            g_ScenarioState.sub_step = 5;
            break;
        }

        case 5:
            if (g_ScriptVarsReq.byte != 5) {
                break;
            }
            id                          = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = id;
            if ((id & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[id].header.flags                            = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -842;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x60;
            }
            g_ScenarioState.sub_step = 6;
            break;

        case 6:
            if (g_ScriptVarsReq.byte != 8) {
                break;
            }
            id                          = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = id;
            if ((id & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[id].header.flags                            = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -684;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x20;
            }
            g_ScenarioState.timer    = 512;
            g_ScenarioState.sub_step = 7;
            break;

        case 7: {
            u16* counter;

            counter = &g_ScenarioState.timer;
            if (*counter != 0) {
                g_AreaCameraOffsetZ = ((*counter * 13u) >> 2);
                (*counter)--;
                break;
            }
            g_ScenarioState.sub_step = 8;
            break;
        }

        case 8:
            if (g_ScriptVarsReq.byte != 0xB) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 9;
            break;

        case 9:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            MESSAGE_START_WAIT(MSG_SCENA00_004);
            SND_BGMFadeOut(2, BGM_CUE_LEVEL_DEFAULT, 0x20);
            g_ScenarioState.sub_step = 0xA;
            break;

        case 10:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_RequestAreaChange(AREA_ID_DAUNA_MINE_WHELP, TO_COORD(99), TO_COORD(12), FACING_RIGHT);
            g_ScenarioState.step     = 5;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6C54[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
