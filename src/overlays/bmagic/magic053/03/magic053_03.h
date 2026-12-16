#ifndef OVERLAY_BMAGIC_MAGIC053_03_H
#define OVERLAY_BMAGIC_MAGIC053_03_H

/* The bmagic/magic053/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_LAVABURST_CHILD_STEP_COUNT 5
#define BMAGIC_LAVABURST_EFFECT_COUNT     32
#define BMAGIC_LAVABURST_SLOT_DELAY_COUNT 8
#define BMAGIC_LAVABURST_SPARK_STEP_COUNT 3

FAKE_ALIAS_DECL(u16 g_ScratchPadHalf5);
extern PORT(const) Callback g_BMagicLavaburstSparkStepHandlers[BMAGIC_LAVABURST_SPARK_STEP_COUNT];
extern u8           g_BMagicLavaburstSlotDelays[BMAGIC_LAVABURST_SLOT_DELAY_COUNT];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicLavaburstEffects[BMAGIC_LAVABURST_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicLavaburstEffects
#define BMAGIC_EFFECT_COUNT 32
/* func_801EFD50 */
void BMagic_LavaburstSlotUpdate(void);
/* func_801F01C0 */
void BMagic_LavaburstRecordDraw(void);

/* D_801F0554 */
extern PORT(const) Callback g_BMagicLavaburstChildStepHandlers[BMAGIC_LAVABURST_CHILD_STEP_COUNT];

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
