/* The victory screen: the experience and zenny split, the item drops and the step to the level-up panel. */
#include "batl_end_00.h"
#include "hooks/mods.h"

static u8  Battle_CountExpShareMembers(void);
static s32 Battle_HasMidasStone(void);

/* func_801EEC58 */
MATCH void Battle_DispatchVictoryStep(void) {
    SYS_DISPATCH_BYTE(g_BattleVictoryStepHandlers, g_Battle.ui_step);
}

/* func_801EEC94 */
MATCH static void Battle_DispatchVictoryExp(void) {
    g_BattleVictoryExpModeHandlers[g_Battle.ui_mode]();
}

/* func_801EECD0 */
MATCH static void Battle_VictoryExpSplit(void) {
    u32* pool = &g_Battle.outcome.reward_exp;
    u8   count;

    if (*pool != 0 && (count = Battle_CountExpShareMembers()) != 0) {
        *pool = HOOK_VALUE(HOOK_REWARD_EXP, (*pool + count - 1) / count, SOURCE_BATTLE);
    } else {
        *pool = 0;
    }
    TEXT_Format(g_TextVariables, g_BattleRewardFormat, g_Battle.outcome.reward_exp);
    g_BattleEventSlots[0].payload = UI_MessageGetText(BATTLE_TEXT_GAIN_EXP);
    EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PL);
    g_Battle.ui_mode += 1;
}

/* func_801EEDA8 */
MATCH static u8 Battle_CountExpShareMembers(void) {
    u8 count = 0;
    u8 slot;

    for (slot = 0; slot < g_Battle.party_count; slot++) {
        if (Battle_SlotIsBlocked(slot) == 0) {
            if ((g_Game.members[slot].u.turn.action_flags.volatile_value & BATTLER_ACTION_SELECT_EXCLUDED) == 0) {
                count++;
            }
        }
    }

    return count;
}

/* func_801EEE4C */
MATCH static void Battle_VictoryExpPanel(void) {
    UI_PanelOpenTask(1, 4);

    g_UIPanelTasks[1].mode            = 4;
    g_UIPanelTasks[1].state           = 0;
    g_UIPanelTasks[1].v.result.height = g_Battle.party_count * 16 + 4;
    if (g_Battle.outcome.reward_exp < 30) {
        g_Battle.step_counter = 1;
    } else {
        g_Battle.step_counter = g_Battle.outcome.reward_exp / 30;
    }
    {
        /* Base held once for the read-modify-write, as in retail. */
        u8* counter = (u8*)&g_Battle.ui_mode;

        *counter += 1;
    }
}

/* func_801EEEE0 */
MATCH void Battle_AdvanceUIModeOnPress(void) {
    if (g_PadStates[0].held != 0) {
        volatile u8* counter = &g_Battle.ui_mode;
        *counter += 1;
    }
}

/* Adds the battle's reward experience a step at a time; a held input pays the rest
 * at once, and either branch clears the amount and advances the UI state. */
/* func_801EEF14 */
MATCH static void Battle_VictoryExpGive(void) {
    if (g_PadStates[0].held != 0 && EMI_IsReady()) {
        Battle_GivePartyExp(g_Battle.outcome.reward_exp);
        g_Battle.outcome.reward_exp = 0;
        g_Battle.ui_mode += 1;
    } else if ((s32)g_Battle.outcome.reward_exp - g_Battle.step_counter > 0) {
        Battle_GivePartyExp(g_Battle.step_counter);
        g_Battle.outcome.reward_exp -= g_Battle.step_counter;
    } else {
        Battle_GivePartyExp(g_Battle.outcome.reward_exp);
        g_Battle.outcome.reward_exp = 0;
        g_Battle.ui_mode += 1;
    }
}

/* func_801EEFCC */
MATCH static void Battle_WaitVictoryLoad(void) {
    if (EMI_IsReady() != 0) {
        g_Battle.selection = 0;
        g_Battle.ui_mode   = 0;
        g_Battle.ui_step += 1;
    }
}

/* func_801EF018 */
MATCH static void Battle_DispatchVictoryLevelUp(void) {
    g_BattleVictoryLevelUpModeHandlers[g_Battle.ui_mode]();
}

/* Steps g_Battle.selection over the party members, asking Battle_GetLevelUpGain about each member's id. On
 * the first hit it sets bit 5 of g_Battle.outcome.result and steps g_Battle.ui_mode; when no member hits it
 * resets g_Battle.ui_mode and steps g_Battle.ui_step. Retail reaches g_Battle.ui_mode, the selected
 * member's id byte and g_Battle.outcome.result as offsets from the g_Battle.selection address, so this
 * keeps the address view. */
/* func_801EF054 */
MATCH void Battle_NextLevelUpMember(void) {
    u8* state = &g_Battle.selection;
    u8* cursor;
    u8* step;
    u8  id;
    u8  mode;

    if (*state < g_Battle.party_count) {
        cursor = state;
        do {
            id        = Battle_GetCharacterSlot(g_Game.members[*cursor].chr.character_id);
            cursor[2] = id;
            *cursor += 1;
            if (Battle_GetLevelUpGain(id, 0) != 0) {
                mode = cursor[-1] + 1;
                cursor[0x43] |= 0x20;
                cursor[-1] = mode;
                return;
            }
        } while (*cursor < g_Battle.party_count);
    }
    step             = &g_Battle.ui_step;
    g_Battle.ui_mode = 0;
    *step += 1;
}

