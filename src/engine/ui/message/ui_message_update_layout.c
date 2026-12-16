#include "engine/slus/slus.h"

/* Rebuilds the two window cells from the packed halfwords g_MenuHeaderPanelX/D_80148336. */
/* func_801503E0 */
MATCH s32 UI_MessageUpdateLayout(void) {
    u16 confirm;

    /* g_MenuHeaderPanelX/D_80148336 stay address symbols: a g_UIPanelTasks[0].pos view changes the code. */
    g_UIMessageWindow.origin.x = (g_UIPanelTasks[0].pos.vx >> 4) + 10;
    g_UIMessageWindow.origin.y = (g_UIPanelTasks[0].pos.vy >> 4) + 6;
    UI_MessageDispatchState();
    UI_MessageDispatchChoiceMode();
    if ((g_UIWindowChannel & FRONTEND_FLAG_SELECTION) == 0) {
        UI_MessageDrawScript();
    }
    confirm = g_UIWindowChannel & FRONTEND_FLAG_CONFIRM;
    return confirm == 0;
}
