#include "engine/game/00/game_00.h"

typedef enum SceneMasterStep {
    SCENE_MASTER_LOAD         = 0,
    SCENE_MASTER_INIT         = 1,
    SCENE_MASTER_RUN          = 2,
    SCENE_MASTER_RELOAD_PARTY = 3,
    SCENE_MASTER_WAIT_EXIT    = 4,
    SCENE_MASTER_WAIT_SCENE   = 5,
} SceneMasterStep;

/* FAKE: the step dispatch and its two pointer increments keep the symbol spelling; the record member moved them. */
/* func_801A7CF0 */
MATCH void UI_PanelOpenMaster(void) {
    switch (g_SaveData.scene_event.step) {
        case SCENE_MASTER_LOAD:
            g_AreaWalkFlags |= AREA_WALK_BUSY_ALL;
            EMI_ArchiveLoad(EMI_SLOT_SISYOU);
            {
                s8* state = &g_SaveData.scene_event.step;
                *state    = *state + 1;
            }
            return;
        case SCENE_MASTER_INIT:
            if (EMI_IsReady() != 0) {
                GFX_PaletteCopy(2U);
                func_801D0C18();
                {
                    s8* state = &g_SaveData.scene_event.step;
                    *state    = *state + 1;
                }
            }
            return;
        default:
            return;
        case SCENE_MASTER_RUN:
            Menu_UpdateMaster();
            return;
        case SCENE_MASTER_RELOAD_PARTY:
            g_EmiStreamFlags = 0x20;
            EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PL);
            g_SaveData.scene_event.step = g_SaveData.scene_event.step + 1;
            return;
        case SCENE_MASTER_WAIT_EXIT:
            if (EMI_IsReady() != 0) {
                g_AreaWalkFlags &= ~AREA_WALK_BUSY_ALL;
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode      = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step      = SCENE_MASTER_LOAD;
                g_SaveData.scene_event.selection = 0;
                return;
            }
            break;
        case SCENE_MASTER_WAIT_SCENE:
            if (g_AreaSceneMode == 2) {
                g_SaveData.scene_event.step = SCENE_MASTER_LOAD;
            }
            break;
    }
}
