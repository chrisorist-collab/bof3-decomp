#ifndef OVERLAY_WORLD04_AREA193_13_H
#define OVERLAY_WORLD04_AREA193_13_H

/* The world04/area193/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

enum {
    DESERT_CAMP_MIN_CELL    = 1,
    DESERT_CAMP_MAX_CELL    = 51,
    DESERT_CAMP_EVENT       = 0x39,
    DESERT_CAMP_RETURN_FLAG = 138
};

typedef enum DesertCampStep {
    CAMP_IDLE           = 0,
    CAMP_ASK_LEAVE      = 10,
    CAMP_WAIT_CHOICE    = 11,
    CAMP_ENTER_DESERT   = 12,
    CAMP_RETURN_TO_MAP  = 14,
    CAMP_STAY           = 16,
    CAMP_RETURN_MESSAGE = 20,
    CAMP_REBUILD_PARTY  = 21,
    CAMP_WAIT_AUDIO     = 22
} DesertCampStep;

typedef struct DesertRoutes {
    Vec2U16 pair[3];
} DesertRoutes;

extern DesertRoutes g_DesertRoutes;
/* The selection record and the request tables it selects from. */
extern u16          g_CampScriptMessages[4];
extern u16          g_WaterJugMessages[4];
extern u8           D_801F3A18[12];
extern u8           D_801F3A19[];

#endif
