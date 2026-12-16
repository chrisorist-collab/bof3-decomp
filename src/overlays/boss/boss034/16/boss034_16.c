/* boss034: one source file; the bytes show no boundary inside this image. */
#include "boss034_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_DrawSpinningSprite(s32 angle);
static void Boss_RunSample3Script(s32 mode);
static void Boss_ChooseMikbaEnding(void);
static void Boss_EndMikbaBattle(void);
static u8   Boss_RunMikbaEvent(u32 mode);
static u8   Boss_RunSample3Event(u32 mode);
static void Boss_ChooseSample3Ending(void);
static void Boss_EndSample3Battle(void);

/* func_800C181C */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1860 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(g_BossMikbaScripts, Boss_EnemyScriptMode, g_BossMikbaSoundIds);
}

/* func_800C18B8 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C18FC */
MATCH void Boss_RunDefeatSubStep(void) {
    SYS_DISPATCH_TASK(g_BossSpinDefeatHandlers, sub_step, g_Self);
}

/* func_800C1940 */
MATCH static void Boss_WaitDefeatAnim(void) {
    if (Script_AnimStepLoop() != 0) {
        SELF(PartyMember)->arg.count    = 64;
        SELF(PartyMember)->timer        = 32;
        SELF(PartyMember)->sub.sub_step = 1;
    }
}

/* func_800C199C */
MATCH static void Boss_TickDefeatSpinDelay(void) {
    u8* flags;
    u8  timer;

    timer = SELF(PartyMember)->arg.count;
    if (timer == SELF(PartyMember)->timer) {
        flags = &g_Battle.boss_flags;
        if (!(*flags & 0x4)) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_ENEMY, 1));
            *flags |= 4;
        }
        Battle_DrawTile(0, 0, 11, 65535, 1);
        SELF(PartyMember)->timer = SELF(PartyMember)->timer >> 1;
    } else {
        SELF(PartyMember)->arg.count = timer - 1;
    }
    if (SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->sub.sub_step += 1;
    }
}

/* func_800C1A78 */
MATCH void Boss_StartSpinEffect(void) {
    Script_AnimStepOnce();
    GFX_ClearRect(832, 256, 192, 256);
    SELF(PartyMember)->vars[3]               = SELF(PartyMember)->screen_x.signed_value;
    SELF(PartyMember)->vars[4]               = SELF(PartyMember)->screen_y.signed_value;
    SELF(PartyMember)->vars[0]               = 190;
    SELF(PartyMember)->vars[1]               = 104;
    SELF(PartyMember)->screen_x.signed_value = 100;
    SELF(PartyMember)->vars[5]               = 0;
    SELF(PartyMember)->screen_y.signed_value = 80;
    SELF(PartyMember)->timer                 = 1;
    SELF(PartyMember)->active_flags |= 0x88;
    SND_SEPlay(EMI_SE_ID(SND_BANK_ENEMY, 2));
    Boss_DrawSpinningSprite(SELF(PartyMember)->arg.count);
    SELF(PartyMember)->sub.sub_step++;
}

/* func_800C1B40 */
MATCH void Boss_StepSpinEffect(void) {
    SELF(PartyMember)->vars[5] += SELF(PartyMember)->timer;
    if (SELF(PartyMember)->vars[0] > 40) {
        SELF(PartyMember)->vars[0]--;
        if (g_FrameCount & 1) {
            SELF(PartyMember)->vars[4]++;
        }
    }
    if (SELF(PartyMember)->vars[1] > 40) {
        SELF(PartyMember)->vars[1] -= 1;
    }
    Boss_DrawSpinningSprite((u16)SELF(PartyMember)->vars[5]);
    if (g_FrameCount & 7) {
        SELF(PartyMember)->timer++;
    }
    if (SELF(PartyMember)->timer >= 64) {
        SELF(PartyMember)->sub.sub_step++;
    }
}

/* func_800C1C44 */
MATCH static void Boss_StartHumanForm(void) {
    Area_SceneSelectRecord(0x1C1);
    SELF(PartyMember)->mirror = 1;
    Script_Select(8U);
    SELF(PartyMember)->active_flags &= 0x77;
    Script_AnimStepLoop();
    EMI_ArchiveLoad(EMI_SLOT_BATL_RET);
    SELF(PartyMember)->sub.sub_step += 1;
}

/* func_800C1CBC */
MATCH static void Boss_EndMikbaDefeat(void) {
    Script_AnimStepLoop();
    if (EMI_IsReady() != 0) {
        Battle_DefeatEnemy();
        SELF(PartyMember)->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        SELF(PartyMember)->header.mode  = BATTLE_ENEMY_MODE_HIT;
        SELF(PartyMember)->header.step  = 4;
        SELF(PartyMember)->sub.sub_step = 6;
    }
}

/* func_800C1D40 */
MATCH void Boss_StepScriptAnimation(void) {
    Script_AnimStepLoop();
}

/* func_800C1D60 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_EnemyScriptMode.inc.c"

/* func_800C1D98 */
MATCH static void Boss_MikbaScriptIdle0(void) {
}

