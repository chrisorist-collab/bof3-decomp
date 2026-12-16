/* boss021: one source file; the bytes show no boundary inside this image. */
#include "boss021_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_RunGolemScript(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C181C */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1860 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(g_BossEmitaiEnemyScript, Boss_EnemyScriptMode, g_BossEnemyActions);
}

/* func_800C18B8 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C18FC */
MATCH static void Boss_StartDeath(void) {
    EnemyBattler* work;

    Script_Request(4);
    SELF(Actor)->mirror = 0;
    Script_AnimStepOnce();
    Battle_DefeatEnemy();
    work = g_BattleCurrentEnemy;
    work->turn.damage_flags.value |= BATTLER_DAMAGE_SKIP_ACTION_STEP;
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_IDLE);
    SELF(Actor)->header.step = 0;
    SELF(Actor)->vars[0]     = 0;
}

/* func_800C198C */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C19C4 */
MATCH static void Boss_EmitaiClearAction(void) {
    g_Battle.action_type = BATTLE_ACTION_NONE;
}

/* func_800C19D4 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C19DC */
MATCH static void Boss_EmitaiScriptIdle2(void) {
}

/* func_800C19E4 */
MATCH static void Boss_RunGolemMode(void) {
    SYS_DISPATCH_TASK(g_BossGolemModeHandlers, mode, g_Self);
}

/* func_800C1A28 */
MATCH static void Boss_InitGolemScript(void) {
    Boss_StartEnemyScript(g_BossGolemScripts, Boss_RunGolemScript, g_BossGolemSoundIds);
}

/* func_800C1A80 */
MATCH static void Boss_RunGolemScript(s32 mode) {
    g_BossGolemScriptHandlers[(u8)mode]();
}

/* func_800C1AB8 */
MATCH static void Boss_GolemScriptIdle0(void) {
}

/* func_800C1AC0 */
MATCH static void Boss_GolemScriptIdle1(void) {
}

/* func_800C1AC8 */
MATCH static void Boss_GolemScriptIdle2(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1B08 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    u8 slot;

    switch ((u8)mode) {
        case BOSS_EVENT_TICK:
            for (slot = 0; slot < BATTLE_PARTY_CHARACTERS_COUNT; slot++) {
                if (Battle_SlotIsBlocked(slot & BYTE_MASK) == 0) {
                    g_Game.members[slot].chr.status |= STATUS_SILENCED;
                }
            }
            for (slot = 3; slot < COMBATANT_COUNT; slot++) {
                if (Battle_SlotIsBlocked(slot & BYTE_MASK) == 0) {
                    ENEMY_COMBATANT(slot & BYTE_MASK).status |= STATUS_SILENCED;
                }
            }
            break;
        case BOSS_EVENT_RESTART_BEGIN:
        case BOSS_EVENT_ACTION_START:
        case BOSS_EVENT_TURN_END:
        case BOSS_EVENT_EFFECTS_LOADED:
        case BOSS_EVENT_RESTART_END:
            break;
    }
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_ChooseBattleEndingSet3.inc.c"

/* func_800C1C64 */
MATCH static void Boss_EndBattle(void) {
    u8* work;

    Battle_ShowActorEntry(0);
    work = (u8*)Battle_FindActorEntry(0);
    SELF_SET(work);
    work[0x2A] = 0;
    Script_Select(4);
    Battle_ClearActorEntry(1);
    Battle_ClearActorEntry(2);
}

/* D_800C1CB0 */
u8 g_BossEmitaiEnemyScript[BOSS_ENEMY_SCRIPT_COUNT] = {0x88, 0x08, 0x88, 0x08, 0x89, 0x09,
                                                       0x88, 0x08, 0x88, 0x08, 0x00, 0x00};

/* D_800C1CBC */
u8 g_BossGolemScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x00, 0x80, 0x01, 0x81, 0x02, 0x82,
                                                  0x01, 0x81, 0x00, 0x80, 0x00, 0x00};

/* D_800C1CC8 */
u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT] = {0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C1CD0 */
u16 g_BossGolemSoundIds[BOSS_ENEMY_SOUND_COUNT] = {0x0600, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C1CD8 */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {Boss_InitEnemyScript,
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

/* D_800C1D08 */
Callback g_BossStepHandlers[BOSS_STEP_COUNT] = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage,
                                                Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil,
                                                Boss_StartDeath,        Battle_EnemyRunHPChange};

/* D_800C1D20 */
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_EmitaiClearAction, Boss_DoNothing,
                                                                  Boss_EmitaiScriptIdle2};

/* D_800C1D2C */
Callback g_BossGolemModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitGolemScript,        Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C1D5C */
Callback g_BossGolemScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_GolemScriptIdle0, Boss_GolemScriptIdle1,
                                                              Boss_GolemScriptIdle2};
