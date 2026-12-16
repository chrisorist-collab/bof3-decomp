/* area134: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area134_13.h"
#include "overlays/area/area134/13/Area_StepSceneModes.h"

static void Area_ZubloRingDraw(s32* center, s32 radius);

static void Area_QuadSpriteStart(void);
static s32  Area_QuadSpritesRun(void);
static void Area_ZubloRingDrawColumn(void);
static void Area_ZubloRingDrawSegment(s32* center, s32 radius, u16 angle, s32 offset_x, s32 offset_y);
u8*         Area_FindFreeEffectRow(void);

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C04 */
#include "overlays/area/shared/Area_RunMode.inc.c"

/* func_801F2C48 */
MATCH static void Area_BlackShipAmmoniteEnterMode1(void) {
    Area_EnterMode1();
}

/* func_801F2C78 */
MATCH static void Area_Row0StepSceneModes(void) {
    Actor* work;

    AREA_STEP_SCENE_MODES(work);
}

/* func_801F2D94 */
MATCH static void Area_Row0AdvanceMode3(void) {
    u8* work;

    work    = Area_AdvanceRow(0);
    work[1] = 3;
    SELF_SET(work);
}

/* func_801F2DE8 */
MATCH static void Area_Row0TestCaughtMode4(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(g_Actors, g_Actors[0].pos.x.fixed, 4);
}

/* func_801F2E68 */
MATCH static void Area_Row0AdvanceMode5(void) {
    u8* work;

    work    = Area_AdvanceRow(0);
    work[1] = 5;
    SELF_SET(work);
}

/* func_801F2EBC */
MATCH static void Area_Row0TestCaughtMode6(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(g_Actors, g_Actors[0].pos.x.fixed, 6);
}

/* func_801F2F3C */
MATCH static void Area_Row0AdvanceMode7(void) {
    u8* work;

    work    = Area_AdvanceRow(0);
    work[1] = 7;
    SELF_SET(work);
}

/* func_801F2F90 */
MATCH static void Area_Row0TestCaughtMode8(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(g_Actors, g_Actors[0].pos.x.fixed, 8);
}

/* func_801F3010 */
MATCH static void Area_Row0AdvanceMode9(void) {
    u8* work;

    work    = Area_AdvanceRow(0);
    work[1] = 9;
    SELF_SET(work);
}

/* func_801F3064 */
MATCH static void Area_Row0TestCaughtMode10(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(g_Actors, g_Actors[0].pos.x.fixed, 0xA);
}

/* func_801F30E4 */
MATCH static void Area_Row0AdvanceMode11(void) {
    u8* work;

    work    = Area_AdvanceRow(0);
    work[1] = 0xB;
    SELF_SET(work);
}

/* func_801F3138 */
MATCH static void Area_Row0TestCaughtMode12(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(g_Actors, g_Actors[0].pos.x.fixed, 0xC);
}

/* func_801F31B8 */
MATCH static void Area_ChaserRestart(void) {
    Actor* work;
    u8*    flag;

    work              = SELF(Actor);
    flag              = &g_ScriptVars[1];
    work->header.mode = 0;
    if (*flag == GAME_NONE || g_ScriptVars[2] == 0x80) {
        *flag = 0;
    }
}

/* func_801F31FC */
MATCH static void Area_BlackShipAmmoniteRow0StepDownToMode14(void) {
    Actor* actor;
    u8*    work;
    s32    i;

    i    = 0;
    work = SELF(u8);
    SELF_SET(&g_Actors[0]);
    actor = &g_Actors[0];
    do {
        actor->pos.y.fixed += 0x4000;
        i++;
    } while ((u8)i < 2);
    work[1] = 0xE;
    SELF_SET(work);
    work[9] = 8;
}

/* func_801F3254 */
MATCH static void Area_Row0HoldThenMode15(void) {
    u8* work;
    u8  timer;

    AREA_TICK_MODE_CHANGE(0xF);
}

/* func_801F328C */
MATCH static void Area_BlackShipAmmoniteRow0StepUpToMode16(void) {
    Actor* actor;
    u8*    work;
    s32    i;

    i    = 0;
    work = SELF(u8);
    SELF_SET(&g_Actors[0]);
    actor = &g_Actors[0];
    do {
        actor->pos.y.fixed += -0x4000;
        i++;
    } while ((u8)i < 4);
    work[1] = 0x10;
    SELF_SET(work);
    work[9] = 8;
}

