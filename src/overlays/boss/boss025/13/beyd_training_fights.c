/* boss025: one source file; the bytes show no boundary inside this image. */
#include "boss025_13.h"
#include "menu/save_data.h"

static void Boss_EnemyScriptMode(s32 index);
static void Boss_RunBeydDuelScript(s32 mode);
static void Boss_RunZigScript(s32 mode);
static void Boss_ChooseTraining1Ending(void);
static void Boss_EndTraining1Battle(void);
static u8   Boss_RunTraining1Event(u32 mode);
static void Boss_ChooseTraining2Ending(void);
static void Boss_EndTraining2Battle(void);
static u8   Boss_RunTraining2Event(u32 mode);
static u8   Boss_RunZigDuelEvent(u32 mode);
static void Boss_ChooseZigDuelEnding(void);
static void Boss_EndZigDuelBattle(void);

/* func_800C1850 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1894 */
MATCH static void Boss_InitEnemyScript(void) {
    EnemyBattler* enemy;
    u16           v;

    enemy                 = g_BattleCurrentEnemy;
    enemy->script         = g_BossBeydEnemyScript;
    enemy->script_handler = Boss_EnemyScriptMode;
    enemy->sound_ids      = g_BossBeydEnemyActions;

    SELF(PartyMember)->header.mode = BATTLE_ENEMY_MODE_STANCE;
    Script_AnimStepLoop();
    if (g_Battle.encounter == BATTLE_ENC_BEYD_TRAINING_2) {
        Battle_LoadEnemyBattler(0, Battle_FindEnemySlotById(89));
        g_BattleCurrentEnemy->identified        = 1;
        g_BattleCurrentEnemy->voice_bank_offset = 30;

        enemy               = g_BattleCurrentEnemy;
        v                   = g_SaveData.characters[CHAR_ID_RYU_ADULT].stats.max_hp;
        enemy->hp           = v;
        enemy->base.max_hp  = v;
        enemy->stats.max_hp = v;

        v                  = g_SaveData.characters[CHAR_ID_RYU_ADULT].stats.power;
        enemy->base.power  = v;
        enemy->stats.power = v;

        v                    = g_SaveData.characters[CHAR_ID_RYU_ADULT].stats.defense;
        enemy->base.defense  = v;
        enemy->stats.defense = v;
    }
}

/* func_800C197C */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C19C0 */
MATCH static void Boss_StartDeath(void) {
    Script_Request(0xFU);
    SELF(PartyMember)->mirror = 0;
    Script_AnimStepOnce();
    Battle_DefeatEnemy();
    SELF(PartyMember)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    SELF(PartyMember)->header.mode  = BATTLE_ENEMY_MODE_IDLE;
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.sub_step = 0;
    if (g_Battle.encounter == BATTLE_ENC_BEYD_TRAINING_1) {
        g_UIPanelMode = 2;
        UI_MessageStartArea(MSG_BOSS025_032);
    }
}

/* func_800C1A68 */
MATCH static void Boss_EnemyScriptMode(s32 index) {
    g_BossBeydEnemyScriptModeHandlers[(u8)index]();
}

/* func_800C1AA0 */
MATCH static void Boss_BeydForceAttack(void) {
    if (g_Battle.encounter == BATTLE_ENC_BEYD_TRAINING_1) {
        if (g_BattleTurnCursor != 0) {
            g_BattleCurrentEnemy->turn.damage_flags.value &= ~BATTLER_DAMAGE_DEFENDING;
        }
        g_Battle.action_type = BATTLE_ACTION_ATTACK;
    }
}

/* func_800C1AF8 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C1B00 */
MATCH static void Boss_BeydShowActorEntry(void) {
    u16* flags = &g_Battle.flags;

    if ((*flags & BATTLE_STATE_WINDOW_BUSY) && WINDOW_EFFECT_IDLE()) {
        Battle_ShowActorEntry(0);
        g_AreaDrawFlags = 0;
        *flags &= ~BATTLE_STATE_WINDOW_BUSY;
    }
}

/* func_800C1B6C */
MATCH static void Boss_RunBeydDuelMode(void) {
    SYS_DISPATCH_TASK(g_BossBeydDuelModeHandlers, mode, g_Self);
}

