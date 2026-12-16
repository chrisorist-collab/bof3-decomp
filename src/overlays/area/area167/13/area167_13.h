#ifndef OVERLAY_WORLD04_AREA167_13_H
#define OVERLAY_WORLD04_AREA167_13_H

/* The world04/area167/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

#define AREA167_MYRIA_WORKERS_LIFT_SPAWNS_BYTES            32
#define AREA167_MYRIA_WORKERS_LIFT_STEP_HANDLERS_COUNT     5
#define AREA167_MYRIA_WORKERS_CUE_LIFT_STEP_HANDLERS_COUNT 4
#define AREA167_MYRIA_WORKERS_CUE_FLAG_STEP_HANDLERS_COUNT 5
#define AREA167_MYRIA_WORKERS_DOOR_Y_BOUNDS_COUNT          2
#define AREA167_MYRIA_WORKERS_SWITCH_TRIGGERS_BYTES        4

/* The work origin offset, step and threshold this overlay advances. */
#define AREA_ORIGIN_OFFSET                                 0x30
#define ACTOR_SCREEN_X_STEP                                0x10
#define ACTOR_SCREEN_X_THRESHOLD                           0x80

/* The game mode the trigger records of this payload match. */
/* The payload includes per-state handler tables. */
extern u8 g_AreaMyriaWorkersLiftSpawns[AREA167_MYRIA_WORKERS_LIFT_SPAWNS_BYTES];
extern PORT(const) Callback g_AreaMyriaWorkersLiftStepHandlers[AREA167_MYRIA_WORKERS_LIFT_STEP_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaMyriaWorkersCueLiftStepHandlers[AREA167_MYRIA_WORKERS_CUE_LIFT_STEP_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaMyriaWorkersCueFlagStepHandlers[AREA167_MYRIA_WORKERS_CUE_FLAG_STEP_HANDLERS_COUNT];
/* The effect's restart y and bottom y for each side. */
extern RangeU8 g_AreaMyriaWorkersDoorYBounds[AREA167_MYRIA_WORKERS_DOOR_Y_BOUNDS_COUNT];
/* Trigger records at the tail of the payload: two match bytes, a mode nibble and a flag bit. */
extern u8      g_AreaMyriaWorkersSwitchTriggers[AREA167_MYRIA_WORKERS_SWITCH_TRIGGERS_BYTES];

#define AREA167_ENTRY_TABLE(type, offset, index) AREA_PAYLOAD_FIELD(g_AreaMyriaWorkersLiftSpawns, type, offset, index)

/* The per-sprite-row screen scale of the quad's far edge: a signed byte a row. */
enum {
    AREA_ROW_SCALE_BYTES = 4
};

extern u8 g_AreaMyriaWorkersTerrainScales[AREA_ROW_SCALE_BYTES];

/* Clear the message request; when the selection is idle, hand the scene to its script with result 0x60. */
#define AREA167_START_SCRIPT_ON_IDLE()      \
    MESSAGE_REQUEST_CLEAR();                \
    if (MENU_SELECTION_IDLE()) {            \
        Game_SetScriptActive();             \
        g_ScriptVars[3]             = 0x60; \
        g_SaveData.scene_event.mode = 0x20; \
        g_SaveData.scene_event.step = 0xA;  \
    }

void Area_MyriaWorkersLiftStart(void);
void Area_ActorAdvanceWhenPartyNear(void);
void Area_SlideScreenX(void);
void Area_ActorAdvanceWhenPartyAway(void);
void Area_SlideScreenDown16(void);

/* func_801F4140 */
void Area_MyriaWorkersPlaceThreeFloorLift(void);
/* func_801F4494 */
void Area_MyriaWorkersRunSceneEvent(void);
s32  Area_MyriaStationWorkersStartTrigger(s32 x, s32 y);

#endif
