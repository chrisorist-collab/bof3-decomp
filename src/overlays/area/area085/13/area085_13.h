#ifndef OVERLAY_WORLD02_AREA085_13_H
#define OVERLAY_WORLD02_AREA085_13_H

/* The world02/area085/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

#define AREA085_GARR_FIGHT_FLASH_MODE_HANDLERS_COUNT 5
#define AREA085_GARR_FIGHT_BLINK_MODE_HANDLERS_COUNT 3
#define AREA085_GARR_FIGHT_ACTOR_SPAWNS_BYTES        36
#define AREA085_GARR_FIGHT_SCRIPT_PICKS_COUNT        5
#define AREA085_GARR_FIGHT_PALETTE_FRAMES_COUNT      3

/* D_801F3D2C */
extern PORT(const) Callback g_AreaGarrFightFlashModeHandlers[AREA085_GARR_FIGHT_FLASH_MODE_HANDLERS_COUNT];
/* D_801F3D40 */
extern PORT(const) Callback g_AreaGarrFightBlinkModeHandlers[AREA085_GARR_FIGHT_BLINK_MODE_HANDLERS_COUNT];
extern u8 g_AreaGarrFightActorSpawns[AREA085_GARR_FIGHT_ACTOR_SPAWNS_BYTES];

/* One row of D_801F3D70: an actor script selector, its script id and start position. */
typedef struct Area085ScriptPick {
    u8 selector;
    u8 script_index;
    u8 position;
} Area085ScriptPick;

ASSERT_SIZE(Area085ScriptPick, 0x3);

extern Area085ScriptPick g_AreaGarrFightScriptPicks[AREA085_GARR_FIGHT_SCRIPT_PICKS_COUNT];
extern u8*               g_AreaGarrFightPaletteFrames[AREA085_GARR_FIGHT_PALETTE_FRAMES_COUNT];

#endif
