#include "sce15ef0_00.h"

/* D_801D1F88 */
PORT(const)
Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] ALIGNED(4) = {
    (Callback)Scene_Scenario15FanStart,    (Callback)Scene_Scenario15FanGrow,      (Callback)Scene_Scenario15FanHold,
    (Callback)Scene_Scenario15FanPanelsIn, (Callback)Scene_Scenario15FanPanelsOut, (Callback)Scene_Scenario15FanBeams,
    (Callback)Scene_Scenario15FanShrink,   (Callback)Scene_Scenario15FanFade};
u8 D_801D1FA8[SCE15EF0_GAP_BYTES] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                                0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
