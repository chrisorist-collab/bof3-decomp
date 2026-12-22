#include "magic062_03.h"

#define BMAGIC_CELERITY_AURA_STEP_COUNT 9
#define BMAGIC_MAGIC062_DEPTH_COUNT     16

static void BMagic_CelerityAddStat(s32 stat);
static PORT(const) Callback s_BMagicCelerityAuraStepHandlers[BMAGIC_CELERITY_AURA_STEP_COUNT];

#include "overlays/bmagic/shared/Effect_DispatchMode.inc.c"

/* func_801EEC94 */
MATCH void BMagic_CelerityStart(void) {
    PartyMember* actor;
    u16*         dest;
    u16*         src;
    PartyMember* owner;
    PartyMember* spawner;
    u8           i;
    u8           slot;

    actor                     = g_Battle.selected_actor;
    SELF(PartyMember)->facing = actor->facing;
    COORD3_COPY(SELF(PartyMember)->pos, actor->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 16;
    SELF(PartyMember)->header.mode += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 74);
    owner                              = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].arg.count    = 0;
    g_BattleEffects[slot].target.party = owner;
    COORD3_COPY(g_BattleEffects[slot].pos, SELF(PartyMember)->pos);
    SELF(PartyMember)->param.timer += 1;
    for (i = 0; i < 4; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 74);
        spawner                            = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].param.timer  = i * 8;
        g_BattleEffects[slot].pick.vars    = i;
        g_BattleEffects[slot].arg.count    = i * 8 + 1;
        g_BattleEffects[slot].target.party = spawner;
        g_BattleEffects[slot].timer        = SELF(PartyMember)->arg.count;
        SELF(PartyMember)->param.timer += 1;
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < 16; i++) {
        dest[i]      = src[i];
        dest[i + 16] = src[i + 16];
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
}

#include "overlays/bmagic/shared/Effect_ReplacePaletteFade.inc.c"

/* func_801EEF68 */
#include "overlays/bmagic/shared/Effect_BrightenPalette.inc.c"

/* func_801EF078 */
MATCH void Effect_NextStep(void) {
    BMagic_AdvanceEffectStep(2);
}

/* func_801EF0C0 */
MATCH void BMagic_CelerityApply(void) {
    s32          i;
    PartyMember* owner;
    u8           slot;

    g_PaletteFades[SELF(PartyMember)->timer].offset.r--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b--;
    if (--SELF(PartyMember)->arg.count == 0) {
        GFX_PaletteFreeFadeTarget(g_Battle.selected_actor);
        Battle_FadePoisonedBattler(g_Battle.target_selector);
        for (i = 0; i < 4; i++) {
            BMagic_CelerityAddStat(g_BattleStatChangeStats[i]);
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 72);
            owner                              = SELF(PartyMember);
            g_BattleEffects[slot].pick.vars    = i;
            g_BattleEffects[slot].arg.count    = i * 5 + 1;
            g_BattleEffects[slot].timer        = i * 12 + 1;
            g_BattleEffects[slot].target.party = owner;
            SELF(PartyMember)->param.timer++;
        }
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EF2A0 */
MATCH void BMagic_CelerityEnd(void) {
    u16* flags;

    if (SELF(PartyMember)->param.timer == 0) {
        flags                           = &g_Battle.flags;
        g_SaveData.celerity_timer.hours = 5;
        *flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    }
}

/* func_801EF2F0 */
MATCH static void BMagic_CelerityAddStat(s32 stat) {
    s16 change;
    s32 delta;

    if (g_Battle.target_selector < BATTLE_PARTY_CHARACTERS_COUNT) {
        g_Battle.target_record = &g_Game.members[g_Battle.target_selector].u.turn;
    } else {
        g_Battle.target_record = &ENEMY_COMBATANT(g_Battle.target_selector).turn;
    }
    g_Battle.target_record->hp_change    = 0;
    g_Battle.target_record->ap_change    = 0;
    g_Battle.target_record->target_flags = 0;
    change                               = (s8)g_Abilities[g_Battle.action_id].power;
    delta                                = ((s8*)g_Battle.target_record + (u8)stat)[0x14] + change;
    if (delta > 100) {
        ((s8*)g_Battle.target_record + (u8)stat)[0x14] = 100;
    } else if (delta < -100) {
        ((s8*)g_Battle.target_record + (u8)stat)[0x14] = -100;
    } else {
        ((s8*)g_Battle.target_record + (u8)stat)[0x14] += change;
        Battle_RescaleStats(g_Battle.target_selector);
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF4C4 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_CelerityAuraDrawSpokes(void);
static void BMagic_CelerityAuraDrawRing(void);

/* func_801EF508 */
MATCH static void BMagic_CelerityAuraUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicCelerityAuraStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        Effect_SetActorMatrix();
        BMagic_CelerityAuraDrawSpokes();
        BMagic_CelerityAuraDrawRing();
        PopMatrix();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_StepWhileTickUnderThree.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

/* func_801EF678 */
MATCH static void BMagic_CelerityAuraDrawSpokes(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count * 5;
    g_ScratchPad.cells.halves[4] = (RANDOM_MASK(3) + 3) * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[5] = (RANDOM_MASK(3) + 3) * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[6] = (RANDOM_MASK(3) + 3) * SELF(PartyMember)->arg.count;
    g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(0), 128U);
    g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(0), 128U);
    for (i = 1; i <= 16; i++) {
        GFX_STEP_TRIANGLE_FAN(i << 8, 128U);
        prim                      = GFX_CURSOR(POLY_G3);
        g_ScratchPadVectors[2].vz = 0;
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EF934 */
MATCH static void BMagic_CelerityAuraDrawRing(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(0), 128U);
    g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(0), 128U);
    g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(0), 256U);
    g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(0), 256U);
    for (i = 1; i <= 16; i++) {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(i << 8), 128U);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i << 8), 128U);
        g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(i << 8), 256U);
        g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(i << 8), 256U);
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

