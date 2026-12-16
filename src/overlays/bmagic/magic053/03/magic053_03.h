#ifndef OVERLAY_BMAGIC_MAGIC053_03_H
#define OVERLAY_BMAGIC_MAGIC053_03_H

/* The bmagic/magic053/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

FAKE_ALIAS_DECL(u16 D_1F80000A);
extern Callback     g_BMagicLavaburstSparkStepHandlers[];
extern u8           g_BMagicLavaburstSlotDelays[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicLavaburstEffects[];
#define BMAGIC_EFFECT_SLOTS g_BMagicLavaburstEffects
#define BMAGIC_EFFECT_COUNT 32
/* func_801EFD50 */
void BMagic_LavaburstSlotUpdate(void);
/* func_801F01C0 */
void BMagic_LavaburstRecordDraw(void);

/* D_801F0554 */
extern Callback g_BMagicLavaburstChildStepHandlers[];

void Effect_RequestTargetOnTimerZero(void);
void BMagic_LavaburstChildEnd(void);
void BMagic_LavaburstChildLaunch(void);
void BMagic_LavaburstChildQuake(void);
void BMagic_LavaburstChildRise(void);
void BMagic_LavaburstChildSettle(void);
void BMagic_FireSparkPlace(void);
/* func_801EFF24 */
void BMagic_LavaburstSparkExpand(void);
/* func_801F0018 */
void BMagic_LavaburstSparkFade(void);

void BMagic_LavaburstChildUpdate(void);

void BMagic_LavaburstRecordRun(void);

#define BMAGIC_LAVABURST_SLOT_MODE_COUNT 1
/* D_801F0568 */
extern Callback g_BMagicLavaburstSlotModeHandlers[BMAGIC_LAVABURST_SLOT_MODE_COUNT];

#endif
