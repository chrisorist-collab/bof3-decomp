/* The scene event state: reset, update and idle step. */
#include "engine/game/00/game_00.h"

/* func_801A7C2C */
MATCH void Scene_ResetEventState(void) {
    s32 i;
    s32 index;
    u8  value;

    i                                = 0;
    g_SaveData.unk_10[0]             = 0;
    g_SceneStep[0]                   = SCENE_STEP_UPDATE_EVENT;
    g_SaveData.scene_event.mode      = SCENE_EVENT_NONE;
    g_SaveData.scene_event.step      = 0;
    g_SaveData.scene_event_timer     = 0;
    g_SaveData.scene_event.selection = 0;
    g_SaveData.unk_10[1]             = 0;
    D_801448F0                       = 0;
    do {
        index = i & BYTE_MASK;
        value = s_EventFlagsReset[index];
        i += 1;
        *(&g_SaveData.scene_event_flags[0] + index) = value;
    } while ((i & BYTE_MASK) < 16U);
}

/* func_801A7CAC */
MATCH void Scene_UpdateEvent(void) {
    SYS_DISPATCH_BYTE(g_SceneEvents, g_SaveData.scene_event.mode);
}

/* func_801A7CE8 */
/* Does nothing: the handler of scene event 0. */
/* func_801A7CE8 */
MATCH void Scene_StepIdle(void) {
}
