/* boss018: one source file; the bytes show no boundary inside this image. */
#include "boss018_16.h"

static void Boss_RunClawScript(s32 mode);
static void Boss_RunCawerScript(s32 mode);
static void Boss_RunPatrioScript(s32 mode);
static void Boss_RunDodaiScript(s32 mode);
static void Boss_SetDodaiTiles(s32 base, s32 pattern);
static u8   Boss_RunClawEvent(u32 mode);
static void Boss_ChooseClawEnding(void);
static void Boss_EndClawBattle(void);
static u8   Boss_RunCawerEvent(u32 mode);
static void Boss_ChooseCawerEnding(void);
static void Boss_EndCawerBattle(void);
static u8   Boss_RunPatrioEvent(u32 mode);
static void Boss_ChoosePatrioEnding(void);
static void Boss_EndPatrioBattle(void);
static void Boss_SyncDodaiTiles(void);
static void Boss_SetCharacterId(void);

/* func_800C184C */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* Initializes a contest boss entrance script, restoring saved HP/AP if its scene flag is already set. */
#define BOSS018_INIT_CONTEST_SCRIPT(flag_bit, scripts, handler, sound_ids) \
    EnemyBattler* work;                                                    \
                                                                           \
    if (SYS_TestFlag(g_SceneFlags, (flag_bit)) != 0) {                     \
        g_BattleCurrentEnemy->hp = g_SceneSavedContestBossHP;              \
        g_BattleCurrentEnemy->ap = g_SceneSavedContestBossAP;              \
    } else {                                                               \
        SYS_SetFlag(g_SceneFlags, (flag_bit));                             \
    }                                                                      \
    work = g_BattleCurrentEnemy;                                           \
    EnemyBattler_SetScript(work, (scripts), (handler), (sound_ids));       \
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_ENTRANCE);                            \
    Script_Request(2);                                                     \
    Script_AnimStepLoop()

/* Redirects a party leader attack aimed at slot 4 onto target selector 5 (contest boss dodge). */
static inline void Boss_RedirectContestTarget(void) {
    if (g_Game.members[0].u.turn.command.target == 4) {
        g_Battle.target_selector = 5;
    }
}

/* func_800C1890 */
MATCH static void Boss_InitClawScript(void) {
    BOSS018_INIT_CONTEST_SCRIPT(53, g_BossClawScripts, Boss_RunClawScript, g_BossClawSoundIds);
}

/* func_800C1940 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EndEntrance.inc.c"

/* func_800C197C */
MATCH static void Boss_RunClawScript(s32 mode) {
    g_BossClawScriptHandlers[(u8)mode]();
}

/* func_800C19B4 */
MATCH void Boss_RedirectClawTarget(void) {
    Boss_RedirectContestTarget();
}

/* func_800C19D8 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C19E0 */
MATCH void Boss_ClawScriptIdle2(void) {
}

/* func_800C19E8 */
MATCH void Boss_RunCawerMode(void) {
    SYS_DISPATCH_TASK(g_BossCawerModeHandlers, mode, g_Self);
}

/* func_800C1A2C */
MATCH static void Boss_InitCawerScript(void) {
    BOSS018_INIT_CONTEST_SCRIPT(54, g_BossCawerScripts, Boss_RunCawerScript, g_BossCawerSoundIds);
}

/* func_800C1ADC */
MATCH static void Boss_EndCawerEntrance(void) {
    if (Script_AnimStepOnce() != 0) {
        ACTOR_SET_MODE(BATTLE_ENEMY_MODE_STANCE);
    }
}

/* func_800C1B18 */
MATCH static void Boss_RunCawerScript(s32 mode) {
    g_BossCawerScriptHandlers[(u8)mode]();
}

/* func_800C1B50 */
MATCH static void Boss_RedirectCawerTarget(void) {
    Boss_RedirectContestTarget();
}

/* func_800C1B74 */
MATCH void Boss_CawerScriptIdle1(void) {
}

/* func_800C1B7C */
MATCH static void Boss_CawerScriptIdle2(void) {
}

