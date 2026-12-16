#ifndef OVERLAY_WORLD02_AREA107_13_H
#define OVERLAY_WORLD02_AREA107_13_H

/* The world02/area107/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

#define AREA107_MODE_HANDLERS_COUNT             5
#define AREA107_TIDAL_QUAKE_SHAKE_OFFSETS_BYTES 4

/* D_801F2E44 */
extern PORT(const) Callback g_AreaModeHandlers[AREA107_MODE_HANDLERS_COUNT];
extern u8 g_AreaTidalQuakeShakeOffsets[AREA107_TIDAL_QUAKE_SHAKE_OFFSETS_BYTES];

#endif
