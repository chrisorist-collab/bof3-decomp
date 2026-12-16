/* boss055: one source file; the bytes show no boundary inside this image. */
#include "boss055_16.h"
#include "menu/save_data.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_SpawnEnemyEffect(u8 mode, u8 index);
static void Boss_StartEffectAction(u8 mode, u8 index, u8 value);
static void Boss_CheckMagicDone(void);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);
static void Boss_InitLowerLayer(void);
static void Boss_SyncLowerLayer(void);
static void Boss_InitUpperLayer(void);
static void Boss_SyncUpperLayer(void);
static void Boss_InitCoreLayer(void);
static void Boss_SyncCoreLayer(void);
static void Boss_InitCastOverlay(void);
static void Boss_StepCastOverlay(void);
static void Boss_InitStrikeOverlay(void);
static void Boss_StepStrikeOverlay(void);
static void Boss_InitReactOverlay(void);
static void Boss_StepReactOverlay(void);
static void Boss_CopyEffectTransform(void);

/* func_800C1864 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C18A8 */
MATCH static void Boss_InitEnemyScript(void) {
    EnemyBattler* enemy;

    enemy         = g_BattleCurrentEnemy;
    g_Battle.work = 0;
    EnemyBattler_SetScript(enemy, g_BossEnemyScript, Boss_EnemyScriptMode, g_BossSoundAndPaletteWords);
    enemy->draw_layer = 6;
    enemy->turn.action_flags.value |= BATTLER_ACTION_OWN_MODE;
    Battle_RequestEnemyScript(0);
    Boss_SpawnEnemyEffect(0, 6);
    Boss_SpawnEnemyEffect(1, 6);
    Boss_SpawnEnemyEffect(2, 6);
    GFX_PaletteStartAnimation(SELF(u8), (u8*)g_BossPaletteAnimFrames);
    SELF(PartyMember)->header.mode = 2;
    Script_AnimStepLoop();
}

/* func_800C1960 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C19A4 */
MATCH static void Boss_StartStance(void) {
    SELF(PartyMember)->param.timer = 1;
    g_Battle.work                  = 0;
    Battle_RequestEnemyScript(0);
    Battle_IsEnemyBlocked();
    SELF(PartyMember)->header.step++;
}

/* func_800C19FC */
MATCH static void Boss_EnterIdleMode(void) {
    SELF(PartyMember)->param.timer = 0;
    Battle_IsEnemyBlocked();
    SELF(PartyMember)->header.mode++;
    SELF(PartyMember)->header.step = 0;
}

/* func_800C1A48 */
MATCH static void Boss_RunStrikeSubStep(void) {
    SYS_DISPATCH_TASK(g_BossStrikeSubStepHandlers, step, g_Self);
}

/* func_800C1A8C */
MATCH static void Boss_StartStrikeOverlay(void) {
    u8 type;

    Boss_StartEffectAction(4, 2, 2);
    type                        = g_BattleCurrentEnemy->type;
    SELF(PartyMember)->arg.vars = ENCOUNTER_ENEMIES[type].script_args[2];
    SELF(PartyMember)->header.step += 1;
}

/* func_800C1B08 */
MATCH static void Boss_TickStrikeSound(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        Battle_PlayEnemySE(*g_BattleCurrentEnemy->sound_ids);
    }
    SELF(PartyMember)->param.timer = 0;
}

/* func_800C1B6C */
MATCH static void Boss_RunStrikeStep(void) {
    SYS_DISPATCH_TASK(g_BossStrikeStepHandlers, step, g_Self);
}

