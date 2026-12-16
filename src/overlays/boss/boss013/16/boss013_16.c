/* boss013: one source file; the bytes show no boundary inside this image. */
#include "boss013_16.h"
#include "menu/save_data.h"

static void Boss_RunSunderScript(s32 mode);
static void Boss_RunNinaScript(s32 mode);
static u8   Boss_RunCaptureEvent(u32 mode);
static void Boss_ChooseCaptureEnding(void);
static void Boss_EndCaptureBattle(void);
static void Boss_ChooseRescueEnding(void);
static void Boss_EndRescueBattle(void);
static u8   Boss_RunRescueEvent(u32 mode);

/* func_800C181C */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1860 */
MATCH void Boss_InitBalioScript(void) {
    g_BattleCurrentEnemy->script         = g_BossBalioScripts;
    g_BattleCurrentEnemy->script_handler = Boss_RunBalioScript;
    g_BattleCurrentEnemy->sound_ids      = g_BossBalioSoundIds;
    SELF(PartyMember)->header.mode       = BATTLE_ENEMY_MODE_STANCE;
    if (g_Battle.encounter == BATTLE_ENC_BALIO_SUNDER_CAPTURE) {
        g_BattleCurrentEnemy->base.max_hp  = 0xFFFF;
        g_BattleCurrentEnemy->stats.max_hp = 0xFFFF;
        g_BattleCurrentEnemy->hp           = 65535;
    }
    Area_SceneSelectRecord(0xEE);
    Script_Select(0U);
    SELF(PartyMember)->mirror = 1;
}

/* func_800C18FC */
MATCH void Boss_RunBalioScript(s32 mode) {
    g_BossBalioScriptHandlers[(u8)mode]();
}

/* func_800C1934 */
MATCH static void Boss_SpeakBalioLines(void) {
    u8* flags;

    if (g_Battle.encounter != BATTLE_ENC_BALIO_SUNDER_RESCUE) {
        return;
    }
    if ((g_Battle.boss_flags & 0x1) && !(g_Battle.boss_flags & 0x2)) {
        g_Battle.action_type = 0;
        g_UIPanelMode        = 2;
        UI_MessageStartArea(MSG_BOSS013_038);
        g_Battle.boss_flags |= 2;
    }
    flags = &g_Battle.boss_flags;
    if (!(*flags & 0x10)) {
        return;
    }
    if (*flags & 0x20) {
        return;
    }
    g_Battle.action_type = 3;
    g_UIPanelMode        = 2;
    UI_MessageStartArea(MSG_BOSS013_041);
    *flags |= 0x20;
}

/* func_800C1A04 */
MATCH void Boss_KeepBalioAlive(void) {
    EnemyBattler* work;

    work = g_BattleCurrentEnemy;
    if (work->hp == 0) {
        work->hp = 1;
    }
}

/* func_800C1A2C */
MATCH void Boss_DoNothing(void) {
}

/* func_800C1A34 */
MATCH static void Boss_RunSunderMode(void) {
    SYS_DISPATCH_TASK(g_BossSunderModeHandlers, mode, g_Self);
}

/* func_800C1A78 */
MATCH static void Boss_InitSunderScript(void) {
    g_BattleCurrentEnemy->script         = g_BossSunderScripts;
    g_BattleCurrentEnemy->script_handler = Boss_RunSunderScript;
    g_BattleCurrentEnemy->sound_ids      = g_BossSunderSoundIds;
    SELF(PartyMember)->header.mode       = BATTLE_ENEMY_MODE_STANCE;
    if (g_Battle.encounter == BATTLE_ENC_BALIO_SUNDER_CAPTURE) {
        g_BattleCurrentEnemy->base.max_hp  = 0xFFFF;
        g_BattleCurrentEnemy->stats.max_hp = 0xFFFF;
        g_BattleCurrentEnemy->hp           = 65535;
    }
    Area_SceneSelectRecord(0xEF);
    Script_Select(0U);
    SELF(PartyMember)->mirror = 1;
}

/* func_800C1B14 */
MATCH static void Boss_RunSunderScript(s32 mode) {
    g_BossSunderScriptHandlers[(u8)mode]();
}

