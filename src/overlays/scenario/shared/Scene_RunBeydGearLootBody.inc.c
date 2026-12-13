#include "hooks/mods.h"
/* Handles retrieving Beyd's loaned weapon and armor from the Rhapala chest. */
#define SCENE_RUN_BEYD_GEAR_LOOT_BODY(weapon_msg, armor_msg)                                                         \
    switch (g_ScenarioState.sub_step) {                                                                              \
        case 0:                                                                                                      \
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {                                                             \
                g_ScriptVars[0]          = 0x1E;                                                                     \
                g_ScenarioState.sub_step = 1;                                                                        \
            }                                                                                                        \
            break;                                                                                                   \
        case 1: {                                                                                                    \
            u8* progress = g_ScriptVars;                                                                             \
            u8* stored;                                                                                              \
            if (*progress != 0x1F) {                                                                                 \
                break;                                                                                               \
            }                                                                                                        \
            stored = &g_SaveData.characters[7].equip.weapon;                                                         \
            if ((u8)Item_Add(ITEM_CATEGORY_WEAPON, *stored + 1,                                                      \
                             HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_EVENT, ITEM_CATEGORY_WEAPON, *stored + 1), \
                             0) == 0) {                                                                              \
                *progress       = 0x20;                                                                              \
                g_ScriptVars[1] = 0;                                                                                 \
                Game_ClearScriptActive();                                                                            \
                g_ScenarioState.sub_step = 0;                                                                        \
                g_ScenarioState.step     = 0;                                                                        \
            } else {                                                                                                 \
                strncpy((char*)g_TextVariables[0], (char*)Item_GetRecord(ITEM_CATEGORY_WEAPON, (u8)(*stored + 1)),   \
                        ITEM_NAME_LENGTH);                                                                           \
                g_TextVariables[0][ITEM_NAME_LENGTH] = 0;                                                            \
                MESSAGE_START_WAIT(weapon_msg);                                                                      \
                SYS_SetFlag(g_SceneFlags, 0x22);                                                                     \
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));                                                           \
                g_ScenarioState.sub_step = 0x15;                                                                     \
            }                                                                                                        \
            break;                                                                                                   \
        }                                                                                                            \
        case 10:                                                                                                     \
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {                                                             \
                g_ScriptVars[0]          = 0x23;                                                                     \
                g_ScenarioState.sub_step = 0xC;                                                                      \
            }                                                                                                        \
            break;                                                                                                   \
        case 12: {                                                                                                   \
            u8* progress = g_ScriptVars;                                                                             \
            u8* stored;                                                                                              \
            if (*progress != 0x24) {                                                                                 \
                break;                                                                                               \
            }                                                                                                        \
            stored = &g_SaveData.characters[7].equip.armor;                                                          \
            if ((u8)Item_Add(ITEM_CATEGORY_ARMOR, *stored + 1,                                                       \
                             HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_EVENT, ITEM_CATEGORY_ARMOR, *stored + 1),  \
                             0) == 0) {                                                                              \
                *progress       = 0x25;                                                                              \
                g_ScriptVars[1] = 0;                                                                                 \
                Game_ClearScriptActive();                                                                            \
                g_ScenarioState.sub_step = 0;                                                                        \
                g_ScenarioState.step     = 0;                                                                        \
            } else {                                                                                                 \
                strncpy((char*)g_TextVariables[1], (char*)Item_GetRecord(ITEM_CATEGORY_ARMOR, (u8)(*stored + 1)),    \
                        ITEM_NAME_LENGTH);                                                                           \
                g_TextVariables[1][ITEM_NAME_LENGTH] = 0;                                                            \
                MESSAGE_START_WAIT(armor_msg);                                                                       \
                SYS_SetFlag(g_SceneFlags, 0x23);                                                                     \
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));                                                           \
                g_ScenarioState.sub_step = 0x15;                                                                     \
            }                                                                                                        \
            break;                                                                                                   \
        }                                                                                                            \
        case 20:                                                                                                     \
            UI_MessageRequest(MSG_SYSTEM_NOTHING_FOUND);                                                             \
            g_GameRequest            = GAME_REQUEST_MESSAGE;                                                         \
            g_ScenarioState.sub_step = 0x15;                                                                         \
            break;                                                                                                   \
        case 21:                                                                                                     \
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {                                                             \
                g_ScriptVars[0] = 0;                                                                                 \
                g_ScriptVars[1] = 0;                                                                                 \
                Game_ClearScriptActive();                                                                            \
                g_ScenarioState.sub_step = 0;                                                                        \
                g_ScenarioState.step     = 0;                                                                        \
            }                                                                                                        \
            break;                                                                                                   \
    }