/* func_801EFBBC */
MATCH static void BMagic_CeleritySpikeUpdate(void) {
    SYS_DISPATCH_TASK((s_BMagicCelerityAuraStepHandlers + 3), step, g_Self);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_LaunchFromRing.inc.c"

/* func_801EFD80 */
#include "overlays/bmagic/shared/BMagic_BuffSpikeSteps.inc.c"

/* func_801EFD80 */
MATCH static void BMagic_CeleritySpikeDrop(void) {
    BMAGIC_BUFF_SPIKE_DROP_BODY(BMagic_BuffSpikeDrawGlow, BMagic_BuffSpikeDraw);
}

/* func_801EFE74 */
MATCH static void BMagic_CeleritySpikeBounce(void) {
    BMAGIC_BUFF_SPIKE_BOUNCE_BODY(BMagic_BuffSpikeDrawGlow, BMagic_BuffSpikeDraw);
}

#include "overlays/bmagic/shared/BMagic_BuffSpikeSpin.inc.c"

#include "overlays/bmagic/shared/BMagic_BuffSpikeOrbit.inc.c"

/* func_801F026C */
MATCH void BMagic_BuffSpikeDraw(void) {
    POLY_G3* prim;
    u8*      first;
    s32      x;
    s32      y;
    s32      depths[BMAGIC_MAGIC062_DEPTH_COUNT];
    s32      p;
    s32      flag;
    s32      tpage;
    s32      i;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    first = g_GfxPrimCursor;
    for (i = SELF(PartyMember)->arg.count; i < SELF(PartyMember)->arg.count + 32; i += 8) {
        g_ScratchPad.cells.halves[1] = 0x50;
        g_ScratchPad.cells.halves[0] = 0x30;
        g_ScratchPad.cells.halves[7] = (i - SELF(PartyMember)->arg.count) / 8;
        g_ScratchPad.cells.halves[4] =
            g_BMagicCelerityOuterColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][0];
        g_ScratchPad.cells.halves[5] =
            g_BMagicCelerityOuterColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][1];
        g_ScratchPad.cells.halves[6] =
            g_BMagicCelerityOuterColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][2];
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
        depths[(i - SELF(PartyMember)->arg.count) / 8] =
            RotAverage3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                        (s32*)&prim->x1, (s32*)&prim->x2, &p, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        g_GfxPrimCursor += sizeof(POLY_G3);
    }
    x = SELF(PartyMember)->pos.x.fixed;
    y = SELF(PartyMember)->pos.y.fixed;
    Battle_CellAddPrims(x, y, depths, first, 4, sizeof(POLY_G3), 2);
    first = g_GfxPrimCursor;
    for (i = SELF(PartyMember)->arg.count; i < SELF(PartyMember)->arg.count + 32; i += 8) {
        g_ScratchPad.cells.halves[7] = (i - SELF(PartyMember)->arg.count) / 8;
        g_ScratchPad.cells.halves[4] =
            g_BMagicCelerityInnerColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][0];
        g_ScratchPad.cells.halves[5] =
            g_BMagicCelerityInnerColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][1];
        g_ScratchPad.cells.halves[6] =
            g_BMagicCelerityInnerColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][2];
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
        depths[(i - SELF(PartyMember)->arg.count) / 8] =
            RotAverage3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                        (s32*)&prim->x1, (s32*)&prim->x2, &p, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        g_GfxPrimCursor += sizeof(POLY_G3);
    }
    x = SELF(PartyMember)->pos.x.fixed;
    y = SELF(PartyMember)->pos.y.fixed;
    Battle_CellAddPrims(x, y, depths, first, 4, sizeof(POLY_G3), 2);
}

