/* magic082: code that recurs in other battle magic overlays. */
#include "magic082_03.h"

#define BMAGIC_STEROIDS_RING_STEP_COUNT 3

static PORT(const) Callback s_BMagicSteroidsRingStepHandlers[BMAGIC_STEROIDS_RING_STEP_COUNT];

#include "overlays/bmagic/shared/Effect_BrightenPalette.inc.c"

/* func_801EF0C4 */
MATCH void Effect_NextStep(void) {
    BMagic_AdvanceEffectStep(2);
}

/* func_801EF10C */
MATCH void BMagic_SteroidsFade(void) {
    u8  timer;
    u32 slot;

    g_PaletteFades[SELF(PartyMember)->timer].offset.r--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b--;
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        GFX_PaletteFreeFadeTarget(g_Battle.selected_actor);
        Battle_FadePoisonedBattler(g_Battle.target_selector);
        if (Battle_TryStatChange(g_BattleStatChangeStats[SELF(PartyMember)->pick.variant], g_Battle.target_selector) &
            BYTE_MASK) {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 72) & BYTE_MASK;
            g_BattleEffects[slot].target.party = SELF(PartyMember);
            g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant;
            g_BattleEffects[slot].arg.count    = 1;
            g_BattleEffects[slot].timer        = 0;
            SELF(PartyMember)->param.timer++;
        } else {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 72) & BYTE_MASK;
            g_BattleEffects[slot].target.party = SELF(PartyMember);
            g_BattleEffects[slot].pick.variant = 8;
            g_BattleEffects[slot].arg.count    = 1;
            g_BattleEffects[slot].timer        = 0;
            SELF(PartyMember)->param.timer++;
        }
        SELF(PartyMember)->header.mode++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EF3A0 */
MATCH s32 BMagic_StatBuffSelectAbility(void) {
    s32 result;

    if (LOBU(g_Battle.action_type) == BATTLE_ACTION_ABILITY) {
        switch (g_Battle.action_id) {
            case ABILITY_PROTECT:
            case ABILITY_PROTECT_SKILL:
                result = 0;
                break;
            case ABILITY_SPEED:
            case ABILITY_SPEED_SKILL:
                result = 1;
                break;
            case ABILITY_STEROIDS:
            case ABILITY_MAGIC_BELT:
            case ABILITY_MIGHT:
            case ABILITY_MIGHT_SKILL:
                result = 2;
                break;
            default:
                result = 3;
                break;
        }
    } else {
        switch (g_Battle.action_id) {
            case 0x10B:
                g_Battle.action_id = ABILITY_PROTECT;
                result             = 0;
                break;
            case 0x211:
                g_Battle.action_id = ABILITY_SPEED;
                result             = 1;
                break;
            case ABILITY_DISEMBOWEL:
            case 0x117:
                g_Battle.action_id = ABILITY_MIGHT;
                result             = 2;
                break;
            default:
                result = 3;
                break;
        }
    }
    return result;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF56C */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_SteroidsRingDrawBand(void);
static void BMagic_SteroidsRingDrawDisc(void);

/* func_801EF5B0 */
MATCH static void BMagic_SteroidsRingUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicSteroidsRingStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        Effect_SetActorMatrix();
        BMagic_SteroidsRingDrawBand();
        BMagic_SteroidsRingDrawDisc();
        PopMatrix();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_StepWhileTickUnderThree.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

/* Draw the magic082 disc as a fan of sixteen shaded triangles, grey at the centre and tinted at the rim by the colour row the effect picks, both scaled by the effect timer byte. */
/* func_801EF720 */
MATCH static void BMagic_SteroidsRingDrawDisc(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s16*     shade;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count * 5;
    g_ScratchPad.cells.halves[4] =
        g_BMagicSteroidsRingColors[SELF(PartyMember)->pick.variant][0] * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[5] =
        g_BMagicSteroidsRingColors[SELF(PartyMember)->pick.variant][1] * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[6] =
        g_BMagicSteroidsRingColors[SELF(PartyMember)->pick.variant][2] * SELF(PartyMember)->arg.count;
    shade                     = &g_ScratchPad.cells.halves[3];
    g_ScratchPadVectors[2].vx = (u32)rsin(0) >> 5;
    g_ScratchPadVectors[2].vy = (u32)rcos(0) >> 5;
    for (i = 1; i <= 16; i++) {
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
        g_ScratchPadVectors[2].vx = (u32)rsin(i << 8) >> 5;
        g_ScratchPadVectors[2].vy = (u32)rcos(i << 8) >> 5;
        prim                      = GFX_CURSOR(POLY_G3);
        g_ScratchPadVectors[2].vz = 0;
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, shade[0], shade[0], shade[0]);
        setRGB1(prim, shade[1], shade[2], shade[3]);
        setRGB2(prim, shade[1], shade[2], shade[3]);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* Draw the magic082 ring as sixteen shaded quads between two radii, tinted at the inner edge by the second colour table and dark at the outer one. */
/* func_801EFA00 */
MATCH static void BMagic_SteroidsRingDrawBand(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[4] =
        g_BMagicSteroidsGlowColors[SELF(PartyMember)->pick.variant][0] * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[5] =
        g_BMagicSteroidsGlowColors[SELF(PartyMember)->pick.variant][1] * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[6] =
        g_BMagicSteroidsGlowColors[SELF(PartyMember)->pick.variant][2] * SELF(PartyMember)->arg.count;
    g_ScratchPadVectors[1].vx = (u32)rsin(0) >> 5;
    g_ScratchPadVectors[1].vy = (u32)rcos(0) >> 5;
    g_ScratchPadVectors[3].vx = (u32)rsin(0) >> 4;
    g_ScratchPadVectors[3].vy = (u32)rcos(0) >> 4;
    for (i = 1; i <= 16; i++) {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[1].vx = (u32)rsin(i << 8) >> 5;
        g_ScratchPadVectors[1].vy = (u32)rcos(i << 8) >> 5;
        g_ScratchPadVectors[3].vx = (u32)rsin(i << 8) >> 4;
        g_ScratchPadVectors[3].vy = (u32)rcos(i << 8) >> 4;
        prim                      = GFX_CURSOR(POLY_G4);
        g_ScratchPadVectors[3].vz = 0;
        g_ScratchPadVectors[2].vz = 0;
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EFD30 */
MATCH static void BMagic_SteroidsSpikeUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicSteroidsSpikeStepHandlers, step, g_Self);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_LaunchFromRing.inc.c"

/* func_801EFEF4 */
#include "overlays/bmagic/shared/BMagic_BuffSpikeSteps.inc.c"

/* func_801EFEF4 */
MATCH void BMagic_SteroidsSpikeDrop(void) {
    BMAGIC_BUFF_SPIKE_DROP_BODY(BMagic_BuffSpikeDrawGlow, BMagic_BuffSpikeDraw);
}

/* func_801EFFE8 */
MATCH void BMagic_SteroidsSpikeBounce(void) {
    BMAGIC_BUFF_SPIKE_BOUNCE_BODY(BMagic_BuffSpikeDrawGlow, BMagic_BuffSpikeDraw);
}

/* D_801F0D14 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_SteroidsRingUpdate, BMagic_SteroidsSpikeUpdate};
/* D_801F0D1C */
static PORT(const) Callback s_BMagicSteroidsRingStepHandlers[BMAGIC_STEROIDS_RING_STEP_COUNT] = {
    Effect_CountUpAndStep, Effect_StepWhileTickUnderThree, Effect_TickOnTimerZero};
