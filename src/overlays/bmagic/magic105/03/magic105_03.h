#ifndef OVERLAY_BMAGIC_MAGIC105_03_H
#define OVERLAY_BMAGIC_MAGIC105_03_H

/* The bmagic/magic105/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

typedef struct BMagicKyrieOrbStepHandlers {
    Callback steps[4];
} BMagicKyrieOrbStepHandlers;

ASSERT_PSX_SIZE(BMagicKyrieOrbStepHandlers, 0x10);

/* D_801EEC04 */
extern BMagicKyrieOrbStepHandlers g_BMagicKyrieModeHandlers;

/* Each orb reads two adjacent edges from the eight-entry table. */
enum {
    KYRIE_ORB_COUNT = 7
};

extern s16          g_BMagicKyrieWaveEdges[KYRIE_ORB_COUNT + 1];
/* The ray colours the work counter picks: red, green and blue per row. */
extern u8           D_801F005C[][3];
/* The step handlers the bank-swap runner dispatches. */
/* D_801F0078 */
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801F00A0[];
#define BMAGIC_EFFECT_SLOTS D_801F00A0
#define BMAGIC_EFFECT_COUNT 64

/* The sprite cell sizes the cell record picks with its low nibble: width and height. */
extern u8 g_BMagicKyrieSpriteSizes[][2];

void BMagic_KyrieOrbPlace(void);
void BMagic_KyrieOrbEmit(void);
void BMagic_KyrieOrbHold(void);
void Effect_TickOnZeroTick(void);
void BMagic_KyrieOrbUpdate(void);
void BMagic_KyrieMoteUpdate(void);

#define BMAGIC_KYRIE_SLOT_MODE_COUNT 1
/* D_801F0074 */
extern Callback g_BMagicKyrieSlotModeHandlers[BMAGIC_KYRIE_SLOT_MODE_COUNT];

#endif
