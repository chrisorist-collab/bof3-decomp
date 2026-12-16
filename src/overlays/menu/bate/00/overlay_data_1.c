#include "bate_00.h"

/* D_801D8720 */
Callback g_MenuBateStep2Sub2StepHandlers[2] ALIGNED(4) = {Menu_BateFadeOutCountdown, Menu_BateFadeOutEnd};
/* D_801D8728 */
u8       g_BatePreviewLabelPower[8] ALIGNED(4)         = {0x12, 0x27, 0x12, 0x30, 0x00, 0x00, 0x00, 0x00};
/* D_801D8730 */
u8       g_BatePreviewLabelDefense[8] ALIGNED(4)       = {0x12, 0x6F, 0x12, 0xB3, 0x00, 0x00, 0x00, 0x00};
/* D_801D8738 */
u8       g_BatePreviewLabelIntelligence[4] ALIGNED(4)  = {0x12, 0x20, 0x65, 0x00};
/* D_801D873C */
u8       g_BatePreviewLabelAgility[8] ALIGNED(4)       = {0x12, 0x81, 0x12, 0x47, 0x65, 0x00, 0x00, 0x00};
/* D_801D8744 */
u8*      g_BatePreviewStatLabels[4]         = {(u8*)g_BatePreviewLabelPower, (u8*)g_BatePreviewLabelDefense,
                                               (u8*)g_BatePreviewLabelIntelligence, (u8*)g_BatePreviewLabelAgility};
/* D_801D8754 */
u8       g_BateEquipSlotIcons[8] ALIGNED(4) = {0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x0C, 0x00, 0x00};
/* D_801D875C */
u8       g_BateEquipSlotCategories[8] ALIGNED(4) = {0x01, 0x02, 0x02, 0x02, 0x03, 0x03, 0x39, 0x66};
