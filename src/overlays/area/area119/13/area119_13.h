#ifndef OVERLAY_WORLD03_AREA119_13_H
#define OVERLAY_WORLD03_AREA119_13_H

/* The world03/area119/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

#define AREA119_HUGE_SLUG_RANDOM_MODES_BYTES         8
#define AREA119_HUGE_SLUG_SHAKE_MODE_HANDLERS_COUNT  8
#define AREA119_HUGE_SLUG_SLIDE_STEP_HANDLERS_COUNT  6
#define AREA119_HUGE_SLUG_RAYS_STEP_HANDLERS_COUNT   2
#define AREA119_HUGE_SLUG_SPAWN_STEP_HANDLERS_COUNT  2
#define AREA119_HUGE_SLUG_SPAWN_COORDS_COUNT         8
#define AREA119_HUGE_SLUG_COLUMN_STEP_HANDLERS_COUNT 4

FAKE_ALIAS_DECL(u8 g_Scenario9Flags[SCENE_FLAG_ROW_BYTES]);
/* The per-cell byte-code table the map bundle publishes. */
/* The area camera position words the route tests. */
/* D_80146920 declared in sys/actor.h. */
extern u8 g_AreaHugeSlugRandomModes[AREA119_HUGE_SLUG_RANDOM_MODES_BYTES];
extern PORT(const) Callback g_AreaHugeSlugShakeModeHandlers[AREA119_HUGE_SLUG_SHAKE_MODE_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaHugeSlugSlideStepHandlers[AREA119_HUGE_SLUG_SLIDE_STEP_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaHugeSlugRaysStepHandlers[AREA119_HUGE_SLUG_RAYS_STEP_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaHugeSlugSpawnStepHandlers[AREA119_HUGE_SLUG_SPAWN_STEP_HANDLERS_COUNT];

/* The eight spawn positions the overlay cycles through, in sixteenths of a cell. */
extern Vec2U16 g_AreaHugeSlugSpawnCoords[AREA119_HUGE_SLUG_SPAWN_COORDS_COUNT];
extern PORT(const) Callback g_AreaHugeSlugColumnStepHandlers[AREA119_HUGE_SLUG_COLUMN_STEP_HANDLERS_COUNT];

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
