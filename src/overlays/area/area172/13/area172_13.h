#ifndef OVERLAY_WORLD04_AREA172_13_H
#define OVERLAY_WORLD04_AREA172_13_H

/* The world04/area172/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

#define AREA_SPIN_RADIUS     24
#define AREA_SPIN_PITCH      (RANDOM_MASK(0x7FF) - 0x400)
#define AREA_SPIN_SCALE_MASK 0x3
#define AREA_SPIN_SCALE_BASE 4
#define AREA_SPIN_FADE       0

/* The scratchpad cell holding this mode's work pointer. */

/* The payload's first words: the per-state handler pointers. */
extern Callback g_AreaTeepoFlashModeHandlers[];
extern Callback g_AreaTeepoRingModeHandlers[];
extern Callback g_AreaTeepoBurstModeHandlers[];
extern Callback g_AreaTeepoFightFallStepHandlers[];
extern Callback g_AreaTeepoSlideStepHandlers[];
extern s8       g_AreaTeepoShakeOffsets[];
extern Callback g_AreaTeepoPanelModeHandlers[];

/* The overlay's flag word. */

#define AREA_SPAWN_SLOT_LIFE        0x20
#define AREA_SPAWN_SLOT_RADIUS      0x180
#define AREA_SPAWN_SLOT_CORE_SHADE  SELF(Actor)->tint.rgb.r
#define AREA_SPAWN_SLOT_RADIUS_STEP 0xC

s32 Area_TeepoStepHook(s32 x, s32 y);

#endif
