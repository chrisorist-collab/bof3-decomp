/* boss023: one source file; the bytes show no boundary inside this image. */
#include "boss023_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
MATCH void Boss_RunMode(void) {
    SYS_DISPATCH_TASK(g_BossModeHandlers, mode, g_Self);
}

/* func_800C1848 */
MATCH static void Boss_InitEnemyScript(void) {
    if (SELF(Actor)->vars[2] == 3) {
        g_BattleCurrentEnemy->script = g_BossType3EnemyScripts;
    } else {
        g_BattleCurrentEnemy->script = g_BossDefaultEnemyScripts;
    }
    if (SELF(Actor)->vars[2] == 3) {
        g_BattleCurrentEnemy->sound_ids = g_BossType3SoundIds;
    } else if (SELF(Actor)->vars[2] == 4) {
        g_BattleCurrentEnemy->sound_ids = g_BossType4SoundIds;
    } else {
        g_BattleCurrentEnemy->sound_ids = g_BossDefaultSoundIds;
    }
    g_BattleCurrentEnemy->script_handler = Boss_EnemyScriptMode;
    SELF(Actor)->header.mode             = BATTLE_ENEMY_MODE_STANCE;
    Script_AnimStepLoop();
}

/* func_800C1934 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C196C */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C1974 */
MATCH static void Boss_EnemyScriptIdle1(void) {
}

/* func_800C197C */
MATCH static void Boss_EnemyScriptIdle2(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C19BC */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* D_800C1A40 */
u8       g_BossDefaultEnemyScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x81, 0x01, 0x82, 0x02, 0x83, 0x03,
                                                               0x82, 0x02, 0x81, 0x01, 0x00, 0x00};
/* D_800C1A4C */
u8       g_BossType3EnemyScripts[BOSS_ENEMY_SCRIPT_COUNT]   = {0x82, 0x02, 0x83, 0x03, 0x84, 0x04,
                                                               0x83, 0x03, 0x82, 0x02, 0x00, 0x00};
/* D_800C1A58 */
u16      g_BossType3SoundIds[BOSS_ENEMY_ACTION_COUNT]       = {0x0600, 0xFFFF, 0xFFFF, 0xFFFF};
/* D_800C1A60 */
u16      g_BossType4SoundIds[BOSS_ENEMY_ACTION_COUNT]       = {0x0601, 0xFFFF, 0xFFFF, 0xFFFF};
/* D_800C1A68 */
u16      g_BossDefaultSoundIds[BOSS_ENEMY_ACTION_COUNT]     = {0x0602, 0xFFFF, 0xFFFF, 0xFFFF};
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT]        = {
    Boss_InitEnemyScript,        Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_ChooseBattleEndingSet3.inc.c"

#include "overlays/boss/shared/Boss_EndBattleSet2.inc.c"

/* D_800C1AA0 */
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_EnemyScriptIdle1,
                                                                  Boss_EnemyScriptIdle2};
