#include "hooks/mods.h"

/* The cell probe of the plchar programs that react to map cells 0xF2 and 0xF8 with the shared PlChar_SpawnActor. */
/* func_801CED1C (plp012, plp015, plp016, plp025, plp026, plp034, plp056), func_801CEE6C (plp478), func_801CF24C (plp578), func_801CF448 (plp278, plp27a), func_801CF468 (plp457), func_801CF664 (plp247), func_801CFA44 (plp257), func_801CFCF8 (plp678), func_801CFF14 (plp467), func_801D02F4 (plp567), func_801D04F0 (plp267) */
MATCH s32 PlChar_PickUpCell(s16 x, s16 y) {
    s32 cell;
    s32 i;
    u32 roll;
    s32 spawn_cue;
    u8* record;

    cell = Area_CellGetCode(x, y) & BYTE_MASK;
    if (cell == 0xF2) {
        if ((Actor_FindFreeSpawned() & BYTE_MASK) != GAME_NONE) {
            PlChar_SpawnActor(0, x, y);
            roll = RANDOM_MASK(0xF);
            if (roll >= 13) {
                spawn_cue = 5;
                if (roll < 15) {
                    spawn_cue = 2;
                }
                if ((g_GameArea.request_flags & 6) && !(RANDOM_MASK(3))) {
                    spawn_cue = (spawn_cue & BYTE_MASK) * CHAR_SPAWN_CUE_SCALE;
                }
                Game_RewardZenny(HOOK_VALUE(HOOK_REWARD_ZENNY, spawn_cue & BYTE_MASK, SOURCE_PICKUP));
                PlChar_SpawnActor(1, x, y);
            }
            SELF(Actor)->param.value = 1;
        }
        Area_CellClear(x, y);
        return 1;
    }
    if (cell == 0xF8) {
        PlChar_SpawnActor(0, x, y);
        record = Item_GetRecord(ITEM_CATEGORY_ITEM, ITEM_HORSERADISH);
        for (i = 0; i < 12; i++) {
            g_TextVariables[0][i] = record[i];
        }
        g_TextVariableNameEnd[0] = 0;
        if (Item_Add(ITEM_CATEGORY_ITEM, ITEM_HORSERADISH,
                     HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_FORAGE, ITEM_CATEGORY_ITEM, ITEM_HORSERADISH), 0) &
            BYTE_MASK) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            UI_MessageRequest(MSG_SYSTEM_FOUND_ITEM);
        } else {
            UI_MessageRequest(MSG_SYSTEM_FOUND_ITEM_NO_ROOM);
        }
        g_GameRequest            = GAME_REQUEST_MESSAGE;
        SELF(Actor)->param.value = 1;
        Area_CellClear(x, y);
        return 1;
    }
    return 0;
}