/* func_800C1BB0 */
MATCH static void Boss_MarkStrikeTarget(void) {
    Battle_MarkDamaged(g_Battle.target_selector);
    SELF(PartyMember)->header.step++;
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RaiseEffectPlaying.inc.c"

/* func_800C1C40 */
MATCH static void Boss_RunHitStep(void) {
    SYS_DISPATCH_TASK(g_BossHitStepHandlers, step, g_Self);
}

/* func_800C1C84 */
MATCH static void Boss_StartHitReact(void) {
    if (g_Battle.action_type != BATTLE_ACTION_ABILITY ||
        (g_Abilities[g_Battle.action_id].targeting_flags & ABILITY_TARGET_FLAG_NO_HIT_REACT)) {
        Boss_StartEffectAction(5, 4, 4);
    }
    SELF(PartyMember)->header.step = 1;
}

/* func_800C1CFC */
MATCH static void Boss_StartDeath(void) {
    EnemyBattler* work;

    Script_AnimStepOnce();
    Battle_DefeatEnemy();
    GFX_PaletteFreeSlotOwner(g_Self);
    work = g_BattleCurrentEnemy;
    work->turn.damage_flags.value |= BATTLER_DAMAGE_SKIP_ACTION_STEP;
    SELF(PartyMember)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_STANCE);
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.sub_step = 0;
}

/* func_800C1D8C */
MATCH static void Boss_RunCastStep(void) {
    SYS_DISPATCH_TASK(g_BossCastStepHandlers, step, g_Self);
}

/* func_800C1DD0 */
MATCH static void Boss_StartCastAction(void) {
    if (!EMI_IsReady()) {
        return;
    }
    if (g_BattleCurrentEnemy->turn.command.type == BATTLE_COMMAND_ABILITY) {
        if (BATTLE_IS_SCRIPTED()) {
            if (Battle_PlayVoiceLine((g_BattleCurrentEnemy->voice_bank_offset + 0x20) & BYTE_MASK,
                                     g_Battle.last_action) != 0) {
                g_Battle.work = 0;
            } else {
                SELF(PartyMember)->arg.vars = 0x1E;
            }
        }
    } else {
        SELF(PartyMember)->arg.vars = 0;
    }
    if (!(g_AbilityTraits[g_Battle.action_id].mask & 0x800)) {
        SELF(PartyMember)->arg.vars = ENCOUNTER_ENEMIES[g_BattleCurrentEnemy->type].script_args[3];
        switch (g_Battle.action_id) {
            case ABILITY_SANCTUARY:
                Boss_StartEffectAction(5, 4, 7);
                Battle_RequestEnemyScript(10);
                break;
            case ABILITY_HOLOCAUST:
                Boss_StartEffectAction(6, 4, 6);
                Battle_RequestEnemyScript(10);
                break;
            case ABILITY_VENOM:
                Boss_StartEffectAction(3, 4, 5);
                Battle_RequestEnemyScript(6);
                break;
            default:
                Boss_StartEffectAction(3, 4, 3);
                Battle_RequestEnemyScript(10);
                break;
        }
        SELF(PartyMember)->header.step++;
    } else {
        SELF(PartyMember)->header.mode++;
    }
    Battle_IsEnemyBlockedOnce();
}

/* func_800C1FBC */
MATCH static void Boss_TickCastSound(void) {
    u8 count;

    SELF(PartyMember)->param.timer = 0;
    count                          = SELF(PartyMember)->arg.count;
    if (count == 0) {
        if ((g_Battle.work == 3) || (g_Battle.work == 5)) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_ENEMY, 2));
        }
        SELF(PartyMember)->header.step += 1;
    } else {
        SELF(PartyMember)->arg.count = count - 1;
    }
    Battle_IsEnemyBlockedOnce();
}

/* func_800C204C */
MATCH static void Boss_WaitCastAnim(void) {
    u8 result;

    result = Battle_IsEnemyBlockedOnce();
    if (result != 0u) {
        SELF(EnemyBattler)->header.mode++;
        SELF(EnemyBattler)->header.step = 0u;
    }
}

/* func_800C20A4 */
MATCH static void Boss_RunMagicAction(void) {
    g_BossMagicStepHandlers[SELF(PartyMember)->header.step]();
    if (SELF(PartyMember)->header.mode == 8 && SELF(PartyMember)->header.step < 3) {
        Boss_CheckMagicDone();
    }
}

/* func_800C2120 */
MATCH static void Boss_StepMagicAnim(void) {
    Battle_IsEnemyBlockedOnce();
    SELF(PartyMember)->header.step++;
}

