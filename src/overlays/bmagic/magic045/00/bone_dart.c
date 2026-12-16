/* magic045: one source file; the bytes show no boundary inside this image. */
#include "magic045_00.h"

static PORT(const) Callback s_BMagicBoneDartShaftHandlers[BMAGIC_BONE_DART_STEP_COUNT];
static PORT(const) Callback s_BMagicBoneDartShadowHandlers[BMAGIC_BONE_DART_STEP_COUNT];

static void BMagic_BoneDartStart(void);

/* func_801EEC04 */
MATCH static void BMagic_BoneDartTask(void) {
    ACTOR_RUN_MODE_HANDLER(BMagic_BoneDartStart, Effect_StartOnZeroTick);
}

/* func_801EEC5C */
MATCH static void BMagic_BoneDartStart(void) {
    u8   first;
    u16* dest;
    u16* src;
    u32  slot;

    if ((g_Battle.target_selector < BATTLE_PARTY_CHARACTERS_COUNT &&
         g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) ||
        (g_Battle.target_selector >= BATTLE_PARTY_CHARACTERS_COUNT &&
         g_Battle.active_battler >= BATTLE_PARTY_CHARACTERS_COUNT)) {
        Battle_MarkDamaged(g_Battle.target_selector);
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    } else {
        SELF(PartyMember)->facing                       = g_BattleEffectBattler->facing;
        SELF(PartyMember)->pos.x                        = g_BattleEffectBattler->pos.x;
        SELF(PartyMember)->pos.y                        = g_BattleEffectBattler->pos.y;
        SELF(PartyMember)->pos.z                        = g_BattleEffectBattler->pos.z;
        first                                           = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 49);
        g_BattleEffects[first & BYTE_MASK].target.party = SELF(PartyMember);
        g_BattleEffects[first & BYTE_MASK].header.mode  = 0;
        slot                                            = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 49) & BYTE_MASK;
        g_BattleEffects[slot].target.party              = SELF(PartyMember);
        g_BattleEffects[slot].param.timer               = first;
        g_BattleEffects[slot].header.mode               = 1;
        g_GfxPalettePending                             = 1;
        BMAGIC_POINT_AT_PALETTE_ROW(dest, src, first);
        do {
            dest[first] = src[first] | PSX_COLOR_STP_BIT;
            first++;
        } while (first < 16);
        g_AreaPaletteCopy[26][0]       = g_AreaPaletteArena[26][0];
        SELF(PartyMember)->param.timer = 2;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EEEA4 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEEE8 */
MATCH static void BMagic_BoneDartShaftUpdate(void) {
    BMAGIC_DISPATCH_SCRIPT_GRID(s_BMagicBoneDartShaftHandlers);
}

