#include "battle_03.h"

/* Overlay head .data, 0x801D0F20..0x801D1014: the panel, preview and
 * result handler tables the overlay dispatches through. */

/* 0x801D0F20 */
/* D_801D0F20 */
StepHandlers3 g_BattleScreenFlashStepHandlers = {
    Battle_StartScreenFlash,
    Battle_RaiseScreenFlash,
    Battle_LowerScreenFlash,
};

/* 0x801D0F2C */
/* D_801D0F2C */
StepHandlers3 g_BattleScreenFadeStepHandlers = {
    Battle_StartScreenFade,
    Battle_RaiseScreenFade,
    Battle_HoldScreenFade,
};

/* 0x801D0F38 */
/* D_801D0F38 */
StepHandlers3 g_BattleScreenEffectModeStepHandlers = {
    Battle_StartScreenEffect,
    Battle_ScreenFlashWaitAnim,
    Battle_ScreenFlashCountdown,
};

/* 0x801D0F44 */
/* D_801D0F44 */
StepHandlers5 g_BattleAilmentActorStepHandlers = {
    Battle_WaitAilment,     Battle_StartAilmentActor, Battle_RestartAilmentActor,
    Battle_RunAilmentActor, Battle_WaitAilmentEffect,
};

/* 0x801D0F58 */
/* D_801D0F58 */
StepHandlers5 g_BattleAilmentModeStepHandlers = {
    Battle_GhostStart, Battle_GhostWait, Battle_GhostLoad, Battle_GhostApply, Battle_GhostGrow,
};

/* 0x801D0F6C */
/* D_801D0F6C */
StepHandlers5 g_BattleFormChangeStepHandlers = {
    Battle_StartFormChange,    Battle_WaitFormChange, Battle_StartCharacterLoad,
    Battle_RebuildFormBattler, Battle_EndFormChange,
};

/* 0x801D0F80 */
/* D_801D0F80 */
ModeHandlers8 g_BattlePanelModeHandlers = {
    Battle_UpdatePartyPanel, Battle_UpdateMenuRowsPanel, Battle_UpdateCommandLabelPanel, Battle_UpdateEventMessagePanel,
    Battle_UpdateEnemyPanel, Battle_UpdateMemberPanel,   Battle_UpdateEventPanel,        Battle_UpdateMessagePanel,
};

/* 0x801D0FA0 */
/* D_801D0FA0 */
StepHandlers3 g_BattlePartyPanelStepHandlers = {
    Battle_SlideInPartyPanel,
    Battle_HoldPartyPanel,
    Battle_DoNothing,
};

/* 0x801D0FAC */
/* D_801D0FAC */
StepHandlers3 g_BattleMenuRowsPanelStepHandlers = {
    Battle_DrawMenuPanels,
    Battle_AnimatePanels,
    Battle_DoNothing,
};

/* 0x801D0FB8 */
/* D_801D0FB8 */
StepHandlers3 g_BattleCommandLabelStepHandlers = {
    Battle_DoNothing,
    Battle_DrawCommandLabelPanel,
    Battle_DoNothing,
};

/* 0x801D0FC4 */
/* D_801D0FC4 */
StepHandlers3 g_BattleEventMessageStepHandlers = {
    Battle_EventMessageIdle,
    Battle_DrawEventPanelMessage,
    Battle_DoNothing,
};

/* 0x801D0FD0 */
/* D_801D0FD0 */
PORT(const)
Callback g_BattleEnemyPanelStepHandlers[BATTLE_ENEMY_PANEL_STEP_COUNT] = {
    Battle_StartEnemyPanel,
    Battle_ShowEnemyPanel,
    Battle_PlaceEnemyPanel,
    Battle_DoNothing,
};

/* 0x801D0FE0 */
/* D_801D0FE0 */
StepHandlers3 g_BattleMemberPanelStepHandlers = {
    Battle_SetPanelGauges,
    Battle_ShowMemberPanel,
    Battle_MovePanel,
};

/* 0x801D0FEC */
/* D_801D0FEC */
BattlePanelTaskStepHandlers g_BattlePanelTaskForwarders = {
    (BattlePanelTaskCallback)Battle_StepGaugeScale,
    (BattlePanelTaskCallback)Battle_DrainGaugeBar,
    (BattlePanelTaskCallback)Battle_FillGaugeBar,
};

/* 0x801D0FF8 */
/* D_801D0FF8 */
StepHandlers3 g_BattleEventPanelStepHandlers = {
    Battle_SlideInEventPanel,
    Battle_EventPanelHold,
    Battle_SlideOutEventPanel,
};

/* 0x801D1004 */
/* D_801D1004 */
StepHandlers4 g_BattleMessagePanelStepHandlers = {
    Battle_WaitMessage,
    Battle_SlideInMessagePanel,
    Battle_HoldMessagePanel,
    Battle_SlideOutMessagePanel,
};
