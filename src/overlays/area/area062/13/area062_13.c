/* area062: one source file; the bytes show no boundary inside this image. */
#include "area062_13.h"
#include "hooks/mods.h"

#define AREA062_EXITS_BYTES        36
#define AREA062_UNK_2_C_BYTES      8
#define AREA062_SETUP_STREAM_BYTES 96
#define AREA062_SCRIPT_0_BYTES     4
#define AREA062_SCRIPT_1_BYTES     36
#define AREA062_SCRIPT_2_BYTES     20
#define AREA062_SCRIPTS_COUNT      3
#define AREA062_AREA_SCRIPTS_COUNT 1

/* func_801F2C04 */
MATCH static void Area_StartPecoEvent(void) {
    Actor* actor;

    actor = g_CurrentActor;
    actor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    if (g_Game.members[0].chr.character_id == CHAR_ID_PECO) {
        Game_SetScriptActive();
        actor                       = g_CurrentActor;
        g_SaveData.scene_event.mode = 0x2A;
        g_SaveData.scene_event.step = 0;
        actor->script_cursor += 1;
    }
}

/* func_801F2C7C */
MATCH void Area_RunFlowerJewelEvent(void) {
    s8* state;
    u8* record;
    u8  i;

    state = &g_SaveData.scene_event.step;
    switch (*state) {
        case 0:
            g_ScriptVars[0] = 0xA;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x0D));
            *state = 1;
            break;

        case 1:
            if (g_ScriptVars[0] == 0xB) {
                record = Item_GetRecord(ITEM_CATEGORY_ITEM, ITEM_FLOWER_JEWEL);
                for (i = 0; i < 12; i++) {
                    g_TextVariables[0][i] = record[i];
                }
                g_TextVariableNameEnd[0] = 0;
                if (Item_Add(ITEM_CATEGORY_ITEM, ITEM_FLOWER_JEWEL,
                             HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_EVENT, ITEM_CATEGORY_ITEM, ITEM_FLOWER_JEWEL),
                             0) &
                    BYTE_MASK) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x06));
                    UI_MessageRequest(MSG_SYSTEM_FOUND_ITEM);
                    SYS_SetFlag(g_SaveData.scene_event_flags, 104);
                } else {
                    UI_MessageRequest(MSG_SYSTEM_FOUND_ITEM_NO_ROOM);
                }
                g_GameRequest               = GAME_REQUEST_MESSAGE;
                g_SaveData.scene_event.step = 2;
            }
            break;

        case 2:
            if (g_GameRequest != *state) {
                Game_ClearScriptActive();
                g_ScriptVars[0]             = 0;
                g_SaveData.scene_event.mode = 0;
                *state                      = 0;
            }
            break;
    }
}

u8 g_AreaExits[AREA062_EXITS_BYTES] = {29,  20, 62, 0, 0, 76, 128, 7,  1,  2, 7, 0,  77, 6,  62, 0, 0, 30,
                                       128, 20, 1,  4, 3, 0,  27,  42, 45, 0, 0, 49, 0,  55, 0,  6, 4, 0};

u8 g_AreaUnk2C[AREA062_UNK_2_C_BYTES] = {65, 3, 135, 2, 103, 8, 0, 0};

u8 g_AreaSetupStream[AREA062_SETUP_STREAM_BYTES] = {
    240, 8,   0,  241, 12, 104, 0,  2,  208, 0, 1,  1, 0,  25,  0,   27, 4,   2,   0,   73, 255, 255, 1,   3,
    2,   201, 0,  1,   1,  0,   25, 0,  27,  4, 2,  0, 72, 255, 255, 2,  254, 254, 240, 8,  1,   17,  1,   80,
    0,   1,   1,  0,   66, 0,   13, 6,  0,   0, 88, 0, 0,  17,  1,   81, 0,   1,   1,   0,  71,  5,   4,   6,
    0,   0,   88, 0,   1,  18,  1,  78, 0,   1, 1,  0, 72, 0,   3,   6,  0,   0,   72,  0,  2,   254, 255, 0};

u8 g_AreaScript0[AREA062_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA062_SCRIPT_1_BYTES] = {202, 0,   255, 201, 1, 244, 8, 0, 0, 235, 14,  1, 0,   0, 233, 0,   0, 0,
                                            0,   248, 0,   255, 0, 233, 0, 0, 0, 40,  248, 0, 255, 0, 162, 230, 0, 0};

u8 g_AreaScript2[AREA062_SCRIPT_2_BYTES] = {160, 0, 244, 8, 0, 0, 161, 10, 14, 1, 0, 1, 232, 5, 250, 5, 20, 8, 0, 230};

u8* g_AreaScripts[AREA062_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2};

PORT(const) Callback g_AreaAreaScripts[AREA062_AREA_SCRIPTS_COUNT] = {Area_StartPecoEvent};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       NULL,
                       NULL,
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       2,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};