/* func_801F32E4 */
MATCH static void Area_Row0HoldThenMode17(void) {
    u8* work;
    u8  timer;

    AREA_TICK_MODE_CHANGE(0x11);
}

/* func_801F331C */
MATCH static void Area_BlackShipAmmoniteRow0StepDownToMode18(void) {
    Actor* actor;
    u8*    work;
    s32    i;

    i    = 0;
    work = SELF(u8);
    SELF_SET(&g_Actors[0]);
    actor = &g_Actors[0];
    do {
        actor->pos.y.fixed += 0x4000;
        i++;
    } while ((u8)i < 2);
    work[1] = 0x12;
    SELF_SET(work);
}

/* func_801F3370 */
MATCH static void Area_Row0CountSteps(void) {
    Actor* work;
    u8     step;

    work              = SELF(Actor);
    step              = work->header.step;
    work->header.step = step + 1;
    if (step >= 15) {
        SELF(Actor)->header.mode = 0xD;
    } else {
        SELF(Actor)->header.mode = 0x14;
    }
}

/* func_801F33B8 */
MATCH void Area_DoNothing(void) {
}

/* FAKE: pin the scratchpad base to v0 for the mode branch. */
/* func_801F33C0 */
MATCH static void Area_ChaserRetry(void) {
    FAKE_REG(Actor*, work, "v0");

    if (g_ScriptVars[1] == GAME_NONE || g_ScriptVars[2] == 0x80) {
        work              = SELF(Actor);
        work->header.mode = 0x17;
    } else {
        g_ScriptVars[1] = 0;
        ACTOR_SET_MODE(0);
    }
    SELF(Actor)->header.step = 0;
}

/* func_801F3420 */
MATCH void Area_ClearActor(void) {
    Actor_Clear();
}

/* func_801F3440 */
MATCH void Area_ChaserResolveEscape(void) {
    Actor* actor;
    u8     step;

    actor       = SELF(Actor);
    g_GameState = &g_Game.members[2];
    SELF_SET(&g_Game.members[2].header.flags);
    if (g_Game.members[2].pos.x.fixed > 0x33FFFF) {
        g_ScriptVars[1] = 0xFF;
        step            = 0x14;
    } else {
        g_ScriptVars[1] = 0xFE;
        step            = 0x1E;
    }
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = step;
    SELF_SET(actor);
    Actor_Clear();
}

