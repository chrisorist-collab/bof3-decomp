#ifndef OVERLAY_BMAGIC_MAGIC096_03_H
#define OVERLAY_BMAGIC_MAGIC096_03_H

/* The bmagic/magic096/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_BLIZZARD_SHARD_GROW_LIMIT_COUNT 16
#define BMAGIC_BLIZZARD_SHARD_OFFSET_COUNT     16

/* The scratch words BMagic_BlizzardTargetCenter sums the screen x, y and height of the living targets into, and their count; the effect view names only halfwords there, so the words go through the scratch math word view. */
#define MAGIC096_SUM_X                         g_ScratchPad.cells.words[0]
#define MAGIC096_SUM_Y                         g_ScratchPad.cells.words[1]
#define MAGIC096_SUM_Z                         g_ScratchPad.cells.words[2]
#define MAGIC096_SUM_COUNT                     g_ScratchPad.cells.words[3]

/* The x and y offset from the battler each spawned effect starts at, one row per effect index (byte 0x04). */
extern Offset2 g_BMagicBlizzardShardOffsets[BMAGIC_BLIZZARD_SHARD_OFFSET_COUNT];
/* D_801F0488 */
extern u8      g_BMagicBlizzardShardGrowLimits[BMAGIC_BLIZZARD_SHARD_GROW_LIMIT_COUNT];

/* One byte per spawned effect. */
enum {
    BLIZZARD_SHARD_COUNT = 16
};

/* D_801F0498 */
extern u8 g_BMagicBlizzardShardDelays[BLIZZARD_SHARD_COUNT];

void Effect_WaitThenEnd(void);
void Effect_CountDownTickerAndStep(void);
void Effect_CountDownTimerStep(void);

void BMagic_BlizzardStart(void);
void BMagic_BlizzardHit(void);
void BMagic_BlizzardShardUpdate(void);

#endif