/* func_800C1BB0 */
MATCH static void Boss_InitBeydDuelScript(void) {
    EnemyBattler* enemy;
    u16           v;

    enemy                 = g_BattleCurrentEnemy;
    enemy->script         = g_BossBeydEnemyScript;
    enemy->script_handler = Boss_RunBeydDuelScript;
    enemy->sound_ids      = g_BossBeydEnemyActions;

    SELF(PartyMember)->header.mode = BATTLE_ENEMY_MODE_STANCE;
    Script_AnimStepLoop();
    SELF(PartyMember)->facing = FACING_UP;

    g_BattleCurrentEnemy->identified = 1;

    enemy               = g_BattleCurrentEnemy;
    v                   = g_SaveData.characters[CHAR_ID_RYU_ADULT].stats.max_hp;
    enemy->hp           = v;
    enemy->base.max_hp  = v;
    enemy->stats.max_hp = v;

    v                  = g_SaveData.characters[CHAR_ID_RYU_ADULT].stats.power;
    enemy->base.power  = v;
    enemy->stats.power = v;

    v                    = g_SaveData.characters[CHAR_ID_RYU_ADULT].stats.defense;
    enemy->base.defense  = v;
    enemy->stats.defense = v;
}

/* func_800C1C6C */
MATCH static void Boss_RunBeydDuelHitStep(void) {
    SYS_DISPATCH_TASK(g_BossBeydDuelHitStepHandlers, step, g_Self);
}

/* func_800C1CB0 */
MATCH static void Boss_StartBeydDuelDeath(void) {
    Script_Request(0xF);
    SELF(PartyMember)->mirror = 0;
    Script_AnimStepOnce();
    Battle_DefeatEnemy();
    SELF(PartyMember)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    SELF(PartyMember)->header.mode  = BATTLE_ENEMY_MODE_IDLE;
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.sub_step = 0;
}

/* func_800C1D2C */
MATCH static void Boss_RunBeydDuelScript(s32 mode) {
    g_BossBeydDuelScriptHandlers[(u8)mode]();
}

/* func_800C1D64 */
MATCH static void Boss_BeydSelectTarget(void) {
    g_Battle.target_selector = 4;
}

/* func_800C1D78 */
MATCH static void Boss_BeydDuelScriptIdle1(void) {
}

/* func_800C1D80 */
MATCH static void Boss_BeydDuelScriptIdle2(void) {
}

/* func_800C1D88 */
MATCH static void Boss_RunZigMode(void) {
    SYS_DISPATCH_TASK(g_BossZigModeHandlers, mode, g_Self);
}

/* func_800C1DCC */
MATCH static void Boss_InitZigScript(void) {
    EnemyBattler* work;

    work                           = g_BattleCurrentEnemy;
    work->script                   = g_BossZigScripts;
    work->script_handler           = Boss_RunZigScript;
    work->sound_ids                = g_BossZigSoundIds;
    SELF(PartyMember)->facing      = FACING_RIGHT;
    SELF(PartyMember)->header.mode = BATTLE_ENEMY_MODE_STANCE;
    Script_AnimStepLoop();
}

/* func_800C1E34 */
MATCH static void Boss_ZigPickEnemyScript(void) {
    if ((g_BattleBossFlagsWord & 0x2800) != 0x800) {
        if (g_BattleCurrentEnemy->turn.damage_flags.value & BATTLER_DAMAGE_DEFENDING) {
            Battle_RequestEnemyScript(8);
        } else {
            Battle_RequestEnemyScript(0);
        }
    } else {
        Script_Request(0xC);
    }
    Battle_IsEnemyBlocked();
    SELF(PartyMember)->header.mode++;
}

/* func_800C1EC8 */
MATCH static void Boss_RunZigStrikeStep(void) {
    SYS_DISPATCH_TASK(g_BossZigStrikeStepHandlers, step, g_Self);
}

