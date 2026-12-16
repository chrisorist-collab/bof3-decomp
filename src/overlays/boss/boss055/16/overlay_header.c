#include "boss055_16.h"

/* D_800C1800 */
OverlayHeader                            g_EmiOverlayHeader = {0x140};
/* D_800C1804 */
Boss055ScriptIds g_BossLowerLayerScripts ALIGNED(4)         = {
    {0, 1, 1, 1, 0, 1, 1, 1, 1, 1}
};
/* D_800C1810 */
Boss055ScriptIds g_BossUpperLayerScripts ALIGNED(4) = {
    {1, 3, 5, 3, 3, 3, 3, 3, 3, 3}
};
/* D_800C181C */
Boss055ScriptIds g_BossCoreLayerScripts ALIGNED(4) = {
    {0, 2, 4, 2, 2, 2, 2, 2, 2, 2}
};
/* D_800C1828 */
Boss055ScriptIds g_BossCastOverlayScripts ALIGNED(4) = {
    {0, 2, 0, 4, 0, 5, 0, 0, 0, 0}
};
/* D_800C1834 */
Boss055ScriptIds g_BossStrikeOverlayScripts ALIGNED(4) = {
    {0, 0, 5, 0, 0, 0, 0, 0, 0, 0}
};
/* D_800C1840 */
Boss055ScriptIds g_BossReactOverlayScripts ALIGNED(4) = {
    {0, 0, 0, 0, 4, 0, 0, 2, 0, 3}
};
/* D_800C184C */
PORT(const)
Callback g_BossHolocaustStepHandlers[BOSS_SUB_STEP_COUNT] = {Boss_InitHolocaustOverlay, Boss_WaitHolocaustOverlay,
                                                             Boss_EndHolocaustOverlay};
/* D_800C1858 */
Boss055ScriptIds g_BossHolocaustOverlayScripts ALIGNED(4) = {
    {0, 0, 0, 0, 0, 0, 0, 2, 1, 3}
};