/* func_800C1B84 */
MATCH static void Boss_RunPatrioMode(void) {
    SYS_DISPATCH_TASK(g_BossPatrioModeHandlers, mode, g_Self);
}

/* func_800C1BC8 */
MATCH static void Boss_InitPatrioScript(void) {
    if (SYS_TestFlag(g_SceneFlags, 55) != 0) {
        g_BattleCurrentEnemy->hp = g_SceneSavedContestBossHP;
        g_BattleCurrentEnemy->ap = g_SceneSavedContestBossAP;
    } else {
        SYS_SetFlag(g_SceneFlags, 55U);
    }
    g_BattleCurrentEnemy->script         = g_BossPatrioScripts;
    g_BattleCurrentEnemy->script_handler = Boss_RunPatrioScript;
    g_BattleCurrentEnemy->sound_ids      = g_BossPatrioSoundIds;
    SELF(PartyMember)->header.mode       = BATTLE_ENEMY_MODE_STANCE;
    Script_AnimStepLoop();
}

/* func_800C1C6C */
MATCH static void Boss_RunPatrioScript(s32 mode) {
    g_BossPatrioScriptHandlers[(u8)mode]();
}

/* func_800C1CA4 */
MATCH static void Boss_RedirectPatrioTarget(void) {
    Boss_RedirectContestTarget();
}

/* func_800C1CC8 */
MATCH void Boss_PatrioScriptIdle1(void) {
}

/* func_800C1CD0 */
MATCH void Boss_PatrioScriptIdle2(void) {
}

/* func_800C1CD8 */
MATCH void Boss_RunDodaiMode(void) {
    if (SELF(Actor)->vars[2] == 4) {
        if (SYS_TestFlag(g_SceneFlags, 52)) {
            g_BattleCurrentEnemy->script = g_BossRightDodaiDamagedScripts;
        } else {
            g_BattleCurrentEnemy->script = g_BossRightDodaiScripts;
        }
    } else {
        if (SYS_TestFlag(g_SceneFlags, 51)) {
            g_BattleCurrentEnemy->script = g_BossLeftDodaiDamagedScripts;
        } else {
            g_BattleCurrentEnemy->script = g_BossLeftDodaiScripts;
        }
    }
    g_BossDodaiModeHandlers[SELF(Actor)->header.mode]();
}

/* func_800C1DC4 */
MATCH void Boss_InitDodaiScript(void) {
    if ((SYS_TestFlag(g_SceneFlags, 30) != 0) || (SYS_TestFlag(g_SceneFlags, 35) != 0)) {
        if (SELF(PartyMember)->slot == 4) {
            g_BattleCurrentEnemy->hp = g_SceneSavedRightDodaiHP;
        } else {
            g_BattleCurrentEnemy->hp = g_SceneSavedLeftDodaiHP;
        }
    }
    if (SELF(PartyMember)->slot == 5) {
        SELF(PartyMember)->facing |= 2;
        g_BattleCurrentEnemy->script = g_BossLeftDodaiScripts;
    } else {
        g_BattleCurrentEnemy->script = g_BossRightDodaiScripts;
    }
    g_BattleCurrentEnemy->script_handler = Boss_RunDodaiScript;
    g_BattleCurrentEnemy->sound_ids      = g_BossDodaiSoundIds;
    SELF(PartyMember)->header.mode       = BATTLE_ENEMY_MODE_STANCE;
    Script_AnimStepLoop();
}

/* func_800C1EE4 */
MATCH static void Boss_RunDodaiHitStep(void) {
    SYS_DISPATCH_TASK(g_BossDodaiHitStepHandlers, step, g_Self);
}

