#ifndef OVERLAY_BMAGIC_MAGIC062_03_H
#define OVERLAY_BMAGIC_MAGIC062_03_H

/* The bmagic/magic062/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"
#include "overlays/battle/battle/15/battle_15.h"

#define BMAGIC_CELERITY_GLOW_COLOR_COUNT       4
#define BMAGIC_CELERITY_INNER_COLOR_SET_COUNT  4
#define BMAGIC_CELERITY_INNER_COLOR_STOP_COUNT 4
#define BMAGIC_CELERITY_OUTER_COLOR_SET_COUNT  4
#define BMAGIC_CELERITY_OUTER_COLOR_STOP_COUNT 4

/* D_801EEC04 */
extern BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers;

/* func_801F026C */
void      BMagic_BuffSpikeDraw(void);
/* The modifier byte of each action record (0x14-byte stride). */
/* The disc colours by effect type and ring: red, green and blue. */
extern u8 g_BMagicCelerityOuterColors[BMAGIC_CELERITY_OUTER_COLOR_SET_COUNT][BMAGIC_CELERITY_OUTER_COLOR_STOP_COUNT]
                                     [BMAGIC_RGB_CHANNELS];
extern u8 g_BMagicCelerityInnerColors[BMAGIC_CELERITY_INNER_COLOR_SET_COUNT][BMAGIC_CELERITY_INNER_COLOR_STOP_COUNT]
                                     [BMAGIC_RGB_CHANNELS];
/* The ring shade triple of each effect type. */
extern u8 g_BMagicCelerityGlowColors[BMAGIC_CELERITY_GLOW_COLOR_COUNT][BMAGIC_RGB_CHANNELS];
/* func_800AF0F8 */
void      Battle_CellAddPrims(s32 pos_x, s32 pos_y, s32* values, u8* base, u8 count, u8 size, u8 seed);

/* func_801F0910 */
void BMagic_BuffSpikeDrawGlow(s32 shade);

void BMagic_BuffSpikeOrbit(void);
void BMagic_BuffSpikeSpin(void);
void Effect_CountDownAndStep(void);
void Effect_CountUpAndStep(void);
void Effect_LaunchFromRing(void);
void Effect_StepWhileTickUnderThree(void);
void Effect_TickOnTimerZero(void);

void BMagic_CelerityStart(void);
void Effect_ReplacePaletteFade(void);
void Effect_BrightenPalette(void);
void Effect_NextStep(void);
void BMagic_CelerityApply(void);
void BMagic_CelerityEnd(void);

#endif