/* Opens the victory level-up panel for the character the battle cursor points at: counts the
 * stat rows the level-ups add and the ability rows the next level teaches, then sizes the panel.
 */
/* func_801EF140 */
MATCH static void Battle_OpenLevelUpPanel(void) {
    u16 i;
    s32 height;
    u8  step;

    height = 0;
    if (g_PadStates[0].pressed == 0) {
        return;
    }
    Battle_SetTextPartyName((g_Battle.selection - 1) & BYTE_MASK);
    g_Battle.level       = g_SaveData.characters[g_Battle.cursor.gene.column].level;
    g_Battle.level_shown = g_SaveData.characters[g_Battle.cursor.gene.column].level +
                           Battle_GetLevelUpGain(g_Battle.cursor.gene.column, 0);
    TEXT_Format(g_TextVariables[1], g_BattleRewardFormat, g_Battle.level_shown);
    g_BattleEventSlots[0].payload = UI_MessageGetText(BATTLE_TEXT_REWARD_VALUE);
    for (i = 1; i < 7; i++) {
        if (Battle_GetLevelUpGain(g_Battle.cursor.gene.column, (u8)i) != 0) {
            height += 0x10;
        }
    }
    if (g_LevelGrowth[g_Battle.cursor.gene.column][g_Battle.level].ability != 0) {
        height += 0x10;
    }
    if (g_LevelGrowth[g_Battle.cursor.gene.column][g_Battle.level].extra_ability != 0) {
        height += 0x10;
    }
    UI_PanelOpenTask(1, 4);
    g_UIPanelTasks[1].mode            = 0;
    g_UIPanelTasks[1].state           = 0;
    g_UIPanelTasks[1].v.result.height = height + 4;
    /* FAKE: retail writes the three fields above before loading the two below. */
    FAKE_BARRIER();
    step                              = g_Battle.ui_mode;
    g_UIPanelTasks[1].v.result.column = g_Battle.cursor.gene.column;
    g_UIPanelTasks[1].v.result.level  = g_Battle.level;
    g_Battle.ui_mode                  = step - 1;
}

/* func_801EF30C */
MATCH static void Battle_DispatchVictoryRewards(void) {
    g_BattleVictoryRewardsModeHandlers[g_Battle.ui_mode]();
}

/* Ends the battle on the victory screen: applies each member's level-ups, pays out the reward zenny
 * and fills the reward and drop panels before loading the next area's archive. */
/* func_801EF348 */
MATCH static void Battle_EndVictoryScreen(void) {
    u8 i;
    u8 j;

    if ((g_Battle.outcome.result & 0x20) != 0) {
        if (g_PadStates[0].pressed == 0) {
            return;
        }
    }
    if (g_PadStates[0].held == 0) {
        return;
    }
    for (i = 0; i < g_Battle.party_count; i++) {
        if (Battle_GetLevelUpGain(Battle_GetCharacterSlot(g_Game.members[i].chr.character_id), 0) != 0) {
            Char_ApplyLevelUps(Battle_GetCharacterSlot(g_Game.members[i].chr.character_id));
        }
    }
    if ((u8)Battle_HasMidasStone() != 0) {
        g_Battle.outcome.reward_zenny += (u32)g_Battle.outcome.reward_zenny >> 1;
    }
    HOOK_UPDATE(HOOK_REWARD_ZENNY, g_Battle.outcome.reward_zenny, SOURCE_BATTLE);
    g_UIPanelTasks[1].active = 0;
    UI_PanelOpenTask(1, 4);
    g_UIPanelTasks[1].mode  = 5;
    g_UIPanelTasks[1].state = 0;
    TEXT_Format(g_TextVariables, g_BattleRewardFormat, g_Battle.outcome.reward_zenny);
    g_BattleEventSlots[0].payload = UI_MessageGetText(BATTLE_TEXT_FOUND_ITEM);
    if ((u32)g_Battle.outcome.reward_zenny < 30) {
        g_Battle.step_counter = 1;
    } else {
        g_Battle.step_counter = (u32)g_Battle.outcome.reward_zenny / 30;
    }
    if (g_Battle.outcome.drop_count != 0) {
        UI_PanelOpenTask(0x15, 4);
        g_UIPanelTasks[21].mode            = 1;
        g_UIPanelTasks[21].pos.vx          = 0x14;
        g_UIPanelTasks[21].pos.vy          = 0x46;
        g_UIPanelTasks[21].v.result.height = ((g_Battle.outcome.drop_count - 1) / 2) * 13 + 18;
        if (g_Battle.outcome.drop_count >= 2) {
            for (i = 0; i < g_Battle.outcome.drop_count - 1; i++) {
                for (j = i + 1; j < g_Battle.outcome.drop_count; j++) {
                    if (g_Battle.outcome.drops.items[i] > g_Battle.outcome.drops.items[j]) {
                        g_Battle.outcome.drops.items[i] ^= g_Battle.outcome.drops.items[j];
                        g_Battle.outcome.drops.items[j] ^= g_Battle.outcome.drops.items[i];
                        g_Battle.outcome.drops.items[i] ^= g_Battle.outcome.drops.items[j];
                        g_Battle.outcome.drops.item_counts[i] ^= g_Battle.outcome.drops.item_counts[j];
                        g_Battle.outcome.drops.item_counts[j] ^= g_Battle.outcome.drops.item_counts[i];
                        g_Battle.outcome.drops.item_counts[i] ^= g_Battle.outcome.drops.item_counts[j];
                    }
                }
            }
        }
    }
    g_EmiStreamFlags |= 0x20;
    EMI_ArchiveLoad(g_GameArea.area_id + EMI_SLOT_AREA);
    {
        /* Base held once for the read-modify-write, as in retail. */
        u8* counter = (u8*)&g_Battle.ui_mode;

        *counter += 1;
    }
}

