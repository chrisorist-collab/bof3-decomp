#ifndef OVERLAY_BMAGIC_MAGIC083_03_H
#define OVERLAY_BMAGIC_MAGIC083_03_H

/* The bmagic/magic083/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_SHIELD_DISC_TINT_COUNT            4
#define BMAGIC_SHIELD_GEM_LOWER_SHADE_SET_COUNT  4
#define BMAGIC_SHIELD_GEM_LOWER_SHADE_STOP_COUNT 4
#define BMAGIC_SHIELD_GEM_UPPER_SHADE_SET_COUNT  4
#define BMAGIC_SHIELD_GEM_UPPER_SHADE_STOP_COUNT 4
#define BMAGIC_SHIELD_GEM_COUNT                  24
#define BMAGIC_SHIELD_RING_TINT_COUNT            4

/* D_801F0EF0 */
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
/* D_801F0F1C */
extern BattleEffect g_BMagicShieldGems[BMAGIC_SHIELD_GEM_COUNT];
#define BMAGIC_EFFECT_SLOTS         g_BMagicShieldGems
#define BMAGIC_EFFECT_COUNT         24
#define BMAGIC_EFFECT_START_HANDLER Effect_StartOnZeroTick
#define BMAGIC_EFFECT_SLOT_STEP     BMagic_ShieldGemDispatch
/* func_801EF844 */
void BMagic_ShieldDrawDisc(void);
/* func_801EFB24 */
void BMagic_ShieldDrawRing(void);

/* func_800AF0F8 */
void Battle_CellAddPrims(s32 pos_x, s32 pos_y, s32* values, u8* base, u8 count, u8 size, u8 seed);

/* The BMagic_ShieldDrawGem fan shades: per effect variant (byte 0x04), four RGB rows for the upper fan and four for the lower. */
/* D_801F0E74 */
extern u8 g_BMagicShieldGemUpperShades[BMAGIC_SHIELD_GEM_UPPER_SHADE_SET_COUNT]
                                      [BMAGIC_SHIELD_GEM_UPPER_SHADE_STOP_COUNT][BMAGIC_RGB_CHANNELS];
/* D_801F0EA4 */
extern u8 g_BMagicShieldGemLowerShades[BMAGIC_SHIELD_GEM_LOWER_SHADE_SET_COUNT]
                                      [BMAGIC_SHIELD_GEM_LOWER_SHADE_STOP_COUNT][BMAGIC_RGB_CHANNELS];

/* One RGB row per effect type, scaled by the effect timer. */
/* D_801F0ED4 */
extern RGBU8 g_BMagicShieldDiscTints[BMAGIC_SHIELD_DISC_TINT_COUNT];
/* D_801F0EE0 */
extern RGBU8 g_BMagicShieldRingTints[BMAGIC_SHIELD_RING_TINT_COUNT];

/* func_801EFE54 */
void BMagic_ShieldGemDispatch(void);

void BMagic_ShieldBattlerUpdate(void);
void BMagic_ShieldGemUpdate(void);
void Effect_LaunchFromRing(void);
void BMagic_ShieldGemRise(void);
void BMagic_ShieldGemFall(void);
void BMagic_ShieldGemSpinUp(void);
void BMagic_ShieldGemOrbit(void);

#define BMAGIC_SHIELD_GEM_MODE_COUNT 1
/* D_801F0F04 */
extern Callback g_BMagicShieldGemModeHandlers[BMAGIC_SHIELD_GEM_MODE_COUNT];

#define BMAGIC_SHIELD_GEM_STEP_COUNT 5
/* D_801F0F08 */
extern Callback g_BMagicShieldGemStepHandlers[BMAGIC_SHIELD_GEM_STEP_COUNT];

#endif
