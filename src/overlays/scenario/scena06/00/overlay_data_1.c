#include "scena06_00.h"

/* D_801FE3BC */
u8 g_PartySlotSelection[SCENA06_PARTY_SLOT_SELECTION_COUNT] ALIGNED(4) = {0x1C, 0x1C, 0x30, 0x1C,
                                                                          0x30, 0x28, 0x14, 0x00};
/* D_801FE3C4 */
ScenarioHandlers g_Scenario06Handlers ALIGNED(4)                       = {
    Scene_RunFrame, Scene_DispatchActor, Scene_CheckRhapalaStep, Scene_CheckNever, Scene_CheckRhapalaCell,
};
/* D_801FE3D8 */
Callback g_SceneRhapalaModes[SCENA06_RHAPALA_MODES_COUNT] ALIGNED(4) = {
    (Callback)Scene_InitRhapalaChapter, (Callback)Scene_ModeEnterArea, (Callback)Scene_ModeRun};