/* func_800C1F0C */
MATCH static void Boss_ZigWaitAttackSE(void) {
    u8 count;

    Battle_IsEnemyBlocked();
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        Battle_PlayEnemySE(*g_BattleCurrentEnemy->sound_ids);
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_800C1F90 */
MATCH static void Boss_ZigApplyHit(void) {
    if (Battle_IsEnemyBlocked()) {
        Battle_MarkDamaged(g_Battle.target_selector);
        if (RANDOM_MASK(3) == 0) {
            g_Battle.flags |= BATTLE_STATE_CRITICAL;
            g_Battle.boss_flags |= 0x10;
            Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 2);
        }
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Battle_ResetEnemyTurn();
    }
}

/* func_800C2030 */
MATCH static void Boss_RunZigHitStep(void) {
    SYS_DISPATCH_TASK(g_BossZigHitStepHandlers, step, g_Self);
}

/* func_800C2074 */
MATCH static void Boss_StartZigDeath(void) {
    Script_Request(0xD);
    SELF(PartyMember)->mirror = 0;
    Script_AnimStepOnce();
    Battle_DefeatEnemy();
    SELF(PartyMember)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    SELF(PartyMember)->header.mode  = BATTLE_ENEMY_MODE_IDLE;
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.sub_step = 0;
}

/* func_800C20F0 */
MATCH static void Boss_RunZigScript(s32 mode) {
    g_BossZigScriptHandlers[(u8)mode]();
}

/* func_800C2128 */
MATCH static void Boss_ZigSelectTarget(void) {
    if (!(g_Battle.boss_flags & 0x8)) {
        g_Battle.target_selector = 3;
    } else {
        g_Battle.action_type = BATTLE_ACTION_NONE;
    }
}

/* func_800C2160 */
MATCH static void Boss_MarkZigStruck(void) {
    u8* flag = &g_Battle.boss_flags;
    *flag |= 0x20;
}

/* func_800C217C */
MATCH static void Boss_ZigScriptIdle2(void) {
}

/* func_800C2184 */
MATCH static void Boss_InstallTraining1Hooks(void) {
    u16  hp;
    u16  max_hp;
    u16  ap;
    u16  max_ap;
    u16* hp_cell;

    g_Battle.choose_ending_hook = Boss_ChooseTraining1Ending;
    g_Battle.end_hook           = Boss_EndTraining1Battle;
    g_Battle.boss_event_hook    = Boss_RunTraining1Event;
    g_Battle.outcome.surprise   = 3;

    hp_cell = &g_BattlePartyBattlers[0].chr.hp;
    hp      = *hp_cell;
    max_hp  = g_BattlePartyBattlers[0].chr.stats.max_hp;
    ap      = g_BattlePartyBattlers[0].chr.ap;
    max_ap  = g_BattlePartyBattlers[0].chr.stats.max_ap;

    g_BossSavedTrainingHP = hp;
    *hp_cell              = max_hp;
    g_BossSavedTrainingAP = ap;
    g_PartyLeaderAP[0]    = max_ap;
}

