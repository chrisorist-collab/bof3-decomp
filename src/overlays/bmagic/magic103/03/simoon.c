#include "magic103_03.h"
#include "overlays/bmagic/shared/dome.h"

#define BMAGIC_SIMOON_DOME_STEP_COUNT 3

static PORT(const) Callback s_BMagicSimoonDomeStepHandlers[BMAGIC_SIMOON_DOME_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* func_801EEC70 */
MATCH void BMagic_SimoonInit(void) {
    u32  slot;
    u32  i;
    u16* dest;
    u16* src;

    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SIMOON) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = BMAGIC_SIMOON_EFFECT_SHADOW;
    SELF(PartyMember)->param.timer     = 1;
    for (i = 0; i < 2; i++) {
        slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SIMOON) & BYTE_MASK;
        g_BattleEffects[slot].target.party = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = BMAGIC_SIMOON_EFFECT_GLOW;
        g_BattleEffects[slot].param.timer  = i;
        g_BattleEffects[slot].arg.count    = i + 1;
        SELF(PartyMember)->param.timer += 1;
    }
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SIMOON) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = BMAGIC_SIMOON_EFFECT_DOME;
    SELF(PartyMember)->param.timer += 1;
    BMAGIC_COPY_OVR_PALETTE_STP(dest, src, i);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_Hit.inc.c"

#include "shared/Effect_StartPlaying.inc.c"

/* func_801EEEC8 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_SimoonDrawDome(void);
static void BMagic_SimoonDrawGlow(void);
static void BMagic_SimoonDrawShadow(void);

/* func_801EEF0C */
MATCH static void BMagic_SimoonDomeUpdate(void) {
    BMAGIC_DISPATCH_AND_DRAW(s_BMagicSimoonDomeStepHandlers, BMagic_SimoonDrawDome);
}

/* func_801EEF94 */
MATCH static void BMagic_SimoonDomePlace(void) {
    PartyMember* src;

    src                                 = g_Battle.selected_actor;
    SELF(PartyMember)->pos.x.fixed      = src->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed      = src->pos.y.fixed;
    COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(src->pos.z);
    SELF(PartyMember)->arg.count        = 0;
    SELF(PartyMember)->timer            = 0;
    SELF(PartyMember)->header.step      = SELF(PartyMember)->header.step + 1;
}

/* func_801EEFF4 */
MATCH static void BMagic_SimoonDomeGrow(void){BMAGIC_STEP_DOME_GROW(0x8)}

/* func_801EF094 */
MATCH static void BMagic_SimoonDomeEnd(void){BMAGIC_STEP_DOME_END(0xC0)}
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* Draws an eight-band textured dome: band 24 down to 17 is a ring of 32 semi-transparent GT4 quads between the radii and heights that rcos and rsin of the band give for the scratch radius word 0, each quad placed in its area cell. */
/* func_801EF1D8 */
MATCH static void BMagic_SimoonDrawDome(void){BMAGIC_DRAW_DOME((band - 16) * 8 + 32 + SELF(PartyMember) -> timer * 4,
                                                               SELF(PartyMember)->timer * 4 + (band - 16) * 8 + 0x28)}

/* func_801EF7CC */
/* Retail writes both radii to params[0], so the inner edge uses whatever params[1] holds. */
/* func_801EF7CC */
MATCH static void BMagic_SimoonDrawRing(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;
    s32      scale;

    scale                        = rcos(ANGLE_180) * 6;
    g_ScratchPad.cells.halves[0] = FIXED_MUL(scale, SELF(PartyMember)->arg.count + 0xE1);
    scale                        = rcos(ANGLE_180) * 6;
    g_ScratchPad.cells.halves[0] = FIXED_MUL(scale, SELF(PartyMember)->arg.count + 0xE0);
    g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]);
    tpage                        = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);

    for (i = 1; i <= 32; i++) {
        prim                      = GFX_BeginPolyG4(1);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vz = 0;
        setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.halves[0]),
                  FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.halves[0]), 0);
        setVector(&g_ScratchPadVectors[2], g_ScratchPadVectors[3].vx, g_ScratchPadVectors[3].vy, 0);
        setVector(&g_ScratchPadVectors[3], FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.halves[1]),
                  FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.halves[1]), 0);
        g_ScratchPad.cells.halves[3] = 0x29 - SELF(PartyMember)->arg.count;
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G4));
    }
}

/* func_801EFB10 */
MATCH static void BMagic_SimoonGlowUpdate(void){
    BMAGIC_DISPATCH_AND_CALL_RUNNING(g_BMagicSimoonGlowStepHandlers, BMagic_SimoonDrawGlow)}

