#include "engine/slus/slus.h"

/* Copies the handler table into the local frame, then runs the entry selected by the shared step byte g_UIMessageWindow.step_id, whose 0x80 base is rebased onto the table's 16 entries. */
/* func_801522F8 */
MATCH void UI_MessageDispatchStep(void) {
    StepHandlers16 table;

    table = g_UIMessageStepHandlers;
    table.steps[g_UIMessageWindow.step_id - 0x80]();
}

const StepHandlers8 g_UIMessageStateStepHandlers = {
    {
     UI_MessageRunScript, UI_MessageTickChoiceTimer,
     UI_MessageUpdateEnd, UI_MessageUpdatePage,
     UI_MessageRunChoice, UI_MessageUpdateScrollChoice,
     UI_MessageResumeScript, UI_MessageUpdateBoxEnd,
     }
};

const StepHandlers8 g_UIMessageChoiceStateStepHandlers = {
    {
     UI_MessageWaitInput, UI_MessageOpenChoice,
     UI_MessageWaitChoiceReady, UI_MessageUpdateChoiceInput,
     UI_MessageToggleChoiceWindow, UI_MessageDispatchAnswerStep,
     UI_MessageRestartRequest, UI_MessageEndAfterChoice,
     }
};

const StepHandlers6 g_UIMessageScrollStateStepHandlers = {
    {
     UI_MessageClosePanel, UI_MessageWaitChoiceOpen,
     UI_MessageScrollChoice, UI_MessageUpdateStepCloseChoice,
     UI_MessageWaitChoiceClosed, UI_MessagePhaseEnd,
     }
};

const ModeHandlers6 g_UIMessageChoiceModeHandlers = {
    {
     UI_MessageChoiceIdle, UI_MessageUpdateChoice,
     UI_MessageChoiceRampUpdate, UI_MessageChoiceRampUpdate,
     UI_MessageChoiceBob, UI_MessageChoiceShiftUpdate,
     }
};

const StepHandlers16 g_UIMessageStepHandlers = {
    {
     UI_MessageAnswerSet0, UI_MessageAnswerSet1,
     UI_MessageAnswerSet2, UI_MessageAnswerSet3,
     UI_MessageAnswerSet4, UI_MessageAnswerSet5,
     UI_MessageAnswerSet6, UI_MessageAnswerSet7,
     UI_MessageAnswerSet8, UI_MessageAnswerSet9,
     UI_MessageAnswerSet10, UI_MessageAnswerSet11,
     UI_MessageAnswerSet12, UI_MessageAnswerSet13,
     UI_MessageAnswerSet14, UI_MessageAnswerSet15,
     }
};

const CallbackHandlers9 g_UIPanels = {
    {
     UI_MessageUpdatePanel, Menu_UpdateShisuTask,
     UI_PanelUpdateMode, Battle_UpdatePanel,
     Battle_UpdateLevelUpPanelMode, Battle_UpdateChoicePanelMode,
     Menu_UpdateStartPanel, Shop_UpdatePanelMode,
     Battle_UpdatePanelMode, }
};

/* D_80149B30 */
const ModeHandlers3 g_UIMessagePanelModeHandlers = {
    {
     UI_MessageUpdateWindow, UI_MessageUpdateChoicePanel,
     UI_MessageUpdatePresetPanel, }
};
/* D_80149B3C */
const StepHandlers5 g_UIMessageWindowStepHandlers = {
    {
     UI_MessageOpenPanel, UI_MessageGrowPanel,
     UI_MessageDrawPanel, UI_MessageShrinkPanel,
     UI_PanelClose, }
};
/* D_80149B50 */
const StepHandlers5 g_UIMessageChoiceStepHandlers = {
    {
     UI_MessageOpenChoicePanel, UI_MessageGrowPanel,
     UI_MessageDrawChoicePanel, UI_MessageShrinkPanel,
     UI_MessageReleasePanel, }
};
/* D_80149B64 */
const StepHandlers5 g_UIMessagePresetStepHandlers = {
    {
     UI_MessageOpenPresetPanel, UI_MessageGrowPanel,
     UI_MessageDrawPresetPanel, UI_MessageShrinkPanel,
     UI_MessageReleasePanel, }
};
