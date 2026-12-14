#ifndef OVERLAY_BMAGIC_MAGIC060_00_H
#define OVERLAY_BMAGIC_MAGIC060_00_H

/* The bmagic/magic060/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

typedef struct BMagicIdentifyStepHandlers {
    Callback steps[5];
} BMagicIdentifyStepHandlers;

ASSERT_PSX_SIZE(BMagicIdentifyStepHandlers, 0x14);

/* D_801EEC04 */
extern BMagicIdentifyStepHandlers g_BMagicIdentifyStepHandlers;

/* D_801F0B8C is the twelve-glyph bar four bytes into D_801F0B88, the one-glyph bar. */
extern u8 g_BMagicIdentifyWeakText[];
extern u8 g_BMagicIdentifyExpText[];
extern u8 g_BMagicIdentifyZennyText[];
extern u8 g_BMagicIdentifyItemText[];
extern u8 g_BMagicIdentifyPointText[];
extern u8 g_BMagicIdentifyMaskGlyph[];
extern u8 g_BMagicIdentifyMaskBar[];

/* D_801F0B98: the texture origin (u, v) of the 12x12 glyph of each of the six resistance elements. */
extern Vec2U16 g_BMagicIdentifyResistanceCells[6];

/* Advance the effect mode when the effect battler's parameter is `param_value`. */
#define MAGIC060_ADVANCE_AT_EFFECT_PARAM(param_value) \
    work = (PartyMember*)g_BattleEffectBattler;       \
    if (work->param.timer == (param_value)) {         \
        SELF(PartyMember)->header.step++;             \
    }

void BMagic_IdentifyStart(void);
void BMagic_IdentifyWaitOpen(void);
void BMagic_IdentifyShowTimed(void);
void BMagic_IdentifyShowUntilInput(void);
void BMagic_IdentifyEnd(void);
void BMagic_IdentifyFadeStart(void);
void BMagic_IdentifyFadeUp(void);
void BMagic_IdentifyFadeDown(void);

#define BMAGIC_IDENTIFY_FADE_STEP_COUNT 3
/* D_801F0BDC */
extern Callback g_BMagicIdentifyFadeStepHandlers[BMAGIC_IDENTIFY_FADE_STEP_COUNT];

#endif
