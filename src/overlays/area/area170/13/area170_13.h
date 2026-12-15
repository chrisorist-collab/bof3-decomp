#ifndef OVERLAY_WORLD04_AREA170_13_H
#define OVERLAY_WORLD04_AREA170_13_H

/* The world04/area170/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The work origin offset, step and threshold this overlay advances. */
#define AREA_ORIGIN_OFFSET       0x30
#define ACTOR_SCREEN_X_STEP      0x10
#define ACTOR_SCREEN_X_THRESHOLD 0xC0

/* The scratchpad cell holding this mode's work pointer. */

/* The overlay's flag word. */

/* The game-overlay state bytes the request writes. */

/* The shared game work word the flag mask sets. */

/* The party position in 16.16 fixed point. */
/* The payload includes the per-state handler tables. */
extern Callback D_801F57BC[];

/* The per-cell tile bytes and the cell primitives. */
extern u8       D_801F57CC[2][7][9];
extern u8       D_801F584C[7][9];
extern Callback D_801F588C[];
extern u8       D_801F58A0[];
/* The row scale bytes the floor quad multiplies by. */
extern u8       D_801F58B8[];
extern Callback D_801F58BC[];
extern u32      D_801F58C8[];
extern s8       D_801F58D0[3][7][9];
extern u8       D_801F5990[];

extern u8 D_801F64B8[];

void Area_HeShellsDialStart(void);
void Area_HeShellsDialInput(void);
/* func_801F2F48 */
void Area_HeShellsDialApply(void);
void Area_ClearActor(void);
/* func_801F3994 */
void Area_HeShellsSetMap(void);
void Area_HeShellsLiftStart(void);
void Area_ActorAdvanceWhenPartyNear(void);
void Area_SlideScreenX(void);
void Area_ActorAdvanceOutsidePartyCell(void);
void Area_SlideScreenDown16(void);

s32 Area_HeShellsStepHook(s32 x, s32 y);

#endif
