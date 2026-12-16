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
    SYS_SetFlag(g_MastersMet, 9);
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
    AREA_START_SCRIPT_MASTER_EVENT(9);
}
