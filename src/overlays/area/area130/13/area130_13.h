#ifndef OVERLAY_WORLD03_AREA130_13_H
#define OVERLAY_WORLD03_AREA130_13_H

/* The world03/area130/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"
#include "platform/platform.h"

#define AREA_SPIN_RADIUS     32
#define AREA_SPIN_PITCH      RANDOM_MASK(0x3FF)
#define AREA_SPIN_SCALE_MASK 0x7
#define AREA_SPIN_SCALE_BASE 8
#define AREA_SPIN_FADE       0

FAKE_ALIAS_DECL(u8 D_80144F5B);
FAKE_ALIAS_DECL(u8 D_80144F5C);
FAKE_ALIAS_DECL(u8 D_80146110);
extern Callback D_801F3ED8[];
extern Callback D_801F3EE4[];
extern u8       D_801F3EF4[];
extern u16      D_801F5058[];

/* func_801F2C60 */
void Area_SpinStart(void);
void Area_UpdateSpin(void);
void Area_ClearActor(void);

#endif