/* func_800C1B4C */
MATCH static void Boss_SpeakSunderLines(void) {
    u8           flags;
    volatile u8* live;

    if (g_Battle.encounter == BATTLE_ENC_BALIO_SUNDER_RESCUE) {
        flags = g_Battle.boss_flags;
        if (flags & 1) {
            if (!(flags & 4)) {
                g_Battle.action_type = 0;
                g_UIPanelMode        = 2;
                UI_MessageStartArea(MSG_BOSS013_037);
                g_Battle.boss_flags |= 4;
                live  = &g_Battle.boss_flags;
                flags = *live;
            }
            if (flags & 8) {
                if (!(flags & 0x10)) {
                    g_Battle.action_type = 0;
                    g_UIPanelMode        = 2;
                    UI_MessageStartArea(MSG_BOSS013_040);
                    g_Battle.boss_flags |= 0x10;
                }
            }
            if (g_Battle.boss_flags & 0x20) {
                g_Battle.action_type = 3;
                g_UIPanelMode        = 2;
                UI_MessageStartArea(MSG_BOSS013_042);
            }
        }
    }
}

/* func_800C1C4C */
MATCH static void Boss_ClampSunderHP(void) {
    EnemyBattler* work;

    if ((g_Battle.encounter == BATTLE_ENC_BALIO_SUNDER_RESCUE) && (g_Battle.active_battler == 8)) {
        work = g_BattleCurrentEnemy;
        if (work->turn.hp_change == 0) {
            work->turn.hp_change = 1;
        }
    }
    work = g_BattleCurrentEnemy;
    if (work->hp == 0) {
        work->hp = 1;
    }
}

/* func_800C1CBC */
MATCH static void Boss_SunderScriptIdle2(void) {
}

/* func_800C1CC4 */
MATCH static void Boss_RunNinaMode(void) {
    SYS_DISPATCH_TASK(g_BossNinaModeHandlers, mode, g_Self);
}

/* func_800C1D08 */
MATCH static void Boss_InitNinaScript(void) {
    EnemyBattler* work;

    work                           = g_BattleCurrentEnemy;
    work->script                   = g_BossNinaCaptiveScripts;
    work->script_handler           = Boss_RunNinaScript;
    work->sound_ids                = g_BossNinaSoundIds;
    SELF(PartyMember)->facing      = FACING_UP;
    SELF(PartyMember)->header.mode = BATTLE_ENEMY_MODE_STANCE;
}

/* func_800C1D58 */
MATCH static void Boss_RunNinaFleeStep(void) {
    SYS_DISPATCH_TASK(g_BossNinaFleeStepHandlers, step, g_Self);
}

/* func_800C1D9C */
MATCH static void Boss_StartNinaFlee(void) {
    Area_SceneSelectRecord(0xF9);
    SELF(PartyMember)->active_flags &= 0xFE;
    Script_Select(2);
    SELF(PartyMember)->header.step++;
}

/* func_800C1DF4 */
MATCH static void Boss_MoveNinaFlee(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    if (work->header.flags & 0x80) {
        work->header.step++;
    } else {
        work->pos.x.fixed += COORD_HALF;
        Script_AnimStepLoop();
        Script_AnimStepLoop();
    }
}

/* func_800C1E58 */
MATCH static void Boss_RunNinaScript(s32 mode) {
    g_BossNinaScriptHandlers[(u8)mode]();
}

/* func_800C1E90 */
MATCH static void Boss_UpdateNinaTurn(void) {
    u8* flags;

    flags = &g_Battle.boss_flags;
    if (*flags & 0x1) {
        g_Battle.action_type = 3;
    } else if (g_BossNinaEscapeTurns != 0) {
        g_BossNinaEscapeTurns--;
        g_Battle.action_type = BATTLE_ACTION_NONE;
    } else {
        g_Battle.action_type     = BATTLE_ACTION_ATTACK;
        g_Battle.target_selector = 4;
        *flags |= 1;
        D_80146322--;
    }
}

/* func_800C1F24 */
MATCH static void Boss_RevealNinaSprite(void) {
    u8* flags;

    Battle_OpenPanel();
    SYS_CopyString(*g_TextVariables, g_SaveData.characters[D_80181B11].name, 8);
    Battle_QueueEvent(2, 0, 0, 45, UI_MessageGetText(0x25U));
    g_BossNinaEscapeTurns = 0;
    Party_MemberLoadSprite(CHAR_ID_NINA_YOUNG, 1);
    SELF(PartyMember)->draw_layer = 4;
    g_BattleCurrentEnemy->script  = g_BossNinaRevealedScripts;
    Script_Select((SELF(PartyMember)->facing + 4) & BYTE_MASK);
    flags = &g_Battle.boss_flags;
    *flags |= 0x40;
}

