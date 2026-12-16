#include "bate_00.h"

/* D_801D8720 */
Callback g_MenuBateStep2Sub2StepHandlers[MENU_BATE_STEP2_SUB2_COUNT] ALIGNED(4) = {Menu_BateFadeOutCountdown,
                                                                                   Menu_BateFadeOutEnd};
/* D_801D8728 */
u8  g_BatePreviewLabelPower[BATE_PREVIEW_STAT_LABEL_LONG] ALIGNED(4) = {0x12, 0x27, 0x12, 0x30, 0x00, 0x00, 0x00, 0x00};
/* D_801D8730 */
u8  g_BatePreviewLabelDefense[BATE_PREVIEW_STAT_LABEL_LONG] ALIGNED(4)       = {0x12, 0x6F, 0x12, 0xB3,
                                                                                0x00, 0x00, 0x00, 0x00};
/* D_801D8738 */
u8  g_BatePreviewLabelIntelligence[BATE_PREVIEW_STAT_LABEL_SHORT] ALIGNED(4) = {0x12, 0x20, 0x65, 0x00};
/* D_801D873C */
u8  g_BatePreviewLabelAgility[BATE_PREVIEW_STAT_LABEL_LONG] ALIGNED(4)       = {0x12, 0x81, 0x12, 0x47,
                                                                                0x65, 0x00, 0x00, 0x00};
/* D_801D8744 */
u8* g_BatePreviewStatLabels[EQUIP_PREVIEW_STAT_COUNT] = {(u8*)g_BatePreviewLabelPower, (u8*)g_BatePreviewLabelDefense,
                                                         (u8*)g_BatePreviewLabelIntelligence,
                                                         (u8*)g_BatePreviewLabelAgility};
/* D_801D8754 */
u8  g_BateEquipSlotIcons[BATE_EQUIP_SLOT_COUNT] ALIGNED(4)      = {0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x0C, 0x00, 0x00};
/* D_801D875C */
u8  g_BateEquipSlotCategories[BATE_EQUIP_SLOT_COUNT] ALIGNED(4) = {0x01, 0x02, 0x02, 0x02, 0x03, 0x03, 0x39, 0x66};