/* func_801F0910 */
MATCH void BMagic_BuffSpikeDrawGlow(s32 shade) {
    POLY_G3* prim;
    s32      i;
    s32      tpage;

    g_ScratchPad.cells.halves[0] = shade;
    g_ScratchPad.cells.halves[4] = g_BMagicCelerityGlowColors[SELF(PartyMember)->pick.variant][0];
    g_ScratchPad.cells.halves[5] = g_BMagicCelerityGlowColors[SELF(PartyMember)->pick.variant][1];
    g_ScratchPad.cells.halves[6] = g_BMagicCelerityGlowColors[SELF(PartyMember)->pick.variant][2];
    for (i = 0; i < 8; i++) {
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY3(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value,
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 9), g_ScratchPad.cells.halves[0]));
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
    }
}

/* D_801F0BA4 */
u8 g_BMagicCelerityOuterColors[BMAGIC_CELERITY_OUTER_COLOR_SET_COUNT][BMAGIC_CELERITY_OUTER_COLOR_STOP_COUNT]
                              [BMAGIC_RGB_CHANNELS] = {
                                  {{96, 192, 96},  {80, 160, 80},  {96, 192, 96},  {80, 160, 80} },
                                  {{96, 96, 192},  {80, 80, 160},  {96, 96, 192},  {80, 80, 160} },
                                  {{192, 64, 64},  {160, 48, 48},  {192, 64, 64},  {160, 48, 48} },
                                  {{192, 192, 96}, {160, 160, 80}, {192, 192, 96}, {160, 160, 80}}
};

/* D_801F0BD4 */
u8 g_BMagicCelerityInnerColors[BMAGIC_CELERITY_INNER_COLOR_SET_COUNT][BMAGIC_CELERITY_INNER_COLOR_STOP_COUNT]
                              [BMAGIC_RGB_CHANNELS] = {
                                  {{80, 160, 80},  {64, 128, 64},  {80, 160, 80},  {64, 128, 64} },
                                  {{80, 80, 160},  {64, 64, 128},  {80, 80, 160},  {64, 64, 128} },
                                  {{160, 48, 48},  {128, 32, 32},  {160, 48, 48},  {128, 32, 32} },
                                  {{160, 160, 80}, {128, 128, 64}, {160, 160, 80}, {128, 128, 64}}
};

/* D_801F0C04 */
u8 g_BMagicCelerityGlowColors[BMAGIC_CELERITY_GLOW_COLOR_COUNT][BMAGIC_RGB_CHANNELS] = {
    {48, 96, 48},
    {48, 48, 96},
    {96, 48, 48},
    {96, 96, 48}
};

/* D_801F0C10 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_CelerityAuraUpdate, BMagic_CeleritySpikeUpdate};
/* D_801F0C18 */
static PORT(const) Callback s_BMagicCelerityAuraStepHandlers[BMAGIC_CELERITY_AURA_STEP_COUNT] = {
    Effect_CountUpAndStep,      Effect_StepWhileTickUnderThree, Effect_TickOnTimerZero,
    Effect_CountDownAndStep,    Effect_LaunchFromRing,          BMagic_CeleritySpikeDrop,
    BMagic_CeleritySpikeBounce, BMagic_BuffSpikeSpin,           BMagic_BuffSpikeOrbit};