/* func_800C1F28 */
MATCH static void Boss_CollapseDodai(void) {
    Script_Select(4);
    Battle_DefeatEnemy();
    if (SELF(PartyMember)->slot == 4) {
        Boss_SetDodaiTiles(1, 2);
    } else {
        Boss_SetDodaiTiles(0, 2);
    }
    g_BattleEnemyBattlers[0].pos.z.part.integer =
        Area_HeightSample(g_BattleEnemyBattlers[0].pos.x.fixed, g_BattleEnemyBattlers[0].pos.y.fixed);
    COORD_INT(g_Game.members[0].pos.z) =
        Area_HeightSample(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed);
    SELF(PartyMember)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_IDLE);
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.sub_step = 0;
}

/* func_800C1FF8 */
MATCH static void Boss_RunDodaiShakeStep(void) {
    SYS_DISPATCH_TASK(g_BossDodaiShakeStepHandlers, step, g_Self);
}

/* func_800C203C */
MATCH static void Boss_ShakeDodai(void) {
    Actor* work;

    work = SELF(Actor);
    work->pos.y.fixed += (g_FrameCount & 0x1) << 9;
}

/* func_800C2064 */
MATCH static void Boss_DodaiShakeStepIdle1(void) {
}

/* func_800C206C */
MATCH static void Boss_DodaiShakeStepIdle2(void) {
}

/* func_800C2074 */
MATCH static void Boss_RunDodaiScript(s32 mode) {
    g_BossDodaiScriptHandlers[(u8)mode]();
}

/* func_800C20AC */
MATCH static void Boss_ClearAction(void) {
    g_Battle.action_type = BATTLE_ACTION_NONE;
}

/* func_800C20BC */
MATCH static void Boss_PlayDodaiHitSE(void) {
    EnemyBattler* work;

    work = g_BattleCurrentEnemy;
    if (work->turn.hp_change > 0) {
        SND_SEQueueSelection((RANDOM_MASK(1)) ? 0x600 : 0x601);
    }
}

/* func_800C210C */
MATCH static void Boss_DodaiScriptIdle2(void) {
}

/* func_800C2114 */
MATCH static void Boss_InstallClawHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseClawEnding, Boss_EndClawBattle, Boss_RunClawEvent);
}

/* func_800C214C */
MATCH static u8 Boss_RunClawEvent(u32 mode) {
    BOSS_RUN_BATTLE_EVENT_BODY(mode);
}

/* Selects the contest ending step (Claw/Cawer) and saves remaining Dodai and boss HP/AP into scene state. */
#define BOSS018_CHOOSE_CONTEST_ENDING(victory_step)           \
    s8 next_step;                                             \
                                                              \
    if (!(g_Battle.outcome.result & BATTLE_RESULT_VICTORY)) { \
        goto next_step;                                       \
    }                                                         \
    if (g_Battle.boss_flags & 0x2) {                          \
        g_ScenarioState.sub_step = 0x1A;                      \
    } else {                                                  \
        g_ScenarioState.sub_step = (victory_step);            \
    }                                                         \
    Battle_EndVictory();                                      \
    goto fallback_step;                                       \
    next_step:                                                \
    if (g_Battle.boss_flags & 0x1) {                          \
        goto after_check;                                     \
    }                                                         \
    if (SYS_TestFlag(g_SceneFlags, 35) == 0) {                \
        goto done_step;                                       \
    }                                                         \
    if (SYS_TestFlag(g_SceneFlags, 36) == 0) {                \
        goto end_step;                                        \
    }                                                         \
    after_check:                                              \
    Battle_EndDefeat();                                       \
    goto fallback_step;                                       \
    end_step:                                                 \
    Boss_SetCharacterId();                                    \
    next_step = 0x3A;                                         \
    goto alt_branch;                                          \
    done_step:                                                \
    Boss_SetCharacterId();                                    \
    next_step = 0x1C;                                         \
    alt_branch:                                               \
    g_ScenarioState.sub_step = next_step;                     \
    Battle_EndToArea();                                       \
    fallback_step:                                            \
    g_SceneSavedRightDodaiHP  = g_BattleEnemyBattlers[1].hp;  \
    g_SceneSavedLeftDodaiHP   = g_BattleEnemyBattlers[2].hp;  \
    g_SceneSavedContestBossHP = g_BattleEnemyBattlers[0].hp;  \
    g_SceneSavedContestBossAP = g_BattleEnemyBattlers[0].ap;  \
    return

