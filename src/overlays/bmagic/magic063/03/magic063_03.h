#ifndef OVERLAY_BMAGIC_MAGIC063_03_H
#define OVERLAY_BMAGIC_MAGIC063_03_H

/* The bmagic/magic063/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

typedef struct BMagicSuddenDeathStepHandlers {
    Callback steps[5];
} BMagicSuddenDeathStepHandlers;

ASSERT_PSX_SIZE(BMagicSuddenDeathStepHandlers, 0x14);

/* D_801EEC04 */
extern BMagicSuddenDeathStepHandlers g_BMagicSuddenDeathStepHandlers;
extern Callback                      g_BMagicSuddenDeathBurstStepHandlers[];

/* D_801F0440 */
extern u8           g_BMagicSuddenDeathOrbits[];
extern PartyMember* D_801F0470[];

/* The task that claimed the claim-table row at `offset`. */
static inline PartyMember* BMagic_ClaimTask(u32 offset) {
    return *(PartyMember**)((u8*)D_801F0470 + offset);
}

/* The four sparkle wedges of BMagic_SuddenDeathMoteDraw: the radius and angle of their two outer corners. */
extern s16 g_BMagicSuddenDeathWedgeInner[];
extern s16 g_BMagicSuddenDeathWedgeOuter[];
extern s16 g_BMagicSuddenDeathWedgeStartAngles[];
extern s16 g_BMagicSuddenDeathWedgeEndAngles[];
/* The phase each wedge adds to the effect tick. */
extern u8  g_BMagicSuddenDeathWedgePhases[];
/* func_801EEF74 */
void       BMagic_SuddenDeathTargetRun(void);
/* func_801EF190 */
void       BMagic_SuddenDeathTargetEnd(void);
/* func_801EF994 */
void       Effect_SetOrbitModelMatrix(void);
/* func_801EFA5C */
void       BMagic_SuddenDeathMoteDraw(void);
u32        BMagic_SuddenDeathMoteAlloc(void);
/* func_801F03B0 */
void       BMagic_SuddenDeathOrbitClear(void);

void BMagic_SuddenDeathTargetStart(void);
void BMagic_SuddenDeathTargetWait(void);
void BMagic_SuddenDeathBurstSpawn(void);
void Effect_EndOnZeroTick(void);
void BMagic_SuddenDeathBurstUpdate(void);
void BMagic_SuddenDeathOrbitUpdate(void);

#define BMAGIC_SUDDEN_DEATH_SLOT_MODE_COUNT 2
/* D_801F0404 */
extern Callback g_BMagicSuddenDeathSlotModeHandlers[BMAGIC_SUDDEN_DEATH_SLOT_MODE_COUNT];

#endif
