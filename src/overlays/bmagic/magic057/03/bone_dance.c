/* magic057: one source file; the bytes show no boundary inside this image. */
#include "magic057_03.h"

typedef struct BMagicBoneDanceTaskStepHandlers {
    Callback steps[4];
} BMagicBoneDanceTaskStepHandlers;

typedef struct BMagicBoneDanceStepHandlers {
    Callback steps[3];
} BMagicBoneDanceStepHandlers;

static const BMagicBoneDanceTaskStepHandlers s_BMagicBoneDanceTaskStepHandlers;
static const BMagicBoneDanceStepHandlers     s_BMagicBoneDanceEffectModeHandlers;
static const BMagicBoneDanceStepHandlers     s_BMagicBoneDanceBoneStepHandlers;
static const BMagicBoneDanceStepHandlers     s_BMagicBoneDanceShakeStepHandlers;
static const BMagicBoneDanceStepHandlers     s_BMagicBoneDanceGroundStepHandlers;

/* func_801EEC50 */
#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

static void BMagic_BoneDanceShakeDown(void);
static void BMagic_BoneDanceShakeUp(void);

/* Places the task at the active battler, copies palette 26 and advances the task mode. */
/* func_801EECB0 */
MATCH void BMagic_BoneDanceInit(void) {
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
    GFX_PaletteCopy(26);
    g_GfxPalettePending += 1;
    SELF(PartyMember)->header.mode += 1;
}

/* Runs the task step that header.step (byte 0x02) selects from s_BMagicBoneDanceTaskStepHandlers. */
/* func_801EED2C */
MATCH void BMagic_BoneDanceTaskUpdate(void) {
    BMagicBoneDanceTaskStepHandlers table;

    table = s_BMagicBoneDanceTaskStepHandlers;
    SYS_DISPATCH_TASK(table.steps, step, g_Self);
}

/* Task step 0: queues the two sounds, selects script 3 for the actor of the effect the task runs on and spawns the shake effect. */
/* func_801EED98 */
MATCH static void BMagic_BoneDanceStart(void) {
    PartyMember* work;
    s32          slot;

    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 2));
    work = SELF(PartyMember);
    SELF_SET(g_BattleActiveEffect->target.party);
    Script_Select(3U);
    SELF_SET(work);
    slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_BONE_DANCE) & BYTE_MASK;
    g_BattleEffects[slot].header.mode  = BMAGIC_BONE_DANCE_EFFECT_SHAKE;
    g_BattleEffects[slot].header.step  = 0;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    SELF(PartyMember)->header.step += 1;
}

/* Task step 1: plays the actor's script and zeroes the bone counts each frame until the shake effect advances the step. */
/* func_801EEE50 */
MATCH static void BMagic_BoneDanceWaitShake(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    SELF_SET(g_BattleActiveEffect->target.party);
    Script_AnimStepOnce();
    SELF_SET(work);
    work->arg.count          = 0;
    SELF(PartyMember)->timer = 0;
}

/* Task step 2: on odd frames spawns a bone effect at the effect battler, up to 32, then advances the step. */
/* func_801EEEB0 */
MATCH static void BMagic_BoneDanceSpawnBones(void) {
    PartyMember* battler;
    s32          z;
    u32          slot;

    if (g_FrameCount & 1) {
        if (SELF(PartyMember)->arg.count < BMAGIC_BONE_DANCE_BONE_COUNT) {
            slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_BONE_DANCE) & BYTE_MASK;
            if (slot != 0xFF) {
                g_BattleEffects[slot].header.mode  = BMAGIC_BONE_DANCE_EFFECT_BONE;
                g_BattleEffects[slot].header.step  = 0;
                battler                            = g_BattleEffectBattler;
                g_BattleEffects[slot].pos.x.fixed  = battler->pos.x.fixed;
                g_BattleEffects[slot].pos.y.fixed  = battler->pos.y.fixed;
                z                                  = battler->pos.z.fixed;
                g_BattleEffects[slot].target.party = SELF(PartyMember);
                g_BattleEffects[slot].pos.z.fixed  = z;
                SELF(PartyMember)->arg.count += 1;
            }
        } else {
            SELF(PartyMember)->header.step += 1;
        }
    }
}

