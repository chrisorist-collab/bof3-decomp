/* boss035: one source file; the bytes show no boundary inside this image. */
#include "boss035_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_RunTorchScript(s32 mode);
static void Boss_RunSample9Script(s32 mode);
static u8   Boss_RunGaistEvent(u32 mode);
static void Boss_ChooseGaistEnding(void);
static void Boss_EndGaistBattle(void);
static u8   Boss_RunSample9Event(u32 mode);
static void Boss_ChooseSample9Ending(void);
static void Boss_EndSample9Battle(void);

/* func_800C181C */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1860 */
MATCH static void Boss_InitGaistScript(void) {
    Boss_StartEnemyScriptAction(g_BossGaistScripts, Boss_EnemyScriptMode, g_BossGaistSoundIds);
}

/* func_800C18C4 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* Boss_DoNothing_800C18FC */
/* func_800C18FC */
MATCH void Boss_DoNothing_800C18FC(void) {
}

/* func_800C1904 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C190C */
MATCH void Boss_ClearWindowBusy(void) {
    u16* flags = &g_Battle.flags;

    if ((*flags & BATTLE_STATE_WINDOW_BUSY) != 0 && WINDOW_EFFECT_IDLE()) {
        g_AreaDrawFlags = 0;
        *flags &= ~BATTLE_STATE_WINDOW_BUSY;
    }
}

/* func_800C1950 */
MATCH static void Boss_RunTorchMode(void) {
    SYS_DISPATCH_TASK(g_BossTorchModeHandlers, mode, g_Self);
}

/* func_800C1994 */
MATCH static void Boss_InitTorchScript(void) {
    Boss_StartEnemyScriptAction(g_BossTorchScripts, Boss_RunTorchScript, g_BossTorchSoundIds);
}

/* func_800C19F8 */
MATCH static void Boss_RunTorchScript(s32 mode) {
    g_BossTorchScriptHandlers[(u8)mode]();
}

/* func_800C1A30 */
MATCH static void Boss_TargetGaist(void) {
    g_Battle.target_selector = 3;
}

/* func_800C1A44 */
MATCH static void Boss_DoNothing_800C1A44(void) {
}

/* func_800C1A4C */
MATCH static void Boss_DoNothing_800C1A4C(void) {
}

/* func_800C1A54 */
MATCH static void Boss_RunSample9Mode(void) {
    SYS_DISPATCH_TASK(g_BossSample9ModeHandlers, mode, g_Self);
}

/* func_800C1A98 */
MATCH static void Boss_InitSample9Script(void) {
    Boss_StartEnemyScriptAction(g_BossGaistScripts, Boss_RunSample9Script, g_BossGaistSoundIds);
}

/* func_800C1AFC */
MATCH static void Boss_RunSample9Script(s32 mode) {
    g_BossSample9ScriptHandlers[(u8)mode]();
}

/* func_800C1B34 */
MATCH static void Boss_DoNothing_800C1B34(void) {
}

/* func_800C1B3C */
MATCH static void Boss_DoNothing_800C1B3C(void) {
}

/* func_800C1B44 */
MATCH static void Boss_DoNothing_800C1B44(void) {
}

/* func_800C1B4C */
MATCH static void Boss_InstallGaistHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseGaistEnding, Boss_EndGaistBattle, Boss_RunGaistEvent);
}

/* func_800C1B84 */
MATCH static u8 Boss_RunGaistEvent(u32 mode) {
    switch ((u8)mode) {
        case BOSS_EVENT_RESTART_BEGIN:
            if (Battle_SlotIsBlocked(3) != 0) {
                g_Battle.outcome.result |= BATTLE_RESULT_VICTORY;
            }
            break;
        case BOSS_EVENT_ACTION_START:
            break;
        case BOSS_EVENT_TURN_END:
            break;
        case BOSS_EVENT_TICK:
            break;
        case BOSS_EVENT_EFFECTS_LOADED:
            break;
        case BOSS_EVENT_RESTART_END:
            break;
    }
    return 0;
}

/* func_800C1BF0 */
MATCH static void Boss_ChooseGaistEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.sub_step = 21;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_SetEndWindowBody.inc.c"

/* func_800C1C3C */
MATCH static void Boss_EndGaistBattle(void) {
    BOSS_SET_END_WINDOW_BODY();
}

/* func_800C1C70 */
MATCH static void Boss_InstallSample9Hooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseSample9Ending, Boss_EndSample9Battle, Boss_RunSample9Event);
}

/* func_800C1CA8 */
MATCH static u8 Boss_RunSample9Event(u32 mode) {
    return 0;
}

/* func_800C1CB0 */
MATCH static void Boss_ChooseSample9Ending(void) {
    BOSS_CHOOSE_SCENARIO_ENDING(5);
}

/* func_800C1CFC */
MATCH static void Boss_EndSample9Battle(void) {
}

/* D_800C1D04 */
u8 g_BossGaistScripts[12] = {0x00, 0x00, 0x01, 0x01, 0x04, 0x04, 0x02, 0x02, 0x00, 0x00, 0x00, 0x00};

/* D_800C1D10 */
u8 g_BossTorchScripts[12] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

/* D_800C1D1C */
u16 g_BossGaistSoundIds[4] = {0x0600, 0x0600, 0x0601, 0xFFFF};

/* D_800C1D24 */
u16 g_BossTorchSoundIds[4] = {0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C1D2C */
Callback g_BossModeHandlers[12] = {Boss_InitGaistScript,      Battle_EnemyDoNothing,       Battle_EnemyRequestStance,
                                   Battle_EnemyUpdateIdle,    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,
                                   Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,      Battle_EnemyUpdateAction,
                                   Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       Battle_EnemyReact};

/* D_800C1D5C */
Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing_800C18FC, Boss_DoNothing, Boss_ClearWindowBusy};

/* D_800C1D68 */
Callback g_BossTorchModeHandlers[12] = {
    Boss_InitTorchScript,        Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C1D98 */
Callback g_BossTorchScriptHandlers[3] = {Boss_TargetGaist, Boss_DoNothing_800C1A44, Boss_DoNothing_800C1A4C};

/* D_800C1DA4 */
Callback g_BossSample9ModeHandlers[12] = {
    Boss_InitSample9Script,      Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C1DD4 */
Callback g_BossSample9ScriptHandlers[3] = {Boss_DoNothing_800C1B34, Boss_DoNothing_800C1B3C, Boss_DoNothing_800C1B44};
