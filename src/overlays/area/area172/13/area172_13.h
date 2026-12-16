#ifndef OVERLAY_WORLD04_AREA172_13_H
#define OVERLAY_WORLD04_AREA172_13_H

/* The world04/area172/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

#define AREA172_TEEPO_FLASH_MODE_HANDLERS_COUNT      5
#define AREA172_TEEPO_RING_MODE_HANDLERS_COUNT       6
#define AREA172_TEEPO_BURST_MODE_HANDLERS_COUNT      4
#define AREA172_TEEPO_FIGHT_FALL_STEP_HANDLERS_COUNT 2
#define AREA172_TEEPO_SLIDE_STEP_HANDLERS_COUNT      2
#define AREA172_TEEPO_SHAKE_OFFSETS_BYTES            16
#define AREA172_TEEPO_PANEL_MODE_HANDLERS_COUNT      3

#define AREA_SPIN_RADIUS                             24
#define AREA_SPIN_PITCH                              (RANDOM_MASK(0x7FF) - 0x400)
#define AREA_SPIN_SCALE_MASK                         0x3
#define AREA_SPIN_SCALE_BASE                         4
#define AREA_SPIN_FADE                               0

/* The scratchpad cell holding this mode's work pointer. */

/* The payload's first words: the per-state handler pointers. */
extern PORT(const) Callback g_AreaTeepoFlashModeHandlers[AREA172_TEEPO_FLASH_MODE_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaTeepoRingModeHandlers[AREA172_TEEPO_RING_MODE_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaTeepoBurstModeHandlers[AREA172_TEEPO_BURST_MODE_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaTeepoFightFallStepHandlers[AREA172_TEEPO_FIGHT_FALL_STEP_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaTeepoSlideStepHandlers[AREA172_TEEPO_SLIDE_STEP_HANDLERS_COUNT];
extern s8 g_AreaTeepoShakeOffsets[AREA172_TEEPO_SHAKE_OFFSETS_BYTES];
extern PORT(const) Callback g_AreaTeepoPanelModeHandlers[AREA172_TEEPO_PANEL_MODE_HANDLERS_COUNT];

/* The overlay's flag word. */

#define AREA_SPAWN_SLOT_LIFE        0x20
#define AREA_SPAWN_SLOT_RADIUS      0x180
#define AREA_SPAWN_SLOT_CORE_SHADE  SELF(Actor)->tint.rgb.r
#define AREA_SPAWN_SLOT_RADIUS_STEP 0xC

#endif
