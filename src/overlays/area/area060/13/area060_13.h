#ifndef OVERLAY_WORLD01_AREA060_13_H
#define OVERLAY_WORLD01_AREA060_13_H

/* The world01/area060/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

#define AREA060_BRIDGE_BACKDROP_STEP_HANDLERS_COUNT 2
#define AREA060_BRIDGE_BACKDROP_STOPS_X_COUNT       6
#define AREA060_BRIDGE_BACKDROP_STOPS_Y_BYTES       8

/* D_80142F94: g_AreaCellPacketLists row 15 tail. */
#define AREA_RESERVE_PACKET_ROW                     15

extern PORT(const) Callback g_AreaBridgeBackdropStepHandlers[AREA060_BRIDGE_BACKDROP_STEP_HANDLERS_COUNT];
extern u16 g_AreaBridgeBackdropStopsX[AREA060_BRIDGE_BACKDROP_STOPS_X_COUNT];
extern u8  g_AreaBridgeBackdropStopsY[AREA060_BRIDGE_BACKDROP_STOPS_Y_BYTES];

#endif