/* Restores the contest boss actor `entry_id` (if still alive) plus the two Dodai actors (entries 3 and 4). */
#define BOSS018_END_CONTEST_BATTLE(entry_id)                                                                          \
    u16* row;                                                                                                         \
                                                                                                                      \
    row = &g_BattleEnemyBattlers[0].status;                                                                           \
    if ((*row & 0x4000) == 0) {                                                                                       \
        Battle_CopyActorEntry((entry_id),                                                                             \
                              (PartyMember*)(row - (DECOMP_OFFSETOF(EnemyBattler, status) / sizeof(*row))), 1);       \
        Battle_ShowActorEntry(entry_id);                                                                              \
    }                                                                                                                 \
    Battle_CopyActorEntry(                                                                                            \
        3, (PartyMember*)(row + ((sizeof(EnemyBattler) - DECOMP_OFFSETOF(EnemyBattler, status)) / sizeof(*row))), 0); \
    Battle_ShowActorEntry(3);                                                                                         \
    Battle_CopyActorEntry(                                                                                            \
        4, (PartyMember*)(row + ((2 * sizeof(EnemyBattler) - DECOMP_OFFSETOF(EnemyBattler, status)) / sizeof(*row))), \
        0);                                                                                                           \
    Battle_ShowActorEntry(4)

/* func_800C2258 */
MATCH static void Boss_ChooseClawEnding(void) {
    BOSS018_CHOOSE_CONTEST_ENDING(0x1B);
}

/* func_800C2378 */
MATCH static void Boss_EndClawBattle(void) {
    BOSS018_END_CONTEST_BATTLE(0);
}

/* func_800C23F8 */
MATCH void Boss_InstallCawerHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseCawerEnding, Boss_EndCawerBattle, Boss_RunCawerEvent);
}

/* func_800C2430 */
MATCH static u8 Boss_RunCawerEvent(u32 mode) {
    BOSS_RUN_BATTLE_EVENT_BODY(mode);
}

/* func_800C253C */
MATCH static void Boss_ChooseCawerEnding(void) {
    BOSS018_CHOOSE_CONTEST_ENDING(0x23);
}

/* func_800C265C */
MATCH static void Boss_EndCawerBattle(void) {
    BOSS018_END_CONTEST_BATTLE(1);
}

/* func_800C26DC */
MATCH void Boss_InstallPatrioHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChoosePatrioEnding, Boss_EndPatrioBattle, Boss_RunPatrioEvent);
}

/* func_800C2714 */
MATCH static u8 Boss_RunPatrioEvent(u32 mode) {
    BOSS_RUN_BATTLE_EVENT_BODY(mode);
}

/* func_800C2820 */
MATCH static void Boss_ChoosePatrioEnding(void) {
    s8 step;

    if (!(g_Battle.outcome.result & BATTLE_RESULT_VICTORY)) {
        goto next_step;
    }
    if (g_Battle.boss_flags & 0x2) {
        g_ScenarioState.sub_step = 0x1A;
    } else {
        g_ScenarioState.sub_step = 0x29;
    }
    Battle_EndVictory();
    goto fallback_step;
next_step:
    if (g_Battle.boss_flags & 0x1) {
        goto after_check;
    }
    if (SYS_TestFlag(g_SceneFlags, 35) == 0) {
        goto done_step;
    }
    if (SYS_TestFlag(g_SceneFlags, 36) == 0) {
        goto end_step;
    }
after_check:
    Battle_EndDefeat();
    goto fallback_step;
end_step:
    step = 0x3A;
    goto alt_branch;
done_step:
    step = 0x1C;
alt_branch:
    g_ScenarioState.sub_step = step;
    Boss_SetCharacterId();
    Battle_EndToArea();
fallback_step:
    g_SceneSavedRightDodaiHP  = g_BattleEnemyBattlers[1].hp;
    g_SceneSavedLeftDodaiHP   = g_BattleEnemyBattlers[2].hp;
    g_SceneSavedContestBossHP = g_BattleEnemyBattlers[0].hp;
    g_SceneSavedContestBossAP = g_BattleEnemyBattlers[0].ap;
}

