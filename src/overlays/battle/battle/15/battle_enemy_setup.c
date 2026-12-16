/* The enemy setup of a battle: the scripted encounter and the enemy init. */
#include "battle_15.h"

/* func_800ABBE0 */
MATCH void Battle_LoadScriptedEncounter(void) {
    Battle_LoadEncounterEnemies();
    g_BattleLoadScriptedEncounterHandlers[g_Battle.encounter]();
}

/* func_800ABC28 */
MATCH static void Battle_ScriptedEncounterNoOp(void) {
}

/* func_800ABC30 */
MATCH void Battle_InitEnemies(void) {
    s32 loop_count;
    s32 count;

    loop_count           = 0;
    count                = 0;
    g_Battle.enemy_count = 0;
    do {
        if (g_EncounterEnemies[loop_count & BYTE_MASK].active != 0) {
            Battle_InitEnemy(count, g_EncounterEnemies[loop_count & BYTE_MASK].id,
                             g_EncounterEnemies[loop_count & BYTE_MASK].pos.x,
                             g_EncounterEnemies[loop_count & BYTE_MASK].pos.y);
            count += 1;
        }
        loop_count += 1;
    } while ((loop_count & BYTE_MASK) < 8u);
    g_Battle.living_enemy_count = g_Battle.enemy_count;
}

/* D_800B5108 */
Callback g_BattleLoadScriptedEncounterHandlers[56] = {
    Battle_ScriptedEncounterNoOp,
    func_800C1E50,
    func_800C1D50,
    func_800C1E3C,
    func_800C1C0C,
    func_800C1FB0,
    func_800C234C,
    func_800C1A0C,
    func_800C1F9C,
    func_800C2088,
    func_800C2184,
    func_800C2280,
    func_800C1B68,
    func_800C200C,
    func_800C19E8,
    func_800C18F0,
    func_800C20D8,
    func_800C19C4,
    func_800C2114,
    func_800C23F8,
    func_800C26DC,
    func_800C1AD0,
    func_800C1A08,
    func_800C1984,
    func_800C19E8,
    func_800C2184,
    func_800C2710,
    func_800C2B60,
    func_800C1B40,
    func_800C18F0,
    func_800C19DC,
    func_800C19C8,
    func_800C19C8,
    func_800C1D70,
    func_800C1EA8,
    func_800C1B4C,
    func_800C1D78,
    func_800C18FC,
    func_800C1A34,
    func_800C1F08,
    func_800C19F4,
    func_800C2340,
    func_800C18FC,
    func_800C1E0C,
    func_800C1B7C,
    func_800C19F4,
    func_800C1A94,
    func_800C1C70,
    func_800C1AB0,
    func_800C1A88,
    func_800C1908,
    func_800C1A14,
    func_800C1B0C,
    func_800C1A88,
    func_800C1930,
    func_800C24A0,
};
