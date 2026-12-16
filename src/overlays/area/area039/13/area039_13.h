#ifndef OVERLAY_WORLD01_AREA039_13_H
#define OVERLAY_WORLD01_AREA039_13_H

/* The world01/area039/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

#define AREA039_WYNDIA_CASTLE_SHAKE_MODE_HANDLERS_COUNT 2
#define AREA039_WYNDIA_CASTLE_SHAKE_OFFSETS_BYTES       16

extern PORT(const) Callback g_AreaWyndiaCastleShakeModeHandlers[AREA039_WYNDIA_CASTLE_SHAKE_MODE_HANDLERS_COUNT];
extern s8 g_AreaWyndiaCastleShakeOffsets[AREA039_WYNDIA_CASTLE_SHAKE_OFFSETS_BYTES];

#endif