/* func_801EEF80 */
MATCH static void BMagic_BoneDartShaftStart(void) {
    PartyMember* work;
    SELF(PartyMember)->facing  = g_BattleEffectBattler->facing;
    SELF(PartyMember)->vars[0] = 0x10000;
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->pos.x.fixed          = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed          = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[1];
    COORD_INT(SELF(PartyMember)->pos.z)     = COORD_INT(g_BattleEffectBattler->pos.z) + 0x100;
    SELF(PartyMember)->sheet_page           = 0x1D;
    SELF(PartyMember)->sheet_row            = 0;
    work                                    = SELF(PartyMember);
    work->scale_flag                        = 1;
    work->scale.x                           = 0x10000;
    work->scale.y                           = 0x10000;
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
    SELF(PartyMember)->rotation             = 1;
    Script_Select(0);
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF118 */
MATCH static void BMagic_BoneDartShaftFly(void) {
    PartyMember** selected;
    PartyMember*  member;
    VECTOR        pos;
    u16*          flags;

    Script_AnimStepLoop();
    selected = &g_Battle.selected_actor;
    setVector(&pos, ((*selected)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN,
              ((*selected)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN, (COORD_INT((*selected)->pos.z) + 0xC0) >> 1);
    Battle_StepRangeToward(pos, 0x30);
    if (Battle_IsInRange((BattleRange*)*selected, 0x8000)) {
        BATTLE_RAISE_STATE(BATTLE_STATE_DAMAGE_APPLIED);
        Battle_MarkDamaged(g_Battle.target_selector);
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 0x03));
        SELF(PartyMember)->header.flags |= 0x20;
        SELF(PartyMember)->tint.rgb.flags = 1;
        SELF(PartyMember)->tint.rgb.r     = 0;
        SELF(PartyMember)->tint.rgb.g     = 0;
        SELF(PartyMember)->tint.rgb.b     = 0;
        SELF(PartyMember)->vars[0]        = ratan2(g_BattleEffectBattler->pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                                   g_BattleEffectBattler->pos.y.fixed - SELF(PartyMember)->pos.y.fixed);
        member                            = SELF(PartyMember);
        member->vars[2]                   = 0x40;
        member->arg.count                 = 16;
        member->vars[5]                   = -8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF2B0 */
MATCH static void BMagic_BoneDartShaftBounce(void) {
    s32          angle;
    s32          dz;
    u8           count;
    PartyMember* task;

    if (g_FrameCount & 0x1) {
        Script_AnimStepLoop();
    }
    SELF(PartyMember)->tint.rgb.r -= 6;
    SELF(PartyMember)->tint.rgb.g -= 6;
    SELF(PartyMember)->tint.rgb.b -= 6;
    SELF(PartyMember)->pos.x.fixed += (rsin(SELF(PartyMember)->vars[0]) << 13) >> 12;
    angle = (rcos(SELF(PartyMember)->vars[0]) << 13) >> 12;
    task  = SELF(PartyMember);
    task->pos.y.fixed += angle;
    count           = task->arg.count - 1;
    task->arg.count = count;
    dz              = task->vars[2] + task->vars[5];
    task->vars[2]   = dz;
    COORD_INT(task->pos.z) += dz;
    if (count == 0) {
        SELF(PartyMember)->header.step++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickDownAndClear.inc.c"

/* func_801EF40C */
MATCH static void BMagic_BoneDartShadowUpdate(void) {
    BMAGIC_DISPATCH_SCRIPT_GRID(s_BMagicBoneDartShadowHandlers);
}

/* func_801EF4A4 */
MATCH static void BMagic_BoneDartShadowStart(void) {
    s8 c                                = -0x40;
    SELF(PartyMember)->pos.x.fixed      = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed      = g_BattleEffectBattler->pos.y.fixed;
    COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(g_BattleEffectBattler->pos.z);
    SELF(PartyMember)->sheet_page       = 0x1D;
    SELF(PartyMember)->sheet_row        = 0;
    SELF(PartyMember)->scale.x          = 0x10000;
    SELF(PartyMember)->scale.y          = 0x10000;
    SELF(PartyMember)->scale_flag       = 1;
    SELF(PartyMember)->clut_select      = 0xA0;
    SELF(PartyMember)->palette_8bit     = 0;
    SELF(PartyMember)->active_flags     = 4;
    SELF(PartyMember)->header.flags |= 0x20;
    SELF(PartyMember)->tint.rgb.flags       = 2;
    SELF(PartyMember)->tint.rgb.r           = c;
    SELF(PartyMember)->tint.rgb.g           = c;
    SELF(PartyMember)->tint.rgb.b           = c;
    SELF(PartyMember)->mirror               = 0;
    SELF(PartyMember)->draw_layer           = 4;
    SELF(PartyMember)->script_section.value = 0;
    SELF(PartyMember)->rotation             = 0;
    Script_Select(0U);
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF608 */
MATCH static void BMagic_BoneDartShadowFollow(void) {
    s32 y;

    Script_AnimStepLoop();
    SELF(PartyMember)->pos.x.fixed      = g_BattleEffects[SELF(PartyMember)->param.timer].pos.x.fixed;
    y                                   = g_BattleEffects[SELF(PartyMember)->param.timer].pos.y.fixed;
    SELF(PartyMember)->pos.y.fixed      = y;
    COORD_INT(SELF(PartyMember)->pos.z) = Area_HeightSample(SELF(PartyMember)->pos.x.fixed, y);
    if (COORD_INT(g_BattleEffects[SELF(PartyMember)->param.timer].pos.z) < COORD_INT(SELF(PartyMember)->pos.z)) {
        SELF(PartyMember)->pos.z.fixed = g_BattleEffects[SELF(PartyMember)->param.timer].pos.z.fixed;
    }
    if (g_BattleEffects[SELF(PartyMember)->param.timer].header.step == 2) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF724 */
MATCH static void BMagic_BoneDartShadowFade(void) {
    PartyMember* work;

    if (g_FrameCount & 1) {
        Script_AnimStepLoop();
    }
    SELF(PartyMember)->tint.rgb.r -= 3;
    SELF(PartyMember)->tint.rgb.g -= 3;
    SELF(PartyMember)->tint.rgb.b -= 3;
    work                                = SELF(PartyMember);
    work->pos.x.fixed                   = g_BattleEffects[work->param.timer].pos.x.fixed;
    work->pos.y.fixed                   = g_BattleEffects[work->param.timer].pos.y.fixed;
    COORD_INT(SELF(PartyMember)->pos.z) = Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed);
    if (COORD_INT(g_BattleEffects[SELF(PartyMember)->param.timer].pos.z) < COORD_INT(SELF(PartyMember)->pos.z)) {
        SELF(PartyMember)->pos.z.fixed = g_BattleEffects[SELF(PartyMember)->param.timer].pos.z.fixed;
    }
    if (g_BattleEffects[SELF(PartyMember)->param.timer].header.step == 3) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF8A4 */
MATCH static void BMagic_BoneDartShadowClear(void) {
    EFFECT_TICK_DOWN_AND_CLEAR();
}

/* D_801EF8D8 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_BONE_DART_MODE_COUNT] = {BMagic_BoneDartShaftUpdate,
                                                                    BMagic_BoneDartShadowUpdate};

/* D_801EF8E0 */
static PORT(const) Callback s_BMagicBoneDartShaftHandlers[BMAGIC_BONE_DART_STEP_COUNT] = {
    BMagic_BoneDartShaftStart, BMagic_BoneDartShaftFly, BMagic_BoneDartShaftBounce, Effect_TickDownAndClear};
/* D_801EF8F0 */
static PORT(const) Callback s_BMagicBoneDartShadowHandlers[BMAGIC_BONE_DART_STEP_COUNT] = {
    BMagic_BoneDartShadowStart, BMagic_BoneDartShadowFollow, BMagic_BoneDartShadowFade, BMagic_BoneDartShadowClear};