/* func_800C2208 */
MATCH static u8 Boss_RunTraining1Event(u32 mode) {
    switch (mode & BYTE_MASK) {
        case BOSS_EVENT_TICK:
            if (!(g_Battle.boss_flags & 0x20) && g_Battle.phase.mode == 1) {
                Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 8);
                g_Battle.boss_flags |= 0x20;
            }
            if (!(g_Battle.boss_flags & 0x10) && LOHU(g_Battle.phase) == 3) {
                g_Game.members[0].u.turn.command.type        = BATTLE_COMMAND_ATTACK;
                g_Game.members[0].chr.stats.accuracy         = 100;
                g_Game.members[0].chr.stats.critical_chance  = 0;
                g_Game.members[0].u.turn.command.target      = 3;
                g_BattleEnemyBattlers[0].turn.command.target = 0;
                g_BattleEnemyBattlers[0].turn.command.type   = 2;
                g_Battle.turn_order[0]                       = 0;
                g_Battle.turn_order[1]                       = 3;
                g_Battle.turn_order[2]                       = 0;
                g_Battle.turn_order[3]                       = 3;
                g_Battle.turn_order[4]                       = 0;
                g_Battle.turn_order[5]                       = 3;
                g_Battle.turn_order[6]                       = 0;
                g_Battle.turn_count                          = 7;
                g_BattleEnemyBattlers[0].turn.damage_flags.value |= 2;
                g_Battle.boss_flags |= 0x10;
            }
            if (!(g_Battle.boss_flags & 1)) {
                g_UIPanelMode = 2;
                UI_MessageStartArea(MSG_BOSS025_025);
                g_Battle.boss_flags |= 1;
            } else if (!(g_Battle.boss_flags & 2)) {
                SELF_SET((PartyMember*)g_BattleEnemyBattlers);
                Battle_RequestEnemyScript(8);
                g_Battle.boss_flags |= 2;
            } else if ((g_BattleBossFlagsWord & 0x600) == 0x200) {
                g_UIPanelMode = 2;
                UI_MessageStartArea(MSG_BOSS025_026);
                g_Battle.boss_flags |= 4;
            } else {
                if (g_Battle.turn_cursor == 4) {
                    if ((LOW(g_Game) & 0xFFFF00) == 0x10600) {
                        g_Game.members[0].u.turn.hp_change = 0;
                        g_Game.members[0].u.turn.ap_change = 0;
                        g_Battle.action_type               = 0xFF;
                        break;
                    }
                    if ((LOW(g_Game) & 0xFFFF00) == 0x200) {
                        goto set_flag;
                    }
                }
                if (g_Battle.turn_cursor == 6 && (LOW(g_Game) & 0xFFFF00) == 0x200) {
                set_flag:
                    g_BattleState |= 0x40;
                }
                break;
            }
            break;
        case BOSS_EVENT_RESTART_BEGIN:
            g_Battle.round = (g_Battle.turn_cursor >> 1) + 1;
            if (g_Battle.turn_cursor == 1) {
                g_UIPanelMode = 2;
                UI_MessageStartArea(MSG_BOSS025_027);
            } else if (g_Battle.turn_cursor == 2) {
                g_UIPanelMode                         = 2;
                g_Game.members[0].u.turn.command.type = BATTLE_COMMAND_ATTACK;
                UI_MessageStartArea(MSG_BOSS025_028);
            } else if (g_Battle.turn_cursor == 3) {
                g_UIPanelMode = 2;
                UI_MessageStartArea(MSG_BOSS025_029);
            } else if (g_Battle.turn_cursor == 4 && !(g_Battle.flags & 0x40)) {
                g_Game.members[0].u.turn.command.type = BATTLE_COMMAND_ABILITY;
                g_Game.members[0].u.turn.command.id   = 0x46;
            } else if (g_Battle.turn_cursor == 5) {
                g_UIPanelMode = 2;
                UI_MessageStartArea(MSG_BOSS025_030);
            } else if (g_Battle.turn_cursor == 6 && !(g_Battle.flags & 0x40)) {
                g_UIPanelMode = 2;
                UI_MessageStartArea(MSG_BOSS025_031);
                g_Game.members[0].u.turn.command.type       = BATTLE_COMMAND_ATTACK;
                g_Game.members[0].chr.stats.critical_chance = 100;
                g_BattleEnemyBattlers[0].hp                 = 1;
            }
            break;
        case BOSS_EVENT_ACTION_START:
        case BOSS_EVENT_TURN_END:
        case BOSS_EVENT_EFFECTS_LOADED:
        case BOSS_EVENT_RESTART_END:
            break;
    }
    return 0;
}

/* func_800C2634 */
MATCH static void Boss_ChooseTraining1Ending(void) {
    g_ScenarioState.sub_step = 4;
    g_Game.members[0].chr.hp = g_BossSavedTrainingHP;
    g_PartyLeaderAP[0]       = g_BossSavedTrainingAP;
    Battle_EndToArea();
}

/* func_800C2680 */
MATCH static void Boss_EndTraining1Battle(void) {
    u16* flags;
    u8   i;

    BATTLE_RAISE_STATE(BATTLE_STATE_WINDOW_BUSY);
    UI_ModeSet(UI_MODE_SLOW_FADE_OUT);
    g_PartySize = g_SceneSavedPartySize;
    for (i = 0; i < g_PartySize; i++) {
        g_SaveData.party.order[PARTY_ORDER_BATTLE][i] = g_SceneSavedBattleOrder[i];
    }
    g_Game.party_size = 3;
}

