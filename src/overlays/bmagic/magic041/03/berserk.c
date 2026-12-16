/* magic041: one source file; the bytes show no boundary inside this image. */
#include "magic041_03.h"

typedef StepHandlers3 BMagicBerserkRingStepHandlers;

typedef StepHandlers4 BMagicBerserkGlowStepHandlers;

static const BMagicBerserkRingStepHandlers s_BMagicBerserkRingStepHandlers;
static const BMagicBerserkGlowStepHandlers s_BMagicBerserkGlowStepHandlers;

#include "overlays/bmagic/shared/Effect_DispatchMode.inc.c"

/* Places the effect on its battler and spawns its eight numbered parts and one mode-1 part, counting each. */
/* func_801EECB0 */
MATCH void BMagic_BerserkStart(void) {
    PartyMember* battler;
    u8           slot;
    u8           count;

    battler                        = g_BattleEffectBattler;
    SELF(PartyMember)->pos.x.fixed = battler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = battler->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = battler->pos.z.fixed;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0xA;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.mode += 1;

    for (count = 0; count < 8; count++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 61);
        g_BattleEffects[slot].target.party = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].arg.count    = count * 8 + 1;
        SELF(PartyMember)->param.timer++;
    }
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 61);
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 1;
    SELF(PartyMember)->param.timer++;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EEE14 */
