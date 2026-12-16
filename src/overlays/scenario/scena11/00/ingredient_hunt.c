/* scena11: ingredient hunt. */
#include "scena11_00.h"
#include "hooks/mods.h"

/* func_801F82D8 */
static void Scene_SetupShalySeed(s32 slot);

/* func_801F7F08 */
MATCH void Scene_IngredientHuntRun(void) {
    u8  index;
    u8* name;
    u32 roll;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_Game.members[0].chr.character_id != CHAR_ID_PECO) {
                g_ScenarioState.sub_step = 0x32;
                break;
            }
            index                       = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = index;
            if (index == 0xFF) {
                break;
            }
            g_SpawnedActors[index].header.flags                      = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type        = 0x34;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.x.fixed = TO_COORD(37);
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.y.fixed = TO_COORD(11);
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.z.fixed = TO_COORD(1280);
            roll                                                     = RANDOM_MASK(0xF);
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.mode = g_SceneTreeDropModes[roll];
            switch (g_SceneTreeDropModes[roll]) {
                case 0:
                    g_ScenarioState.sub_step = 0x32;
                    break;
                case 2:
                    g_ScenarioState.sub_step = 1;
                    break;
                case 4:
                    g_ScenarioState.sub_step = 0x32;
                    break;
                case 5:
                    Scene_SetupShalySeed(g_ScratchPad.cells.bytes[0]);
                    g_ScenarioState.sub_step = 5;
                    break;
            }
            break;
        case 1:
            SELF_SET(&g_Game.members[0]);
            g_GameState = &g_Game.members[0];
            Party_FlashDamage(PARTY_DAMAGE_COLOR_RED);
            Char_HPLose(1, CHAR_ID_PECO);
            UI_MessageRequest(MSG_SYSTEM_STUNG_BY_CATERPILLAR);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 0x32;
            break;
        case 5:
            if ((Item_Add(ITEM_CATEGORY_ITEM, ITEM_SHALY_SEED,
                          HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 9, SOURCE_EVENT, ITEM_CATEGORY_ITEM, ITEM_SHALY_SEED), 0) &
                 BYTE_MASK) == 0) {
                name = Item_GetRecord(ITEM_CATEGORY_ITEM, ITEM_SHALY_SEED);
                strncpy((char*)g_TextVariables[0], (char*)name, 12);
                g_TextVariableNameEnd[0] = 0;
                UI_MessageRequest(MSG_SYSTEM_FOUND_ITEM_NO_ROOM);
                g_GameRequest            = GAME_REQUEST_MESSAGE;
                g_ScenarioState.sub_step = 2;
            } else {
                UI_MessageStartArea(MSG_SCENA11_066);
                g_GameRequest            = GAME_REQUEST_MESSAGE;
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            g_ScenarioState.sub_step = 0x32;
            break;
        case 0x14:
            if (g_Game.members[0].chr.character_id != CHAR_ID_RYU_ADULT) {
                g_ScenarioState.sub_step = 0x32;
                break;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            UI_MessageStartArea(MSG_SCENA11_000);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x15;
            break;
        case 0x15:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Item_Add(ITEM_CATEGORY_ITEM, ITEM_HORSERADISH,
                     HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_EVENT, ITEM_CATEGORY_ITEM, ITEM_HORSERADISH), 0);
            g_ScenarioState.sub_step = 0x32;
            break;
        case 0x32:
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
    }
}

/* func_801F82D8 */
MATCH static void Scene_SetupShalySeed(s32 slot) {
    Actor* work;
    Actor* other;

    SELF_SET(&g_SpawnedActors[slot & BYTE_MASK]);
    Area_SceneSelectRecord(0x18);

    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    SELF(Actor)->rotation     = (SELF(Actor)->rotation + 1);
    SELF(Actor)->scale_flag   = 0;

    work              = SELF(Actor);
    work->tint.rgb.r  = 0;
    other             = SELF(Actor);
    work->vel.z       = 0;
    work->gravity     = -8;
    other->tint.rgb.g = 0;

    SELF(Actor)->tint.rgb.b = 0;
    Script_Select(0xE);

    SELF(Actor)->header.mode = 3;
    SELF(Actor)->header.step = 1;
}