/* func_800C2710 */
MATCH void Boss_InstallTraining2Hooks(void) {
    g_Battle.choose_ending_hook = Boss_ChooseTraining2Ending;
    g_Battle.end_hook           = Boss_EndTraining2Battle;
    g_Battle.boss_event_hook    = Boss_RunTraining2Event;
    D_801FE4F0                  = 0;
    D_801FE4E8                  = 0;
    D_801FE4EF                  = 0;
}

/* func_800C2760 */
MATCH static u8 Boss_RunTraining2Event(u32 mode) {
    s16 hp_change;

    switch (mode & BYTE_MASK) {
        case BOSS_EVENT_RESTART_BEGIN:
            if ((g_Battle.active_battler == 3) && (g_Battle.target_selector < 3)) {
                hp_change = g_Game.members[g_Battle.target_selector].u.turn.hp_change;
                if (hp_change > 0) {
                    D_801FE4F0 += hp_change;
                    break;
                }
            }
            if ((g_Battle.target_selector == 3) || (g_Battle.target_selector & BATTLE_TARGET_BOTH_SIDES)) {
                if (!(g_BattleEnemyBattlers[0].turn.damage_flags.value & BATTLER_DAMAGE_DEFENDING)) {
                    hp_change = g_BattleEnemyBattlers[0].turn.hp_change;
                    if (hp_change > 0) {
                        D_801FE4E8 += hp_change;
                        break;
                    }
                } else {
                    D_801FE4EF += 1;
                }
            }
            break;
        case BOSS_EVENT_ACTION_START:
            if (g_Battle.turn_cursor != 1) {
                break;
            }
            if (g_BattleEnemyBattlers[0].choice_ai != g_Battle.turn_cursor) {
                break;
            }
            g_BattleEnemyBattlers[0].header.mode       = BATTLE_ENEMY_MODE_STANCE;
            g_BattleEnemyBattlers[0].header.step       = 0;
            g_BattleEnemyBattlers[0].turn.command.type = BATTLE_COMMAND_DEFEND;
            g_BattleEnemyBattlers[0].turn.damage_flags.value |= BATTLER_DAMAGE_DEFENDING;
            break;
        case BOSS_EVENT_TURN_END:
            if (g_Battle.round == 21) {
                g_BattleResult |= 4;
            }
            break;
        case BOSS_EVENT_TICK:
            if (g_Battle.boss_flags & 0x20) {
                break;
            }
            if (g_Battle.phase.mode != BATTLE_MODE_COMMANDS) {
                break;
            }
            Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 8);
            g_Battle.boss_flags |= 0x20;
            break;
        case BOSS_EVENT_EFFECTS_LOADED:
        case BOSS_EVENT_RESTART_END:
            break;
    }
    return 0;
}

/* func_800C2984 */
MATCH static void Boss_ChooseTraining2Ending(void) {
    BOSS_SEND_PARTY_TO_ENDING_POSE(0)
    BOSS_SEND_PARTY_TO_ENDING_POSE(1)
    BOSS_SEND_PARTY_TO_ENDING_POSE(2)
    *g_ScriptVars = 4;
    Battle_EndToArea();
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_SetEndWindowBody.inc.c"

/* func_800C2B2C */
MATCH static void Boss_EndTraining2Battle(void) {
    BOSS_SET_END_WINDOW_BODY();
}

/* func_800C2B60 */
MATCH void Boss_InstallZigDuelHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseZigDuelEnding, Boss_EndZigDuelBattle, Boss_RunZigDuelEvent);
}

