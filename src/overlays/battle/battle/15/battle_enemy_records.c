/* The fields of an enemy record and the merge of enemy panels. */
#include "battle_15.h"

/* func_8009CF80 */
MATCH void Battle_SetEnemyResistance(u8* record, s32 index, s32 new_value) {
    switch (index & BYTE_MASK) {
        case BATTLE_EVENT_ELEMENT_FIRE:
            ((EnemyBattler*)record)->base.resistances[RES_INDEX_FIRE] = new_value;
            break;
        case BATTLE_EVENT_ELEMENT_FROST:
            ((EnemyBattler*)record)->base.resistances[RES_INDEX_FROST] = new_value;
            break;
        case BATTLE_EVENT_ELEMENT_ELECTRIC:
            ((EnemyBattler*)record)->base.resistances[RES_INDEX_ELECTRIC] = new_value;
            break;
        case BATTLE_EVENT_ELEMENT_EARTH:
            ((EnemyBattler*)record)->base.resistances[RES_INDEX_EARTH] = new_value;
            break;
        case BATTLE_EVENT_ELEMENT_WIND:
            ((EnemyBattler*)record)->base.resistances[RES_INDEX_WIND] = new_value;
            break;
        case BATTLE_EVENT_ELEMENT_HOLY:
            ((EnemyBattler*)record)->base.resistances[RES_INDEX_HOLY] = new_value;
            break;
        case BATTLE_EVENT_ELEMENT_PSIONIC:
            ((EnemyBattler*)record)->base.resistances[RES_INDEX_PSIONIC] = new_value;
            break;
        case BATTLE_EVENT_ELEMENT_DEATH:
            ((EnemyBattler*)record)->base.resistances[RES_INDEX_DEATH] = new_value;
            break;
    }
}

/* func_8009CFEC */
MATCH void Battle_MergeEnemyPanels(void) {
    PanelOwner entries[BATTLE_ENEMY_MESSAGE_MAX];
    u8         count;
    u8         i;
    u8         j;
    u8         found;

    count = 0;
    found = 0;
    for (i = 0; i < g_BattleEnemyMessageCount; i++) {
        for (j = 0; j < count; j++) {
            if (g_BattleEnemyBattlers[g_BattleEnemyMessages[i].owner_index].enemy_id.byte.type !=
                g_BattleEnemyBattlers[entries[j].owner_index].enemy_id.byte.type) {
                continue;
            }
            if (g_BattleEnemyMessages[i].panel_id != entries[j].panel_id) {
                continue;
            }
            found = 1;
            break;
        }
        if (!found) {
            entries[count] = g_BattleEnemyMessages[i];
            count++;
        }
        found = 0;
    }
    g_BattleEnemyMessageCount = count;
    for (i = 0; i < g_BattleEnemyMessageCount; i++) {
        g_BattleEnemyMessages[i] = entries[i];
    }
}

static u8 s_gap_80096950[BATTLE_RODATA_GAP_BYTES] = {
    0x00,
    0x00,
    0x00,
    0x00,
};
