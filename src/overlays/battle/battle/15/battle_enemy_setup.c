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
PORT(const)
Callback g_BattleLoadScriptedEncounterHandlers[BATTLE_ENC_COUNT] = {
    Battle_ScriptedEncounterNoOp,
    Boss_InstallMoguHooks,
    func_800C1D50,
    Boss_InstallNueCaveHooks,
    Boss_InstallMinerEngineerHooks,
    Boss_InstallEngineerForemanHooks,
    Boss_InstallMinerForemanHooks,
    func_800C1A0C,
    Boss_InstallTorastHooks,
    Boss_InstallKassenHooks,
    func_800C2184,
    Boss_InstallDoksenHooks,
    Boss_InstallAmalgamHooks,
    Boss_InstallCaptureHooks,
    func_800C19E8,
    func_800C18F0,
    Boss_InstallRescueHooks,
    func_800C19C4,
    func_800C2114,
    Boss_InstallCawerHooks,
    Boss_InstallPatrioHooks,
    func_800C1AD0,
    func_800C1A08,
    func_800C1984,
    func_800C19E8,
    func_800C2184,
    Boss_InstallTraining2Hooks,
    Boss_InstallZigDuelHooks,
    func_800C1B40,
    func_800C18F0,
    func_800C19DC,
    func_800C19C8,
    func_800C19C8,
    Boss_InstallBoss033Hooks,
    func_800C1EA8,
    func_800C1B4C,
    func_800C1D78,
    func_800C18FC,
    func_800C1A34,
    Boss_InstallSample1Hooks,
    func_800C19F4,
    func_800C2340,
    func_800C18FC,
    func_800C1E0C,
    func_800C1B7C,
    func_800C19F4,
    Boss_InstallSample8Hooks,
    Boss_InstallSample9Hooks,
    Boss_InstallSample10Hooks,
    func_800C1A88,
    Boss_InstallBoss050Hooks,
    func_800C1A14,
    Boss_InstallBoss052Hooks,
    func_800C1A88,
    func_800C1930,
    Boss_InstallBoss055Hooks,
};
