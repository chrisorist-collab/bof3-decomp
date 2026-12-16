#include "area109_13.h"
#include "area/map.h"

#define AREA109_EXITS_BYTES        168
#define AREA109_SETUP_STREAM_BYTES 40
#define AREA109_SCRIPTS_COUNT      1

/* D_801F2E90 */
u8 g_AreaSwitchPatternRows[AREA109_SWITCH_PATTERN_ROWS_BYTES] = {14, 15,  16,  0,   0, 0, 128, 0, 0, 0, 128, 255,
                                                                 0,  255, 128, 255, 0, 1, 0,   2, 3, 2, 4,   102};

u8 g_AreaExits[AREA109_EXITS_BYTES] = {
    4,  42, 108, 0, 128, 33, 0,   46, 0, 2, 5, 0, 24, 25, 109, 0, 128, 59, 0,   30, 0, 2, 1, 0,
    59, 31, 109, 0, 128, 24, 0,   26, 0, 2, 5, 0, 74, 31, 109, 0, 128, 53, 0,   3,  0, 2, 5, 0,
    53, 2,  109, 0, 128, 74, 0,   30, 0, 2, 1, 0, 62, 2,  109, 0, 128, 24, 0,   7,  0, 2, 1, 0,
    24, 8,  109, 0, 128, 62, 0,   3,  0, 2, 5, 0, 77, 4,  1,   0, 0,   31, 128, 49, 1, 2, 3, 0,
    66, 26, 109, 0, 128, 72, 0,   96, 0, 2, 1, 0, 72, 97, 109, 0, 128, 66, 0,   27, 0, 2, 5, 0,
    1,  8,  109, 0, 0,   4,  128, 73, 1, 2, 7, 0, 5,  73, 109, 0, 0,   2,  128, 8,  1, 2, 3, 0,
    39, 95, 1,   0, 0,   12, 128, 46, 1, 2, 3, 0, 35, 53, 1,   0, 0,   31, 128, 27, 1, 2, 3, 0};

u8 g_AreaSetupStream[AREA109_SETUP_STREAM_BYTES] = {240, 8,  1,  224, 24, 0,  0, 0, 2, 9,   254, 144, 1, 2,
                                                    0,   0,  56, 0,   56, 74, 5, 3, 0, 0,   144, 1,   2, 0,
                                                    0,   71, 0,  55,  75, 28, 0, 0, 0, 255, 0,   0};

void* g_AreaScripts[AREA109_SCRIPTS_COUNT] = {g_AreaScripts};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       &g_AreaLoad,
                       NULL,
                       g_AreaScripts,
                       NULL,
                       NULL,
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       13,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       NULL};
