#include "boss004_13.h"

static u8   Boss_RunMinerForemanEvent(u32 mode);
static void Boss_ChooseMinerForemanEnding(void);
static void Boss_EndMinerForemanBattle(void);

/* func_800C234C */
MATCH void Boss_InstallMinerForemanHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseMinerForemanEnding, Boss_EndMinerForemanBattle, Boss_RunMinerForemanEvent);
}

/* func_800C2384 */
MATCH static u8 Boss_RunMinerForemanEvent(u32 mode) {
    BOSS_RUN_BATTLE_EVENT_BODY(mode);
}

/* func_800C2524 */
MATCH static void Boss_ChooseMinerForemanEnding(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_DEFEAT) {
        g_Game.battle_order = 7;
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

/* func_800C25A4 */
MATCH static void Boss_EndMinerForemanBattle(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_DEFEAT) {
        Battle_ShowActorEntry(4);
        Battle_ShowActorEntry(5);
        return;
    }
    Battle_ShowActorEntry(4);
    Battle_CopyActorEntry(4, (PartyMember*)g_BattleEnemyBattlers, 1);
    SELF_SET(Battle_FindActorEntry(4));
    Area_SceneSelectRecord(0x5F);
    SELF(PartyMember)->scale_flag = 0;
    SELF(PartyMember)->mirror     = 1;
    Script_Select(1);
    SELF(PartyMember)->script_pc   = g_BattleEnemyBattlers[0].script_pc;
    SELF(PartyMember)->frame_cells = g_BattleEnemyBattlers[0].frame_cells;
    Battle_ShowActorEntry(5);
    Battle_CopyActorEntry(5, (PartyMember*)&g_BattleEnemyBattlers[1], 1);
    SELF_SET(Battle_FindActorEntry(5));
    Area_SceneSelectRecord(0x5F);
    SELF(PartyMember)->scale_flag = 0;
    SELF(PartyMember)->mirror     = 1;
    Script_Select(1);
    SELF(PartyMember)->script_pc   = g_BattleEnemyBattlers[1].script_pc;
    SELF(PartyMember)->frame_cells = g_BattleEnemyBattlers[1].frame_cells;
    SELF(PartyMember)->pos.x.fixed = g_BattleEnemyBattlers[1].pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = g_BattleEnemyBattlers[1].pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = g_BattleEnemyBattlers[1].pos.z.fixed;
}

/* D_800C2720 */
u8 g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT] = {0, 129, 2, 131, 4, 133, 2, 131, 0, 129, 0, 0};