/* func_800C2004 */
MATCH static void Boss_NinaScriptIdle2(void) {
}

/* func_800C200C */
MATCH void Boss_InstallCaptureHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseCaptureEnding, Boss_EndCaptureBattle, Boss_RunCaptureEvent);
}

/* func_800C2044 */
MATCH static u8 Boss_RunCaptureEvent(u32 mode) {
    return 0;
}

/* func_800C204C */
MATCH static void Boss_ChooseCaptureEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 0x32;
        Battle_EndVictory();
    } else {
        g_ScriptVars[0] = 0x32;
        Battle_EndToArea();
        g_Game.battle_order = 3;
    }
}

/* func_800C20B0 */
MATCH static void Boss_EndCaptureBattle(void) {
    Battle_ShowActorEntry(0);
    Battle_ShowActorEntry(1);
}

/* func_800C20D8 */
MATCH void Boss_InstallRescueHooks(void) {
    g_Battle.choose_ending_hook = Boss_ChooseRescueEnding;
    g_Battle.end_hook           = Boss_EndRescueBattle;
    g_Battle.boss_event_hook    = Boss_RunRescueEvent;
    g_BossNinaEscapeTurns       = RANDOM_MASK(2) + 8;
}

/* func_800C2138 */
MATCH static u8 Boss_RunRescueEvent(u32 mode) {
    u8* flags;

    switch ((u8)mode) {
        case BOSS_EVENT_RESTART_BEGIN:
            if ((ENEMY_COMBATANT(3).status & STATUS_LOW_HP) || (ENEMY_COMBATANT(4).status & STATUS_LOW_HP)) {
                g_Battle.boss_flags |= 0x8;
            }
            break;
        case BOSS_EVENT_ACTION_START:
            if ((g_Battle.active_battler == 0) && (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) &&
                !(g_Battle.boss_flags & 0x1)) {
                g_Battle.action_type = BATTLE_ACTION_NONE;
                g_UIPanelMode        = 2;
                UI_MessageStartArea(MSG_BOSS013_039);
            }
            break;
        case BOSS_EVENT_TURN_END:
            flags = &g_Battle.boss_flags;
            if ((*flags & 0x40) || g_BossNinaEscapeTurns) {
                break;
            }
            Battle_OpenPanel();
            SYS_CopyString(*g_TextVariables, g_SaveData.characters[D_80181B11].name, 8);
            Battle_QueueEvent(2, 0, 0, 0x2D, UI_MessageGetText(0x25U));
            g_BossNinaEscapeTurns = 0;
            SELF_SET(&g_BattleEnemyBattlers[2]);
            g_BattleCurrentEnemy = &g_BattleEnemyBattlers[2];
            Party_MemberLoadSprite(1, 1);
            g_BattleCurrentEnemy->script  = g_BossNinaRevealedScripts;
            SELF(PartyMember)->draw_layer = 4;
            Script_Select((SELF(PartyMember)->facing + 4) & BYTE_MASK);
            *flags |= 0x40;
            break;
        case BOSS_EVENT_TICK:
        case BOSS_EVENT_EFFECTS_LOADED:
        case BOSS_EVENT_RESTART_END:
            break;
    }
    return 0;
}

/* func_800C2348 */
MATCH static void Boss_ChooseRescueEnding(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_VICTORY) {
        *g_ScriptVars               = 0x14;
        g_Battle.outcome.reward_exp = ENEMY_COMBATANT(3).exp + ENEMY_COMBATANT(4).exp;
        Battle_EndVictory();
    } else {
        if (g_Battle.boss_flags & 0x40) {
            SELF_SET(&g_BattleEnemyBattlers[2]);
            Area_SceneSelectRecord(0xF9);
            SELF(PartyMember)->active_flags &= 0xFE;
            SELF(PartyMember)->mirror = 1;
            Script_Select(1U);
        }
        *g_ScriptVars = 0x50;
        Battle_EndToArea();
    }
    g_SaveData.snd_bgm_id = 0x31;
    g_GameFlags &= 0xFF7F;
}