/* func_800C2158 */
MATCH static void Boss_ConsumeMagicAP(void) {
    u16* state;

    Battle_IsEnemyBlockedOnce();
    if (g_BattleCurrentEnemy->turn.command.type == BATTLE_COMMAND_ABILITY) {
        g_BattleCurrentEnemy->ap -= g_Battle.ap_cost;
    }
    state = &g_Battle.flags;
    *state |= 0x800;
    g_BattleCurrentEnemy->turn.command.type = BATTLE_COMMAND_EXAMINE;
    SELF(PartyMember)->header.step += 1;
}

/* func_800C21E4 */
MATCH static void Boss_WaitMagicEffect(void) {
    if ((g_AbilityTraits[g_Battle.action_id].mask & 0x800) == 0) {
        Battle_IsEnemyBlockedOnce();
    }
}

/* func_800C2234 */
MATCH static void Boss_ClearPartSync(void) {
    SELF(PartyMember)->param.timer = 0;
}

/* func_800C2244 */
MATCH static void Boss_EndHolocaustAction(void) {
    Battle_ResetEnemyTurn();
    ACTOR_SET_MODE(BATTLE_ENEMY_MODE_STANCE);
    SELF(PartyMember)->header.step = 0;
}

/* func_800C227C */
MATCH static void Boss_CheckMagicDone(void) {
    if (g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) {
        if (g_Battle.action_id == ABILITY_HOLOCAUST) {
            SELF(PartyMember)->param.timer = 1;
            g_Battle.work                  = 8;
            SELF(PartyMember)->header.step = 3;
            return;
        }
        Battle_ResetEnemyTurn();
    }
}

/* func_800C22F0 */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    g_BossEnemyScriptModeHandlers[(u8)mode]();
}

/* func_800C2328 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C2330 */
MATCH static void Boss_EnemyScriptIdle1(void) {
}

/* func_800C2338 */
MATCH static void Boss_EnemyScriptIdle2(void) {
}

/* func_800C2340 */
MATCH static void Boss_StartEffectAction(u8 mode, u8 index, u8 value) {
    Boss_SpawnEnemyEffect(mode, index);
    SELF(PartyMember)->param.timer = 1;
    g_Battle.work                  = value;
}

/* func_800C238C */
MATCH static void Boss_SpawnEnemyEffect(u8 mode, u8 index) {
    u32      effect_slot;
    Battler* dest;
    Battler* src;

    effect_slot                                           = Battle_AllocEffect(BATTLE_EFFECT_MODE_BOSS, 5);
    dest                                                  = (Battler*)&g_BattleEffects[effect_slot & BYTE_MASK];
    src                                                   = (Battler*)g_BattleEnemyBattlers;
    *dest                                                 = *src;
    g_BattleEffects[effect_slot & BYTE_MASK].slot_mode    = 3;
    g_BattleEffects[effect_slot & BYTE_MASK].effect_type  = 5;
    g_BattleEffects[effect_slot & BYTE_MASK].header.mode  = mode;
    g_BattleEffects[effect_slot & BYTE_MASK].header.step  = 0;
    g_BattleEffects[effect_slot & BYTE_MASK].arg.count    = 0;
    g_BattleEffects[effect_slot & BYTE_MASK].target.enemy = g_BattleEnemyBattlers;
    g_BattleEffects[effect_slot & BYTE_MASK].action_step  = index;
}

/* Shared code, placed here for link order. */
/* func_800C24A0 */
MATCH void Boss_InstallBoss055Hooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseBattleEnding, Boss_EndBattle, Boss_RunBattleEvent);
}

/* func_800C24D8 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C24E0 */
MATCH static void Boss_ChooseBattleEnding(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_VICTORY) {
        BOSS_SEND_PARTY_TO_ENDING_POSE(0)
        BOSS_SEND_PARTY_TO_ENDING_POSE(1)
        BOSS_SEND_PARTY_TO_ENDING_POSE(2)
        g_ScenarioState.sub_step = 15;
        Battle_EndToArea();
        g_SaveData.snd_bgm_id = BGM_NONE;
        return;
    }
    Battle_EndDefeat();
}

