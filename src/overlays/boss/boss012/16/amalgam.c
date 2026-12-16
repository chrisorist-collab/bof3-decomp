/* boss012: one source file; the bytes show no boundary inside this image. */
#include "boss012_16.h"

/* D_800C1800 */

static void Boss_AmalgamDeathDrawFade(s32 shade);

static void Boss_AmalgamDeathStart(void);
static void Boss_EnemyScriptMode(s32 mode);
static void Boss_AmalgamDeathDrawStrip(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_AmalgamInitEnemyScript(void) {
    EnemyBattler* work;
    u8*           spad;

    work = g_BattleCurrentEnemy;
    spad = SELF(u8);
    EnemyBattler_SetScript(work, g_BossAmalgamEnemyScript, Boss_EnemyScriptMode, g_BossAmalgamEnemyActions);
    GFX_PaletteStartAnimation(spad, (u8*)g_BossAmalgamPaletteAnimation);
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_STANCE);
    Script_AnimStepLoop();
}

/* func_800C18B4 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C18F8 */
MATCH static void Boss_AmalgamUpdateDeathStep(void) {
    SYS_DISPATCH_TASK(g_BossAmalgamDeathStepHandlers, sub_step, g_Self);
}

/* func_800C193C */
MATCH void Boss_AmalgamDeathWait(void) {
    if (Script_AnimStepLoop() != 0) {
        SELF(Actor)->vars[0] = 1;
    }
}

/* func_800C1978 */
MATCH static void Boss_AmalgamDeathStart(void) {
    g_Battle.flags |= BATTLE_STATE_EFFECT_LOADING;
    Script_AnimStepOnce();
    GFX_ClearRect(832, 256, 128, 256);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_ENEMY, 1));
    SELF(Actor)->args[0]  = (s16)SELF(Actor)->screen_x;
    SELF(Actor)->args[1]  = SELF(Actor)->screen_y;
    SELF(Actor)->screen_x = 50;
    SELF(Actor)->screen_y = 65;
    SELF(Actor)->gravity  = 0;
    SELF(Actor)->active_flags |= 0x88;
    Boss_AmalgamDeathDrawStrip(LOHU(SELF(Actor)->gravity));
    SELF(Actor)->vars[0] = 2;
}

/* func_800C1A24 */
MATCH static void Boss_AmalgamDeathWipe(void) {
    Boss_AmalgamDeathDrawStrip((u16)SELF(Actor)->gravity);
    Boss_AmalgamDeathDrawFade((u16)SELF(Actor)->gravity);
    SELF(Actor)->gravity += 2;
    if (SELF(Actor)->gravity == 0x56) {
        SELF(Actor)->vars[0] = 3;
    }
}

/* func_800C1A90 */
MATCH static void Boss_AmalgamDeathEnd(void) {
    EnemyBattler* work;

    GFX_PaletteFreeSlotOwner(g_Self);
    Battle_DefeatEnemy();
    work = g_BattleCurrentEnemy;
    work->turn.damage_flags.value |= BATTLER_DAMAGE_SKIP_ACTION_STEP;
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_IDLE);
    SELF(Actor)->header.step = 0;
    SELF(Actor)->vars[0]     = 0;
}

/* func_800C1B18 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C1B50 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C1B58 */
MATCH static void Boss_AmalgamScriptIdle1(void) {
}

/* func_800C1B60 */
MATCH static void Boss_AmalgamScriptIdle2(void) {
}

/* Shared code, placed here for link order. */
/* func_800C1B68 */
MATCH void Boss_InstallAmalgamHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseBattleEnding, Boss_EndBattle, Boss_RunBattleEvent);
}

