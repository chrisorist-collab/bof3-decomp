#ifndef OVERLAY_WORLD03_AREA139_13_H
#define OVERLAY_WORLD03_AREA139_13_H

/* The world03/area139/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"
#include "platform/platform.h"

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

#define AREA139_RIBBON_COLOR_COUNT 1
#define AREA139_MODE_HANDLER_COUNT 4
#define AREA139_DOOR_ROW_COUNT     4
#define AREA139_DOOR_COLUMN_COUNT  4
#define AREA139_STEP_HANDLER_COUNT 5
#define AREA139_DOOR_SPAWNS_BYTES  12
#define AREA139_CELL_TRIGGER_BYTES 8

/* Ribbon effect RGB colour row indexed by Area_LineEffectDrawRibbon. */
/* D_801F442C */
extern RGBU8    g_AreaFactoryOutsideRibbonColors[AREA139_RIBBON_COLOR_COUNT];
/* The state handler tables the dispatchers index. */
/* D_801F4430 */
extern Callback g_AreaModeHandlers[AREA139_MODE_HANDLER_COUNT];
extern u8       g_AreaFactoryOutsideDoorRows[AREA139_DOOR_ROW_COUNT];
extern u8       g_AreaFactoryOutsideDoorColumns[AREA139_DOOR_COLUMN_COUNT];
/* D_801F4448 */
extern Callback g_AreaStepHandlers[AREA139_STEP_HANDLER_COUNT];
extern u8       g_AreaFactoryOutsideDoorSpawns[AREA139_DOOR_SPAWNS_BYTES];
/* The game mode the trigger records of this payload match. */
/* Trigger records: two match bytes, a mode nibble and a flag bit. */
extern u8       g_AreaFactoryOutsideCellTriggers[AREA139_CELL_TRIGGER_BYTES];

/* The sprite-word fields above the floor quad's cell coordinate. */
#define AREA_FLOOR_QUAD_PART ((0x150) << 16)

void Area_LineEffectStart(void);
void Area_LineEffectAlongZ(void);
void Area_LineEffectAlongX(void);
void Area_LineEffectWatch(void);
/* func_801F3AD0 */
void Area_FactoryOutsideDoorStart(void);
void Area_ActorAdvanceWhenPartyNear(void);
void Area_SlideScreenOffBottom(void);
void Area_ActorAdvanceWhenPartyAway(void);
void Area_SlideScreenUp(void);
void Area_Update(void);

s32 Area_FactoryOutsideCellHook(s32 x, s32 y);

#endif
