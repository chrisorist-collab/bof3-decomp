#ifndef OVERLAY_WORLD02_AREA085_13_H
#define OVERLAY_WORLD02_AREA085_13_H

/* The world02/area085/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

/* D_801F3D2C */
extern Callback g_AreaGarrFightFlashModeHandlers[];
/* D_801F3D40 */
extern Callback g_AreaGarrFightBlinkModeHandlers[];
extern u8       g_AreaGarrFightActorSpawns[0x24];

/* One row of D_801F3D70: an actor script selector, its script id and start position. */
typedef struct Area085ScriptPick {
    u8 selector;
    u8 script_index;
    u8 position;
} Area085ScriptPick;

ASSERT_SIZE(Area085ScriptPick, 0x3);

extern Area085ScriptPick g_AreaGarrFightScriptPicks[5];
extern u8*               g_AreaGarrFightPaletteFrames[];

#endif