/* func_800C26B4 */
MATCH static void Boss_EndBattle(void) {
    Battle_ShowActorEntry(0);
}

/* func_800C26D4 */
MATCH static void Boss_UpdateEffectMode(void) {
    g_BattleCurrentEnemy = g_BattleEnemyBattlers;
    g_BossEffectModeHandlers[SELF(PartyMember)->header.mode]();
}

/* func_800C2728 */
MATCH static void Boss_RunLowerLayer(void) {
    Callback steps[BOSS_PAIR_STEP_COUNT] = {Boss_InitLowerLayer, Boss_SyncLowerLayer};

    steps[SELF(PartyMember)->header.step]();
}

/* func_800C2780 */
MATCH static void Boss_InitLowerLayer(void) {
    Area_SceneSelectRecord(0x30D);
    SELF(Actor)->scale_flag   = 0;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->pos.z.fixed  = 0;
    Boss_SyncLowerLayer();
    SELF(PartyMember)->header.step++;
}

/* func_800C27E8 */
MATCH static void Boss_SyncLowerLayer(void) {
    Boss055ScriptIds scripts;

    scripts = g_BossLowerLayerScripts;
    if (g_BattleEffectBattler->param.timer != 0) {
        Script_Select(scripts.byte[g_Battle.work]);
    }
    Battle_IsEnemyBlocked();
    Area_AddActor();
    Boss_CopyEffectTransform();
}

/* func_800C2888 */
MATCH static void Boss_RunUpperLayer(void) {
    Callback steps[BOSS_PAIR_STEP_COUNT] = {Boss_InitUpperLayer, Boss_SyncUpperLayer};

    steps[SELF(PartyMember)->header.step]();
}

/* func_800C28E0 */
MATCH static void Boss_InitUpperLayer(void) {
    Area_SceneSelectRecord(0x30C);
    SELF(Actor)->scale_flag   = 0;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->pos.z.fixed  = 0;
    Boss_SyncUpperLayer();
    SELF(PartyMember)->header.step++;
}

/* func_800C2948 */
MATCH static void Boss_SyncUpperLayer(void) {
    Boss055ScriptIds scripts;

    scripts = g_BossUpperLayerScripts;
    if (g_BattleEffectBattler->param.timer != 0) {
        Script_Select(scripts.byte[g_Battle.work]);
    }
    Battle_IsEnemyBlocked();
    Area_AddActor();
    Boss_CopyEffectTransform();
}

/* func_800C29E8 */
MATCH static void Boss_RunCoreLayer(void) {
    Callback steps[BOSS_PAIR_STEP_COUNT] = {Boss_InitCoreLayer, Boss_SyncCoreLayer};

    steps[SELF(PartyMember)->header.step]();
}

/* func_800C2A40 */
MATCH static void Boss_InitCoreLayer(void) {
    Area_SceneSelectRecord(0x30C);
    SELF(Actor)->scale_flag   = 0;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->pos.z.fixed  = 0;
    Boss_SyncCoreLayer();
    SELF(PartyMember)->header.step++;
}

/* func_800C2AA8 */
MATCH static void Boss_SyncCoreLayer(void) {
    Boss055ScriptIds scripts;

    scripts = g_BossCoreLayerScripts;
    if (g_BattleEffectBattler->param.timer != 0) {
        Script_Select(scripts.byte[g_Battle.work]);
    }
    Battle_IsEnemyBlocked();
    Area_AddActor();
    Boss_CopyEffectTransform();
}

/* func_800C2B48 */
MATCH static void Boss_RunCastOverlay(void) {
    Callback steps[BOSS_PAIR_STEP_COUNT] = {Boss_InitCastOverlay, Boss_StepCastOverlay};

    steps[SELF(PartyMember)->header.step]();
}

