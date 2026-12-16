#include "boss004_13.h"

static u8   Boss_RunEngineerForemanEvent(u32 mode);
static void Boss_ChooseEngineerForemanEnding(void);
static void Boss_EndEngineerForemanBattle(void);

/* func_800C1FB0 */
MATCH void Boss_InstallEngineerForemanHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseEngineerForemanEnding, Boss_EndEngineerForemanBattle, Boss_RunEngineerForemanEvent);
}

/* func_800C1FE8 */
MATCH static u8 Boss_RunEngineerForemanEvent(u32 mode) {
    BOSS_RUN_BATTLE_EVENT_BODY(mode);
}

/* func_800C2188 */
MATCH static void Boss_ChooseEngineerForemanEnding(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_DEFEAT) {
        g_Game.battle_order = 8;
        g_Battle.outcome.options |= BATTLE_OPT_RUN_SCENE_PARTY;
        Battle_EndToArea();
        g_ScenarioState.sub_step = 0x32;
    } else {
        u8* step;

        step = &g_ScenarioState.sub_step;
        (*step)++;
        Battle_EndToArea();
    }
}

/* func_800C2208 */
MATCH static void Boss_EndEngineerForemanBattle(void) {
    BOSS_END_PAIR_BATTLE(2, 3, 0);
}

/* The 4 bytes from 0x800C1840 to 0x800C1844. */
const u8 D_800C1840[BOSS004_RODATA_PAD_BYTES] = {
    0x00,
    0x00,
    0x00,
    0x00,
};