/* func_800C1DA0 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C1DA8 */
MATCH static void Boss_MikbaScriptIdle2(void) {
}

/* func_800C1DB0 */
MATCH static void Boss_RunSample3Mode(void) {
    SYS_DISPATCH_TASK(g_BossSample3ModeHandlers, mode, g_Self);
}

/* func_800C1DF4 */
MATCH static void Boss_InitSample3Script(void) {
    Boss_StartEnemyScriptAction(g_BossMikbaScripts, Boss_RunSample3Script, g_BossMikbaSoundIds);
}

/* func_800C1E58 */
MATCH static void Boss_RunSample3Script(s32 mode) {
    g_BossSample3ScriptHandlers[(u8)mode]();
}

/* func_800C1E90 */
MATCH static void Boss_Sample3ScriptIdle0(void) {
}

/* func_800C1E98 */
MATCH void Boss_Sample3ScriptIdle1(void) {
}

/* func_800C1EA0 */
MATCH void Boss_Sample3ScriptIdle2(void) {
}

/* func_800C1EA8 */
MATCH static void Boss_InstallMikbaHooks(void) {
    u8 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (g_Game.members[i].character_index == D_80181B14) {
            g_BossReiPartySlot = i;
        }
    }
    g_Battle.choose_ending_hook = Boss_ChooseMikbaEnding;
    g_Battle.end_hook           = Boss_EndMikbaBattle;
    g_Battle.boss_event_hook    = Boss_RunMikbaEvent;
}

/* func_800C1F30 */
MATCH static u8 Boss_RunMikbaEvent(u32 mode) {
    switch (mode & BYTE_MASK) {
        case BOSS_EVENT_RESTART_BEGIN:
        case BOSS_EVENT_TURN_END:
        case BOSS_EVENT_TICK:
        case BOSS_EVENT_EFFECTS_LOADED:
            break;
        case BOSS_EVENT_ACTION_START:
            if (!(g_Battle.boss_flags & BOSS034_FLAG_WERETIGER_GRANTED) &&
                (g_Battle.boss_flags & BOSS034_FLAG_FIRST_TURN_INSERTED) &&
                (g_Battle.active_battler == g_BossReiPartySlot)) {
                g_Battle.action_type        = BATTLE_ACTION_ABILITY;
                g_Battle.action->type       = BATTLE_ACTION_ABILITY;
                g_Battle.action->ability_id = ABILITY_WERETIGER;
                g_Battle.action_id          = ABILITY_WERETIGER;
                g_Battle.target_selector    = g_BossReiPartySlot;
                g_Battle.boss_flags |= BOSS034_FLAG_WERETIGER_GRANTED;
                Char_AbilityAdd(ABILITY_WERETIGER, CHAR_ID_REI, 0, 0);
                Char_AbilityAdd(ABILITY_WERETIGER, g_BossReiPartySlot, 0, 1);
            }
            break;
        case BOSS_EVENT_RESTART_END:
            if (!(g_Battle.flags & BATTLE_STATE_RELOAD_PARTY) &&
                !(g_Battle.boss_flags & BOSS034_FLAG_FIRST_TURN_INSERTED) &&
                !(g_Game.members[g_BossReiPartySlot].chr.status & STATUS_LOW_HP)) {
                g_Battle.boss_flags |= BOSS034_FLAG_FIRST_TURN_INSERTED;
                Battle_InsertTurnFirst(g_BossReiPartySlot);
            }
            break;
    }
    return 0;
}

/* func_800C20A8 */
MATCH static void Boss_ChooseMikbaEnding(void) {
    s8* ending;

    if (g_Battle.outcome.result & BATTLE_RESULT_VICTORY) {
        BOSS_SEND_PARTY_TO_ENDING_POSE(0)
        BOSS_SEND_PARTY_TO_ENDING_POSE(1)
        BOSS_SEND_PARTY_TO_ENDING_POSE(2)
        if (!(g_Battle.boss_flags & BOSS034_FLAG_WERETIGER_GRANTED)) {
            Char_AbilityAdd(ABILITY_WERETIGER, CHAR_ID_REI, 0, 0);
            Char_AbilityAdd(ABILITY_WERETIGER, g_BossReiPartySlot, 0, 1);
        }
        g_BattleResult |= BATTLE_RESULT_NO_BGM;
        Battle_EndVictory();
        ending = &g_ScenarioState.sub_step;
        *ending += 1;
        return;
    }
    Battle_EndDefeat();
}

/* func_800C22D0 */
MATCH static void Boss_EndMikbaBattle(void) {
    Battle_ShowActorEntry(0);
    SELF_SET(Battle_FindActorEntry(0));
    Area_SceneSelectRecord(0x1C1);
    Script_Select(8);
    SELF(PartyMember)->mirror      = 1;
    SELF(PartyMember)->script_pc   = g_BattleEnemyBattlers[0].script_pc;
    SELF(PartyMember)->frame_cells = g_BattleEnemyBattlers[0].frame_cells;
}

