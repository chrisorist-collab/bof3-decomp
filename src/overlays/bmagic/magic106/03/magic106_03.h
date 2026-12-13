#ifndef OVERLAY_BMAGIC_MAGIC106_03_H
#define OVERLAY_BMAGIC_MAGIC106_03_H

/* The bmagic/magic106/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern void (*D_801EF9C0[])(void);
extern Callback g_BMagicDeathSparkStepHandlers[4];
/* Per blade of the four-blade fan: the two corner radii, the two corner angles and the phase of the height wave. */
extern s16      g_BMagicDeathWedgeInner[];
extern s16      g_BMagicDeathWedgeOuter[];
extern s16      g_BMagicDeathWedgeStartAngles[];
extern s16      g_BMagicDeathWedgeEndAngles[];
extern u8       g_BMagicDeathWedgePhases[];
/* The effect work rows the module runner walks (stride 0x20). */
extern u8       g_BMagicDeathOrbits[];

/* func_801EF52C */
void Effect_SetOrbitModelMatrix(void);
/* func_801EF5F4 */
void BMagic_DeathDrawSpark(void);

u32 BMagic_DeathSparkAlloc(void);

typedef struct DeathSparkOwnerRow {
    PartyMember* owner;
    u8           pad_04[0x1C];
} DeathSparkOwnerRow;

ASSERT_PSX_SIZE(DeathSparkOwnerRow, 0x20);

/* The battler column of the D_801EF9F8 rows, stride 0x20. */
extern DeathSparkOwnerRow D_801EFA14[];

void BMagic_DeathUpdateStep(void);

#endif
