/* boss002: one source file; the bytes show no boundary inside this image. */
#include "boss002_16.h"
#include "menu/save_data.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_RunNueCaveScript(s32 mode);
static void Boss_RunSample1Script(s32 mode);
static u8   Boss_RunMtGlausEvent(u32 mode);
static void Boss_ChooseMtGlausEnding(void);
static void Boss_EndMtGlausBattle(void);
static u8   Boss_RunNueCaveEvent(u32 mode);
static void Boss_ChooseNueCaveEnding(void);
static void Boss_EndNueCaveBattle(void);
static u8   Boss_RunSample1Event(u32 mode);
static void Boss_ChooseSample1Ending(void);
static void Boss_EndSample1Battle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(g_BossNueScripts, Boss_EnemyScriptMode, g_BossNueSoundIds);
}

/* func_800C18A0 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C18E4 */
MATCH static void Boss_StartFleeAnim(void) {
    Script_Select(6);
    SELF(Actor)->header.step++;
}

/* func_800C191C */
MATCH static void Boss_EndFleeAnim(void) {
    u8* record;
    u8* flags;
    s32 index;

    Script_AnimStepOnce();
    index  = (u8)Battle_FindActorByEntry(0);
    record = &g_Actors[index].interaction_flags;
    if (!Actor_DispatchMovement(record, 0, -0xE, 0x40, -0x400, 0xFF, 0)) {
        Battle_ClearSlotPending(SELF(Actor)->vars[2]);
        flags = &g_Battle.outcome.result;
        *flags |= BATTLE_RESULT_VICTORY;
        Battle_ClearActor();
    }
}

/* func_800C19C8 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C1A00 */
MATCH static void Boss_TriggerRetreat(void) {
    EnemyBattler* work;

    work = g_BattleCurrentEnemy;
    if (work->hp == 65535) {
        g_Battle.action_type = 3;
        SELF(Actor)->vars[1] = 0;
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_ENEMY, 2));
    }
}

/* func_800C1A4C */
MATCH static void Boss_CheckRetreatHP(void) {
    EnemyBattler* work;
    u8*           flags;
    u32           limit;
    s32           remaining;

    work      = g_BattleCurrentEnemy;
    remaining = work->hp - work->turn.hp_change;
    limit     = work->stats.max_hp >> 2;
    if (!((s32)limit < remaining)) {
        flags = &g_Battle.boss_flags;
        *flags |= 1;
        work->hp = 65535;
    }
}

/* func_800C1AA0 */
MATCH static void Boss_MtGlausNueScriptIdle2(void) {
}

/* func_800C1AA8 */
MATCH static void Boss_RunNueCaveMode(void) {
    SYS_DISPATCH_TASK(g_BossNueCaveModeHandlers, mode, g_Self);
}

/* func_800C1AEC */
MATCH static void Boss_InitNueCaveScript(void) {
    Boss_StartEnemyScript(g_BossNueScripts, Boss_RunNueCaveScript, g_BossNueSoundIds);
}

/* func_800C1B44 */
MATCH static void Boss_RunNueCaveHitStep(void) {
    SYS_DISPATCH_TASK(g_BossNueCaveHitStepHandlers, step, g_Self);
}

/* func_800C1B88 */
MATCH static void Boss_EndDefeat(void) {
    BOSS_END_DEFEAT();
}

/* func_800C1C08 */
MATCH static void Boss_RunNueCaveScript(s32 mode) {
    g_BossNueCaveScriptHandlers[(u8)mode]();
}

/* func_800C1C40 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C1C48 */
MATCH static void Boss_NueCaveScriptIdle1(void) {
}

/* func_800C1C50 */
MATCH static void Boss_NueCaveScriptIdle2(void) {
}

/* func_800C1C58 */
MATCH static void Boss_RunSample1Mode(void) {
    SYS_DISPATCH_TASK(g_BossSample1ModeHandlers, mode, g_Self);
}

/* func_800C1C9C */
MATCH static void Boss_InitSample1Script(void) {
    Boss_StartEnemyScriptAction(g_BossNueScripts, Boss_RunSample1Script, g_BossSample1SoundIds);
}

/* func_800C1D00 */
MATCH static void Boss_RunSample1Script(s32 mode) {
    g_BossSample1ScriptHandlers[(u8)mode]();
}

/* func_800C1D38 */
MATCH static void Boss_Sample1ScriptIdle0(void) {
}

/* func_800C1D40 */
MATCH static void Boss_Sample1ScriptIdle1(void) {
}

/* func_800C1D48 */
MATCH static void Boss_Sample1ScriptIdle2(void) {
}

