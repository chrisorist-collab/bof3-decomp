#ifndef OVERLAY_WORLD03_AREA119_13_H
#define OVERLAY_WORLD03_AREA119_13_H

/* The world03/area119/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

FAKE_ALIAS_DECL(u8 D_80144ED0[]);
/* The per-cell byte-code table the map bundle publishes. */
/* The area camera position words the route tests. */
/* D_80146920 declared in sys/actor.h. */
extern u8       D_801F45C4[];
extern Callback D_801F45CC[];
extern Callback D_801F45EC[];
extern Callback D_801F4604[];
extern Callback D_801F460C[];

/* The eight spawn positions the overlay cycles through, in sixteenths of a cell. */
extern Vec2U16  D_801F4614[8];
extern Callback D_801F4634[];

enum {
    AREA_SLUG_SELECTION_BYTES = 24
};

extern u8 D_801F4644[AREA_SLUG_SELECTION_BYTES];

/* The distance from a camera word to the point the overlay watches, given as the
 * point's offset from zero. */
static inline s32 Area_DistanceTo(s32 value, s32 point) {
    s32 delta;

    delta = value + point;
    return ABS(delta);
}

#endif
