/* boss054: one source file; the bytes show no boundary inside this image. */
#include "boss054_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);
static void Boss_StepDropProjectile(void);

/* func_800C1838 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C187C */
MATCH static void Boss_InitEnemyAction(void) {
    Boss_StartEnemyScriptAction(g_BossEnemyScript, Boss_EnemyScriptMode, g_BossEnemyActions);
}

/* func_800C18E0 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C1918 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C1920 */
MATCH static void Boss_EnemyScriptIdle1(void) {
}

/* func_800C1928 */
MATCH static void Boss_EnemyScriptIdle2(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1968 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C1970 */
MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 50;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C19BC */
MATCH static void Boss_EndBattle(void) {
}

/* func_800C19C4 */
MATCH static void Boss_RunBarrageEffect(void) {
    ModeHandlers10 handlers;

    handlers = g_BossBarrageModeHandlers;
    handlers.modes[SELF(PartyMember)->header.mode]();
}

/* func_800C1A54 */
MATCH void Boss_StartBarrageAnim(void) {
    PartyMember* saved;

    saved = SELF(PartyMember);
    SELF_SET(g_BattleActiveEffect->target.party);
    Script_Select(2);
    SELF_SET(saved);
    saved->vars[0] = 8;
    saved->header.mode++;
}

/* func_800C1AB4 */
MATCH void Boss_WaitBarrageSound(void) {
    PartyMember* saved_work;
    s32          timer;

    timer                      = SELF(PartyMember)->vars[0] - 1;
    SELF(PartyMember)->vars[0] = timer;
    if (timer == 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_ENEMY, 1));
        SELF(PartyMember)->header.mode += 1;
    }
    saved_work = (SELF(PartyMember));
    SELF_SET(g_BattleActiveEffect->target.party);
    Script_AnimStepOnce();
    SELF_SET(saved_work);
}

/* func_800C1B40 */
MATCH void Boss_EndBarrageWindup(void) {
    PartyMember* saved;

    saved = SELF(PartyMember);
    SELF_SET((g_BattleActiveEffect->target.bytes));
    if (Script_AnimStepOnce() & BYTE_MASK) {
        saved->timer = 0;
        saved->header.mode++;
    }
    SELF_SET(saved);
}

/* func_800C1BA8 */
MATCH void Boss_SpawnBarrageDrop(void) {
    u32 slot;

    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 93) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    SELF(PartyMember)->timer += 1;
    SELF(PartyMember)->header.mode += 1;
}

/* func_800C1C18 */
MATCH void Boss_WaitBarrageHit(void) {
    u8* selector;
    u32 slot;
    u32 step;

    if (SELF(PartyMember)->timer == 0) {
        selector = (u8*)&g_Battle.target_selector;
        if (Battle_SlotIsBlocked(*selector) & BYTE_MASK) {
            SELF(PartyMember)->header.mode = 9;
            return;
        }
        slot = *selector;
        if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
            step = g_Game.members[slot].header.mode;
        } else {
            step = ENEMY_COMBATANT(slot).header.mode;
        }
        if (step != 6) {
            SELF(PartyMember)->header.mode += 1;
        }
    }
}

/* Shared code, placed here for link order. */
#include "shared/Effect_StartPlaying.inc.c"

/* func_800C1D30 */
MATCH void Boss_RunDropProjectile(void) {
    Callback handlers[BOSS_SINGLE_STEP_COUNT];

    handlers[0] = Boss_StepDropProjectile;
    handlers[SELF(Actor)->header.mode]();
}

/* func_800C1D7C */
MATCH static void Boss_StepDropProjectile(void) {
    StepHandlers3 handlers;

    handlers = g_BossDropProjectileStepHandlers;
    handlers.steps[SELF(PartyMember)->header.step]();
    if (ACTOR_IN_USE(*SELF(PartyMember))) {
        Script_AnimStepLoop();
        Area_AddGridActor();
    }
}

/* func_800C1E0C */
MATCH void Boss_InitDropProjectile(void) {
    Area_SceneSelectRecord(467);
    if (g_Battle.target_selector < 3) {
        SELF(PartyMember)->pos.x = g_Game.members[g_Battle.target_selector].pos.x;
        SELF(PartyMember)->pos.y = g_Game.members[g_Battle.target_selector].pos.y;
    } else {
        SELF(PartyMember)->pos.x = ENEMY_COMBATANT(g_Battle.target_selector).pos.x;
        SELF(PartyMember)->pos.y = ENEMY_COMBATANT(g_Battle.target_selector).pos.y;
    }
    SELF(PartyMember)->vars[5] = -16;
    COORD_INT(SELF(PartyMember)->pos.z) += 0x800;
    SELF(PartyMember)->vars[2]        = 0;
    SELF(PartyMember)->tint.rgb.r     = 0;
    SELF(PartyMember)->tint.rgb.g     = 0;
    SELF(PartyMember)->tint.rgb.b     = 0;
    SELF(PartyMember)->tint.rgb.flags = 0;
    SELF(PartyMember)->active_flags   = 0;
    SELF(PartyMember)->scale_flag     = 0;
    SELF(PartyMember)->mirror         = 0;
    SELF(PartyMember)->draw_layer     = 2;
    Script_Select(3);
    SELF(PartyMember)->header.step++;
}

/* The scratchpad work area is the party member this landing moves; each use reloads the cell. */

/* func_800C1FA8 */
MATCH void Boss_FallDropProjectile(void) {
    COORD_INT(SELF(PartyMember)->pos.z) += SELF(PartyMember)->vars[2];
    SELF(PartyMember)->vars[2] += SELF(PartyMember)->vars[5];
    /* At +0x48 retail adds 0x180 to the result instead of sign-extending it. */
    if (COORD_INT(SELF(PartyMember)->pos.z) <
        FAKE_CALL_WORD2(Area_HeightSample)(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed) + 0x180) {
        SELF(PartyMember)->header.step++;
    }
}

/* func_800C2030 */
MATCH void Boss_HitDropProjectile(void) {
    Battle_MarkDamaged(g_Battle.target_selector);
    g_BattleEffectBattler->timer--;
    Effect_Reset();
}

/* D_800C2078 */
u8       g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT]     = {0x00, 0x00, 0x01, 0x01, 0x04, 0x04,
                                                           0x01, 0x01, 0x00, 0x00, 0x00, 0x00};
/* D_800C2084 */
u16      g_BossEnemyActions[BOSS054_ENEMY_ACTION_COUNT] = {0x0600, 0x0600, 0x0602, 0xFFFF, 0x0601, 0x0000};
/* D_800C2090 */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT]    = {
    Boss_InitEnemyAction,        Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C20C0 */
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_EnemyScriptIdle1,
                                                                  Boss_EnemyScriptIdle2};
