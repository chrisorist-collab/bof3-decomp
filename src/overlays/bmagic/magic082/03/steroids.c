#include "magic082_03.h"

#define BMAGIC_STEROIDS_RING_STEP_COUNT 3
#define BMAGIC_MAGIC082_VALUE_COUNT     16

static PORT(const) Callback s_BMagicSteroidsRingStepHandlers[BMAGIC_STEROIDS_RING_STEP_COUNT];

#include "overlays/bmagic/shared/Effect_DispatchMode.inc.c"

/* func_801EEC94 */
MATCH void BMagic_SteroidsStart(void) {
    u8           i;
    u8           slot;
    PartyMember* actor;
    u16*         dest;
    u16*         src;

    actor                     = g_Battle.selected_actor;
    SELF(PartyMember)->facing = actor->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &actor->pos);
    SELF(PartyMember)->pick.variant = BMagic_StatBuffSelectAbility();
    SELF(PartyMember)->param.timer  = 0;
    SELF(PartyMember)->arg.count    = 16;
    SELF(PartyMember)->header.mode += 1;
    slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 5);
    {
        PartyMember* work;

        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].target.party = work;
        g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant;
        g_BattleEffects[slot].arg.count    = 0;
    }
    {
        PartyMember* work;

        work                        = SELF(PartyMember);
        g_BattleEffects[slot].pos.x = work->pos.x;
        g_BattleEffects[slot].pos.y = work->pos.y;
        g_BattleEffects[slot].pos.z = work->pos.z;
        work->param.timer += 1;
    }
    for (i = 0; i < 4; i++) {
        PartyMember* work;

        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 5);
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].target.party = work;
        g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant;
        g_BattleEffects[slot].param.timer  = i * 8;
        g_BattleEffects[slot].arg.count    = i * 8 + 1;
        g_BattleEffects[slot].timer        = SELF(PartyMember)->arg.count;
        SELF(PartyMember)->param.timer += 1;
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < 16; i++) {
        dest[i]      = src[i];
        dest[i + 16] = src[i + 16];
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

#include "overlays/bmagic/shared/Effect_ReplacePaletteFade.inc.c"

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

#include "overlays/bmagic/shared/BMagic_BuffSpikeSpin.inc.c"

#include "overlays/bmagic/shared/BMagic_BuffSpikeOrbit.inc.c"

/* func_801F03E0 */
MATCH void BMagic_BuffSpikeDraw(void) {
    POLY_G3* prim;
    u8*      base;
    s32      depth;
    s32      flag;
    s32      values[BMAGIC_MAGIC082_VALUE_COUNT];
    s32      i;
    s32      tpage;
    s32      x;
    s32      y;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    base = g_GfxPrimCursor;
    for (i = SELF(PartyMember)->arg.count; i < SELF(PartyMember)->arg.count + 32; i += 8) {
        g_ScratchPad.cells.halves[1] = 0x50;
        g_ScratchPad.cells.halves[0] = 0x30;
        g_ScratchPad.cells.halves[7] = (i - SELF(PartyMember)->arg.count) / 8;
        g_ScratchPad.cells.halves[4] =
            g_BMagicSteroidsOuterColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][0];
        g_ScratchPad.cells.halves[5] =
            g_BMagicSteroidsOuterColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][1];
        g_ScratchPad.cells.halves[6] =
            g_BMagicSteroidsOuterColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][2];
        g_ScratchPadVectors[0].vx    = 0;
        g_ScratchPadVectors[0].vy    = 0;
        g_ScratchPadVectors[0].vz    = g_ScratchPad.cells.halves[1];
        g_ScratchPad.cells.halves[2] = (i & 0x1F) << 7;
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz    = 0;
        g_ScratchPad.cells.halves[2] = ((i + 8) & 0x1F) << 7;
        g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vz    = 0;
        prim                         = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        SetSemiTrans(prim, 0);
        values[(i - SELF(PartyMember)->arg.count) / 8] =
            RotAverage3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                        (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        g_GfxPrimCursor += sizeof(POLY_G3);
    }
    x = SELF(PartyMember)->pos.x.fixed;
    y = SELF(PartyMember)->pos.y.fixed;
    Battle_CellAddPrims(x, y, values, base, 4, sizeof(POLY_G3), 2);
    base = g_GfxPrimCursor;
    for (i = SELF(PartyMember)->arg.count; i < SELF(PartyMember)->arg.count + 32; i += 8) {
        g_ScratchPad.cells.halves[7] = (i - SELF(PartyMember)->arg.count) / 8;
        g_ScratchPad.cells.halves[4] =
            g_BMagicSteroidsInnerColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][0];
        g_ScratchPad.cells.halves[5] =
            g_BMagicSteroidsInnerColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][1];
        g_ScratchPad.cells.halves[6] =
            g_BMagicSteroidsInnerColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][2];
        g_ScratchPadVectors[0].vx    = 0;
        g_ScratchPadVectors[0].vy    = 0;
        g_ScratchPadVectors[0].vz    = -g_ScratchPad.cells.halves[1];
        g_ScratchPad.cells.halves[2] = (i & 0x1F) << 7;
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz    = 0;
        g_ScratchPad.cells.halves[2] = ((i + 8) & 0x1F) << 7;
        g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vz    = 0;
        prim                         = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        SetSemiTrans(prim, 0);
        values[(i - SELF(PartyMember)->arg.count) / 8] =
            RotAverage3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                        (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        g_GfxPrimCursor += sizeof(POLY_G3);
    }
    x = SELF(PartyMember)->pos.x.fixed;
    y = SELF(PartyMember)->pos.y.fixed;
    Battle_CellAddPrims(x, y, values, base, 4, sizeof(POLY_G3), 2);
}

