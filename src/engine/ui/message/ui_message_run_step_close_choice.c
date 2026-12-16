#include "engine/slus/slus.h"

/* Runs the step handler of g_UIMessageWindow.step_id (the area table below 0x80, else UI_MessageDispatchStep) and starts the choice panel closing. */
/* func_80151710 */
MATCH void UI_MessageUpdateStepCloseChoice(void) {
    u32                   step_id;
    u8                    next_step;
    PORT(const) Callback* handlers;

    step_id = g_UIMessageWindow.step_id;
    if (step_id < 128) {
        handlers = ((AreaLoad*)g_AreaLoads[g_GameArea.area_id])->steps;
        handlers[step_id]();
    } else {
        UI_MessageDispatchStep();
    }
    next_step               = g_UIMessageStep;
    g_UIMessagePhase[0]     = 0;
    g_UIPanelTasks[1].state = 3;
    g_UIMessageStep         = next_step + 1;
}