/* func_800C2340 */
MATCH static void Boss_InstallSample3Hooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseSample3Ending, Boss_EndSample3Battle, Boss_RunSample3Event);
}

/* func_800C2378 */
MATCH static u8 Boss_RunSample3Event(u32 mode) {
    return 0;
}

/* func_800C2380 */
MATCH static void Boss_ChooseSample3Ending(void) {
    BOSS_CHOOSE_SCENARIO_ENDING(5);
}

/* func_800C23CC */
MATCH static void Boss_EndSample3Battle(void) {
}

/* func_800C23D4 */
MATCH static void Boss_DrawSpinningSprite(s32 angle) {
    SVECTOR   vec;
    VECTOR    out;
    MATRIX    matrix;
    s32       flag;
    POLY_FT4* poly;
    s32       lift;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_HALF, 832, 256));

    PushMatrix();
    lift = 40;
    setVector(&vec, 0, 0, (u16)angle * 16);
    RotMatrixYXZ(&vec, &matrix);
    SetRotMatrix(&matrix);

    setVector(&out, 0, 0, 0);
    TransMatrix(&matrix, &out);
    SetTransMatrix(&matrix);

    poly        = GFX_CURSOR(POLY_FT4);
    poly->tpage = GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_HALF, 832, 256);
    PSX_SET_NEUTRAL_RGB(poly);

    vec.vx = -(SELF(PartyMember)->vars[0] / 2);
    vec.vy = -(SELF(PartyMember)->vars[1] / 2);
    RotTrans(&vec, &out, &flag);
    setXY0(poly, SELF(PartyMember)->vars[3] + out.vx, SELF(PartyMember)->vars[4] + (out.vy - lift));

    vec.vx = SELF(PartyMember)->vars[0] / 2;
    vec.vy = -(SELF(PartyMember)->vars[1] / 2);
    RotTrans(&vec, &out, &flag);
    poly->x1 = SELF(PartyMember)->vars[3] + out.vx;
    poly->y1 = SELF(PartyMember)->vars[4] + (out.vy - lift);

    vec.vx = -(SELF(PartyMember)->vars[0] / 2);
    vec.vy = SELF(PartyMember)->vars[1] / 2;
    RotTrans(&vec, &out, &flag);
    poly->x2 = SELF(PartyMember)->vars[3] + out.vx;
    poly->y2 = SELF(PartyMember)->vars[4] + (out.vy - lift);

    vec.vx = SELF(PartyMember)->vars[0] / 2;
    vec.vy = SELF(PartyMember)->vars[1] / 2;
    RotTrans(&vec, &out, &flag);
    poly->x3 = SELF(PartyMember)->vars[3] + out.vx;
    poly->y3 = SELF(PartyMember)->vars[4] + (out.vy - lift);

    setUV4(poly, 0, 0, 191, 0, 0, 104, 191, 104);
    SetPolyFT4(poly);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
    PopMatrix();
}

/* D_800C26B8 */
u8 g_BossMikbaScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x00, 0x00, 0x01, 0x01, 0x02, 0x02,
                                                  0x01, 0x01, 0x03, 0x03, 0x00, 0x00};

/* D_800C26C4 */
u16 g_BossMikbaSoundIds[BOSS_ENEMY_SOUND_COUNT] = {0x0600, 0x0600, 0xFFFF, 0xFFFF};

/* D_800C26CC */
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

/* D_800C26FC */
PORT(const)
Callback g_BossStepHandlers[BOSS_STEP_COUNT] = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage,
                                                Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil,
                                                Boss_RunDefeatSubStep,  Battle_EnemyRunHPChange};

/* D_800C2714 */
PORT(const)
Callback g_BossSpinDefeatHandlers[BOSS034_SPIN_DEFEAT_STEP_COUNT] = {
    Boss_WaitDefeatAnim, Boss_TickDefeatSpinDelay, Boss_StartSpinEffect,    Boss_StepSpinEffect,
    Boss_StartHumanForm, Boss_EndMikbaDefeat,      Boss_StepScriptAnimation};
/* D_800C2730 */
PORT(const)
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_MikbaScriptIdle0, Boss_DoNothing,
                                                                  Boss_MikbaScriptIdle2};

/* D_800C273C */
PORT(const)
Callback g_BossSample3ModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitSample3Script,      Battle_EnemyDoNothing,     Battle_EnemyRequestStance, Battle_EnemyUpdateIdle,
    Battle_EnemyModeStartAction, Battle_EnemyUpdateStrike,  Battle_EnemyUpdateHit,     Battle_EnemyUpdateCast,
    Battle_EnemyUpdateAction,    Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,     Battle_EnemyReact};

/* D_800C276C */
PORT(const)
Callback g_BossSample3ScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_Sample3ScriptIdle0, Boss_Sample3ScriptIdle1,
                                                                Boss_Sample3ScriptIdle2};

/* D_800C2778 */
u8 g_BossReiPartySlot ALIGNED(4) = 0;
