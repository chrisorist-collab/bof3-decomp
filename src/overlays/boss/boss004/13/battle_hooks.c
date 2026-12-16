#include "boss004_13.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunMinerEngineerEvent(u32 mode);
static void Boss_ChooseMinerEngineerEnding(void);
static void Boss_EndMinerEngineerBattle(void);

/* func_800C1860 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C18A4 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(g_BossEnemyScript, Boss_EnemyScriptMode, g_BossEnemyActions);
}

/* func_800C18FC */
MATCH void Boss_RunHitStep(void) {
    SYS_DISPATCH_TASK(g_BossHitStepHandlers, step, g_Self);
}

/* func_800C1940 */
MATCH static void Boss_EndDefeat(void) {
    BOSS_END_DEFEAT();
}

/* func_800C19C0 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C1A04 */
MATCH static void Boss_StartCollapseTimer(void) {
    Battle_RequestEnemyScript(4);
    SELF(PartyMember)->arg.count = 60;
    SELF(PartyMember)->header.step++;
}

/* func_800C1A4C */
MATCH static void Boss_DropCharredBody(void) {
    u8* result;
    u8  timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        Area_SceneSelectRecord(0x5F);
        if (g_Battle.encounter == BATTLE_ENC_ENGINEER_FOREMAN) {
            SELF(PartyMember)->mirror = 0;
            SELF(PartyMember)->pos.y.fixed += TO_COORD(1) + COORD_HALF;
        } else {
            SELF(PartyMember)->mirror = 1;
            SELF(PartyMember)->pos.x.fixed += TO_COORD(1) + COORD_HALF;
        }
        COORD_INT(SELF(PartyMember)->pos.z) =
            Area_HeightSample(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed);
        g_BattleCurrentEnemy->script = g_BossCharredScripts;
        Script_Select(1U);
        result = &g_Battle.outcome.result;
        *result |= 4;
        g_Battle.boss_flags |= 1 << SELF(PartyMember)->slot;
        SELF(PartyMember)->header.step += 1;
    }
    Script_AnimStepLoop();
}

/* func_800C1B9C */
MATCH static void Boss_StepScriptAnimation(void) {
    Script_AnimStepLoop();
}

/* func_800C1BBC */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C1BF4 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C1BFC */
MATCH static void Boss_EnemyScriptIdle1(void) {
}

/* func_800C1C04 */
MATCH static void Boss_EnemyScriptIdle2(void) {
}

/* func_800C1C0C */
MATCH void Boss_InstallMinerEngineerHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseMinerEngineerEnding, Boss_EndMinerEngineerBattle, Boss_RunMinerEngineerEvent);
}

/* func_800C1C44 */
MATCH static u8 Boss_RunMinerEngineerEvent(u32 mode) {
    BOSS_RUN_BATTLE_EVENT_BODY(mode);
}

/* func_800C1DE4 */
MATCH static void Boss_ChooseMinerEngineerEnding(void) {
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

/* func_800C1E64 */
MATCH static void Boss_EndMinerEngineerBattle(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_DEFEAT) {
        Battle_ShowActorEntry(0);
        Battle_ShowActorEntry(1);
        return;
    }
    Battle_ShowActorEntry(0);
    Battle_CopyActorEntry(0, (PartyMember*)g_BattleEnemyBattlers, 1);
    SELF_SET(Battle_FindActorEntry(0));
    Area_SceneSelectRecord(0x5F);
    SELF(PartyMember)->scale_flag = 0;
    SELF(PartyMember)->mirror     = 1;
    Script_Select(1);
    SELF(PartyMember)->script_pc   = g_BattleEnemyBattlers[0].script_pc;
    SELF(PartyMember)->frame_cells = g_BattleEnemyBattlers[0].frame_cells;
    Battle_ShowActorEntry(1);
    Battle_CopyActorEntry(1, (PartyMember*)&g_BattleEnemyBattlers[1], 1);
    SELF_SET(Battle_FindActorEntry(1));
    Area_SceneSelectRecord(0x5F);
    SELF(PartyMember)->scale_flag = 0;
    SELF(PartyMember)->mirror     = 1;
    Script_Select(1);
    SELF(PartyMember)->script_pc   = g_BattleEnemyBattlers[1].script_pc;
    SELF(PartyMember)->frame_cells = g_BattleEnemyBattlers[1].frame_cells;
}

/* D_800C272C */
u8       g_BossCharredScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x01, 0x81, 0x01, 0x81, 0x01, 0x81,
                                                          0x01, 0x81, 0x01, 0x81, 0x00, 0x00};
/* D_800C2738 */
u16      g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT]   = {0x0600, 0xFFFF, 0xFFFF, 0xFFFF};
/* D_800C2740 */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT]   = {
    Boss_InitEnemyScript,        Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Boss_RunHitStep,           Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Boss_RunStep};
/* D_800C2770 */
Callback g_BossHitStepHandlers[BOSS_HIT_STEP_COUNT]            = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage,
                                                                  Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil,
                                                                  Boss_EndDefeat,         Battle_EnemyRunHPChange};
/* D_800C2788 */
Callback g_BossStepHandlers[BOSS_STEP_COUNT]                   = {Boss_StartCollapseTimer, Boss_DropCharredBody,
                                                                  Boss_StepScriptAnimation};
/* D_800C2794 */
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_EnemyScriptIdle1,
                                                                  Boss_EnemyScriptIdle2};

/* The 4 bytes from 0x800C1820 to 0x800C1824. */
const u8 D_800C1820[BOSS004_RODATA_PAD_BYTES] = {
    0x00,
    0x00,
    0x00,
    0x00,
};