/* func_800C2B98 */
MATCH static u8 Boss_RunZigDuelEvent(u32 mode) {
    u8 damage_flags;
    u8 battler;

    switch (mode & BYTE_MASK) {
        case BOSS_EVENT_RESTART_BEGIN:
            if (g_BattleEnemyBattlers[0].status & STATUS_KO) {
                g_Battle.outcome.result |= 4;
                g_Battle.boss_flags |= 1;
            } else if (g_BattleEnemyBattlers[1].status & STATUS_KO) {
                g_Battle.outcome.result |= 4;
                g_Battle.boss_flags |= 2;
            } else {
                if (g_Battle.outcome.result == 0 && !(g_Battle.boss_flags & 8)) {
                    battler = g_Battle.turn_order[g_Battle.turn_cursor - 1];
                    if (BATTLER_IS_PLAYER(battler)) {
                        damage_flags = g_Game.members[battler].u.turn.damage_flags.value;
                        if (!(damage_flags & BATTLER_DAMAGE_EXAMINING)) {
                            if (!(damage_flags & BATTLER_DAMAGE_DEFENDING)) {
                                g_Battle.outcome.result |= 4;
                                g_Battle.boss_flags |= 4;
                            }
                        }
                    }
                }
                if (g_Battle.boss_flags & 0x20) {
                    g_Battle.boss_flags &= 0xD7;
                }
            }
            break;
        case BOSS_EVENT_TURN_END:
            if (!(g_Battle.outcome.result & 4) && (g_Battle.boss_flags & 0x10)) {
                g_Battle.boss_flags &= 0xEF;
                SELF_SET(&g_BattleEnemyBattlers[1]);
                Script_Request(0xC);
                g_Battle.boss_flags |= 8;
            }
            break;
        case BOSS_EVENT_ACTION_START:
        case BOSS_EVENT_TICK:
        case BOSS_EVENT_EFFECTS_LOADED:
        case BOSS_EVENT_RESTART_END:
            break;
    }
    return 0;
}

/* func_800C2D7C */
MATCH static void Boss_ChooseZigDuelEnding(void) {
    volatile u8* flags;

    BOSS_SEND_PARTY_TO_ENDING_POSE(0)
    BOSS_SEND_PARTY_TO_ENDING_POSE(1)
    BOSS_SEND_PARTY_TO_ENDING_POSE(2)
    flags = &g_Battle.boss_flags;
    if (*flags & 0x1) {
        g_ScenarioState.sub_step = 0xF;
    }
    if (*flags & 0x2) {
        g_ScenarioState.sub_step = 7;
    }
    if (*flags & 0x4) {
        g_ScenarioState.sub_step = 0x14;
    }
    Battle_EndToArea();
}

/* func_800C2F74 */
MATCH static void Boss_EndZigDuelBattle(void) {
    if (g_Battle.boss_flags & 0x1) {
        Battle_CopyActorEntry(1, (PartyMember*)g_BattleEnemyBattlers, 0);
    }
    Battle_ShowActorEntry(1);
    if (g_Battle.boss_flags & 0x2) {
        Battle_CopyActorEntry(2, (PartyMember*)&g_BattleEnemyBattlers[1], 0);
    }
    Battle_ShowActorEntry(2);
}

/* func_800C2FF4 */
MATCH static void Boss_RunTurnCounterMode(void) {
    SYS_DISPATCH_TASK(g_BossTurnCounterModeHandlers, mode, g_Self);
}

/* func_800C3038 */
MATCH static void Boss_BeydWaitPanel(void) {
    if (g_UIPanelTasks[20].state == 0 && (g_Battle.outcome.event_flags & 0x2) == 0) {
        SELF(PartyMember)->header.mode++;
    }
}

/* func_800C3088 */
MATCH static void Boss_BeydDrawTurnCounter(void) {
    u8* buf;

    Battle_DrawEventPanelFrame(0x6B, 0x10);
    buf = g_TextVariables[1];
    TEXT_Format(buf, g_BossBeydTurnCounterFormat, 0x15 - g_Battle.round);
    UI_TextDrawASCII(112, 18, UI_TEXT_CAUTION, buf);
    UI_TextDraw(128, 18, UI_TEXT_NORMAL, 10, g_BossTurnsLeftText);

    if (g_UIPanelTasks[20].state != 0 || (g_Battle.outcome.event_flags & 0x2) != 0) {
        SELF(PartyMember)->header.mode -= 1;
    }
    if (g_Battle.phase.mode == BATTLE_MODE_RESULT) {
        Effect_Reset();
    }
}

