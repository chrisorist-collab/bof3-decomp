#include "sce15ef1_00.h"

/* D_801D3954 */
PORT(const)
Callback g_Scenario15DissolveModes[SCE15EF1_SCENARIO15_DISSOLVE_MODES_COUNT] = {
    Scene_Scenario15DissolveSpawnCopy,   Scene_Scenario15DissolveCapture,  Scene_Scenario15DissolveSampleDots,
    Scene_Scenario15DissolveScatterDots, Scene_Scenario15DissolveStepDots, Scene_ClearActor};
/* D_801D396C */
PORT(const)
Callback g_Scenario15RingModes[SCE15EF1_SCENARIO15_RING_MODES_COUNT] = {
    Scene_Scenario15RingStart, Scene_Scenario15RingGrow, Scene_Scenario15RingRewind, Scene_Scenario15RingShrink};

/* D_801D397C */
PORT(const)
Callback g_Scenario15ReformModes[SCE15EF1_SCENARIO15_REFORM_MODES_COUNT] = {
    Scene_Scenario15DissolveSpawnCopy,   Scene_Scenario15DissolveCapture,  Scene_Scenario15DissolveSampleDots,
    Scene_Scenario15DissolveScatterDots, Scene_Scenario15DissolveStepDots, Scene_Scenario15ReformSpawnCopy,
    Scene_Scenario15ReformCapture,       Scene_Scenario15ReformSampleDots, Scene_Scenario15ReformScatterDots,
    Scene_Scenario15ReformGatherDots,    Scene_Scenario15ReformClear};

/* D_801D39A8 */
AreaSpawnSlot g_Scenario15EffectSlots[EFFECT_SLOT_COUNT] = {0};
