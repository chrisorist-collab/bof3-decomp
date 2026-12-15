/* area098: code that recurs in other area overlays. */
#include "area098_13.h"

#include "overlays/area/shared/Area_DrawSpinTriangle.inc.c"

/* func_801F5580 */
MATCH static void Area_DrawSpinTriangle(const SpinEffect* spin) {
    Area_DrawSpinTriangleOn(spin, 2);
}

/* Shared code, placed here for link order. */
#include "shared/Area_InitSpin.inc.c"

#include "overlays/area/shared/Area_DrawSlotRecords.inc.c"

/* func_801F5940 */
MATCH void Area_DeisBurstDrawShards(void) {
    AREA_DRAW_SLOT_RECORDS(Area_DrawSpinTriangle);
}

/* func_801F59F4 */
MATCH void Area_AnswerSetFlag9(void) {
    MESSAGE_REQUEST_CLEAR();
    SYS_SetFlag(D_8014554C, 9);
    if (MENU_SELECTION_IDLE()) {
        g_ScriptVars[1] = 0;
    } else {
        SYS_SetFlag(g_SceneFlags, 26);
        g_ScriptVars[1] = 1;
    }
}

/* Area_AnswerMasterSubStep3 */
/* func_801F5A68 */
MATCH void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_AnswerMasterSubStep5 */
/* func_801F5A98 */
MATCH void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F5AC8 */
MATCH void Area_AnswerDeisComeBackSometime(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA098_COME_BACK_SOMETIME);
}

/* func_801F5B0C */
MATCH void Area_AnswerComeBackSometime(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA098_COME_BACK_SOMETIME);
}

/* func_801F5B50 */
MATCH void Area_StartEvent2D(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x2D, 0);
    }
}

/* func_801F5BA0 */
MATCH void Area_DeisSpawnType37(void) {
    SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
    if (SELF(Actor)->param.actor_slot == GAME_NONE) {
        return;
    }
    g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags   = ACTOR_FLAG_IN_USE;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].type           = 0x37;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.x.fixed    = SELF(Actor)->pos.x.fixed;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.y.fixed    = SELF(Actor)->pos.y.fixed;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.z.fixed    = SELF(Actor)->pos.z.fixed;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].script_section = 0x11D;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].area_slot      = 0;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].owner_slot     = 0;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].draw_layer     = 2;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].layer          = 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
}

/* func_801F5DD0 */
MATCH void Area_DeisInitCells(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        Area_CellSetCode(i + 4, 5, 0x50);
    }
}

/* func_801F5E1C */
MATCH void Area_ChangeAreaEvent(void) {
    s8* flag;

    flag = &g_SaveData.scene_event.step;
    if (*flag == 0 && g_GameRequest != GAME_REQUEST_MESSAGE) {
        g_SaveData.return_point.x       = g_Game.members[0].pos.x.fixed;
        g_SaveData.return_point.y       = g_Game.members[0].pos.y.fixed;
        g_SaveData.return_point.area_id = g_GameArea.area_id;
        Game_RequestAreaChange(AREA_ID_DEIS_ROOM, TO_COORD(56), TO_COORD(44), FACING_UP);
        Game_ClearScriptActive();
        g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
        *flag                       = 0;
    }
}

/* func_801F5EBC */
MATCH s32 Area_DeisStartMasterEvent(void) {
    /* FAKE: the product needs the retail temporary registers. */
    FAKE_REG(s32, step, "v1");
    FAKE_REG(s32, part, "a0");
    s32    request;
    Actor* record1;
    Actor* record2;
    /* FAKE: pin carries the record row in a1 so the difference recycles
     * into it (subu a1,a1,v1). */
    FAKE_REG(Actor*, record, "a1");
    /* FAKE: pin carries the g_Actors row in v1; unpinned the address
     * materialization sinks and the schedule breaks. */
    FAKE_REG(sptr, base, "v1");

    Game_SetScriptActive();
    record1               = g_ScriptActor;
    request               = 4;
    record1->header.mode  = request;
    record2               = g_ScriptActor;
    base                  = (sptr)g_Actors;
    record2->script_index = 0;
    /* FAKE: a block boundary keeps the g_Actors row materialized before the unk_77
     * store. */
    FAKE_ORDER_FENCE();
    record                = g_ScriptActor;
    record->script_cursor = 0;
    AREA_WRITE_SCRIPT_RECORD_INDEX(record, base, part, step);
    step                             = 9;
    g_SaveData.scene_event.mode      = request;
    g_SaveData.scene_event.selection = step;
    return 0;
}
