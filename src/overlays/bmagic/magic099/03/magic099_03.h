#ifndef OVERLAY_BMAGIC_MAGIC099_03_H
#define OVERLAY_BMAGIC_MAGIC099_03_H

/* The bmagic/magic099/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 3

#include "overlays/bmagic/bmagic.h"

/* The bolt's first segment length, and the flicker of the later ones: base plus or minus a random part. */
#define BOLT_RADIUS       0x40
#define BOLT_FLICKER_MASK 0x3F
#define BOLT_FLICKER_BASE 0x80
#define BOLT_FLICKER_CELL g_ScratchPad.cells.words[0]

/* The bolt point g_ScratchPadVectors, also read as halfwords, and the scratch words of the bolt. */
/* D_801EEC04 */
extern BMagicEffectStepHandlers g_BMagicOverlayModeHandlers;

/* Advance the effect timer: one step of the counter, reloading the work cell on every store. */
static inline void BMagic_EffectTimerStep(void) {
    PartyMember* work;

    /* A store through the pointer may alias the cell, so each step reloads it. */
    SELF(PartyMember)->param.timer++;
    work = SELF(PartyMember);
    if (work->timer < 16) {
        work->timer += 2;
    } else {
        work->arg.count = 60;
        work            = SELF(PartyMember);
        work->header.step++;
    }
}

static inline void BMagic_OrbitProjectionStep(s32 depth) {
    PartyMember* member;
    s32          counter;
    s32          angle;
    /* FAKE: retail keeps the angle cell in $s0 across both scratchpad stores; without the pin GCC rematerialises its address and the function measured 0x8 short. */
    FAKE_REG(s32*, angle_cell, "s0");
    s32 velocity;

    SELF(PartyMember)->param.timer++;

    member                      = SELF(PartyMember);
    counter                     = member->vars[0] + 1;
    member->vars[0]             = counter;
    angle                       = (counter & 0x7F) << 5;
    angle_cell                  = &g_ScratchPad.cells.words[1];
    *angle_cell                 = angle;
    g_ScratchPad.cells.words[0] = depth;

    velocity            = rcos(angle) * g_ScratchPad.cells.words[0];
    member              = SELF(PartyMember);
    member->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + velocity;

    velocity                       = rsin(*angle_cell) * g_ScratchPad.cells.words[0];
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + velocity;

    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->header.step++;
    }
}

void BMagic_MyollnirStart(void);
void BMagic_MyollnirFadeOut(void);
void BMagic_MyollnirWaitChildren(void);
void Effect_BrightenPalette(void);
void BMagic_MyollnirEnd(void);

#endif