/* func_800C243C */
MATCH static void Boss_EndRescueBattle(void) {
    if (!(g_Battle.outcome.result & BATTLE_RESULT_VICTORY)) {
        if (!(g_Battle.boss_flags & 0x1)) {
            Battle_ShowActorEntry(2);
            SELF_SET(Battle_FindActorEntry(2));
            Area_SceneSelectRecord(0xF9);
            SELF(PartyMember)->active_flags &= 0xFE;
            if (g_Battle.boss_flags & 0x40) {
                Script_Select(1);
            } else {
                Script_Begin(5, 4);
            }
            SELF(PartyMember)->mirror = 1;
        }
        Battle_ShowActorEntry(1);
        SELF_SET(Battle_FindActorEntry(1));
        Area_SceneSelectRecord(0xEF);
        Script_Select(0);
        SELF(PartyMember)->script_pc   = g_BattleEnemyBattlers[1].script_pc;
        SELF(PartyMember)->frame_cells = g_BattleEnemyBattlers[1].frame_cells;
        Battle_ShowActorEntry(0);
        SELF_SET(Battle_FindActorEntry(0));
        Area_SceneSelectRecord(0xEE);
        Script_Select(0);
        SELF(PartyMember)->script_pc   = g_BattleEnemyBattlers[0].script_pc;
        SELF(PartyMember)->frame_cells = g_BattleEnemyBattlers[0].frame_cells;
    }
    Scene_RunScenario(1);
    g_Game.members[1].header.flags |= 0x40;
    if (*g_ScriptVars == 0x14) {
        g_Game.battle_order = 6;
    } else {
        g_Game.battle_order = 7;
    }
}

/* D_800C25D8 */
u8 g_BossBalioScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x00, 0x80, 0x01, 0x81, 0x02, 0x82,
                                                  0x01, 0x81, 0x00, 0x80, 0x00, 0x00};

/* D_800C25E4 */
u8 g_BossSunderScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x00, 0x80, 0x01, 0x81, 0x02, 0x82,
                                                   0x01, 0x81, 0x00, 0x80, 0x00, 0x00};

/* D_800C25F0 */
u8 g_BossNinaCaptiveScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x05, 0x85, 0x01, 0x81, 0x05, 0x05,
                                                        0x01, 0x81, 0x05, 0x85, 0x00, 0x00};

/* D_800C25FC */
u8 g_BossNinaRevealedScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x05, 0x05, 0x0D, 0x0D, 0x11, 0x11,
                                                         0x01, 0x01, 0x05, 0x05, 0x00, 0x00};

/* D_800C2608 */
u16 g_BossBalioSoundIds[BOSS_ENEMY_SOUND_COUNT] = {0x0600, 0x0600, 0x0602, 0xFFFF};

/* D_800C2610 */
u16 g_BossSunderSoundIds[BOSS_ENEMY_SOUND_COUNT] = {0x0600, 0x0600, 0x0603, 0xFFFF};

/* D_800C2618 */
u16 g_BossNinaSoundIds[BOSS_ENEMY_SOUND_COUNT] = {0x0601, 0x0601, 0x0400, 0xFFFF};

/* D_800C2620 */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitBalioScript,        Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C2650 */
Callback g_BossBalioScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_SpeakBalioLines, Boss_KeepBalioAlive,
                                                              Boss_DoNothing};

/* D_800C265C */
Callback g_BossSunderModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitSunderScript,       Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C268C */
Callback g_BossSunderScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_SpeakSunderLines, Boss_ClampSunderHP,
                                                               Boss_SunderScriptIdle2};

/* D_800C2698 */
Callback g_BossNinaModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitNinaScript,         Battle_EnemyDoNothing,    Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike, Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Boss_RunNinaFleeStep,     Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C26C8 */
Callback g_BossNinaFleeStepHandlers[BOSS_SUB_STEP_COUNT] = {Boss_StartNinaFlee, Boss_MoveNinaFlee,
                                                            Battle_EnemyEndEscape};

/* D_800C26D4 */
Callback g_BossNinaScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_UpdateNinaTurn, Boss_RevealNinaSprite,
                                                             Boss_NinaScriptIdle2};

/* D_800C26E0 */
u8 g_BossNinaEscapeTurns = 0x00;