/* func_800C292C */
MATCH static void Boss_EndPatrioBattle(void) {
    BOSS018_END_CONTEST_BATTLE(2);
}

/* func_800C29AC */
MATCH static void Boss_SetDodaiTiles(s32 base, s32 pattern) {
    s32 row;
    s32 col;

    for (row = 0; row < 2; row++) {
        for (col = 0; col < 2; col++) {
            MEM_PTR(u32, MAP_BUNDLE_BASE + AREA_MAP_BUNDLE_SIZE)
            [(g_BossDodaiTileOrigins[base].y + row) * AREA_MAP_BUNDLE->width + (g_BossDodaiTileOrigins[base].x + col)] =
                g_BossDodaiTilePatterns[pattern];
        }
    }
}

/* func_800C2A40 */
MATCH static void Boss_SetCharacterId(void) {
    switch (g_Game.members[0].chr.character_id) {
        case CHAR_ID_RYU_YOUNG:
            g_Game.battle_order = 0x2C;
            break;
        case CHAR_ID_NINA_YOUNG:
            g_Game.battle_order = 0x2D;
            break;
        case CHAR_ID_MOMO:
            g_Game.battle_order = 0x2E;
            break;
        case CHAR_ID_PECO:
            g_Game.battle_order = 0x2F;
            break;
    }
}

/* func_800C2AA4 */
MATCH static void Boss_SyncDodaiTiles(void) {
    if (!(g_BattleEnemyBattlers[1].status & STATUS_KO)) {
        if (g_BattleEnemyBattlers[1].status & STATUS_LOW_HP) {
            SYS_SetFlag(g_SceneFlags, 52);
            SELF_SET(&g_BattleEnemyBattlers[1]);
            Script_Request(3);
            Boss_SetDodaiTiles(1, 1);
        } else {
            SYS_ClearFlag(g_SceneFlags, 52);
            SELF_SET(&g_BattleEnemyBattlers[1]);
            Script_Request(2);
            Boss_SetDodaiTiles(1, 0);
        }
    }
    if (!(g_BattleEnemyBattlers[2].status & STATUS_KO)) {
        if (g_BattleEnemyBattlers[2].status & STATUS_LOW_HP) {
            SYS_SetFlag(g_SceneFlags, 51);
            SELF_SET(&g_BattleEnemyBattlers[2]);
            Script_Request(3);
            Boss_SetDodaiTiles(0, 1);
        } else {
            SYS_ClearFlag(g_SceneFlags, 51);
            SELF_SET(&g_BattleEnemyBattlers[2]);
            Script_Request(2);
            Boss_SetDodaiTiles(0, 0);
        }
    }
    g_BattleEnemyBattlers[0].pos.z.part.integer =
        Area_HeightSample(g_BattleEnemyBattlers[0].pos.x.fixed, g_BattleEnemyBattlers[0].pos.y.fixed);
    COORD_INT(g_Game.members[0].pos.z) =
        Area_HeightSample(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed);
    if (g_Game.members[0].u.turn.action_flags.value & 2) {
        D_801EBF5C = g_Game.members[0].pos.z.fixed;
    }
}

/* D_800C2C38 */
u8 g_BossClawScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x03, 0x83, 0x04, 0x84, 0x05, 0x85,
                                                 0x04, 0x84, 0x03, 0x83, 0x00, 0x00};

/* D_800C2C44 */
u8 g_BossCawerScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x03, 0x83, 0x04, 0x84, 0x05, 0x85,
                                                  0x04, 0x84, 0x03, 0x83, 0x00, 0x00};

/* D_800C2C50 */
u8 g_BossPatrioScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x03, 0x83, 0x04, 0x84, 0x05, 0x85,
                                                   0x04, 0x84, 0x03, 0x83, 0x00, 0x00};

