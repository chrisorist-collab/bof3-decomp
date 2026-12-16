#ifndef OVERLAY_WORLD04_AREA193_13_H
#define OVERLAY_WORLD04_AREA193_13_H

/* The world04/area193/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

enum {
    AREA193_CAMERA_SCRIPTS_COUNT  = 1,
    AREA193_DEF_ROWS_COUNT        = 2,
    AREA193_HEADER_GAP_BYTES      = 4,
    AREA193_SCRIPT0_BYTES         = 4,
    AREA193_SCRIPT14_1_BYTES      = 4,
    AREA193_SCRIPT14_2_BYTES      = 4,
    AREA193_SCRIPT14_9_BYTES      = 4,
    AREA193_SCRIPTS_COUNT         = 5,
    AREA193_ANSWER_MESSAGES_COUNT = 6,
    AREA193_STEPS_COUNT           = 6,
    AREA193_DEF_TARGET1_COUNT     = 7,
    AREA193_SCRIPT14_0_BYTES      = 8,
    AREA193_SCRIPT14_3_BYTES      = 8,
    AREA193_SCRIPT14_4_BYTES      = 8,
    AREA193_SCRIPT14_8_BYTES      = 8,
    AREA193_SCRIPT3_BYTES         = 8,
    AREA193_TILE_RUNS_BYTES       = 8,
    AREA193_CAMERA_SCRIPT0_BYTES  = 12,
    AREA193_EXITS_BYTES           = 12,
    AREA193_SCRIPT14_11_BYTES     = 12,
    AREA193_SCRIPT14_12_BYTES     = 12,
    AREA193_SCRIPT14_14_BYTES     = 16,
    AREA193_SCRIPT14_15_BYTES     = 16,
    AREA193_SCRIPT14_17_BYTES     = 16,
    AREA193_SCRIPT14_18_BYTES     = 16,
    AREA193_SCRIPT2_BYTES         = 16,
    AREA193_SCRIPTS14_COUNT       = 19,
    AREA193_DEF_TARGET0_COUNT     = 20,
    AREA193_SCRIPT14_10_BYTES     = 28,
    AREA193_SCRIPT1_BYTES         = 32,
    AREA193_SCRIPT4_BYTES         = 32,
    AREA193_SCRIPT14_13_BYTES     = 36,
    AREA193_SCRIPT14_16_BYTES     = 48,
    AREA193_SCRIPT14_7_BYTES      = 48,
    AREA193_SCRIPT14_6_BYTES      = 52,
    AREA193_SCRIPT14_5_BYTES      = 64,
    AREA193_SETUP_STREAM_BYTES    = 192,
};

enum {
    DESERT_CAMP_MIN_CELL         = 1,
    DESERT_ROUTE_PAIR_COUNT      = 3,
    DESERT_CAMP_SCRIPT_MSG_COUNT = 4,
    DESERT_WATER_JUG_MSG_COUNT   = 4,
    DESERT_CAMP_ANSWER_ARG_COUNT = 6,
    DESERT_CAMP_MAX_CELL         = 51,
    DESERT_CAMP_EVENT            = 0x39,
    DESERT_CAMP_RETURN_FLAG      = 138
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
    Vec2U16 pair[DESERT_ROUTE_PAIR_COUNT];
} DesertRoutes;

extern DesertRoutes       g_DesertRoutes;
/* The selection record and the request tables it selects from. */
extern u16                g_CampScriptMessages[DESERT_CAMP_SCRIPT_MSG_COUNT];
extern u16                g_WaterJugMessages[DESERT_WATER_JUG_MSG_COUNT];
extern ScriptSelectorSpec g_AreaDesertCampAnswerArgs[DESERT_CAMP_ANSWER_ARG_COUNT];

extern u16 g_AreaAnswerMessages[AREA193_ANSWER_MESSAGES_COUNT];

#endif
