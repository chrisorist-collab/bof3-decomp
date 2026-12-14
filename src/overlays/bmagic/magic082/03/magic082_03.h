#ifndef OVERLAY_BMAGIC_MAGIC082_03_H
#define OVERLAY_BMAGIC_MAGIC082_03_H

/* The bmagic/magic082/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers;

/* func_801EF3A0 */
s32 BMagic_StatBuffSelectAbility(void);

/* func_801F03E0 */
void BMagic_BuffSpikeDraw(void);

/* func_801F0A84 */
void BMagic_BuffSpikeDrawGlow(s32 radius);

/* battle/battle/15: the stat each variant of the stat change effect changes, and the try of that change on a battler. */
/* D_800B6BF0 */
extern u8 g_BattleStatChangeStats[];
/* func_800AED5C */
u8        Battle_TryStatChange(s32 stat_index, u32 battler_index);

/* The colours of the four triangles of the upper and the lower fan, per colour row. */
extern u8 g_BMagicSteroidsOuterColors[][4][3];
extern u8 g_BMagicSteroidsInnerColors[][4][3];

/* The red, green and blue of each colour row, indexed by the effect byte 0x04. */
extern u8 g_BMagicSteroidsRingColors[][3];

/* The ring colours, laid out as D_801F0CFC. */
extern u8 g_BMagicSteroidsGlowColors[][3];

/* battle/battle/15: links count packets of size bytes from base into the map cell at the position, ordered by values[]. */
/* func_800AF0F8 */
void Battle_CellAddPrims(s32 pos_x, s32 pos_y, s32* values, u8* base, u8 count, u8 size, u8 seed);

void BMagic_SteroidsStart(void);
void Effect_ReplacePaletteFade(void);
void Effect_BrightenPalette(void);
void Effect_NextStep(void);
void BMagic_SteroidsFade(void);
void Effect_CountDownAndStep(void);
void Effect_LaunchFromRing(void);
void BMagic_SteroidsSpikeDrop(void);
void BMagic_SteroidsSpikeBounce(void);
void BMagic_BuffSpikeSpin(void);
void BMagic_BuffSpikeOrbit(void);

#define BMAGIC_STEROIDS_SPIKE_STEP_COUNT 6
/* D_801F0D28 */
extern Callback g_BMagicSteroidsSpikeStepHandlers[BMAGIC_STEROIDS_SPIKE_STEP_COUNT];

#endif