/* func_800C1D50 */
MATCH static void Boss_InstallMtGlausHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseMtGlausEnding, Boss_EndMtGlausBattle, Boss_RunMtGlausEvent);
}

/* func_800C1D88 */
MATCH static u8 Boss_RunMtGlausEvent(u32 mode) {
    if ((u8)mode == 0) {
        if BATTLE_IS_VICTORY () {
            g_UIPanelMode = 2;
            UI_MessageStartArea(MSG_BOSS002_025);
        }
    }
    return 0;
}

/* func_800C1DD4 */
MATCH static void Boss_ChooseMtGlausEnding(void) {
    if (LOWU(g_Battle.outcome.result) & 0x6) {
        Battle_ClearActorEntry(0);
        g_ScriptVars[0]       = 0x24;
        g_SaveData.snd_bgm_id = 0x1B;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1E34 */
MATCH static void Boss_EndMtGlausBattle(void) {
}

/* func_800C1E3C */
MATCH void Boss_InstallNueCaveHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseNueCaveEnding, Boss_EndNueCaveBattle, Boss_RunNueCaveEvent);
}

/* func_800C1E74 */
MATCH static u8 Boss_RunNueCaveEvent(u32 mode) {
    return 0;
}

/* func_800C1E7C */
MATCH static void Boss_ChooseNueCaveEnding(void) {
    if (LOWU(g_Battle.outcome.result) & 0x6) {
        Battle_CopyActorEntry(0, (PartyMember*)g_BattleEnemyBattlers, 0);
        g_ScriptVars[0]       = 0x6D;
        g_SaveData.snd_bgm_id = 0x18;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1EE8 */
MATCH static void Boss_EndNueCaveBattle(void) {
    Battle_ShowActorEntry(0);
}

/* func_800C1F08 */
MATCH void Boss_InstallSample1Hooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseSample1Ending, Boss_EndSample1Battle, Boss_RunSample1Event);
}

/* func_800C1F40 */
MATCH static u8 Boss_RunSample1Event(u32 mode) {
    return 0;
}

/* func_800C1F48 */
MATCH static void Boss_ChooseSample1Ending(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_VICTORY) {
        g_ScenarioState.sub_step = 5;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1F94 */
MATCH static void Boss_EndSample1Battle(void) {
}

/* D_800C1F9C */
u8 g_BossNueScripts[BOSS002_NUE_SCRIPT_COUNT] = {0x00, 0x00, 0x01, 0x01, 0x03, 0x03, 0x08, 0x08,
                                                 0x00, 0x00, 0x05, 0x06, 0x07, 0x00, 0x00, 0x00};

/* D_800C1FAC */
u16 g_BossNueSoundIds[BOSS_ENEMY_SOUND_COUNT] = {0x0600, 0x0600, 0xFFFF, 0x0601};

/* D_800C1FB4 */
u16 g_BossSample1SoundIds[BOSS_ENEMY_SOUND_COUNT] = {0x0600, 0x0600, 0xFFFF, 0xFFFF};

/* D_800C1FBC */
PORT(const)
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitEnemyScript,   Battle_EnemyDoNothing,       Battle_EnemyRequestStance,
    Battle_EnemyUpdateIdle, Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
    Battle_EnemyUpdateHit,  Battle_EnemyUpdateCast,      Battle_EnemyUpdateAction,
    Boss_RunStep,           Battle_EnemyDoNothing,       Battle_EnemyReact};

/* D_800C1FEC */
PORT(const) Callback g_BossStepHandlers[BOSS_STEP_COUNT] = {Boss_StartFleeAnim, Boss_EndFleeAnim};
/* D_800C1FF4 */
PORT(const)
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_TriggerRetreat, Boss_CheckRetreatHP,
                                                                  Boss_MtGlausNueScriptIdle2};

/* D_800C2000 */
PORT(const)
Callback g_BossNueCaveModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitNueCaveScript,      Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Boss_RunNueCaveHitStep,    Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C2030 */
PORT(const)
Callback g_BossNueCaveHitStepHandlers[BOSS_HIT_STEP_COUNT] = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage,
                                                              Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil,
                                                              Boss_EndDefeat,         Battle_EnemyRunHPChange};

/* D_800C2048 */
PORT(const)
Callback g_BossNueCaveScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_NueCaveScriptIdle1,
                                                                Boss_NueCaveScriptIdle2};

/* D_800C2054 */
PORT(const)
Callback g_BossSample1ModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitSample1Script,      Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C2084 */
PORT(const)
Callback g_BossSample1ScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_Sample1ScriptIdle0, Boss_Sample1ScriptIdle1,
                                                                Boss_Sample1ScriptIdle2};