MATCH void BMagic_BerserkTint(void) {
    u8            timer;
    PartyMember** selected;

    timer                       = SELF(PartyMember)->arg.vars - 1;
    SELF(PartyMember)->arg.vars = timer;
    if (!(timer & BYTE_MASK)) {
        selected = &g_Battle.selected_actor;
        GFX_PaletteFreeFadeTarget(*selected);
        SELF(PartyMember)->arg.vars = GFX_PaletteAllocFade(*selected, 0, 0, 0, 1);
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEEB4 */
MATCH void BMagic_BerserkBrighten(void) {
    u8 timer;

    g_PaletteFades[SELF(PartyMember)->arg.count].offset.r += 2;
    g_PaletteFades[SELF(PartyMember)->arg.count].offset.g += 1;
    g_PaletteFades[SELF(PartyMember)->arg.count].offset.b += 1;
    timer                    = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer = timer;
    if (timer == 8) {
        SELF(PartyMember)->header.mode++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_NextStepOnWorkLastTick.inc.c"

/* func_801EEFF8 */
MATCH void BMagic_BerserkFade(void) {
    g_PaletteFades[SELF(PartyMember)->arg.count].offset.r -= 2;
    g_PaletteFades[SELF(PartyMember)->arg.count].offset.g -= 1;
    g_PaletteFades[SELF(PartyMember)->arg.count].offset.b -= 1;
    if (--SELF(PartyMember)->timer == 0) {
        GFX_PaletteFreeFadeTarget(g_Battle.selected_actor);
        Battle_FadePoisonedBattler(g_Battle.target_selector);
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EF190 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_BerserkGlowDraw(void);

static void BMagic_BerserkRingDraw(void);

/* func_801EF1D4 */
MATCH static void BMagic_BerserkRingUpdate(void) {
    BMagicBerserkRingStepHandlers handlers;

    handlers = s_BMagicBerserkRingStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (ACTOR_IN_USE(*SELF(PartyMember)) && SELF(PartyMember)->header.step != 0) {
        BMAGIC_DRAW_IN_ACTOR_MATRIX(BMagic_BerserkRingDraw);
    }
}

/* func_801EF27C */
MATCH void BMagic_BerserkRingStart(void) {
    PartyMember* src;
    PartyMember* dest;

    if (--SELF(PartyMember)->arg.count == 0) {
        src                      = g_BattleEffectBattler;
        dest                     = SELF(PartyMember);
        dest->pos.x.fixed        = src->pos.x.fixed;
        dest->pos.y.fixed        = src->pos.y.fixed;
        dest->pos.z              = src->pos.z;
        dest->arg.count          = 0;
        SELF(PartyMember)->timer = 0;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF308 */
MATCH static void BMagic_BerserkRingGrow(void) {
    u8 timer;

    BMAGIC_STEP_TIMER(timer, 4, 32);
}

/* func_801EF358 */
MATCH static void BMagic_BerserkRingFade(void) {
    PartyMember* work;
    PartyMember* active;
    u8           count;

    work = SELF(PartyMember);
    work->arg.count += 4;
    work        = SELF(PartyMember);
    count       = work->timer - 1;
    work->timer = count;
    if (count == 0) {
        active = g_BattleEffectBattler;
        active->param.timer--;
        Effect_Reset();
    }
}

/* func_801EF3D0 */
MATCH static void BMagic_BerserkGlowUpdate(void) {
    BMagicBerserkGlowStepHandlers handlers;

    handlers = s_BMagicBerserkGlowStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (ACTOR_IN_USE(*SELF(PartyMember)) && SELF(PartyMember)->header.step != 0) {
        BMAGIC_DRAW_IN_ACTOR_MATRIX(BMagic_BerserkGlowDraw);
    }
}

/* func_801EF484 */
MATCH static void BMagic_BerserkGlowStart(void) {
    PartyMember* src;

    src                            = (PartyMember*)g_BattleEffectBattler;
    SELF(PartyMember)->pos.x.fixed = src->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = src->pos.y.fixed;
    SELF(PartyMember)->pos.z       = src->pos.z;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpByTwoAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_NextStepOnLastTick.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* Draws the effect's ring of 64 red quads, each joining the inner ring of jittered radius and height to the outer ring of radius 0x80. */
/* func_801EF670 */
MATCH static void BMagic_BerserkRingDraw(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      start;
    s32      x;
    s32      y;
    s32      tpage;

    g_ScratchPad.cells.halves[2] = ((RANDOM_MASK(3) + SELF(PartyMember)->arg.count) & 0xF) * 256;
    start                        = g_ScratchPad.cells.halves[2];
    g_ScratchPad.cells.halves[0] = 0x80;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->arg.count + 160 - FIXED_MUL(rsin(start), 16);
    g_ScratchPad.cells.halves[4] =
        (SELF(PartyMember)->timer << 3) + 32 - FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), 8);
    setVector(&g_ScratchPadVectors[1], FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]),
              FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]), -g_ScratchPad.cells.halves[4]);
    g_ScratchPadVectors[3].vx = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[3].vy = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[2].vz = 0;
    g_ScratchPadVectors[3].vz = 0;
    for (i = 1; i <= 64; i++) {
        g_ScratchPad.cells.halves[2] = ((RANDOM_MASK(3) + i + SELF(PartyMember)->arg.count) & 0xF) * 256;
        if (i == 64) {
            g_ScratchPad.cells.halves[2] = start;
        }
        g_ScratchPad.cells.halves[1] =
            SELF(PartyMember)->arg.count + 160 - FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), 16);
        g_ScratchPad.cells.halves[4] =
            (SELF(PartyMember)->timer << 3) + 32 - FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), 8);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz;
        setVector(&g_ScratchPadVectors[1], FIXED_MUL(rcos(i << 6), g_ScratchPad.cells.halves[1]),
                  FIXED_MUL(rsin(i << 6), g_ScratchPad.cells.halves[1]), -g_ScratchPad.cells.halves[4]);
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[3].vx = FIXED_MUL(rcos(i << 6), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[3].vy = FIXED_MUL(rsin(i << 6), g_ScratchPad.cells.halves[0]);
        x                         = (g_ScratchPadVectors[3].vx << 9) + SELF(PartyMember)->pos.x.fixed;
        y                         = (g_ScratchPadVectors[3].vx << 9) + SELF(PartyMember)->pos.y.fixed;
        tpage                     = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 0xC0, 0x30, 0x30);
        setRGB3(prim, 0xC0, 0x30, 0x30);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_CellAddPrim(x, y, 0, sizeof(POLY_G4));
    }
}

/* func_801EFAB8 */
MATCH static void BMagic_BerserkGlowDraw(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = 0x88;
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count << 3;
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]), 0);
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;

    for (i = 1; i <= 16; i++) {
        prim = GFX_BeginPolyG3(1);
        GFX_STEP_TRIANGLE_FAN(i << 8, g_ScratchPad.cells.halves[0]);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3] / 4, g_ScratchPad.cells.halves[3] / 4);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3] / 4, g_ScratchPad.cells.halves[3] / 4);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* D_801EEC1C */
static const BMagicBerserkRingStepHandlers s_BMagicBerserkRingStepHandlers = {
    {BMagic_BerserkRingStart, BMagic_BerserkRingGrow, BMagic_BerserkRingFade}
};
/* D_801EEC28 */
static const BMagicBerserkGlowStepHandlers s_BMagicBerserkGlowStepHandlers = {
    {BMagic_BerserkGlowStart, Effect_CountUpByTwoAndStep, Effect_NextStepOnLastTick, Effect_TickOnTimerZero}
};

/* D_801EFD8C */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_BerserkRingUpdate, BMagic_BerserkGlowUpdate};