/* D_800C3174 */
u8 g_BossBeydEnemyScript[BOSS_ENEMY_SCRIPT_COUNT] = {0x8B, 0x0B, 0x8C, 0x0C, 0x8D, 0x0D,
                                                     0x8C, 0x0C, 0x8E, 0x0E, 0x00, 0x00};

/* D_800C3180 */
u8 g_BossZigScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x04, 0x84, 0x0A, 0x8A, 0x0B, 0x8B, 0x0A, 0x8A, 0x09, 0x89, 0x00, 0x00};

/* D_800C318C */
u16 g_BossBeydEnemyActions[BOSS_ENEMY_ACTION_COUNT] = {0x0600, 0x0600, 0x0601, 0x0601};

/* D_800C3194 */
u16 g_BossZigSoundIds[BOSS_ENEMY_SOUND_COUNT] = {0x0602, 0x0602, 0x0603, 0x0603};

/* D_800C319C */
PORT(const)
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

/* D_800C31CC */
PORT(const)
Callback g_BossStepHandlers[BOSS_STEP_COUNT] = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage,
                                                Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil,
                                                Boss_StartDeath,        Battle_EnemyRunHPChange};

/* D_800C31E4 */
PORT(const)
Callback g_BossBeydEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_BeydForceAttack, Boss_DoNothing,
                                                                      Boss_BeydShowActorEntry};

/* D_800C31F0 */
PORT(const)
Callback g_BossBeydDuelModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitBeydDuelScript,     Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Boss_RunBeydDuelHitStep,   Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C3220 */
PORT(const)
Callback g_BossBeydDuelHitStepHandlers[BOSS_HIT_STEP_COUNT] = {Battle_EnemyEnterStep1,  Battle_EnemyUpdateDamage,
                                                               Battle_EnemyEnterStep1,  Battle_EnemyUpdateRecoil,
                                                               Boss_StartBeydDuelDeath, Battle_EnemyRunHPChange};

/* D_800C3238 */
PORT(const)
Callback g_BossBeydDuelScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_BeydSelectTarget, Boss_BeydDuelScriptIdle1,
                                                                 Boss_BeydDuelScriptIdle2};

/* D_800C3244 */
PORT(const)
Callback g_BossZigModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitZigScript,          Battle_EnemyDoNothing,     Boss_ZigPickEnemyScript, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Boss_RunZigStrikeStep,     Boss_RunZigHitStep,      Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,   Battle_EnemyReact};

/* D_800C3274 */
PORT(const) Callback g_BossZigStrikeStepHandlers[BOSS_PAIR_STEP_COUNT] = {Boss_ZigWaitAttackSE, Boss_ZigApplyHit};

/* D_800C327C */
PORT(const)
Callback g_BossZigHitStepHandlers[BOSS_HIT_STEP_COUNT] = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage,
                                                          Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil,
                                                          Boss_StartZigDeath,     Battle_EnemyRunHPChange};

/* D_800C3294 */
PORT(const)
Callback g_BossZigScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_ZigSelectTarget, Boss_MarkZigStruck,
                                                            Boss_ZigScriptIdle2};
/* D_800C32A0 */
PORT(const)
Callback g_BossTurnCounterModeHandlers[BOSS_PAIR_STEP_COUNT] = {Boss_BeydWaitPanel, Boss_BeydDrawTurnCounter};

/* D_800C32A8 */
u8 g_BossTurnsLeftText[BOSS025_TURNS_LEFT_TEXT_BYTES] = {0x74, 0x75, 0x72, 0x6E, 0x73, 0xFF,
                                                         0x6C, 0x65, 0x66, 0x74, 0x00, 0x00};

/* The 4 bytes from 0x800C184C to 0x800C1850. */
/* D_800C184C */
const u8 g_BossBeydTurnCounterFormat[BOSS025_TURN_COUNTER_FMT_BYTES] = "%2d";

/* D_800C32B4 */
u8 g_BossSavedTrainingHP ALIGNED(4) = 0;
/* D_800C32B8 */
u8 g_BossSavedTrainingAP ALIGNED(4) = 0;
