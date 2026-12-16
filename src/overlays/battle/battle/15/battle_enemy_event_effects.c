/* The effects an enemy event applies: the event itself and the stat scaling. */
#include "battle_15.h"

static void Battle_ScaleEnemyStat(EnemyBattler* battler, s32 rate_type, s32 rate_percent);

/* applies one battle event packet to the current enemy work row,
 * dispatches the per-type record updates, then copies the packet's eight tail
 * bytes.
 */
/* func_8009C994 */
MATCH void Battle_ApplyEnemyEvent(EnemyBattler* work_arg, BattleEventPacket* event) {
    EnemyBattler* work;
    void*         saved;
    u32           mask;
    s32           factor;
    s32           scaled;
    u8            i;

    work = (EnemyBattler*)(void*)work_arg;
    switch (event->effect_type) {
        case BATTLE_EVENT_EFFECT_AI_ONLY:
            break;
        case BATTLE_EVENT_EFFECT_ACTIONS:
            work->event_flags = event->selector;
            break;
        case BATTLE_EVENT_EFFECT_STATUS:
            saved = SELF(void);
            SELF_SET(work);
            Battle_CureStatus(work->slot, 0xFFFF);
            Battle_AddStatus(SELF(EnemyBattler)->slot, *(u8*)&((EnemyBattler*)(void*)work)->status | event->selector);
            SELF_SET(saved);
            break;
        case BATTLE_EVENT_EFFECT_STATS:
            mask = event->selector;
            for (i = 0; i < 8; i++) {
                if (mask & 0x80) {
                    Battle_ScaleEnemyStat(work, i, event->value);
                }
                mask <<= 1;
            }
            break;
        case BATTLE_EVENT_EFFECT_RESISTANCES:
            mask = event->selector;
            for (i = 0; i < 8; i++) {
                if (mask & 0x80) {
                    Battle_SetEnemyResistance((u8*)work, i, event->value);
                }
                mask <<= 1;
            }
            break;
        case BATTLE_EVENT_EFFECT_ITEM_RATES:
            if (event->selector & 0x2) {
                work->drops[0].rate = event->value;
            }
            if (event->selector & 0x1) {
                work->drops[1].rate = event->value;
            }
            break;
        case BATTLE_EVENT_EFFECT_REWARDS:
            if (event->selector & 0x2) {
                factor    = event->value * 100;
                scaled    = work->exp * factor / 1000;
                work->exp = (u32)scaled > 0xFFFF ? 0xFFFF : scaled;
            }
            if (event->selector & 0x1) {
                factor      = event->value * 100;
                scaled      = work->zenny * factor / 1000;
                work->zenny = (u32)scaled > 0xFFFF ? 0xFFFF : scaled;
            }
            break;
        case BATTLE_EVENT_EFFECT_BATTLE_FLAG:
            g_Battle.enemy_event_selector = event->selector;
            break;
    }
    work->choice_ai = event->choice_ai;
    for (i = 0; i < ENEMY_SKILL_COUNT; i++) {
        work->skills[i] = event->skills[i];
    }
    Battle_RescaleStats(work->slot);
    if (work->hp != 0 && event->panel_id != 0 && g_BattleEnemyMessageCount < 8) {
        g_BattleEnemyMessages[g_BattleEnemyMessageCount].owner_index = work->slot - 3;
        g_BattleEnemyMessages[g_BattleEnemyMessageCount].panel_id    = event->panel_id;
        g_BattleEnemyMessageCount++;
    }
}

/* func_8009CCBC */
MATCH static void Battle_ScaleEnemyStat(EnemyBattler* battler, s32 rate_type, s32 rate_percent) {
    EnemyBattler* enemy;
    u32           cap;
    u32           value;
    u8            percent;
    u8            type;
    s32           scale;

    enemy   = battler;
    type    = rate_type & BYTE_MASK;
    percent = rate_percent & BYTE_MASK;
    switch (type) {
        case 0:
            scale = percent * 100;
            value = enemy->hp * scale / 1000;
            cap   = enemy->base.max_hp;
            if (cap >= value) {
                enemy->hp = value;
                return;
            }
            enemy->hp = cap;
            return;
        case 1:
            scale = percent * 100;
            value = enemy->ap * scale / 1000;
            cap   = enemy->base.max_ap;
            if (cap >= value) {
                enemy->ap = value;
                return;
            }
            enemy->ap = cap;
            return;
        case 2:
            value = enemy->base.power * (scale = percent * 100) / 1000;
            if (value < 0x3E8U) {
                enemy->base.power = value;
                return;
            }
            enemy->base.power = 0x3E7U;
            return;
        case 3:
            value = enemy->base.defense * (scale = percent * 100) / 1000;
            if (value < 0x3E8U) {
                enemy->base.defense = value;
                return;
            }
            enemy->base.defense = 0x3E7U;
            return;
        case 4:
            value = enemy->base.agility * (scale = percent * 100) / 1000;
            if (value < 0x3E8U) {
                enemy->base.agility = value;
                return;
            }
            enemy->base.agility = 0x3E7U;
            return;
        case 5:
            value = enemy->base.intelligence * (scale = percent * 100) / 1000;
            if (value < 0x3E8U) {
                enemy->base.intelligence = value;
                return;
            }
            enemy->base.intelligence = 0x3E7U;
            return;
        case 6:
            value = enemy->level * percent * (scale = percent * 100) / 1000;
            if (value < 0x3E8U) {
                enemy->level = value;
                return;
            }
            enemy->level = 0x3E7U;
            return;
        default:
            return;
    }
}

static u8 s_gap_80096910[BATTLE_RODATA_GAP_BYTES] = {
    0x00,
    0x00,
    0x00,
    0x00,
};
