#ifndef OVERLAY_BMAGIC_MAGIC105_03_H
#define OVERLAY_BMAGIC_MAGIC105_03_H

/* The bmagic/magic105/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_KYRIE_EFFECT_COUNT      64
#define BMAGIC_KYRIE_ORB_COLOR_COUNT   8

#define BMAGIC_KYRIE_SPRITE_SIZE_COUNT 16

typedef StepHandlers4 BMagicKyrieOrbStepHandlers;

ASSERT_PSX_SIZE(BMagicKyrieOrbStepHandlers, 0x10);

/* D_801EEC04 */
extern BMagicKyrieOrbStepHandlers g_BMagicKyrieModeHandlers;

/* Each orb reads two adjacent edges from the eight-entry table. */
enum {
    KYRIE_ORB_COUNT = 7
};

extern s16          g_BMagicKyrieWaveEdges[KYRIE_ORB_COUNT + 1];
/* The ray colours the work counter picks: red, green and blue per row. */
extern u8           g_BMagicKyrieOrbColors[BMAGIC_KYRIE_ORB_COLOR_COUNT][BMAGIC_RGB_CHANNELS];
/* The step handlers the bank-swap runner dispatches. */
/* D_801F0078 */
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicKyrieEffects[BMAGIC_KYRIE_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicKyrieEffects
#define BMAGIC_EFFECT_COUNT 64

/* The sprite cell sizes the cell record picks with its low nibble: width and height. */
extern Size2U8 g_BMagicKyrieSpriteSizes[BMAGIC_KYRIE_SPRITE_SIZE_COUNT];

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
