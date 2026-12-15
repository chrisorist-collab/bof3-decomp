#include "boss036_16.h"

/* D_800C1800 */
OverlayHeader g_EmiOverlayHeader                    = {0x136};
/* D_800C1804 */
Callback g_BossSubStepHandlers[BOSS_SUB_STEP_COUNT] = {Boss_InitCastOverlay, Boss_StepCastOverlay, Boss_ResetEffect};