/* func_801F0A84 */
#include "overlays/bmagic/shared/BMagic_BuffSpikeGlowBody.inc.c"

/* func_801F0A84 */
MATCH void BMagic_BuffSpikeDrawGlow(s32 radius) {
    BMAGIC_BUFF_SPIKE_GLOW_BODY(radius);
}

/* D_801F0C9C */
u8 g_BMagicSteroidsOuterColors[BMAGIC_STEROIDS_OUTER_COLOR_SET_COUNT][BMAGIC_STEROIDS_OUTER_COLOR_STOP_COUNT]
                              [BMAGIC_RGB_CHANNELS] = {
                                  {{96, 192, 96},  {80, 160, 80},  {96, 192, 96},  {80, 160, 80} },
                                  {{96, 96, 192},  {80, 80, 160},  {96, 96, 192},  {80, 80, 160} },
                                  {{192, 64, 64},  {160, 48, 48},  {192, 64, 64},  {160, 48, 48} },
                                  {{192, 192, 96}, {160, 160, 80}, {192, 192, 96}, {160, 160, 80}}
};

/* D_801F0CCC */
u8 g_BMagicSteroidsInnerColors[BMAGIC_STEROIDS_INNER_COLOR_SET_COUNT][BMAGIC_STEROIDS_INNER_COLOR_STOP_COUNT]
                              [BMAGIC_RGB_CHANNELS] = {
                                  {{80, 160, 80},  {64, 128, 64},  {80, 160, 80},  {64, 128, 64} },
                                  {{80, 80, 160},  {64, 64, 128},  {80, 80, 160},  {64, 64, 128} },
                                  {{160, 48, 48},  {128, 32, 32},  {160, 48, 48},  {128, 32, 32} },
                                  {{160, 160, 80}, {128, 128, 64}, {160, 160, 80}, {128, 128, 64}}
};

/* D_801F0CFC */
u8 g_BMagicSteroidsRingColors[BMAGIC_STEROIDS_RING_COLOR_COUNT][BMAGIC_RGB_CHANNELS] = {
    {3, 5, 2},
    {2, 3, 5},
    {5, 3, 2},
    {5, 5, 2}
};

/* D_801F0D08 */
u8 g_BMagicSteroidsGlowColors[BMAGIC_STEROIDS_GLOW_COLOR_COUNT][BMAGIC_RGB_CHANNELS] = {
    {1, 5, 1},
    {1, 1, 5},
    {5, 1, 1},
    {5, 5, 1}
};

/* D_801F0D14 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_SteroidsRingUpdate, BMagic_SteroidsSpikeUpdate};
/* D_801F0D1C */
static PORT(const) Callback s_BMagicSteroidsRingStepHandlers[BMAGIC_STEROIDS_RING_STEP_COUNT] = {
    Effect_CountUpAndStep, Effect_StepWhileTickUnderThree, Effect_TickOnTimerZero};

/* D_801F0D28 */
Callback g_BMagicSteroidsSpikeStepHandlers[BMAGIC_STEROIDS_SPIKE_STEP_COUNT] ALIGNED(4) = {
    (Callback)Effect_CountDownAndStep,    (Callback)Effect_LaunchFromRing, (Callback)BMagic_SteroidsSpikeDrop,
    (Callback)BMagic_SteroidsSpikeBounce, (Callback)BMagic_BuffSpikeSpin,  (Callback)BMagic_BuffSpikeOrbit};