/* func_801EFB88 */
MATCH void BMagic_SimoonGlowPlace(void) {
    PartyMember* work;
    u8           timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        work                     = SELF(PartyMember);
        work->pos.x.fixed        = g_BattleSelectedActor->pos.x.fixed + g_BMagicSimoonGlowOffsets[work->param.timer].x;
        work->pos.y.fixed        = g_BattleSelectedActor->pos.y.fixed + g_BMagicSimoonGlowOffsets[work->param.timer].y;
        work->pos.z.fixed        = g_BattleSelectedActor->pos.z.fixed + g_BMagicSimoonGlowOffsets[work->param.timer].z;
        work->arg.count          = 0;
        SELF(PartyMember)->timer = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFC70 */
MATCH void BMagic_SimoonGlowGrow(void) {
    u8 count;

    Battle_ProjectRange();
    SELF(PartyMember)->timer += 2;
    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 8) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFCF4 */
MATCH void BMagic_SimoonGlowRise(void) {
    PartyMember* work;
    u8           counter;
    s32          drop;

    Battle_ProjectRange();
    work            = SELF(PartyMember);
    counter         = work->arg.count + 1;
    drop            = (FAKE_VOLATILE(u8, work->arg.count) - 8) / 2;
    work->arg.count = counter;
    work->screen_y.value -= drop;
    if ((counter & BYTE_MASK) == 0x1C) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFD74 */
MATCH void BMagic_SimoonGlowEnd(void) {
    u8 counter;

    Battle_ProjectRange();
    SELF(PartyMember)->screen_y.value -= (SELF(PartyMember)->arg.count - 8) / 2;
    if ((SELF(PartyMember)->arg.count & BYTE_MASK) != 0x2C) {
        SELF(PartyMember)->arg.count = SELF(PartyMember)->arg.count + 1;
    }
    counter                  = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = counter;
    if (!(counter & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* Draw the magic103 tinted glow quad, turning with the effect timer (byte 0x09) around the effect screen point. */
/* func_801EFE20 */
MATCH static void BMagic_SimoonDrawGlow(void) {
    POLY_GT4* prim;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_GT4);
    SetPolyGT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    if (SELF(PartyMember)->header.step >= 2) {
        g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 2;
    } else {
        g_ScratchPad.cells.halves[0] = (SELF(PartyMember)->arg.count - 8) / 4 + 0x10;
    }
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->timer * 8;
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->timer * 7;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->timer * 4;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[7] = SELF(PartyMember)->screen_y.value;
    setXY4(prim,
           g_ScratchPad.cells.halves[6] +
               FIXED_MUL(rsin((u8)(SELF(PartyMember)->arg.count + 0x80) << 4), g_ScratchPad.cells.halves[0]),
           g_ScratchPad.cells.halves[7] +
               FIXED_MUL(rcos((u8)(SELF(PartyMember)->arg.count + 0x80) << 4), g_ScratchPad.cells.halves[0]),
           g_ScratchPad.cells.halves[6] +
               FIXED_MUL(rsin((u8)(SELF(PartyMember)->arg.count + 0x40) << 4), g_ScratchPad.cells.halves[0]),
           g_ScratchPad.cells.halves[7] +
               FIXED_MUL(rcos((u8)(SELF(PartyMember)->arg.count + 0x40) << 4), g_ScratchPad.cells.halves[0]),
           g_ScratchPad.cells.halves[6] +
               FIXED_MUL(rsin((u8)(SELF(PartyMember)->arg.count + 0xC0) << 4), g_ScratchPad.cells.halves[0]),
           g_ScratchPad.cells.halves[7] +
               FIXED_MUL(rcos((u8)(SELF(PartyMember)->arg.count + 0xC0) << 4), g_ScratchPad.cells.halves[0]),
           g_ScratchPad.cells.halves[6] +
               FIXED_MUL(rsin(SELF(PartyMember)->arg.count << 4), g_ScratchPad.cells.halves[0]),
           g_ScratchPad.cells.halves[7] +
               FIXED_MUL(rcos(SELF(PartyMember)->arg.count << 4), g_ScratchPad.cells.halves[0]));
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256);
    prim->clut  = GetClut(16, 506);
    setUVWH(prim, 1, 1, 30, 30);
    GFX_SET_RGB_ALL(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(POLY_GT4));
}

/* func_801F02BC */
MATCH static void BMagic_SimoonShadowUpdate(void) {
    BMAGIC_DISPATCH_AND_DRAW(g_BMagicSimoonShadowStepHandlers, BMagic_SimoonDrawShadow);
}

/* func_801F0344 */
MATCH void BMagic_SimoonShadowPlace(void) {
    PartyMember* src;

    src                            = g_Battle.selected_actor;
    SELF(PartyMember)->pos.x.fixed = src->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = src->pos.y.fixed;
    SELF(PartyMember)->pos.z       = src->pos.z;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
}

/* func_801F03A4 */
MATCH void BMagic_SimoonShadowGrow(void){BMAGIC_STEP_SHADOW_GROW(8)}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TimerSteps.inc.c"

/* func_801F04E0 */
MATCH static void BMagic_SimoonDrawShadow(void){BMAGIC_DRAW_SHADOW_DISC(0x160)}

/* D_801F0794 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {
    BMagic_SimoonDomeUpdate,
    BMagic_SimoonGlowUpdate,
    BMagic_SimoonShadowUpdate
};

/* D_801F07A0 */
static PORT(const) Callback s_BMagicSimoonDomeStepHandlers[BMAGIC_SIMOON_DOME_STEP_COUNT] = {
    BMagic_SimoonDomePlace, BMagic_SimoonDomeGrow, BMagic_SimoonDomeEnd};

/* D_801F07AC */
Vec3S32 g_BMagicSimoonGlowOffsets[BMAGIC_SIMOON_GLOW_OFFSET_COUNT] ALIGNED(4) = {
    {0,     49152, 4194304},
    {49152, 0,     4194304}
};

/* D_801F07C4 */
PORT(const)
Callback g_BMagicSimoonGlowStepHandlers[BMAGIC_SIMOON_GLOW_STEP_COUNT] = {BMagic_SimoonGlowPlace, BMagic_SimoonGlowGrow,
                                                                          BMagic_SimoonGlowRise, BMagic_SimoonGlowEnd};

/* D_801F07D4 */
PORT(const)
Callback g_BMagicSimoonShadowStepHandlers[BMAGIC_SIMOON_SHADOW_STEP_COUNT] = {
    BMagic_SimoonShadowPlace, BMagic_SimoonShadowGrow, Effect_HoldShadowStep, Effect_CountDownTimerCapped};