/* func_800C2BA0 */
MATCH static void Boss_InitCastOverlay(void) {
    Boss055ScriptIds scripts;

    scripts = g_BossCastOverlayScripts;
    Area_SceneSelectRecord(0x30D);
    SELF(PartyMember)->scale_flag   = 0;
    SELF(PartyMember)->active_flags = 0;
    SELF(PartyMember)->pos.z.fixed  = 0;
    Script_Select(scripts.byte[g_Battle.work]);
    Battle_IsEnemyBlockedOnce();
    Area_AddActor();
    Boss_CopyEffectTransform();
    SELF(PartyMember)->header.step++;
}

/* func_800C2C78 */
MATCH static void Boss_StepCastOverlay(void) {
    Battle_IsEnemyBlocked();
    if (g_BattleEffectBattler->header.mode == 2) {
        Effect_Reset();
    } else {
        Area_AddActor();
        Boss_CopyEffectTransform();
    }
}

/* func_800C2CD4 */
MATCH static void Boss_RunStrikeOverlay(void) {
    Callback steps[BOSS_PAIR_STEP_COUNT] = {Boss_InitStrikeOverlay, Boss_StepStrikeOverlay};

    steps[SELF(PartyMember)->header.step]();
}

/* func_800C2D2C */
MATCH static void Boss_InitStrikeOverlay(void) {
    Boss055ScriptIds scripts;

    scripts = g_BossStrikeOverlayScripts;
    Area_SceneSelectRecord(0x318);
    SELF(PartyMember)->scale_flag   = 0;
    SELF(PartyMember)->active_flags = 0;
    SELF(PartyMember)->pos.z.fixed  = 0;
    Script_Select(scripts.byte[g_Battle.work]);
    Battle_IsEnemyBlockedOnce();
    Area_AddActor();
    Boss_CopyEffectTransform();
    SELF(PartyMember)->header.step++;
}

/* func_800C2E04 */
MATCH static void Boss_StepStrikeOverlay(void) {
    if (Battle_IsEnemyBlockedOnce() & BYTE_MASK) {
        g_BattleEffectBattler->header.mode += 1;
        g_BattleEffectBattler->header.step = 0;
        Effect_Reset();
        return;
    }
    Area_AddActor();
    Boss_CopyEffectTransform();
}

/* func_800C2E74 */
MATCH static void Boss_RunReactOverlay(void) {
    Callback steps[BOSS_PAIR_STEP_COUNT] = {Boss_InitReactOverlay, Boss_StepReactOverlay};

    steps[SELF(PartyMember)->header.step]();
}

/* func_800C2ECC */
MATCH static void Boss_InitReactOverlay(void) {
    Boss055ScriptIds scripts;

    scripts = g_BossReactOverlayScripts;
    Area_SceneSelectRecord(0x318);
    SELF(PartyMember)->scale_flag   = 0;
    SELF(PartyMember)->active_flags = 0;
    SELF(PartyMember)->pos.z.fixed  = 0;
    Script_Select(scripts.byte[g_Battle.work]);
    Battle_IsEnemyBlocked();
    Area_AddActor();
    Boss_CopyEffectTransform();
    SELF(PartyMember)->header.step++;
}

/* func_800C2FA4 */
MATCH static void Boss_StepReactOverlay(void) {
    if (g_BattleEffectBattler->header.mode == 2) {
        Effect_Reset();
    } else {
        Battle_IsEnemyBlocked();
        Area_AddActor();
        Boss_CopyEffectTransform();
    }
}

/* func_800C2FFC */
MATCH static void Boss_RunHolocaustOverlay(void) {
    Callback steps[BOSS_SUB_STEP_COUNT];

    memcpy(steps, g_BossHolocaustStepHandlers, sizeof(steps));
    steps[SELF(PartyMember)->header.step]();
}

/* func_800C305C */
MATCH void Boss_InitHolocaustOverlay(void) {
    Boss055ScriptIds scripts;

    scripts = g_BossHolocaustOverlayScripts;
    Area_SceneSelectRecord(0x318);
    SELF(PartyMember)->scale_flag   = 0;
    SELF(PartyMember)->active_flags = 0;
    SELF(PartyMember)->pos.z.fixed  = 0;
    Script_Select(scripts.byte[g_Battle.work]);
    Battle_IsEnemyBlocked();
    Area_AddActor();
    Boss_CopyEffectTransform();
    SELF(PartyMember)->header.step++;
}

