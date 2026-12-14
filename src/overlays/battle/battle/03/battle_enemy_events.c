/* The enemy sounds, drops, defeat, critical hits and the desert defeat. */
#include "battle_03.h"
#include "hooks/mods.h"

/* func_801E52F0 */
MATCH void Battle_PlayEnemySE(u16 se_id) {
    u16 masked_id;

    masked_id = se_id & HALF_MASK;
    if (masked_id != 0xFFFFu) {
        SND_SEPlay(masked_id);
    }
}

/* func_801E531C */
MATCH static void Battle_RollEnemyDrops(void) {
    DropChances chances = g_BattleDropChances;
    u8          i;
    u8          j;

    PORT(if (g_Battle.outcome.drop_count > BATTLE_DROP_COUNT_MAX) {
        g_Battle.outcome.drop_count = BATTLE_DROP_COUNT_MAX;
    })
    for (i = 0; i < ARRAY_COUNT(g_BattleCurrentEnemy->drops); i++) {
        if (!g_BattleCurrentEnemy->drops[i].item || !g_BattleCurrentEnemy->drops[i].rate) {
            continue;
        }
        if (HOOK_VALUE(HOOK_DROP_CHANCE, chances.chance[g_BattleCurrentEnemy->drops[i].rate],
                       g_BattleCurrentEnemy->type, i) < RANDOM_MASK(BYTE_MASK)) {
            continue;
        }
        PORT(if (g_Battle.outcome.drop_count > BATTLE_DROP_COUNT_MAX) {
            g_Battle.outcome.drop_count = BATTLE_DROP_COUNT_MAX;
        })
        for (j = 0; j < g_Battle.outcome.drop_count; j++) {
            if (g_Battle.outcome.drops.items[j] == g_BattleCurrentEnemy->drops[i].item) {
                g_Battle.outcome.drops.item_counts[j]++;
                g_BattleCurrentEnemy->drops[i].item = 0;
                /* A break and count check change the branch at +0xB0. */
                goto next;
            }
        }
        g_Battle.outcome.drops.items[g_Battle.outcome.drop_count]       = g_BattleCurrentEnemy->drops[i].item;
        g_Battle.outcome.drops.item_counts[g_Battle.outcome.drop_count] = 1;
        if (g_Battle.outcome.drop_count < BATTLE_DROP_COUNT_MAX) {
            g_Battle.outcome.drop_count++;
        }
        g_BattleCurrentEnemy->drops[i].item = 0;
    next:;
    }
}

/* func_801E54EC */
MATCH void Battle_DefeatEnemy(void) {
    SELF(PartyMember)->header.flags |= ACTOR_FLAG_HIDDEN;
    (void)HOOK_EVENT(HOOK_ENEMY_DEFEATED, SELF(PartyMember)->slot);
    g_Battle.outcome.reward_exp += g_BattleCurrentEnemy->exp;
    g_Battle.outcome.reward_zenny += g_BattleCurrentEnemy->zenny;
    g_BattleCurrentEnemy->status |= STATUS_KO;
    g_BattleCurrentEnemy->zenny = 0;
    Battle_CancelTurn(SELF(PartyMember)->slot);
    Battle_RollEnemyDrops();
    if (--g_Battle.living_enemy_count == 0) {
        g_Battle.outcome.result |= BATTLE_RESULT_VICTORY;
    }
    if (((g_Battle.flags & BATTLE_STATE_INFLUENCE) != 0) && (g_Battle.influence_battler == SELF(PartyMember)->slot)) {
        g_Battle.flags &= ~BATTLE_STATE_INFLUENCE;
    }
    func_800AD074(g_BattleCurrentEnemy->enemy_id.byte.type);
    GFX_PaletteFreeFadeTarget(SELF(void));
    g_BattleCurrentEnemy->turn.damage_flags.value &=
        ~(BATTLER_DAMAGE_UNK_4 | BATTLER_DAMAGE_UNK_5 | BATTLER_DAMAGE_TAKEN);
    Battle_ClearSlotPending(SELF(PartyMember)->slot);
    SELF(PartyMember)->header.mode  = BATTLE_ENEMY_MODE_STANCE;
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.sub_step = 0;
}

/* func_801E567C */
MATCH void Battle_ResetEnemyTurn(void) {
    SELF(PartyMember)->header.mode = BATTLE_ENEMY_MODE_STANCE;
    SELF(PartyMember)->header.step = 0u;
    Battle_ClearSlotPending(SELF(PartyMember)->slot);

    {
        EnemyBattler* enemy = g_BattleCurrentEnemy;
        enemy->turn.damage_flags.value &= ~BATTLER_DAMAGE_ROW_PRESENT;
        if ((g_Battle.flags & BATTLE_STATE_REPRISAL_PENDING) == 0u) {
            enemy->turn.command.type = BATTLE_COMMAND_EXAMINE;
        }
    }
}

/* func_801E5704 */
MATCH void Battle_TriggerCritical(void) {
    if ((g_BattleCurrentEnemy->event_flags & ENEMY_EVENT_CRITICAL) && RANDOM_MASK(1)) {
        g_Battle.flags |= BATTLE_STATE_CRITICAL;
        Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 2u);
    }
}

/* func_801E5768 */
MATCH void Battle_RunDesertDefeat(void) {
    if (((g_Battle.outcome.result & BATTLE_RESULT_DEFEAT) != 0u) &&
        (g_GameArea.last_area_id == AREA_ID_DESERT_OF_DEATH_MAP)) {
        g_ScenarioState.step     = 1u;
        g_ScenarioState.sub_step = 0x19u;
        Game_SetScriptActive();
        Battle_EndToArea();
    }
}

/* func_801E57C8 */
MATCH void Battle_EndDesertDefeat(void) {
    if (((g_Battle.outcome.result & BATTLE_RESULT_DEFEAT) != 0u) &&
        (g_GameArea.last_area_id == AREA_ID_DESERT_OF_DEATH_MAP)) {
        UI_ModeSet(UI_MODE_SLOW_FADE_OUT);
        g_Battle.phase.sub_step = (g_Battle.phase.sub_step + 1u);
    }
}
