#ifndef OVERLAY_WORLD00_AREA032_13_H
#define OVERLAY_WORLD00_AREA032_13_H

/* The area032 world overlay's local declarations: the sprite and scratch views,
 * its handler table and prototypes. Only this image includes the file. */
#include "overlays/area/worlds/world00.h"

enum {
    AREA032_SCRIPT0_BYTES        = 4,
    AREA032_SCRIPT14_0_BYTES     = 4,
    AREA032_SCRIPT14_1_BYTES     = 4,
    AREA032_SCRIPT14_2_BYTES     = 4,
    AREA032_SCRIPT8_BYTES        = 4,
    AREA032_SCRIPT14_3_BYTES     = 8,
    AREA032_SCRIPT9_BYTES        = 8,
    AREA032_CAMERA_SCRIPT1_BYTES = 12,
    AREA032_SCRIPT2_BYTES        = 12,
    AREA032_SCRIPT5_BYTES        = 12,
    AREA032_SCRIPT3_BYTES        = 20,
    AREA032_SCRIPT1_BYTES        = 28,
    AREA032_CAMERA_SCRIPT0_BYTES = 36,
    AREA032_SCRIPT4_BYTES        = 36,
    AREA032_SCRIPT6_BYTES        = 36,
    AREA032_SCRIPT14_8_BYTES     = 64,
    AREA032_SCRIPT14_6_BYTES     = 72,
    AREA032_SCRIPT14_5_BYTES     = 84,
    AREA032_SCRIPT7_BYTES        = 88,
    AREA032_SCRIPT14_7_BYTES     = 116,
    AREA032_SCRIPT14_4_BYTES     = 216,
};

/* D_801468E4 declared in sys/actor.h. */
enum {
    AREA032_DEF_ROW_COUNT           = 1,
    AREA032_CAMERA_SCRIPT_COUNT     = 2,
    AREA032_GHOST_FADE_STEP_COUNT   = 2,
    AREA032_SUB_STEP_COUNT          = 2,
    AREA032_MODE_HANDLER_COUNT      = 3,
    AREA032_MARKER_MODE_COUNT       = 5,
    AREA032_ACTOR_MODE_COUNT        = 8,
    AREA032_SCRIPT14_COUNT          = 9,
    AREA032_SCRIPT_COUNT            = 10,
    AREA032_FADE_SPAWN_RECORD_BYTES = 20,
    AREA032_EXITS_BYTES             = 108,
    AREA032_SETUP_STREAM_BYTES      = 152,
    AREA032_DEF_QUAD_BYTES          = 1080,
};

/* D_801F3F80 */
extern const Callback g_AreaModeHandlers[AREA032_MODE_HANDLER_COUNT];

/* func_801F2EE4 */

extern const u8         g_AreaDaunaMineFadeSpawnRecord[AREA032_FADE_SPAWN_RECORD_BYTES];
extern const u8         g_AreaDaunaMineExits[AREA032_EXITS_BYTES];
extern const u8         g_AreaDaunaMineSetupStream[AREA032_SETUP_STREAM_BYTES];
extern const u8* const  g_AreaDaunaMineScripts[AREA032_SCRIPT_COUNT];
extern const u8* const  g_AreaDaunaMineScripts14[AREA032_SCRIPT14_COUNT];
extern const u8* const  g_AreaDaunaMineCameraScripts[AREA032_CAMERA_SCRIPT_COUNT];
extern const u8         g_AreaDaunaMineDefQuads[AREA032_DEF_QUAD_BYTES];
extern const AreaDefRow g_AreaDefRows[AREA032_DEF_ROW_COUNT];

void Area_SpawnEffect50Layer120(void);
void Area_SpawnEffect4E(void);

#endif