/* func_800C1BA0 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1BA8 */
MATCH static void Boss_ChooseBattleEnding(void) {
    u8* status;
    u8  bits;

    status = &g_Battle.outcome.result;
    bits   = *status;
    if (bits & BATTLE_RESULT_VICTORY) {
        g_ScriptVars[0] = 0x23;
        *status         = bits | BATTLE_RESULT_NO_BGM;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1C00 */
MATCH static void Boss_EndBattle(void) {
}

/* func_800C1C08 */
MATCH static void Boss_AmalgamDeathDrawStrip(s32 mode) {
    SPRT*  sprt;
    Actor* task;
    s32    y1;
    s32    y2;

    GFX_ADD_DRAW_MODE(GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_HALF, 0x340, 0x100));

    sprt = GFX_CURSOR(SPRT);
    PSX_SET_NEUTRAL_RGB(sprt);
    task     = SELF(Actor);
    sprt->x0 = task->args[0] - 0x28;
    y1       = task->args[1];
    y2       = task->gravity - 0x3C;
    sprt->w  = 0x68;
    setUV0(sprt, 0, mode);
    sprt->h  = 0x56;
    sprt->y0 = y1 + y2;
    SetSprt(sprt);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_800C1CD8 */
MATCH static void Boss_AmalgamDeathDrawFade(s32 shade) {
    POLY_FT4* poly;
    s32       bottom;
    Actor*    task;

    GFX_ADD_DRAW_MODE(GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_HALF, 0x340, 0x100));

    poly        = GFX_CURSOR(POLY_FT4);
    poly->tpage = GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_HALF, 0x340, 0x100);
    PSX_SET_NEUTRAL_RGB(poly);
    task = SELF(Actor);
    setXY2(poly, task->args[0] - 0x28, 0, task->args[0] + 0x40, 0);
    poly->x2 = task->args[0] - 0x28;
    bottom   = task->gravity - 0x3C;
    poly->y2 = task->args[1] + bottom;
    poly->x3 = task->args[0] + 0x40;
    poly->y3 = (task->args[1] - 0x3C) + task->gravity;
    setUV4(poly, 0, shade, 0x68, shade, 0, shade, 0x68, shade);
    SetPolyFT4(poly);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* D_800C1E14 */
u8  g_BossAmalgamEnemyScript[BOSS_ENEMY_SCRIPT_COUNT]       = {0x00, 0x80, 0x01, 0x81, 0x02, 0x82,
                                                               0x01, 0x81, 0x00, 0x80, 0x00, 0x00};
/* D_800C1E20 */
u16 g_BossAmalgamEnemyActions[BOSS012_AMALGAM_ACTION_COUNT] = {
    0x0600, 0x0600, 0xFFFF, 0x0601, 0x8401, 0x031E, 0x2018, 0x0307, 0x2718, 0x0307, 0x2E18, 0x0307,
    0x3518, 0x0307, 0x3C18, 0x0307, 0x4318, 0x0307, 0x4A18, 0x0307, 0x08FF, 0,      0x8401, 0x031E,
    0x5118, 0x0307, 0x5818, 0x0307, 0x5F18, 0x1707, 0x6601, 0x0A1E, 0x01FF, 0};
/* D_800C1E64 */
u8* g_BossAmalgamPaletteAnimation[BOSS012_PALETTE_ANIM_COUNT] = {
    (u8*)&g_BossAmalgamEnemyActions[4], (u8*)&g_BossAmalgamEnemyActions[22], (u8*)&g_BossAmalgamEnemyActions[4],
    (u8*)&g_BossAmalgamEnemyActions[22]};
/* D_800C1E74 */
PORT(const)
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {Boss_AmalgamInitEnemyScript,
                                                        Battle_EnemyDoNothing,
                                                        Battle_EnemyRequestStance,
                                                        Battle_EnemyUpdateIdle,
                                                        Battle_EnemyModeStartAction,
                                                        Battle_EnemyUpdateStrike,
                                                        Boss_RunStep,
                                                        Battle_EnemyUpdateCast,
                                                        Battle_EnemyUpdateAction,
                                                        Battle_EnemyRunEscapeStep,
                                                        Battle_EnemyDoNothing,
                                                        Battle_EnemyReact};
/* D_800C1EA4 */
PORT(const)
Callback g_BossStepHandlers[BOSS_STEP_COUNT] = {Battle_EnemyEnterStep1,      Battle_EnemyUpdateDamage,
                                                Battle_EnemyEnterStep1,      Battle_EnemyUpdateRecoil,
                                                Boss_AmalgamUpdateDeathStep, Battle_EnemyRunHPChange};
/* D_800C1EBC */
PORT(const)
Callback g_BossAmalgamDeathStepHandlers[BOSS012_DEATH_STEP_COUNT] = {Boss_AmalgamDeathWait, Boss_AmalgamDeathStart,
                                                                     Boss_AmalgamDeathWipe, Boss_AmalgamDeathEnd};
/* D_800C1ECC */
PORT(const)
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_AmalgamScriptIdle1,
                                                                  Boss_AmalgamScriptIdle2};
