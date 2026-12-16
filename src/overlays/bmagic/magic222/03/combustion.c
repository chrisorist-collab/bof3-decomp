/* magic222: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic222_03.h"

#define BMAGIC_COMBUSTION_ACTOR_STEP_COUNT  6
#define BMAGIC_COMBUSTION_SHADOW_STEP_COUNT 4
#define BMAGIC_COMBUSTION_SPARK_STEP_COUNT  3

static PORT(const) Callback s_BMagicCombustionActorStepHandlers[BMAGIC_COMBUSTION_ACTOR_STEP_COUNT];
static PORT(const) Callback s_BMagicCombustionShadowStepHandlers[BMAGIC_COMBUSTION_SHADOW_STEP_COUNT];
static PORT(const) Callback s_BMagicCombustionSparkStepHandlers[BMAGIC_COMBUSTION_SPARK_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* func_801EEC70 */
MATCH void BMagic_CombustionInit(void) {
    u32  slot;
    s32  i;
    u16* dest;
    u16* src;

    Battle_CenterCamera();
    Battle_ProjectRange();
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 16;
    SELF(PartyMember)->header.mode += 1;
    slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_COMBUSTION) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 1;
    g_BattleEffects[slot].arg.count    = 16;
    SELF(PartyMember)->param.timer += 1;
    slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_COMBUSTION) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].arg.count    = 16;
    SELF(PartyMember)->param.timer += 1;
    /* Copies arena palette rows 26 and 2 into the work copy with STP set, then restores the first color of each. */
    for (i = 0, dest = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW],
        src = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
         i < AREA_PALETTE_COLORS; i++) {
        *dest++ = *src++ | PSX_COLOR_STP_BIT;
    }
    {
        u16* row_dest;
        u16* row_src;

        for (i = 0, row_dest = g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW],
            row_src = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW];
             i < 16; i++) {
            *row_dest++ = *row_src++ | PSX_COLOR_STP_BIT;
        }
    }
    g_GfxPalettePending                             = 1;
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][0];
    g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][0]   = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW][0];
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownTimerQueueEffect.inc.c"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEEE0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEF24 */
MATCH void BMagic_CombustionActorUpdate(void) {
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(s_BMagicCombustionActorStepHandlers, SELF(PartyMember)->header.step);
    if ((SELF(PartyMember)->header.flags & 0x1) && SELF(PartyMember)->header.step != 0) {
        Battle_ProjectRange();
        Area_AddGridActor();
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EEFC8 */
MATCH static void BMagic_CombustionActorPlace(void) {
    PartyMember* work;

    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->vars[2]              = TO_COORD(0x780);
        SELF(PartyMember)->vars[5]              = TO_COORD(96);
        SELF(PartyMember)->pos.x.fixed          = g_BattleEffectBattler->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed          = g_BattleEffectBattler->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed          = g_BattleEffectBattler->pos.z.fixed + SELF(PartyMember)->vars[2];
        SELF(PartyMember)->sheet_page           = 0x1D;
        SELF(PartyMember)->sheet_row            = 0;
        SELF(PartyMember)->clut_select          = 0x1A;
        SELF(PartyMember)->palette_8bit         = 1;
        work                                    = SELF(PartyMember);
        work->scale_flag                        = 2;
        work->scale.x                           = 0x10000;
        work->scale.y                           = 0x10000;
        SELF(PartyMember)->tint.rgb.r           = 0;
        SELF(PartyMember)->tint.rgb.g           = 0;
        SELF(PartyMember)->tint.rgb.b           = 0;
        SELF(PartyMember)->tint.rgb.flags       = 0;
        SELF(PartyMember)->mirror               = 0;
        SELF(PartyMember)->draw_layer           = 4;
        SELF(PartyMember)->script_section.value = 0;
        SELF(PartyMember)->rotation             = 1;
        SELF(PartyMember)->active_flags         = 0;
        Script_Select(0U);
        SELF(PartyMember)->arg.count = 0x10;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF148 */
MATCH static void BMagic_CombustionActorFall(void) {
    u32 slot;
    u8  i;

    SELF(PartyMember)->vars[2] -= SELF(PartyMember)->vars[5];
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + SELF(PartyMember)->vars[2];
    if (--SELF(PartyMember)->arg.count == 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        for (i = 0; i < 8; i++) {
            slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_COMBUSTION) & BYTE_MASK;
            g_BattleEffects[slot].target.party = g_BattleEffectBattler;
            g_BattleEffects[slot].header.mode  = 2;
            g_BattleEffects[slot].param.timer  = i;
            g_BattleEffectBattler->param.timer += 1;
        }
        g_AreaCameraAngle.vx += 20;
        SELF(PartyMember)->arg.count = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF274 */
MATCH static void Effect_SwingCameraAngle(void) {
    BMAGIC_SWING_CAMERA(22);
}

/* func_801EF324 */
MATCH static void BMagic_CombustionActorSpawnWave(void) {
    u8           count;
    u32          slot;
    PartyMember* work;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x02));
        slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_COMBUSTION) & BYTE_MASK;
        work = g_BattleEffectBattler;
        g_BattleEffects[slot].header.mode  = 3;
        g_BattleEffects[slot].target.party = work;
        g_BattleEffectBattler->param.timer += 1;
        SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(PartyMember)->tint.rgb.flags = 1;
        SELF(PartyMember)->tint.rgb.r     = 0x40;
        SELF(PartyMember)->tint.rgb.g     = 0x40;
        SELF(PartyMember)->tint.rgb.b     = 0x40;
        SELF(PartyMember)->arg.count      = 12;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartTint.inc.c"

static void BMagic_CombustionDrawShadow(void);

/* func_801EF4F0 */
MATCH static void BMagic_CombustionActorFade(void) {
    SELF(PartyMember)->tint.rgb.r -= 0x10;
    SELF(PartyMember)->tint.rgb.g -= 0x10;
    SELF(PartyMember)->tint.rgb.b -= 0x10;
    SELF(PartyMember)->scale.x += 0x1800;
    if ((s8)SELF(PartyMember)->tint.rgb.r == -0x80) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* func_801EF5A4 */
MATCH void BMagic_CombustionShadowUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicCombustionShadowStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Effect_SetActorMatrix();
        BMagic_CombustionDrawShadow();
        BMagic_DrawDarkRing();
        PopMatrix();
    }
}

/* func_801EF634 */
MATCH static void BMagic_CombustionShadowPlace(void) {
    PartyMember* src;
    PartyMember* dest;

    if (--SELF(PartyMember)->arg.count == 0) {
        src                      = g_BattleEffectBattler;
        dest                     = SELF(PartyMember);
        dest->pos.x.fixed        = src->pos.x.fixed;
        dest->pos.y.fixed        = src->pos.y.fixed;
        dest->pos.z              = src->pos.z;
        dest->vars[2]            = 0;
        dest->arg.count          = 0;
        SELF(PartyMember)->timer = 38;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF6C8 */
MATCH static void BMagic_CombustionShadowGrow(void) {
    SELF(PartyMember)->arg.count += 1;
    SELF(PartyMember)->vars[2] += 6;
    if (SELF(PartyMember)->arg.count == 0x10) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF87C */
#include "overlays/bmagic/shared/BMagic_DrawSubDisc.inc.c"

/* func_801EF87C */
MATCH static void BMagic_CombustionDrawShadow(void) {
    BMAGIC_DRAW_SUB_DISC(BMAGIC_LAYER_BEHIND_BATTLERS, 5);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DarkRingQuads.inc.c"

/* func_801EFACC */
MATCH void BMagic_DrawDarkRing(void) {
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256));
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[2];
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->vars[2] * 2;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->arg.count * 4;
    BMAGIC_DRAW_DARK_RING_QUADS(BMAGIC_LAYER_BEHIND_BATTLERS, 5);
}

/* func_801EFDEC */
MATCH void BMagic_CombustionSparkUpdate(void) {
    BMAGIC_DISPATCH_AND_DRAW_IN_OWN_MATRIX(s_BMagicCombustionSparkStepHandlers, BMagic_CombustionSetSparkMatrix,
                                           BMagic_CombustionDrawSpark);
}

/* D_801F0D64 */
static PORT(const) Callback s_BMagicCombustionActorStepHandlers[BMAGIC_COMBUSTION_ACTOR_STEP_COUNT] = {
    BMagic_CombustionActorPlace,     BMagic_CombustionActorFall, Effect_SwingCameraAngle,
    BMagic_CombustionActorSpawnWave, Effect_StartTint,           BMagic_CombustionActorFade};

/* D_801F0D7C */
static PORT(const) Callback s_BMagicCombustionShadowStepHandlers[BMAGIC_COMBUSTION_SHADOW_STEP_COUNT] = {
    BMagic_CombustionShadowPlace, BMagic_CombustionShadowGrow, Effect_CountDownAndStep, Effect_TickOnTimerZero};

/* D_801F0D8C */
static PORT(const) Callback s_BMagicCombustionSparkStepHandlers[BMAGIC_COMBUSTION_SPARK_STEP_COUNT] = {
    BMagic_FireSparkPlace, BMagic_CombustionSparkFly, BMagic_CombustionSparkEnd};

/* D_801F0D98 */
PORT(const)
Callback g_BMagicCombustionWaveStepHandlers[BMAGIC_COMBUSTION_WAVE_STEP_COUNT] = {
    BMagic_CombustionWavePlace, Effect_CountUpByTwoAndStep, BMagic_CombustionWaveWait, BMagic_CombustionWaveRise,
    BMagic_CombustionWaveEnd};
