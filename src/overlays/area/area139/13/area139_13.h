#ifndef OVERLAY_WORLD03_AREA139_13_H
#define OVERLAY_WORLD03_AREA139_13_H

/* The world03/area139/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"
#include "platform/platform.h"

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

/* The overlay payload: one three-byte colour row per actor row (red at
 * D_801F442C, green at D_801F442D, blue at D_801F442E), and behind it the
 * entry-cell payload Area_FactoryOutsideDoorStart steps by, with the cell bytes at 0x38 and
 * 0x39 and the z and screen-x words at 0x30 and 0x34. */
extern u8       D_801F442C[];
extern u8       D_801F442D[];
extern u8       D_801F442E[];
/* The state handler tables the dispatchers index. */
/* D_801F4430 */
extern Callback g_AreaModeHandlers[];
extern u8       g_AreaFactoryOutsideDoorRows[];
extern u8       g_AreaFactoryOutsideDoorColumns[];
/* D_801F4448 */
extern Callback g_AreaStepHandlers[];
extern u8       g_AreaFactoryOutsideDoorSpawns[];
/* The game mode the trigger records of this payload match. */
/* Trigger records: two match bytes, a mode nibble and a flag bit. */
extern u8       g_AreaFactoryOutsideCellTriggers[];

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