/* func_801EF6C0 */
MATCH static s32 Battle_HasMidasStone(void) {
    u8 slot;

    for (slot = 0; slot < g_Battle.party_count; slot++) {
        if (Battle_SlotIsBlocked(slot) == 0) {
            if ((g_Game.members[slot].chr.equip.accessories[0] == ACCESSORY_MIDAS_STONE) ||
                (g_Game.members[slot].chr.equip.accessories[1] == ACCESSORY_MIDAS_STONE)) {
                return 1;
            }
        }
    }

    return 0;
}

/* func_801EF77C */
MATCH static void Battle_VictoryRewardsWait(void) {
    if (g_PadStates[0].held != 0) {
        g_Battle.selection = 0;
        g_Battle.ui_mode += 1;
    }
}

/* Adds the battle's reward zenny a step at a time; a held input pays the rest at
 * once, and either branch clears the amount and advances the UI state. */
/* func_801EF7B4 */
MATCH static void Battle_PayRewardZenny(void) {
    if (g_PadStates[0].held != 0 && EMI_IsReady()) {
        Party_AddZenny(g_Battle.outcome.reward_zenny, 0);
        g_Battle.outcome.reward_zenny = 0;
        g_Battle.ui_mode += 1;
    } else if (g_Battle.outcome.reward_zenny - g_Battle.step_counter > 0) {
        Party_AddZenny(g_Battle.step_counter, 0);
        g_Battle.outcome.reward_zenny -= g_Battle.step_counter;
    } else {
        Party_AddZenny(g_Battle.outcome.reward_zenny, 0);
        g_Battle.outcome.reward_zenny = 0;
        g_Battle.ui_mode += 1;
    }
}

/* func_801EF870 */
MATCH static void Battle_GrantQueuedItems(void) {
    u8  slot;
    u16 item;

    if (EMI_IsReady() != 0) {
        for (slot = 0; slot < g_Battle.outcome.drop_count; slot++) {
            item = g_Battle.outcome.drops.items[slot];
            Item_Add(item >> 8, item & BYTE_MASK,
                     HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, g_Battle.outcome.drops.item_counts[slot], SOURCE_BATTLE,
                                item >> 8, item & BYTE_MASK),
                     0);
        }

        g_Battle.phase.step     = 4;
        g_Battle.phase.sub_step = 0;
        g_Battle.ui_step        = 0;
        g_Battle.ui_mode        = 0;
    }
}

/* D_801F0C98 */
PORT(const)
Callback g_BattleVictoryStepHandlers[BATTLE_VICTORY_STEP_COUNT] = {
    Battle_DispatchVictoryExp, Battle_DispatchVictoryLevelUp, Battle_DispatchVictoryRewards};
/* D_801F0CA4 */
PORT(const)
Callback g_BattleVictoryExpModeHandlers[BATTLE_VICTORY_EXP_MODE_COUNT] = {
    Battle_VictoryExpSplit, Battle_VictoryExpPanel, Battle_AdvanceUIModeOnPress, Battle_VictoryExpGive,
    Battle_WaitVictoryLoad};
/* D_801F0CB8 */
PORT(const)
Callback g_BattleVictoryLevelUpModeHandlers[BATTLE_VICTORY_LEVELUP_MODES] = {Battle_NextLevelUpMember,
                                                                             Battle_OpenLevelUpPanel};
/* D_801F0CC0 */
PORT(const)
Callback g_BattleVictoryRewardsModeHandlers[BATTLE_VICTORY_REWARDS_MODES] = {
    Battle_EndVictoryScreen, Battle_VictoryRewardsWait, Battle_PayRewardZenny, Battle_GrantQueuedItems};

/* D_801F0CD0 */
char g_BattleZennyUnitText[BATTLE_ZENNY_UNIT_TEXT_SIZE] = "`";

/* D_801F0CD4 */
u8 g_BattleItemIconTextures[BATTLE_ITEM_ICON_TEXTURE_COUNT] = {6, 8, 10, 9, 11, 12, 6, 6, 6, 6, 20, 21};
