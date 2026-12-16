#ifndef OVERLAY_BMAGIC_MAGIC120_03_H
#define OVERLAY_BMAGIC_MAGIC120_03_H

/* The bmagic/magic120/03 overlay (Whelp Breath, ability 0x78). Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_STEP_COUNT                     8
#define BMAGIC_WHELP_BREATH_PUFF_AGE_COUNT    8
#define BMAGIC_WHELP_BREATH_PUFF_OFFSET_COUNT 3
#define BMAGIC_WHELP_BREATH_SHADE_PHASE_COUNT 4

/* The effects the task spawns: header.mode picks the routine g_BMagicEffectModeHandlers runs. */
typedef enum BMagicWhelpBreathEffectMode {
    BMAGIC_WHELP_BREATH_EFFECT_STREAM,
    BMAGIC_WHELP_BREATH_EFFECT_ACTOR
} BMagicWhelpBreathEffectMode;

/* The roles of the actors: byte 0x0B of an actor effect picks its script and its steps. */
typedef enum BMagicWhelpBreathActor {
    BMAGIC_WHELP_BREATH_ACTOR_PLAY,
    BMAGIC_WHELP_BREATH_ACTOR_LOOP,
    BMAGIC_WHELP_BREATH_ACTOR_PUFFS,
    BMAGIC_WHELP_BREATH_ACTOR_SHADE
} BMagicWhelpBreathActor;

/* The frames the stream waits before it aims. */
#define BMAGIC_WHELP_BREATH_AIM_DELAY 4
/* Task byte 0x0B once the stream has grown. */
#define BMAGIC_WHELP_BREATH_GROWN     1

/* D_801F0CE4: the offset of each of the three rows of puffs from an enemy, in 16.16. */
extern Vec3S32 g_BMagicWhelpBreathPuffOffsets[BMAGIC_WHELP_BREATH_PUFF_OFFSET_COUNT];

/* D_801F0D08: the phase of the shade wedge for each facing, in 1/64 turn. */
extern u8 g_BMagicWhelpBreathShadePhases[BMAGIC_WHELP_BREATH_SHADE_PHASE_COUNT];
/* D_801F0D0C: the age of each of the six puffs. */
extern u8 g_BMagicWhelpBreathPuffAges[BMAGIC_WHELP_BREATH_PUFF_AGE_COUNT];

/* func_800B0118 */
void Battle_SetDragonBreathOffset(void);

/* D_801F0CC4 */
extern PORT(const) Callback BMagic_StepHandlers[BMAGIC_STEP_COUNT];

void BMagic_WhelpBreathInit(void);
void BMagic_WhelpBreathWaitGrown(void);
void Effect_PlayOnIdleTick(void);
void BMagic_WhelpBreathStreamUpdate(void);
void BMagic_UpdateStep(void);

#endif
