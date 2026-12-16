/* area144: one source file; the bytes show no boundary inside this image. */
#include "area144_13.h"

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(144);

static void Area_DragnierMidpoint(u8 from, u8 to, u8 dest);

/* func_801F2E18 */
static void Area_DragnierInitPanes(void);
static u8   Area_DragnierStepPanes(void);
static void Area_DragnierFadePanes(void);

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C04 */
MATCH static void Area_DragnierPanesUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaDragnierPanesModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Area_DragnierStart(void) {
    Actor* actor;

    actor          = SELF(Actor);
    actor->vars[3] = g_AreaDrawFlags;
    g_AreaDrawFlags =
        AREA_DRAW_SORTED_RECORDS | 0x2 | AREA_DRAW_APPEND_ACTOR_PRIMITIVES | AREA_DRAW_APPEND_AREA_PRIMITIVES;
    Area_DragnierInitPanes();
    g_DragnierElderPaneSoundIndex = 0;
    SELF(Actor)->header.mode++;
}

/* func_801F2CA4 */
MATCH void Area_DragnierFadeWhenSettled(void) {
    if (Area_DragnierStepPanes() == 0) {
        Area_DragnierFadePanes();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2CFC */
MATCH void Area_DragnierWaitPanes(void) {
    if (Area_DragnierStepPanes() == 0) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2D44 */
MATCH void Area_DragnierRestoreDrawFlags(void) {
    Actor* actor;

    actor           = SELF(Actor);
    g_AreaDrawFlags = actor->vars[3];
    actor->header.mode += 1;
}

/* func_801F2D70 */
MATCH void Area_AdvanceMode(void) {
    SELF(Actor)->header.mode += 1;
}

/* func_801F2D90 */
MATCH void Area_DragnierAdvanceMode5(void) {
    SELF(Actor)->header.mode += 1;
}

/* func_801F2DB0 */
MATCH void Area_DragnierAdvanceMode6(void) {
    SELF(Actor)->header.mode += 1;
}

/* func_801F2DD0 */
MATCH void Area_DragnierAdvanceMode7(void) {
    SELF(Actor)->header.mode += 1;
}

/* func_801F2DF0 */
MATCH void Area_DragnierEndPanes(void) {
    Actor_Clear();
    g_ScenarioState.timer = 0;
}

/* Seeds the six light rows, points each at its five projected points and averages the corners of the eight-point star into its six midpoints. */
/* func_801F2E18 */
MATCH static void Area_DragnierInitPanes(void) {
    /* 16 bytes of frame the function never uses. */
    VECTOR unused;
    s32    i;

    for (i = 0; (u16)i < 6; i++) {
        g_LightRows[i].active  = 1;
        g_LightRows[i].timer   = (u16)i * 15;
        g_LightRows[i].step    = 0;
        g_LightRows[i].color.r = 0xF0;
        g_LightRows[i].color.g = 0xF0;
        g_LightRows[i].color.b = 0xF0;
        if ((i & 1) == 0) {
            g_LightRows[i].layer = 3;
        } else {
            g_LightRows[i].layer = 1;
        }
    }

    g_LightRows[0].points[0] = &g_LightPoints[0];
    g_LightRows[0].points[1] = &g_LightPoints[1];
    g_LightRows[0].points[2] = &g_LightPoints[4];
    g_LightRows[0].points[3] = &g_LightPoints[5];
    g_LightRows[0].points[4] = &g_LightPoints[8];
    g_LightRows[0].script    = 1;
    Area_DragnierMidpoint(0, 5, 8);

    g_LightRows[1].points[0] = &g_LightPoints[0];
    g_LightRows[1].points[1] = &g_LightPoints[1];
    g_LightRows[1].points[2] = &g_LightPoints[2];
    g_LightRows[1].points[3] = &g_LightPoints[3];
    g_LightRows[1].points[4] = &g_LightPoints[9];
    g_LightRows[1].script    = 1;
    Area_DragnierMidpoint(0, 3, 9);

    g_LightRows[2].points[0] = &g_LightPoints[2];
    g_LightRows[2].points[1] = &g_LightPoints[0];
    g_LightRows[2].points[2] = &g_LightPoints[6];
    g_LightRows[2].points[3] = &g_LightPoints[4];
    g_LightRows[2].points[4] = &g_LightPoints[10];
    g_LightRows[2].script    = 7;
    Area_DragnierMidpoint(2, 4, 0xA);

    g_LightRows[3].points[0] = &g_LightPoints[2];
    g_LightRows[3].points[1] = &g_LightPoints[3];
    g_LightRows[3].points[2] = &g_LightPoints[6];
    g_LightRows[3].points[3] = &g_LightPoints[7];
    g_LightRows[3].points[4] = &g_LightPoints[11];
    Area_DragnierMidpoint(2, 7, 0xB);

    g_LightRows[3].script    = 5;
    g_LightRows[4].points[0] = &g_LightPoints[4];
    g_LightRows[4].points[1] = &g_LightPoints[5];
    g_LightRows[4].points[2] = &g_LightPoints[6];
    g_LightRows[4].points[3] = &g_LightPoints[7];
    g_LightRows[4].points[4] = &g_LightPoints[12];
    g_LightRows[4].script    = 5;
    Area_DragnierMidpoint(4, 7, 0xC);

    g_LightRows[5].points[0] = &g_LightPoints[3];
    g_LightRows[5].points[1] = &g_LightPoints[1];
    g_LightRows[5].points[2] = &g_LightPoints[7];
    g_LightRows[5].points[3] = &g_LightPoints[5];
    Area_DragnierMidpoint(3, 5, 0xD);
    g_LightRows[5].script    = 3;
    g_LightRows[5].points[4] = &g_LightPoints[13];
}

/* func_801F30CC */
MATCH static void Area_DragnierFadePanes(void) {
    /* FAKE: unused frame, 16 bytes. */
    FAKE_STACK_PADS(u8, 16);
    /* FAKE: the held constants keep their loads ahead of the entry base; plain stores put the base first. */
    u8           one;
    u8           thirty;
    u8           three;
    u8           shade;
    /* FAKE: the stores keep their source order behind one base; plain stores reorder and need a second base. */
    volatile u8* entry;
    u16          i;

    i      = 0;
    one    = 1;
    thirty = 30;
    three  = 3;
    shade  = 240;
    entry  = (u8*)&g_LightRows->color.b;
    for (; i < 6; i++) {
        entry[2]  = one;
        entry[3]  = thirty;
        entry[1]  = three;
        entry[-2] = 0;
        entry[-1] = shade;
        entry[0]  = 0;
        entry += sizeof(LightRow);
    }
}

/* func_801F3124 */
MATCH static void Area_DragnierDrawPane(LightRow* data) {
    POLY_G3* poly;
    u8       half_color;

    GFX_ADD_DITHERED_DRAW_MODE(data->layer, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));

    poly = GFX_CURSOR(POLY_G3);
    SetPolyG3(poly);
    PSX_SET_SEMI_TRANSPARENT(poly);
    *(DVECTOR*)&poly->x0 = *data->points[4];
    *(DVECTOR*)&poly->x1 = *data->points[0];
    *(DVECTOR*)&poly->x2 = *data->points[1];
    setRGB0(poly, data->color.r, data->color.g, data->color.b);
    half_color = data->color.r >> 1;
    poly->r2   = half_color;
    poly->r1   = half_color;
    half_color = data->color.g >> 1;
    poly->g2   = half_color;
    poly->g1   = half_color;
    half_color = data->color.b >> 1;
    poly->b2   = half_color;
    poly->b1   = half_color;
    GFX_AddPrim(data->layer, sizeof(POLY_G3));

    poly = GFX_CURSOR(POLY_G3);
    SetPolyG3(poly);
    PSX_SET_SEMI_TRANSPARENT(poly);
    *(DVECTOR*)&poly->x0 = *data->points[4];
    *(DVECTOR*)&poly->x1 = *data->points[1];
    *(DVECTOR*)&poly->x2 = *data->points[3];
    setRGB0(poly, data->color.r, data->color.g, data->color.b);
    half_color = data->color.r >> 1;
    poly->r2   = half_color;
    poly->r1   = half_color;
    half_color = data->color.g >> 1;
    poly->g2   = half_color;
    poly->g1   = half_color;
    half_color = data->color.b >> 1;
    poly->b2   = half_color;
    poly->b1   = half_color;
    GFX_AddPrim(data->layer, sizeof(POLY_G3));

    poly = GFX_CURSOR(POLY_G3);
    SetPolyG3(poly);
    PSX_SET_SEMI_TRANSPARENT(poly);
    *(DVECTOR*)&poly->x0 = *data->points[4];
    *(DVECTOR*)&poly->x1 = *data->points[3];
    *(DVECTOR*)&poly->x2 = *data->points[2];
    setRGB0(poly, data->color.r, data->color.g, data->color.b);
    half_color = data->color.r >> 1;
    poly->r2   = half_color;
    poly->r1   = half_color;
    half_color = data->color.g >> 1;
    poly->g2   = half_color;
    poly->g1   = half_color;
    half_color = data->color.b >> 1;
    poly->b2   = half_color;
    poly->b1   = half_color;
    GFX_AddPrim(data->layer, sizeof(POLY_G3));

    poly = GFX_CURSOR(POLY_G3);
    SetPolyG3(poly);
    PSX_SET_SEMI_TRANSPARENT(poly);
    *(DVECTOR*)&poly->x0 = *data->points[4];
    *(DVECTOR*)&poly->x1 = *data->points[2];
    *(DVECTOR*)&poly->x2 = *data->points[0];
    setRGB0(poly, data->color.r, data->color.g, data->color.b);
    half_color = data->color.r >> 1;
    poly->r2   = half_color;
    poly->r1   = half_color;
    half_color = data->color.g >> 1;
    poly->g2   = half_color;
    poly->g1   = half_color;
    half_color = data->color.b >> 1;
    poly->b2   = half_color;
    poly->b1   = half_color;
    GFX_AddPrim(data->layer, sizeof(POLY_G3));
}

/* func_801F34FC */
MATCH static u8 Area_DragnierStepPanes(void) {
    MATRIX    world;
    MATRIX    screen;
    Actor*    task;
    LightRow* record;
    u16       i;
    u8        active;

    active = 0;
    Camera_SetMatrix(&world);
    for (i = 0; i < 14; i++) {
        Camera_ProjectPoint((s32*)&g_DragnierPanePoints[i], g_LightPoints + i);
    }
    Camera_SetMatrix(&screen);
    record = g_LightRows;
    for (i = 0; i < 6; record++, i++) {
        if (record->active == 0) {
            continue;
        }
        active = 1;
        switch (record->step) {
            case 0:
                if (record->timer == 0) {
                    SND_SEPlay(g_DragnierPaneSounds[g_DragnierElderPaneSoundIndex]);
                    g_DragnierElderPaneSoundIndex++;
                    if (g_DragnierElderPaneSoundIndex >= 3) {
                        g_DragnierElderPaneSoundIndex = 0;
                    }
                    record->timer = 15;
                    record->step++;
                } else {
                    record->timer--;
                }
                continue;
            case 1:
                record->color.r -= 0x10;
                record->color.b -= 0x10;
                if (record->timer == 10) {
                    task = SELF(Actor);
                    SELF_SET((Actor*)&g_Game);
                    Script_Select(record->script);
                    SELF_SET(task);
                }
                if (--record->timer == 0) {
                    record->timer = 15;
                    record->step++;
                }
                break;
            case 2:
                record->color.g -= 0x10;
                if (--record->timer == 0) {
                    record->active = 0;
                }
                break;
            case 3:
                record->color.g -= 0x8;
                if (--record->timer == 0) {
                    record->active = 0;
                }
                break;
            default:
                continue;
        }
        Area_DragnierDrawPane(record);
    }
    return active;
}

/* func_801F376C */
MATCH static void Area_DragnierMidpoint(u8 from, u8 to, u8 dest) {
    g_DragnierPanePoints[dest].vx = (g_DragnierPanePoints[from].vx + g_DragnierPanePoints[to].vx) >> 1;
    g_DragnierPanePoints[dest].vy = (g_DragnierPanePoints[from].vy + g_DragnierPanePoints[to].vy) >> 1;
    g_DragnierPanePoints[dest].vz = (g_DragnierPanePoints[from].vz + g_DragnierPanePoints[to].vz) >> 1;
}

/* Area_PickSceneScript */
/* func_801F3818 */
MATCH void Area_PickSceneScript(void) {
    if (SYS_TestFlag(g_SceneFlags, 23) == 0) {
        g_ScriptState->script_index = 2;
        g_ScriptState->cursor       = 0xFFFE;
    } else if (SYS_TestFlag(g_SceneFlags, 24) == 0) {
        if (g_Game.members[0].chr.character_id != CHAR_ID_GARR) {
            g_ScriptState->script_index = 3;
        } else {
            g_ScriptState->script_index = 4;
            SYS_SetFlag(g_SceneFlags, 24);
        }
    } else if (SYS_TestFlag(g_SceneFlags, 25) == 0) {
        if (g_Game.members[0].chr.character_id == CHAR_ID_NINA_ADULT) {
            g_ScriptState->script_index = 7;
            SYS_SetFlag(g_SceneFlags, 25);
        } else if (g_Game.members[0].chr.character_id == CHAR_ID_MOMO) {
            g_ScriptState->script_index = 6;
        } else {
            g_ScriptState->script_index = 5;
        }
    } else if (SYS_TestFlag(g_SceneFlags, 26) == 0) {
        if (g_Game.members[0].chr.character_id == CHAR_ID_RYU_ADULT) {
            g_ScriptState->script_index = 0xA;
        } else if (g_Game.members[0].chr.character_id == CHAR_ID_NINA_ADULT) {
            g_ScriptState->script_index = 9;
        } else {
            g_ScriptState->script_index = 8;
        }
    } else if (SYS_TestFlag(g_SceneFlags, 27) == 0) {
        if (g_Game.members[0].chr.character_id == CHAR_ID_RYU_ADULT) {
            g_ScriptState->script_index = 0xD;
            SYS_SetFlag(g_SceneFlags, 27);
        } else {
            g_ScriptState->script_index = 0xC;
        }
    }
    g_ScriptState->cursor = 0xFFFE;
}

/* func_801F3A20 */
MATCH void Area_DragnierWalkToY29Half(void) {
    s32 diff;

    diff = (TO_COORD(29) + COORD_HALF - SELF(Actor)->pos.y.fixed) >> 15;
    if (diff != 0) {
        g_ScriptState->steps = abs(diff);
        if (diff < 0) {
            SELF(Actor)->direction = FACING_UP;
        } else {
            SELF(Actor)->direction = FACING_DOWN;
        }
        Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
    }
}

/* func_801F3AB4 */
MATCH void Area_DragnierSkipIfThirdIsRei(void) {
    if (g_Game.members[2].chr.character_id == CHAR_ID_REI) {
        g_ScriptState->cursor = (g_ScriptState->cursor + 3);
    }
}

/* func_801F3AEC */
MATCH void Area_DragnierSkipIfThirdIsGarr(void) {
    if (g_Game.members[2].chr.character_id == CHAR_ID_GARR) {
        g_ScriptState->cursor = (g_ScriptState->cursor + 3);
    }
}

/* func_801F3B24 */
MATCH void Area_DragnierWalkToY28LockScroll(void) {
    s32 diff;

    diff = (TO_COORD(28) - SELF(Actor)->pos.y.fixed) >> 15;
    if (diff != 0) {
        SELF(Actor)->direction = FACING_UP;
        g_ScriptState->steps   = abs(diff);
        Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
    }
    g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
}

/* func_801F3BAC */
MATCH void Area_DragnierSpawnEffect85(void) {
    u8 slot;

    slot = Actor_FindFreeSpawned();
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0x85;
        g_SpawnedActors[slot].area_slot    = g_CurrentActor - g_Actors;
    } else {
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F3C78 */
MATCH void Area_DragnierSnapPartyAndScroll(void) {
    Actor* work;
    u8     mode;

    work                                 = SELF(Actor);
    g_PartyPos.x.fixed                   = work->pos.x.fixed;
    g_PartyPos.y.fixed                   = work->pos.y.fixed;
    g_PartyPos.z.fixed                   = work->pos.z.fixed;
    mode                                 = g_ScriptState->move_mode;
    g_ScrollActor.script_state.steps     = 1;
    g_ScrollActor.script_state.move_mode = mode;
    Area_SetFacingOffsetX(3);
}

/* func_801F3CE4 */
MATCH void Area_AnswerPickScript(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_ARMED()) {
        g_ScriptVars[0] = 0x23;
    } else {
        g_ScriptVars[0] = 0x1E;
    }
}

/* Area_AnswerDropIn */
/* func_801F3D14 */
MATCH void Area_AnswerDropIn(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        g_ScriptVars[0] = 5;
        Scene_SetupParty(6);
        g_ScenarioState.step     = 7;
        g_ScenarioState.sub_step = 0x14;
    } else {
        Scene_SetupParty(5);
    }
}