/* func_800C3134 */
MATCH void Boss_WaitHolocaustOverlay(void) {
    Boss055ScriptIds scripts;

    scripts = g_BossHolocaustOverlayScripts;
    if (g_BattleEffectBattler->param.timer != 0) {
        Script_Select(scripts.byte[g_Battle.work]);
        SELF(PartyMember)->header.step++;
    }
    Battle_IsEnemyBlocked();
    Area_AddActor();
    Boss_CopyEffectTransform();
}

/* func_800C31F0 */
MATCH void Boss_EndHolocaustOverlay(void) {
    if (Battle_IsEnemyBlockedOnce() & BYTE_MASK) {
        g_BattleEffectBattler->header.step += 1;
        Effect_Reset();
        return;
    }
    Area_AddActor();
    Boss_CopyEffectTransform();
}

/* Shared code, placed here for link order. */
#include "shared/Area_RoundSpriteCoordinate.inc.c"

/* func_800C3284 */
MATCH static void Boss_CopyEffectTransform(void) {
    SELF(PartyMember)->header.flags   = g_BattleEffectBattler->header.flags;
    SELF(PartyMember)->scale_flag     = g_BattleEffectBattler->scale_flag;
    SELF(PartyMember)->scale.x        = g_BattleEffectBattler->scale.x;
    SELF(PartyMember)->scale.y        = g_BattleEffectBattler->scale.y;
    SELF(PartyMember)->clut_select    = g_BattleEffectBattler->clut_select;
    SELF(PartyMember)->palette_8bit   = g_BattleEffectBattler->palette_8bit;
    SELF(PartyMember)->mirror         = g_BattleEffectBattler->mirror;
    SELF(PartyMember)->screen_x.value = g_BattleEffectBattler->screen_x.value;
    SELF(PartyMember)->screen_y.value = g_BattleEffectBattler->screen_y.value;
    SELF(PartyMember)->depth          = g_BattleEffectBattler->depth;
    SELF(PartyMember)->tint.rgb.flags = g_BattleEffectBattler->tint.rgb.flags;
    SELF(PartyMember)->tint.rgb.r     = g_BattleEffectBattler->tint.rgb.r;
    SELF(PartyMember)->tint.rgb.g     = g_BattleEffectBattler->tint.rgb.g;
    SELF(PartyMember)->tint.rgb.b     = g_BattleEffectBattler->tint.rgb.b;

    if (SELF(PartyMember)->scale_flag != 0) {
        SELF(PartyMember)->screen_x.value += Area_RoundSpriteCoordinate(
            g_BossEffectOffsets[SELF(PartyMember)->header.mode].vx * SELF(PartyMember)->scale.x,
            SELF(PartyMember)->scale.x);
        SELF(PartyMember)->screen_y.value += Area_RoundSpriteCoordinate(
            g_BossEffectOffsets[SELF(PartyMember)->header.mode].vy * SELF(PartyMember)->scale.y,
            SELF(PartyMember)->scale.y);
    } else {
        SELF(PartyMember)->screen_x.value +=
            Area_RoundSpriteCoordinate(TO_COORD(g_BossEffectOffsets[SELF(PartyMember)->header.mode].vx), TO_COORD(1));
        SELF(PartyMember)->screen_y.value +=
            Area_RoundSpriteCoordinate(TO_COORD(g_BossEffectOffsets[SELF(PartyMember)->header.mode].vy), TO_COORD(1));
    }
}

/* D_800C34D4 */
Pos2 g_BossEffectOffsets[BOSS055_EFFECT_OFFSET_COUNT] = {
    {-47, 41 },
    {-60, -73},
    {0,   0  },
    {-60, -73},
    {-28, -73},
    {-60, -73},
    {-60, -73}
};
/* D_800C34F0 */
u8  g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT]                   = {0x0D, 0x0D, 0x0B, 0x0B, 0x09, 0x09,
                                                                    0x08, 0x08, 0x09, 0x09, 0x0B, 0x0B};