/* D_800C2C5C */
u8 g_BossRightDodaiScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x82, 0x02, 0x82, 0x02, 0x82, 0x02,
                                                       0x82, 0x02, 0x82, 0x02, 0x00, 0x00};

/* D_800C2C68 */
u8 g_BossRightDodaiDamagedScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x83, 0x03, 0x83, 0x03, 0x83, 0x03,
                                                              0x83, 0x03, 0x83, 0x03, 0x00, 0x00};

/* D_800C2C74 */
u8 g_BossLeftDodaiScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x02, 0x82, 0x02, 0x82, 0x02, 0x82,
                                                      0x02, 0x82, 0x02, 0x82, 0x00, 0x00};

/* D_800C2C80 */
u8 g_BossLeftDodaiDamagedScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x03, 0x83, 0x03, 0x83, 0x03, 0x83,
                                                             0x03, 0x83, 0x02, 0x82, 0x00, 0x00};

/* D_800C2C8C */
u16 g_BossClawSoundIds[BOSS_ENEMY_SOUND_COUNT] = {0x0602, 0x0602, 0xFFFF, 0xFFFF};

/* D_800C2C94 */
u16 g_BossCawerSoundIds[BOSS_ENEMY_SOUND_COUNT] = {0x0602, 0x0602, 0xFFFF, 0xFFFF};

/* D_800C2C9C */
u16 g_BossPatrioSoundIds[BOSS_ENEMY_SOUND_COUNT] = {0x0602, 0x0602, 0xFFFF, 0xFFFF};

/* D_800C2CA4 */
u16 g_BossDodaiSoundIds[BOSS_ENEMY_SOUND_COUNT] = {0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF};

/* D_800C2CAC */
PORT(const)
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitClawScript,         Boss_EndEntrance,          Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C2CDC */
PORT(const)
Callback g_BossClawScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_RedirectClawTarget, Boss_DoNothing,
                                                             Boss_ClawScriptIdle2};

/* D_800C2CE8 */
PORT(const)
Callback g_BossCawerModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitCawerScript,        Boss_EndCawerEntrance,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C2D18 */
PORT(const)
Callback g_BossCawerScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_RedirectCawerTarget, Boss_CawerScriptIdle1,
                                                              Boss_CawerScriptIdle2};

/* D_800C2D24 */
PORT(const)
Callback g_BossPatrioModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitPatrioScript,       Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C2D54 */
PORT(const)
Callback g_BossPatrioScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_RedirectPatrioTarget, Boss_PatrioScriptIdle1,
                                                               Boss_PatrioScriptIdle2};

/* D_800C2D60 */
PORT(const)
Callback g_BossDodaiModeHandlers[BOSS018_DODAI_MODE_COUNT] = {
    Boss_InitDodaiScript,        Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Boss_RunDodaiHitStep,      Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact,
    Boss_RunDodaiShakeStep};

/* D_800C2D94 */
PORT(const)
Callback g_BossDodaiHitStepHandlers[BOSS_HIT_STEP_COUNT] = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage,
                                                            Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil,
                                                            Boss_CollapseDodai,     Battle_EnemyRunHPChange};

/* D_800C2DAC */
PORT(const)
Callback g_BossDodaiShakeStepHandlers[BOSS_SUB_STEP_COUNT] = {Boss_ShakeDodai, Boss_DodaiShakeStepIdle1,
                                                              Boss_DodaiShakeStepIdle2};
/* D_800C2DB8 */
PORT(const)
Callback g_BossDodaiScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_ClearAction, Boss_PlayDodaiHitSE,
                                                              Boss_DodaiScriptIdle2};

/* D_800C2DC4 */
Cell2 g_BossDodaiTileOrigins[BOSS018_DODAI_TILE_ORIGIN_COUNT] = {
    {199, 15},
    {193, 15}
};

/* D_800C2DC8 */
u32 g_BossDodaiTilePatterns[BOSS018_DODAI_TILE_PATTERN_COUNT] = {0x10101010, 0xA0A0A0A, 0x6060606};