/* func_801F34DC */
MATCH static void Area_Row0CaughtLeader(void) {
    u8     scene_step = 0x1E;
    Actor* work;
    s32    edge;

    work = SELF(Actor);
    edge = g_Actors->pos.x.fixed;
    SELF_SET(g_Actors);
    g_GameState       = g_Game.members;
    work->pos.x.fixed = g_Game.members[0].pos.x.fixed - edge;
    SELF_SET(work);
    do {
        *(void**)&g_Self = g_Game.members;
        SELF_SET(work);
    } while (0);
    g_ScenarioState.sub_step = scene_step;
    Actor_Clear();
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3560 */
MATCH static void Area_Row1RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaBlackShipAmmoniteRow1ModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F35A4 */
MATCH static void Area_BlackShipAmmoniteRow1EnterMode1(void) {
    Area_EnterMode1();
}

/* Area_Row1StepSceneModes */
/* Area_Row1StepSceneModes */
/* func_801F35D4 */
MATCH static void Area_Row1StepSceneModes(void) {
    Actor* work;

    AREA_STEP_SCENE_MODES(work);
}

/* func_801F36F0 */
MATCH static void Area_Row1AdvanceMode3(void) {
    u8* work;

    work    = Area_AdvanceRow(1);
    work[1] = 3;
    SELF_SET(work);
}

/* func_801F3744 */
MATCH static void Area_Row1TestCaughtMode4(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(&D_80146920, D_80146954.x.fixed, 4);
}

/* func_801F37C4 */
MATCH static void Area_Row1AdvanceMode5(void) {
    u8* work;

    work    = Area_AdvanceRow(1);
    work[1] = 5;
    SELF_SET(work);
}

/* func_801F3818 */
MATCH static void Area_Row1TestCaughtMode6(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(&D_80146920, D_80146954.x.fixed, 6);
}

/* func_801F3898 */
MATCH static void Area_Row1AdvanceMode7(void) {
    u8* work;

    work    = Area_AdvanceRow(1);
    work[1] = 7;
    SELF_SET(work);
}

/* func_801F38EC */
MATCH static void Area_Row1TestCaughtMode8(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(&D_80146920, D_80146954.x.fixed, 8);
}

/* func_801F396C */
MATCH static void Area_Row1AdvanceMode9(void) {
    u8* work;

    work    = Area_AdvanceRow(1);
    work[1] = 9;
    SELF_SET(work);
}

/* func_801F39C0 */
MATCH static void Area_Row1TestCaughtMode10(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(&D_80146920, D_80146954.x.fixed, 0xA);
}

/* func_801F3A40 */
MATCH static void Area_Row1AdvanceMode11(void) {
    u8* work;

    work    = Area_AdvanceRow(1);
    work[1] = 0xB;
    SELF_SET(work);
}

/* func_801F3A94 */
MATCH static void Area_Row1TestCaughtMode12(void) {
    Actor* work;

    AREA_SET_MODE_OR_END(&D_80146920, D_80146954.x.fixed, 0xC);
}

/* func_801F3B14 */
MATCH static void Area_ClearMode(void) {
    SELF(Actor)->header.mode = 0;
}

/* func_801F3B24 */
MATCH static void Area_BlackShipAmmoniteRow1StepDownToMode14(void) {
    Actor* actor;
    u8*    work;
    s32    i;

    i    = 0;
    work = SELF(u8);
    SELF_SET(&g_Actors[1]);
    actor = &g_Actors[1];
    do {
        actor->pos.y.fixed += 0x4000;
        i++;
    } while ((u8)i < 2);
    work[1] = 0xE;
    SELF_SET(work);
    work[9] = 8;
}

/* func_801F3B7C */
MATCH static void Area_Row1HoldThenMode15(void) {
    u8* work;
    u8  timer;

    AREA_TICK_MODE_CHANGE(0xF);
}

/* func_801F3BB4 */
MATCH static void Area_BlackShipAmmoniteRow1StepUpToMode16(void) {
    Actor* actor;
    u8*    work;
    s32    i;

    i    = 0;
    work = SELF(u8);
    SELF_SET(&g_Actors[1]);
    actor = &g_Actors[1];
    do {
        actor->pos.y.fixed += -0x4000;
        i++;
    } while ((u8)i < 4);
    work[1] = 0x10;
    SELF_SET(work);
    work[9] = 8;
}

/* func_801F3C0C */
MATCH static void Area_Row1HoldThenMode17(void) {
    u8* work;
    u8  timer;

    AREA_TICK_MODE_CHANGE(0x11);
}

/* func_801F3C44 */
MATCH static void Area_BlackShipAmmoniteRow1StepDownToMode18(void) {
    Actor* actor;
    u8*    work;
    s32    i;

    i    = 0;
    work = SELF(u8);
    SELF_SET(&g_Actors[1]);
    actor = &g_Actors[1];
    do {
        actor->pos.y.fixed += 0x4000;
        i++;
    } while ((u8)i < 2);
    work[1] = 0x12;
    SELF_SET(work);
}

/* func_801F3C98 */
MATCH static void Area_Row1CountSteps(void) {
    u8 step;

    step                     = SELF(Actor)->header.step;
    SELF(Actor)->header.step = step + 1;
    if (step >= 0xF) {
        SELF(Actor)->header.mode = 0xD;
    } else {
        if (g_ScriptVars[1] == GAME_NONE || g_ScriptVars[2] == 0x80) {
            /* FAKE: pin the scratchpad base to v0 for the mode store. */
            FAKE_REG(Actor*, work, "v0");
            work              = SELF(Actor);
            work->header.mode = 0x17;
        } else {
            g_ScriptVars[1] = 0;
            ACTOR_SET_MODE(0);
        }
        SELF(Actor)->header.step = 0;
    }
}

/* func_801F3D38 */
MATCH static void Area_Row1DoNothing(void) {
}

/* func_801F3D40 */
MATCH static void Area_Row1DoNothing2(void) {
}

/* func_801F3D48 */
MATCH static void Area_Row1ClearActor(void) {
    Actor_Clear();
}

/* func_801F3D68 */
MATCH static void Area_Row1ClearActor2(void) {
    Actor_Clear();
}

/* func_801F3D88 */
MATCH static void Area_Row1CaughtLeader(void) {
    Actor* work;
    void*  address;
    s32*   edge_address;
    s32    edge;

    work         = SELF(Actor);
    address      = D_801468BC;
    edge_address = address;
    edge         = edge_address[0];
    SELF_SET(g_Actors);
    address           = g_Game.members;
    g_GameState       = g_Game.members;
    work->pos.x.fixed = g_Game.members[0].pos.x.fixed - edge;
    SELF_SET(work);
    *(void**)&g_Self = address;
    SELF_SET(work);
    g_ScenarioState.sub_step = 0x1E;
    Actor_Clear();
}

/* func_801F3E0C */
/* Shared code, placed here for link order. */
#define AREA_DISPATCH_MODE_HANDLERS g_AreaBlackShipAmmoniteChaserModeHandlers
#include "overlays/area/shared/Area_DispatchMode.inc.c"

/* func_801F3E50 */
MATCH static void Area_WaitPressRight(void) {
    if (g_PadStates[0].held == (PADLup | PADLright) || g_PadStates[0].held == (PADLright | PADLdown) ||
        g_PadStates[0].held == PADLright) {
        SELF(Actor)->header.mode = 1;
    }
}

/* func_801F3E8C */
MATCH static void Area_ChaserRollWatch(void) {
    Actor* actor;
    u8*    state;

    state = &g_ScriptVars[1];
    if (*state == 0xFE) {
        Actor_Clear();
    }
    actor          = SELF(Actor);
    g_Game.current = (PartyMember*)&D_80146110;
    SELF_SET(&D_80146110);
    if (g_Game.members[2].pos.x.fixed > 0x33FFFF) {
        *state                   = 0xFF;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.sub_step = 0x14;
        SELF_SET(actor);
        Actor_Clear();
    } else {
        SELF_SET(actor);
        *state                   = g_AreaBlackShipAmmoniteChaserRolls[RANDOM_MASK(0xF)];
        SELF(Actor)->header.mode = 2;
    }
}

/* func_801F3F78 */
MATCH static void Area_ChaserWatchInput(void) {
    u8*    state;
    Actor* actor;
    u8*    p;
    u8     val;

    state = &g_ScriptVars[1];
    if (*state == 0xFE) {
        Actor_Clear();
    }
    actor          = SELF(Actor);
    g_Game.current = (PartyMember*)&D_80146110;
    SELF_SET(&D_80146110);
    if (g_Game.members[2].pos.x.fixed > 0x33FFFF) {
        *state                   = 0xFF;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.sub_step = 0x14;
        SELF_SET(actor);
        Actor_Clear();
        return;
    }
    SELF_SET(actor);
    if (*state == 0) {
        SELF(Actor)->timer       = g_AreaBlackShipAmmoniteChaserRolls[0x10 + (RANDOM_MASK(0xF))];
        SELF(Actor)->header.mode = 3;
        return;
    }
    if (g_PadStates[0].held == (PADLup | PADLright) || g_PadStates[0].held == (PADLright | PADLdown) ||
        g_PadStates[0].held == PADLright) {
        p   = &g_ScriptVars[2];
        val = *p;
        *p  = val + 1;
        if (val < 0x10) {
            return;
        }
        *p = 0x80;
        Actor_Clear();
    }
}

/* func_801F40C8 */
MATCH static void Area_ChaserPauseWait(void) {
    Actor* actor;
    u8*    state;

    state = &g_ScriptVars[1];
    if (*state == 0xFE) {
        Actor_Clear();
    }
    actor          = SELF(Actor);
    g_Game.current = (PartyMember*)&D_80146110;
    SELF_SET(&D_80146110);
    if (g_Game.members[2].pos.x.fixed > 0x33FFFF) {
        *state                   = 0xFF;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.sub_step = 0x14;
        SELF_SET(actor);
        Actor_Clear();
    } else {
        SELF_SET(actor);
        if (SELF(Actor)->timer-- == 0) {
            g_ScenarioState.timer    = 0;
            SELF(Actor)->header.mode = 1;
        }
    }
}

/* func_801F41B0 */
MATCH static void Area_ChaserClearActor(void) {
    Actor_Clear();
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F41D0 */
MATCH static void Area_RunQuadEmitter(void) {
    SYS_DISPATCH_BYTE(g_AreaBlackShipAmmoniteQuadEmitterModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F4214 */
MATCH static void Area_QuadEmitterInit(void) {
    s32 count;

    if (g_AreaBlackShipAmmoniteQuadEmitterCount == 0) {
        Area_ClearWorkColumn();
    }
    SELF(Actor)->timer                      = 128;
    count                                   = g_AreaBlackShipAmmoniteQuadEmitterCount + 1;
    g_AreaBlackShipAmmoniteQuadEmitterCount = count;
    SELF(Actor)->vars[3]                    = count;
    SELF(Actor)->header.mode += 1;
}

/* func_801F4288 */
MATCH static void Area_QuadEmitterRun(void) {
    u8 timer;

    if (!(SELF(Actor)->timer & 0x3)) {
        Area_QuadSpriteStart();
    }
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if (!(timer & BYTE_MASK)) {
        SELF(Actor)->header.mode += 1;
    }
    Area_QuadSpritesRun();
}

/* func_801F4310 */
MATCH static void Area_QuadEmitterEnd(void) {
    if (!(Area_QuadSpritesRun() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F4344 */
MATCH static void Area_RunZubloRing(void) {
    SYS_DISPATCH_BYTE(g_AreaBlackShipAmmoniteRingModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F4388 */
MATCH void Area_ZubloRingStart(void) {
    Actor* work;
    Actor* work2;
    s32    x;
    s32    y;
    s32    z;

    Area_ClearWorkColumn();
    work        = SELF(Actor);
    x           = work->pos.x.fixed;
    y           = work->pos.y.fixed;
    z           = work->pos.z.fixed;
    work->timer = 64;
    work2       = SELF(Actor);
    /* FAKE: indexed stores across gravity and active_flags preserve the coordinate load order. */
    Area_InitZubloRingWork(work, 0x1000000);
    work->vel.x   = x;
    work->vel.y   = y;
    work->vel.z   = z;
    work->args[1] = z;
    work2->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 8));
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ZubloRingGrow.inc.c"

#include "overlays/area/shared/Area_ZubloRingFade.inc.c"

/* func_801F44C0 */
MATCH void Area_ZubloRingFade(void) {
    AREA_ZUBLO_RING_FADE(Area_ZubloRingDrawColumn);
}

/* func_801F453C */
MATCH static void Area_ZubloRingClearActor(void) {
    Actor_Clear();
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F455C */
MATCH static void Area_RunAmmoniteSpin(void) {
    SYS_DISPATCH_BYTE(g_AreaBlackShipAmmoniteSpinModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F45A0 */
MATCH static void Area_BlackShipAmmoniteSeedVelocity(void) {
    Actor* work;
    s32    sample_y;

    work        = SELF(Actor);
    work->vel.x = work->pos.x.fixed + TO_COORD(-1);
    sample_y    = work->pos.y.fixed + TO_COORD(-1);
    work->vel.y = sample_y;
    {
        Coord x = {work->vel.x};
        Coord y = {sample_y};

        work->vel.z = Area_HeightSample(x.fixed, y.fixed) << 0x10;
    }
    work->args[1]      = 0;
    SELF(Actor)->timer = 10;
    SELF(Actor)->header.mode += 1;
}

/* func_801F4624 */
MATCH void Area_TurnSpinEffect(void) {
    Actor* work;
    Actor* work2;
    Actor* work3;
    u8     count;

    work = SELF(Actor);
    Area_ZubloRingDraw(&work->vel.x, work->args[1]);
    work2 = SELF(Actor);
    work->args[1] += 0x1199;
    count        = (work2->timer - 1);
    work2->timer = count;
    if (count == 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 15));
        work3 = SELF(Actor);
        work3->header.mode++;
    }
}

/* func_801F46AC */
MATCH static void Area_AmmoniteClearActor(void) {
    Actor_Clear();
}

/* func_801F46CC */
MATCH static void Area_AmmoniteClearActor2(void) {
    Actor_Clear();
}

/* func_801F46EC */
MATCH static void Area_QuadSpriteDraw(AreaQuadSprite* sprite) {
    DVECTOR   screen;
    u16       size[2];
    s32*      object;
    POLY_FT4* prim;
    u8        shade;

    object = &sprite->origin.x;
    prim   = GFX_CURSOR(POLY_FT4);

    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);

    Camera_ProjectPoint(object, &screen);
    size[0] = sprite->half_size;
    size[1] = sprite->half_size;
    Game_ProjectWorldPoint(object, size, size);

    setXY4(prim, screen.vx - ((s16)size[0] >> 1), screen.vy - ((s16)size[1] >> 1),
           (screen.vx - ((s16)size[0] >> 1)) + size[0], screen.vy - ((s16)size[1] >> 1),
           screen.vx - ((s16)size[0] >> 1), (screen.vy - ((s16)size[1] >> 1)) + size[1],
           (screen.vx - ((s16)size[0] >> 1)) + size[0], (screen.vy - ((s16)size[1] >> 1)) + size[1]);
    setUV4(prim, 224u, 48u, 255u, 48u, 224u, 79u, 255u, 79u);
    setClut(prim, 160, STAGE_PALETTE_Y + 3);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
    shade       = sprite->shade;
    prim->b0    = shade;
    prim->g0    = shade;
    prim->r0    = shade;

    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* func_801F48B0 */
MATCH static void Area_QuadSpriteStart(void) {
    AreaQuadSprite* record;

    record = (AreaQuadSprite*)Area_FindFreeEffectRow();
    if (record == NULL) {
        return;
    }
    record->active    = SELF(Actor)->vars[3];
    record->stage     = 0;
    record->count     = 0;
    record->shade     = 0x80;
    record->half_size = 0x80;
    record->origin.x  = SELF(Actor)->pos.x.fixed;
    record->origin.y  = SELF(Actor)->pos.y.fixed;
    record->origin_z  = 0;
    record->vx        = 0x1800;
    record->vy        = 0;
    record->vz        = 0;
}

/* func_801F4938 */
MATCH u8* Area_FindFreeEffectRow(void) {
    u8* p;
    u8  i;

    p = (u8*)AREA_QUAD_SPRITES;
    for (i = 0; i < 32; i++) {
        if (p[0] == 0) {
            return p;
        }
        p += 0x28;
    }
    return NULL;
}

/* Shared code, placed here for link order. */
#include "shared/Area_ClearWorkColumn.inc.c"

/* Steps the quad sprites whose owner byte is the acting row: grow, fade, shrink, then free. */
/* func_801F49A0 */
MATCH static s32 Area_QuadSpritesRun(void) {
    MATRIX          matrix;
    AreaQuadSprite* work;
    u8              found;
    u8              i;

    Camera_SetMatrix(&matrix);
    found = 0;
    work  = AREA_QUAD_SPRITES;
    i     = 0;
    do {
        if (work->active != SELF(Actor)->vars[3]) {
            goto next;
        }
        found = 1;
        switch (work->stage) {
            case 0:
                work->half_size += 4;
                if ((work->count += 1) == 8) {
                    work->stage += 1;
                }
                break;
            case 1:
                work->shade -= 8;
                if ((work->count += 1) == 16) {
                    work->stage += 1;
                }
                break;
            case 2:
                work->half_size -= 16;
                if ((work->count += 1) == 24) {
                    work->stage += 1;
                }
                break;
            case 3:
                work->half_size -= 16;
                if ((work->count += 1) == 32) {
                    work->active = 0;
                }
                break;
        }
        work->origin.x += work->vx;
        work->half_size += 8;
        work->origin.y += work->vy;
        {
            Coord sample_x = {work->origin.x};
            Coord sample_y = {work->origin.y};

            work->origin_z = TO_COORD(Area_HeightSample(sample_x.fixed, sample_y.fixed));
        }
        Area_QuadSpriteDraw(work);
    next:
        work++;
        i++;
    } while ((i & BYTE_MASK) < 32);
    return found;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_DrawRingColumn.inc.c"

/* func_801F4B6C */
MATCH static void Area_ZubloRingDrawColumn(void) {
    AREA_DRAW_RING_COLUMN(192);
}

/* func_801F4E64 */
MATCH static void Area_ZubloRingDraw(s32* center, s32 radius) {
    u8  scratch[32];
    s32 i;
    s32 index;

    Camera_SetMatrix(scratch);
    i = 0;
    do {
        index = i & BYTE_MASK;
        Area_ZubloRingDrawSegment(center, radius, (index << 10), D_801F5848[index], D_801F5858[index]);
        i += 1;
    } while (((i & BYTE_MASK)) < 4u);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ZubloRingDrawSegment.inc.c"

/* D_801F5724 */
u8 g_AreaBlackShipAmmoniteChaserRolls[32] = {0x03, 0x04, 0x04, 0x05, 0x03, 0x05, 0x04, 0x04, 0x04, 0x03, 0x04,
                                             0x04, 0x05, 0x05, 0x04, 0x05, 0x1E, 0x1E, 0x3C, 0x3C, 0x3C, 0x3C,
                                             0x1E, 0x1E, 0x1E, 0x3C, 0x3C, 0x3C, 0x28, 0x28, 0x28, 0x28};

/* D_801F5744 */
Callback g_AreaModeHandlers[24]                       = {Area_BlackShipAmmoniteEnterMode1,
                                                         Area_Row0StepSceneModes,
                                                         Area_Row0AdvanceMode3,
                                                         Area_Row0TestCaughtMode4,
                                                         Area_Row0AdvanceMode5,
                                                         Area_Row0TestCaughtMode6,
                                                         Area_Row0AdvanceMode7,
                                                         Area_Row0TestCaughtMode8,
                                                         Area_Row0AdvanceMode9,
                                                         Area_Row0TestCaughtMode10,
                                                         Area_Row0AdvanceMode11,
                                                         Area_Row0TestCaughtMode12,
                                                         Area_ChaserRestart,
                                                         Area_BlackShipAmmoniteRow0StepDownToMode14,
                                                         Area_Row0HoldThenMode15,
                                                         Area_BlackShipAmmoniteRow0StepUpToMode16,
                                                         Area_Row0HoldThenMode17,
                                                         Area_BlackShipAmmoniteRow0StepDownToMode18,
                                                         Area_Row0CountSteps,
                                                         Area_DoNothing,
                                                         Area_ChaserRetry,
                                                         Area_ClearActor,
                                                         Area_ChaserResolveEscape,
                                                         Area_Row0CaughtLeader};
/* D_801F57A4 */
Callback g_AreaBlackShipAmmoniteRow1ModeHandlers[24]  = {Area_BlackShipAmmoniteRow1EnterMode1,
                                                         Area_Row1StepSceneModes,
                                                         Area_Row1AdvanceMode3,
                                                         Area_Row1TestCaughtMode4,
                                                         Area_Row1AdvanceMode5,
                                                         Area_Row1TestCaughtMode6,
                                                         Area_Row1AdvanceMode7,
                                                         Area_Row1TestCaughtMode8,
                                                         Area_Row1AdvanceMode9,
                                                         Area_Row1TestCaughtMode10,
                                                         Area_Row1AdvanceMode11,
                                                         Area_Row1TestCaughtMode12,
                                                         Area_ClearMode,
                                                         Area_BlackShipAmmoniteRow1StepDownToMode14,
                                                         Area_Row1HoldThenMode15,
                                                         Area_BlackShipAmmoniteRow1StepUpToMode16,
                                                         Area_Row1HoldThenMode17,
                                                         Area_BlackShipAmmoniteRow1StepDownToMode18,
                                                         Area_Row1CountSteps,
                                                         Area_Row1DoNothing,
                                                         Area_Row1DoNothing2,
                                                         Area_Row1ClearActor,
                                                         Area_Row1ClearActor2,
                                                         Area_Row1CaughtLeader};
/* D_801F5804 */
Callback g_AreaBlackShipAmmoniteChaserModeHandlers[5] = {
    Area_WaitPressRight, Area_ChaserRollWatch, Area_ChaserWatchInput, Area_ChaserPauseWait, Area_ChaserClearActor};

/* D_801F5818 */
s32 g_AreaBlackShipAmmoniteQuadEmitterCount = 0;

/* D_801F581C */
Callback g_AreaBlackShipAmmoniteQuadEmitterModeHandlers[3] = {Area_QuadEmitterInit, Area_QuadEmitterRun,
                                                              Area_QuadEmitterEnd};
/* D_801F5828 */
Callback g_AreaBlackShipAmmoniteRingModeHandlers[4] = {Area_ZubloRingStart, Area_ZubloRingGrow, Area_ZubloRingFade,
                                                       Area_ZubloRingClearActor};
/* D_801F5838 */
Callback g_AreaBlackShipAmmoniteSpinModeHandlers[4] = {Area_BlackShipAmmoniteSeedVelocity, Area_TurnSpinEffect,
                                                       Area_AmmoniteClearActor, Area_AmmoniteClearActor2};