/* Task step 3: once every bone has ended (the ended count in byte 0x0A equals the spawned count in byte 0x09), advances the task mode. */
/* func_801EEFA4 */
MATCH static void BMagic_BoneDanceWaitBones(void) {
    if (SELF(PartyMember)->arg.count == SELF(PartyMember)->timer) {
        SELF(PartyMember)->header.mode += 1;
        SELF(PartyMember)->header.step = 0;
    }
}

/* Raises BATTLE_STATE_EFFECT_PLAYING, marks the selected battlers damaged and clears the effect. */
/* func_801EEFEC */
MATCH void BMagic_BoneDanceEnd(void) {
    u16* battle_flags;

    battle_flags = &g_BattleState;
    *battle_flags |= 4;
    Battle_MarkDamaged(g_Battle.target_selector);
    Effect_Reset();
}

/* Runs the effect routine that header.mode (byte 0x01) selects from s_BMagicBoneDanceEffectModeHandlers. */
/* func_801EF02C */
MATCH static void BMagic_BoneDanceEffectUpdate(void) {
    BMagicBoneDanceStepHandlers handlers;

    handlers = s_BMagicBoneDanceEffectModeHandlers;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);
}

/* Runs the bone step that header.step selects with the battle script table set, and draws the bone while its effect is in use. */
/* func_801EF08C */
MATCH static void BMagic_BoneDanceBoneUpdate(void) {
    BMagicBoneDanceStepHandlers handlers;

    handlers  = s_BMagicBoneDanceBoneStepHandlers;
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_TASK(handlers.steps, step, g_Self);
    if (SELF(PartyMember)->header.flags & 0x1) {
        Area_AddGridActor();
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* Places the effect at a random offset on the battler's facing side, lifts it by 0x600 and starts its arc. */
/* func_801EF134 */
MATCH static void BMagic_BoneDanceBoneStart(void) {
    PartyMember* member;

    if (SELF(PartyMember)->facing & 1) {
        s32 offset = TO_COORD(RANDOM_MOD(6)) + 0x20000;

        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + offset;
    } else {
        s32 offset = TO_COORD(RANDOM_MOD(6)) - 0x30000;

        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + offset;
    }
    if (SELF(PartyMember)->facing & 1) {
        s32 offset = TO_COORD(RANDOM_MOD(6)) + 0x30000;

        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + offset;
    } else {
        s32 offset = TO_COORD(RANDOM_MOD(6)) + 0x20000;

        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + offset;
    }
    member                                  = SELF(PartyMember);
    member->vars[2]                         = -0x20;
    member->vars[5]                         = -1;
    member->sheet_page                      = 0x1D;
    COORD_INT(member->pos.z)                = (u16)COORD_INT(member->pos.z) + 0x600;
    SELF(PartyMember)->sheet_row            = 0;
    SELF(PartyMember)->scale_flag           = 1;
    SELF(PartyMember)->clut_select          = 0xA0;
    SELF(PartyMember)->palette_8bit         = 0;
    SELF(PartyMember)->active_flags         = 4;
    SELF(PartyMember)->tint.rgb.r           = 0;
    SELF(PartyMember)->tint.rgb.g           = 0;
    SELF(PartyMember)->tint.rgb.b           = 0;
    SELF(PartyMember)->tint.rgb.flags       = 0;
    SELF(PartyMember)->mirror               = 0;
    SELF(PartyMember)->draw_layer           = 4;
    SELF(PartyMember)->script_section.value = 0;
    Script_Select(0);
    SELF(PartyMember)->arg.count = BMAGIC_BONE_DANCE_BONE_BOUNCES;
    SELF(PartyMember)->header.step += 1;
}

/* Bone step 1: moves the bone along its arc; each time it reaches the ground it jumps to a new random offset, and after 3 bounces it advances the step. */
/* func_801EF3C4 */
MATCH static void BMagic_BoneDanceBoneBounce(void) {
    s32 offset_x;
    s32 offset_y;
    u8  count;

    COORD_INT(SELF(PartyMember)->pos.z) = (u16)COORD_INT(SELF(PartyMember)->pos.z) + SELF(PartyMember)->vars[2];
    SELF(PartyMember)->vars[2]          = SELF(PartyMember)->vars[2] + SELF(PartyMember)->vars[5];
    Script_AnimStepLoop();
    if (COORD_INT(SELF(PartyMember)->pos.z) <
        Area_HeightSample(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed)) {
        offset_x                            = TO_COORD(RANDOM_MOD(6)) + 0x20000;
        SELF(PartyMember)->pos.x.fixed      = g_BattleEffectBattler->pos.x.fixed + offset_x;
        offset_y                            = TO_COORD(RANDOM_MOD(6)) - 0x30000;
        SELF(PartyMember)->pos.y.fixed      = g_BattleEffectBattler->pos.y.fixed + offset_y;
        SELF(PartyMember)->vars[2]          = -0x20;
        COORD_INT(SELF(PartyMember)->pos.z) = (u16)COORD_INT(SELF(PartyMember)->pos.z) + 0x600;
        count                               = SELF(PartyMember)->arg.count - 1;
        SELF(PartyMember)->arg.count        = count;
        if (count == 0) {
            SELF(PartyMember)->header.step += 1;
        }
    }
}

/* Bone step 2: counts the bone as ended on the task (byte 0x0A) and clears the effect. */
/* func_801EF528 */
MATCH static void BMagic_BoneDanceBoneEnd(void) {
    PartyMember* work;

    work        = (PartyMember*)g_BattleEffectBattler;
    work->timer = work->timer + 1;
    Effect_Reset();
}

/* Runs the shake step that header.step selects from s_BMagicBoneDanceShakeStepHandlers. */
/* func_801EF55C */
MATCH static void BMagic_BoneDanceShakeUpdate(void) {
    BMagicBoneDanceStepHandlers handlers;

    handlers = s_BMagicBoneDanceShakeStepHandlers;
    SYS_DISPATCH_TASK(handlers.steps, step, g_Self);
}

/* Shake step 0: loads the length of the first shake and queues its sound. */
/* func_801EF5BC */
MATCH static void BMagic_BoneDanceShakeStart(void) {
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->timer     = g_BMagicBoneDanceShakeFrames[SELF(PartyMember)->arg.count];
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->vars[1] = 0;
    SELF(PartyMember)->header.step++;
}

/* Shake step 1: runs the shake phase, moves the camera by its offset, and at the end of each of 3 shakes queues the sound again; after the third it advances the task. */
/* func_801EF620 */
MATCH static void BMagic_BoneDanceShakeRun(void) {
    Callback     handlers[2] = {BMagic_BoneDanceShakeDown, BMagic_BoneDanceShakeUp};
    PartyMember* phase_record;
    PartyMember* tail_record;
    PartyMember* work;
    u8           stage;
    s32          ramp;

    handlers[SELF(PartyMember)->sub.sub_step]();
    if (SELF(PartyMember)->timer != 0xFF && --SELF(PartyMember)->timer == 0) {
        work            = SELF(PartyMember);
        stage           = work->arg.count + 1;
        work->arg.count = stage;
        /* The third shake ends the task. There is no fourth duration to load. */
        PORT(if (stage < BMAGIC_BONE_DANCE_SHAKE_COUNT)) {
            work->timer = g_BMagicBoneDanceShakeFrames[stage];
        }
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (SELF(PartyMember)->arg.count == BMAGIC_BONE_DANCE_SHAKE_COUNT) {
            g_BattleEffectBattler->header.step++;
            SELF(PartyMember)->timer = 0xFF;
        } else {
            SELF(PartyMember)->sub.sub_step = 0;
        }
    }
    if ((g_BattleEffectBattler->header.flags & 1) == 0) {
        tail_record = SELF(PartyMember);
        tail_record->header.step += 1;
        tail_record->vars[1]       = 0;
        phase_record               = SELF(PartyMember);
        phase_record->sub.sub_step = 0;
    }
    ramp                     = SELF(PartyMember)->vars[1];
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = ramp * 2;
}

/* func_801EF7A0 */
MATCH static void BMagic_BoneDanceShakeDown(void) {
    PartyMember* member;

    member = SELF(PartyMember);
    if (member->vars[1] >= -2) {
        member->vars[1]--;
    } else {
        member->sub.sub_step++;
    }
}

/* Shake phase 1: raises the camera offset back to 0, then switches to the drop phase. */
/* func_801EF7E0 */
MATCH static void BMagic_BoneDanceShakeUp(void) {
    PartyMember* member;

    member = SELF(PartyMember);
    if (member->vars[1] < 0) {
        member->vars[1]++;
    } else {
        member->sub.sub_step--;
    }
}

/* Shake step 2: clears the effect. */
/* func_801EF81C */
MATCH static void Effect_End_801EF81C(void) {
    Effect_Reset();
}

/* Runs the ground step that header.step selects with the battle script table set, and draws it until the first bone has ended (the task's byte 0x0A is 0). */
/* func_801EF83C */
MATCH static void BMagic_BoneDanceGroundUpdate(void) {
    BMagicBoneDanceStepHandlers handlers;

    handlers  = s_BMagicBoneDanceGroundStepHandlers;
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_TASK(handlers.steps, step, g_Self);
    if ((SELF(PartyMember)->header.flags & 0x1) && (g_BattleEffectBattler->timer == 0)) {
        Area_AddGridActor();
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* Ground step 0: places the actor on the ground height at the effect battler and starts script 0 dark. */
/* func_801EF900 */
MATCH static void BMagic_BoneDanceGroundStart(void) {
    PartyMember* work;
    s16          height;
    s32          x;
    s8           tone;

    SELF(PartyMember)->pos.x.fixed          = g_BattleEffectBattler->pos.x.fixed - 1;
    SELF(PartyMember)->pos.y.fixed          = g_BattleEffectBattler->pos.y.fixed - 1;
    x                                       = SELF(PartyMember)->pos.x.fixed;
    height                                  = Area_HeightSample(x, x);
    work                                    = SELF(PartyMember);
    work->sheet_page                        = 0x1D;
    COORD_INT(work->pos.z)                  = height;
    SELF(PartyMember)->sheet_row            = 0;
    SELF(PartyMember)->scale_flag           = 1;
    SELF(PartyMember)->clut_select          = 0xA0;
    SELF(PartyMember)->palette_8bit         = 0;
    SELF(PartyMember)->active_flags         = 4;
    tone                                    = -0x80;
    SELF(PartyMember)->tint.rgb.r           = tone;
    SELF(PartyMember)->tint.rgb.g           = tone;
    SELF(PartyMember)->tint.rgb.b           = tone;
    SELF(PartyMember)->tint.rgb.flags       = 0;
    SELF(PartyMember)->mirror               = 0;
    SELF(PartyMember)->draw_layer           = 4;
    SELF(PartyMember)->script_section.value = 0;
    Script_Select(0U);
    SELF(PartyMember)->header.step += 1;
}

/* Ground step 1: keeps the actor on the ground height at the effect battler until that effect ends. */
/* func_801EFA38 */
MATCH static void BMagic_BoneDanceGroundFollow(void) {
    s32 x;

    SELF(PartyMember)->pos.x.fixed      = g_BattleEffectBattler->pos.x.fixed - 1;
    SELF(PartyMember)->pos.y.fixed      = g_BattleEffectBattler->pos.y.fixed - 1;
    x                                   = SELF(PartyMember)->pos.x.fixed;
    COORD_INT(SELF(PartyMember)->pos.z) = Area_HeightSample(x, x);
    if (!(0x1 & g_BattleEffectBattler->header.flags)) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* Ground step 2: clears the effect. */
/* func_801EFABC */
MATCH static void Effect_End(void) {
    Effect_Reset();
}

/* D_801EEC10 */
static const BMagicBoneDanceTaskStepHandlers s_BMagicBoneDanceTaskStepHandlers = {
    {BMagic_BoneDanceStart, BMagic_BoneDanceWaitShake, BMagic_BoneDanceSpawnBones, BMagic_BoneDanceWaitBones}
};
/* D_801EEC20 */
static const BMagicBoneDanceStepHandlers s_BMagicBoneDanceEffectModeHandlers = {
    {BMagic_BoneDanceBoneUpdate, BMagic_BoneDanceShakeUpdate, BMagic_BoneDanceGroundUpdate}
};
/* D_801EEC2C */
static const BMagicBoneDanceStepHandlers s_BMagicBoneDanceBoneStepHandlers = {
    {BMagic_BoneDanceBoneStart, BMagic_BoneDanceBoneBounce, BMagic_BoneDanceBoneEnd}
};
/* D_801EEC38 */
static const BMagicBoneDanceStepHandlers s_BMagicBoneDanceShakeStepHandlers = {
    {BMagic_BoneDanceShakeStart, BMagic_BoneDanceShakeRun, Effect_End_801EF81C}
};
/* D_801EEC44 */
static const BMagicBoneDanceStepHandlers s_BMagicBoneDanceGroundStepHandlers = {
    {BMagic_BoneDanceGroundStart, BMagic_BoneDanceGroundFollow, Effect_End}
};
