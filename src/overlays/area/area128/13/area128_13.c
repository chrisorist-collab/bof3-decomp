/* area128: one source file; the bytes show no boundary inside this image. */
#include "area128_13.h"

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(128);

/* Draws the six translucent glow quads of the ring: each spans two ring points and fades from their shade to black where it reaches out along the camera angle. */
/* func_801F2C04 */
MATCH void Area_MachineDockDrawGlowRing(void) {
    POLY_G4* prim;
    s32      quad;
    s32      i;
    s32      depth;
    s32      flag;

    g_AreaSceneMode = 1;
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BATTLE_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256));
    for (quad = 0; quad < AREA128_GLOW_QUAD_COUNT; quad++) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        for (i = 0; i < 2; i++) {
            g_ScratchPadVectors[i].vx = g_AreaMachineDockGlowPoints[g_AreaMachineDockGlowQuads[quad] + i].pos.x;
            g_ScratchPadVectors[i].vy = g_AreaMachineDockGlowPoints[g_AreaMachineDockGlowQuads[quad] + i].pos.y;
            g_ScratchPadVectors[i].vz = g_AreaMachineDockGlowPoints[g_AreaMachineDockGlowQuads[quad] + i].pos.z;
        }
        for (i = 0; i < 2; i++) {
            g_ScratchPadVectors[i + 2].vx = g_AreaMachineDockGlowPoints[g_AreaMachineDockGlowQuads[quad] + i].pos.x +
                                            g_AreaMachineDockGlowReaches[g_AreaMachineDockGlowQuads[quad] + i].radius *
                                                rsin(g_AreaCameraAngle.vz + ANGLE_45) / ONE;
            g_ScratchPadVectors[i + 2].vy = g_AreaMachineDockGlowPoints[g_AreaMachineDockGlowQuads[quad] + i].pos.y +
                                            g_AreaMachineDockGlowReaches[g_AreaMachineDockGlowQuads[quad] + i].radius *
                                                rcos(g_AreaCameraAngle.vz + ANGLE_45) / ONE;
            g_ScratchPadVectors[i + 2].vz = g_AreaMachineDockGlowReaches[g_AreaMachineDockGlowQuads[quad] + i].z;
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        prim->r0 = prim->g0 = prim->b0 = g_AreaMachineDockGlowPoints[g_AreaMachineDockGlowQuads[quad]].shade;
        prim->r1 = prim->g1 = prim->b1 = g_AreaMachineDockGlowPoints[g_AreaMachineDockGlowQuads[quad] + 1].shade;
        prim->r2 = prim->r3 = prim->g2 = prim->g3 = prim->b2 = prim->b3 = 0;
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_G4));
    }
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_BATTLE_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
}

/* func_801F2F84 */
MATCH void Area_AnswerBoardShip(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 0) {
        g_ScriptActor->script_cursor = 11;
        g_ScriptVars[0]              = 15;
        g_ScenarioState.sub_step     = 3;
    } else {
        g_ScenarioState.sub_step = 8;
    }
}

/* func_801F2FD8 */
MATCH void Area_AnswerStartNow(void) {
    if (g_UIMessageChoice == 0) {
        Scene_StartEvent(0x38, 0xA);
        g_UIMessageState.request = MSG_AREA128_START_NOW;
    } else {
        MESSAGE_REQUEST_CLEAR();
    }
}

/* func_801F3030 */
MATCH void Area_MachineDockPlaceActor(void) {
    Actor*       work;
    PartyMember* member;

    work              = SELF(Actor);
    member            = g_Game.current;
    work->pos.x.fixed = TO_COORD_HALF(78);
    work->pos.z.fixed = 0;
    if (member->chr.character_id == CHAR_ID_GARR) {
        work->pos.y.fixed = TO_COORD_HALF(8);
    } else {
        work->pos.y.fixed = TO_COORD(8);
    }
    SELF(Actor)->direction = FACING_UP;
}

/* func_801F307C */
MATCH void Area_SkipIfGarr(void) {
    if (g_Game.current->chr.character_id == CHAR_ID_GARR) {
        g_ScriptState->cursor = (g_ScriptState->cursor + 1);
    }
}

/* func_801F30BC */
MATCH void Area_MachineDockDepartEvent(void) {
    s8* state;

    state = &g_SaveData.scene_event.step;
    switch (*state) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                Scene_SetupParty(6);
                SYS_SetFlag(state + 0x63C, 136);
                goto done;
            }
            break;
        case 10:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                SYS_SetFlag(state + 0x63C, 137);
                Game_RequestAreaChange(AREA_ID_STEEL_BEACH_MAP, TO_COORD(0x2A), TO_COORD(0x1A), FACING_LEFT);
            done:
                g_SaveData.scene_event.mode = 0;
                *state                      = 0;
            }
            break;
    }
}

/* func_801F3184 */
MATCH void Area_MachineDockStartEvent38(void* entity) {
    Actor* actor;

    actor = entity;
    Scene_StartEvent(0x38, 0);
    /* FAKE: preserve the store order. */
    FAKE_ORDER_FENCE();
    actor->script_cursor = actor->script_cursor + 1;
}

/* func_801F31D0 */
MATCH void Area_MachineDockOnLoad(void) {
    if (g_GameArea.last_area_id == AREA_ID_STEEL_BEACH_MAP) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 67);
        SYS_ClearFlag(g_SaveData.scene_event_flags, 66);
        Area_RunBundleObjects();
    }
    if (g_ScenarioState.scenario_id >= SCENARIO_SHISU && SYS_TestFlag(g_SaveData.scene_event_flags, 67)) {
        Area_CellSetCode(31, 57, 0xC0);
        Area_CellSetCode(32, 57, 0xC0);
        Area_CellSetCode(31, 58, 0xA1);
        Area_CellSetCode(32, 58, 0xA1);
    }
}
