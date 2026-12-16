#ifndef OVERLAY_BMAGIC_MAGIC114_03_H
#define OVERLAY_BMAGIC_MAGIC114_03_H

/* The bmagic/magic114/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 5

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_FIRE_WHIP_MODE_COUNT 7

#define BMAGIC_FIRE_WHIP_DIR_COUNT  5

/* D_801EEC04 */
extern Callback g_BMagicFireWhipModeHandlers[BMAGIC_FIRE_WHIP_MODE_COUNT];
extern Offset2  g_BMagicFireWhipDirs[BMAGIC_FIRE_WHIP_DIR_COUNT];

/* func_800AF0F8 */
void Battle_CellAddPrims(s32 pos_x, s32 pos_y, s32* values, u8* base, u8 count, u8 size, u8 seed);
/* func_801EF280 */
void BMagic_FireWhipDrawTriangle(s32* values);
/* func_801F0FBC */
void BMagic_FireWhipDrawRays(void);

void BMagic_FireWhipSetModelMatrix(void);

void BMagic_FireWhipStart(void);
void BMagic_FireWhipWaitTimer(void);
void BMagic_FireWhipWaitCount(void);
void BMagic_FireWhipLaunch(void);
void BMagic_FireWhipRaysHold(void);
void BMagic_FireWhipCountdown(void);
void Effect_WaitThenDamage(void);

#endif
