/* area044: a second object, set off by its own .rodata. */
#include "area044_13.h"

/* FAKE: the scene event reads stay on the symbol cells; as record members they moved the schedule. */
/* func_801F3740 */
MATCH void Area_MomoTowerRunSwitchBScene(void) {
    u8 state;
    u8 state_type;
    u8 slot;

    state      = g_ScriptVars[3];
    state_type = state & 3;
    slot       = (state & 0x30) >> 4;

    switch (g_SceneEventStep) {
        case 0:
            if (slot == 0) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x17) != 0) {
                    Area_MomoTowerSlidePlatform(FACING_LEFT, 1);
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                    g_ScriptVars[3]  = (g_ScriptVars[3] & 0x0F) | 0x20;
                    g_SceneEventStep = 1;
                    break;
                }
            } else if (slot == 2) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x17) == 0) {
                    Area_MomoTowerSlidePlatform(FACING_RIGHT, 1);
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                    g_ScriptVars[3] &= 0x0F;
                    g_SceneEventStep = 1;
                    break;
                }
            }
            g_SceneEventStep = 10;
            break;

        case 1:
            if (g_PartyActors[1].timer != 0) {
                break;
            }
            Area_MomoTowerUpdatePlatformCells();
            /* fallthrough */
        case 10: {
            s8* step;

            if (state_type == 0) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x17) != 0) {
                    Area_MomoTowerSlidePlatform(FACING_DOWN, 0);
                    g_ScriptVars[3] = (g_ScriptVars[3] & 0xF0) | 2;
                    goto advance;
                }
            } else if (state_type == 2) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x17) == 0) {
                    Area_MomoTowerSlidePlatform(FACING_UP, 0);
                    g_ScriptVars[3] &= 0xF0;
                    goto advance;
                }
            }
            goto tail;
        advance:
            SND_SEPlay((g_SceneEventStep == 1) ? EMI_SE_ID(SND_BANK_AREA, 0x0E) : EMI_SE_ID(SND_BANK_AREA, 1));
            g_SceneEventStep = 11;
        tail:
            step = &g_SaveData.scene_event.step;
            if (*step != 11) {
                if (*step == 1) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
                }
                *step = 20;
            }
        } break;

        case 11:
            if (g_PartyActors[0].timer == 0) {
                Area_MomoTowerUpdatePlatformCells();
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
                g_SceneEventStep = 20;
            }
            break;

        case 20:
            g_SceneEventMode = SCENE_EVENT_NONE;
            g_SceneEventStep = 0;
            Game_ClearScriptActive();
            break;
    }
}