/* D_800C34FC */
u16 g_BossSoundAndPaletteWords[BOSS055_SOUND_PALETTE_WORD_COUNT] = {
    0x0600, 0x0602, 0x0601, 0xFFFF, 0xD078, 0x6208, 0xA878, 0x0208, 0xD878, 0x0208, 0xA078, 0x0208,
    0xD878, 0x0208, 0xA878, 0x0208, 0xD078, 0x0208, 0x06FF, 0x0000, 0xD078, 0x4008, 0x01FF, 0x0000};
/* D_800C352C */
u8* g_BossPaletteAnimFrames[BOSS055_PALETTE_ANIM_FRAME_COUNT] = {
    (u8*)&g_BossSoundAndPaletteWords[4],  (u8*)&g_BossSoundAndPaletteWords[4],  (u8*)&g_BossSoundAndPaletteWords[4],
    (u8*)&g_BossSoundAndPaletteWords[4],  (u8*)&g_BossSoundAndPaletteWords[4],  (u8*)&g_BossSoundAndPaletteWords[4],
    (u8*)&g_BossSoundAndPaletteWords[20], (u8*)&g_BossSoundAndPaletteWords[20], (u8*)&g_BossSoundAndPaletteWords[4],
    (u8*)&g_BossSoundAndPaletteWords[20], (u8*)&g_BossSoundAndPaletteWords[20], (u8*)&g_BossSoundAndPaletteWords[20],
    (u8*)&g_BossSoundAndPaletteWords[20], (u8*)&g_BossSoundAndPaletteWords[20], (u8*)&g_BossSoundAndPaletteWords[20],
    (u8*)&g_BossSoundAndPaletteWords[20]};
/* D_800C356C */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {
    Boss_InitEnemyScript,  Battle_EnemyDoNothing,     Boss_RunStep,          Battle_EnemyUpdateIdle,
    Boss_RunStrikeSubStep, Boss_RunStrikeStep,        Boss_RunHitStep,       Boss_RunCastStep,
    Boss_RunMagicAction,   Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing, Battle_EnemyReact};
/* D_800C359C */
Callback g_BossStepHandlers[BOSS_STEP_COUNT]                 = {Boss_StartStance, Boss_EnterIdleMode};
/* D_800C35A4 */
Callback g_BossStrikeSubStepHandlers[BOSS_PAIR_STEP_COUNT]   = {Boss_StartStrikeOverlay, Boss_TickStrikeSound};
/* D_800C35AC */
Callback g_BossStrikeStepHandlers[BOSS055_STRIKE_STEP_COUNT] = {Boss_MarkStrikeTarget, Boss_RaiseEffectPlaying};
/* D_800C35B4 */
Callback g_BossHitStepHandlers[BOSS_HIT_STEP_COUNT]          = {Boss_StartHitReact,     Battle_EnemyUpdateDamage,
                                                                Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil,
                                                                Boss_StartDeath,        Battle_EnemyRunHPChange};
/* D_800C35CC */
Callback g_BossCastStepHandlers[BOSS055_CAST_STEP_COUNT]     = {Boss_StartCastAction, Boss_TickCastSound,
                                                                Boss_WaitCastAnim};
/* D_800C35D8 */
Callback g_BossMagicStepHandlers[BOSS055_MAGIC_STEP_COUNT]   = {
    Boss_StepMagicAnim, Boss_ConsumeMagicAP, Boss_WaitMagicEffect, Boss_ClearPartSync, Boss_EndHolocaustAction};
/* D_800C35EC */
Callback g_BossEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoNothing, Boss_EnemyScriptIdle1,
                                                                  Boss_EnemyScriptIdle2};
/* D_800C35F8 */
Callback g_BossEffectModeHandlers[BOSS055_EFFECT_MODE_COUNT]   = {
    Boss_RunLowerLayer,    Boss_RunUpperLayer,   Boss_RunCoreLayer,       Boss_RunCastOverlay,
    Boss_RunStrikeOverlay, Boss_RunReactOverlay, Boss_RunHolocaustOverlay};
