#ifndef OVERLAY_WORLD01_AREA069_13_H
#define OVERLAY_WORLD01_AREA069_13_H

/* The world01/area069/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

#define AREA069_EYGNOCK_ROAD_GLIDE_MODE_HANDLERS_COUNT 2
#define AREA069_EYGNOCK_ROAD_GLIDE_STEP_OFFSETS_BYTES  16

extern PORT(const) Callback g_AreaEygnockRoadGlideModeHandlers[AREA069_EYGNOCK_ROAD_GLIDE_MODE_HANDLERS_COUNT];
extern s8 g_AreaEygnockRoadGlideStepOffsets[AREA069_EYGNOCK_ROAD_GLIDE_STEP_OFFSETS_BYTES];

#endif
