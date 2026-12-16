/* area121: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area121_14.h"

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

/* func_801F2C3C */
MATCH void Area_SteelBeachUpdateCamera(void) {
    SYS_DISPATCH_BYTE(g_AreaSteelBeachMapCameraStepHandlers, SELF(Actor)->vars[1]);
}

/* func_801F2C80 */
MATCH void Area_SteelBeachCameraStart(void) {
    g_AreaCameraOffsetZ  = -0x424;
    SELF(Actor)->vars[1] = 1;
    g_ScriptState->cursor -= 2;
}

/* func_801F2CBC */
MATCH void Area_SteelBeachCameraApproach(void) {
    if (g_AreaCameraOffsetZ < 0x5DC) {
        g_AreaCameraOffsetZ += 0x40;
        g_ScriptState->cursor -= 2;
    } else {
        g_AreaCameraOffsetZ  = 0x5DC;
        SELF(Actor)->vars[1] = 0;
    }
    g_AreaCameraRefreshCount = 2;
}

/* func_801F2D30 */
MATCH void Area_SteelBeachTriggerScenarioStep4(void) {
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    g_CurrentActor->script_index  = 0;
    g_CurrentActor->script_cursor = 0;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x17));
    Game_SetScriptActive();
    *g_ScriptVars            = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 4;
}

/* func_801F2DC0 */
MATCH void Area_SteelBeachSpawnEffectBA(void) {
    s32           actor_slot;
    SpawnedActor* slot;

    actor_slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_slot == GAME_NONE) {
        return;
    }
    slot               = &g_SpawnedActors[actor_slot];
    slot->header.flags = ACTOR_FLAG_IN_USE;
    slot->type         = 0xBA;
}

/* func_801F2E1C */
MATCH void Area_SteelBeachShowRequestMessage(void) {
    s32 i;
    u16 seed;
    s8* step;
    u8* counter;

    step = &g_SaveData.scene_event.step;
    switch (*step) {
        case 0:
            Game_SetScriptActive();
            seed = g_GameArea.request_area_id;
            for (i = 0; i < 4; i++) {
                if (seed == g_AreaSteelBeachMapRequestAreas[i]) {
                    break;
                }
            }
            MESSAGE_START_WAIT((s16)(i + 1));
            counter = (u8*)&g_SaveData.scene_event.step;
            *counter += 1;
            break;

        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode      = 0;
                *step                            = 0;
                g_SaveData.scene_event.selection = 0;
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunCellTypeStep.inc.c"

/* func_801F2F04 */
MATCH void Area_RunCellTypeStep(void) {
    AREA_RUN_CELL_TYPE_STEP(g_AreaSteelBeachMapCellTypeStepHandlers);
}
