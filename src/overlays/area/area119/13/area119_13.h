#ifndef OVERLAY_WORLD03_AREA119_13_H
#define OVERLAY_WORLD03_AREA119_13_H

/* The world03/area119/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

FAKE_ALIAS_DECL(u8 D_80144ED0[]);
/* The per-cell byte-code table the map bundle publishes. */
/* The area camera position words the route tests. */
/* D_80146920 declared in sys/actor.h. */
extern u8       g_AreaHugeSlugRandomModes[];
extern Callback g_AreaHugeSlugShakeModeHandlers[];
extern Callback g_AreaHugeSlugSlideStepHandlers[];
extern Callback g_AreaHugeSlugRaysStepHandlers[];
extern Callback g_AreaHugeSlugSpawnStepHandlers[];

/* The eight spawn positions the overlay cycles through, in sixteenths of a cell. */
extern Vec2U16  g_AreaHugeSlugSpawnCoords[8];
extern Callback g_AreaHugeSlugColumnStepHandlers[];

enum {
    AREA_SLUG_SELECTION_BYTES = 24
};

extern u8 g_AreaHugeSlugPartyActorSelections[AREA_SLUG_SELECTION_BYTES];

/* The distance from a camera word to the point the overlay watches, given as the
 * point's offset from zero. */
static inline s32 Area_DistanceTo(s32 value, s32 point) {
    s32 delta;

    delta = value + point;
    return ABS(delta);
}

#endif
