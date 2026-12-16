/* magic053: code that recurs in other battle magic overlays. */
#include "magic053_03.h"

/* func_801EF7E0 */
#include "overlays/bmagic/shared/BMagic_DrawDiscs.inc.c"

/* func_801EFD50 */
MATCH void BMagic_LavaburstSlotUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicLavaburstSlotModeHandlers, mode, g_Self);
}

/* BMagic_LavaburstRecordRun */
/* BMagic_LavaburstRecordRun */
/* func_801EFD94 */
MATCH void BMagic_LavaburstRecordRun(void) {
    BMAGIC_DISPATCH_AND_DRAW(g_BMagicLavaburstSparkStepHandlers, BMagic_LavaburstRecordDraw);
}

/* D_801F0548 */
u8 g_BMagicLavaburstSlotDelays[BMAGIC_LAVABURST_SLOT_DELAY_COUNT] = {0x10, 0x50, 0x30, 0x00, 0x40, 0x70, 0x20, 0x60};

/* D_801F0550 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_LavaburstChildUpdate};

/* D_801F0554 */
PORT(const)
Callback g_BMagicLavaburstChildStepHandlers[BMAGIC_LAVABURST_CHILD_STEP_COUNT] = {
    BMagic_LavaburstChildLaunch, BMagic_LavaburstChildRise, BMagic_LavaburstChildQuake, BMagic_LavaburstChildSettle,
    BMagic_LavaburstChildEnd};
