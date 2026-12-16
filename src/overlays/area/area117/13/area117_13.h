#ifndef OVERLAY_WORLD03_AREA117_13_H
#define OVERLAY_WORLD03_AREA117_13_H

/* The world03/area117/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

#define AREA117_GATE_STEP_COUNT   6
#define AREA117_PANEL_STEP_COUNT  5
#define AREA117_PANEL_COUNT       4
#define AREA117_PARTY_SPAWN_BYTES 12
#define AREA117_TRIGGER_BOX_COUNT 1
#define AREA117_ANSWER_COUNT      6
#define AREA117_SWITCH_COUNT      1

/* The event-flag table the step checks. */
FAKE_ALIAS_DECL(u8 D_80144ED0[SCENE_FLAG_ROW_BYTES]);
extern Callback          g_AreaHiddenFactoryEntranceGateStepHandlers[AREA117_GATE_STEP_COUNT];
extern u8                g_AreaHiddenFactoryPanelShowFlags[AREA117_PANEL_COUNT];
extern u8                g_AreaHiddenFactoryPanelStateFlags[AREA117_PANEL_COUNT];
extern Callback          g_AreaHiddenFactoryEntrancePanelStepHandlers[AREA117_PANEL_STEP_COUNT];
/* Cell coordinates of the four Hidden Factory entrance panels. */
extern Cell2             g_AreaHiddenFactoryPanelCells[AREA117_PANEL_COUNT];
extern u8                g_AreaHiddenFactoryPartySpawnType3[AREA117_PARTY_SPAWN_BYTES];
extern u8                g_AreaHiddenFactoryPartySpawnType45[AREA117_PARTY_SPAWN_BYTES];
extern u8                g_AreaHiddenFactoryPartySpawnType2[AREA117_PARTY_SPAWN_BYTES];
extern FlaggedTriggerBox g_AreaHiddenFactoryTriggerBoxes[AREA117_TRIGGER_BOX_COUNT];
/* Message script request IDs indexed by message choice. */
extern u16               g_AreaHiddenFactoryAnswerMessages[AREA117_ANSWER_COUNT];
extern u16               g_AreaHiddenFactoryPanelChoices[AREA117_ANSWER_COUNT];
/* Switch cell, facing, and flag toggled when interacted with. */
extern AreaSwitchTrigger g_AreaHiddenFactorySwitchTriggers[AREA117_SWITCH_COUNT];

/* func_801F4534 */
s32 Area_ToggleTriggerSwitch(s32 x, s32 y);

/* The variant byte the cancel path stores in the game-overlay state. */
#define AREA_RESET_SELECTION 0x1C

#endif
