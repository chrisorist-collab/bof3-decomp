#include "area/map.h"
#include "sys/emi.h"

#define AREA137_EXITS_BYTES        164
#define AREA137_EXIT_COUNTS_BYTES  4
#define AREA137_EXIT_LISTS_COUNT   1
#define AREA137_SETUP_STREAM_BYTES 28
#define AREA137_SCRIPTS_COUNT      1

/* D_801F2C00 */
EMIModuleId g_AreaModuleId = AREA_MODULE_ID(137);

/* D_801F2C04 */
u8 g_AreaExits[AREA137_EXITS_BYTES] = {
    43,  45, 188, 0,  0,   32,  128, 21, 1, 2, 3,   0, 11,  45, 137, 0,   0, 31,  128, 28, 1, 2, 7,  0,
    32,  28, 137, 0,  0,   12,  128, 45, 1, 2, 3,   0, 32,  4,  137, 0,   0, 65,  128, 45, 1, 2, 3,  0,
    64,  45, 137, 0,  0,   31,  128, 4,  1, 2, 23,  0, 4,   16, 137, 0,   0, 100, 128, 14, 1, 2, 23, 0,
    101, 14, 137, 0,  0,   5,   128, 16, 1, 2, 3,   0, 78,  11, 137, 0,   0, 123, 128, 4,  1, 2, 3,  0,
    122, 4,  137, 0,  0,   77,  128, 11, 1, 2, 7,   0, 121, 17, 137, 0,   0, 99,  128, 46, 1, 2, 23, 0,
    100, 46, 137, 0,  0,   122, 128, 17, 1, 2, 3,   0, 97,  46, 255, 255, 0, 0,   0,   0,  1, 2, 7,  0,
    126, 0,  0,   45, 128, 33,  12,  63, 7, 0, 134, 0, 0,   45, 128, 41,  0, 0,   7,   0};

/* D_801F2CA8 */
u8 g_AreaExitCounts[AREA137_EXIT_COUNTS_BYTES] = {1, 0, 0, 0};

/* D_801F2CAC */
u8* g_AreaExitLists[AREA137_EXIT_LISTS_COUNT] = {g_AreaExits + 0x90};

/* D_801F2CB0 */
u8 g_AreaSetupStream[AREA137_SETUP_STREAM_BYTES] = {144, 0,  75, 0, 5,  74, 5,  45,  154, 33, 0, 0, 0,   144,
                                                    0,   75, 0,  5, 82, 5,  24, 155, 24,  3,  0, 0, 255, 0};

/* D_801F2CCC */
void* g_AreaScripts[AREA137_SCRIPTS_COUNT] = {g_AreaScripts};

/* D_801F2CD0 */
AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       &g_AreaLoad,
                       NULL,
                       g_AreaScripts,
                       NULL,
                       NULL,
                       NULL,
                       g_AreaExits,
                       (u8*)g_AreaExitLists,
                       g_AreaExitCounts,
                       NULL,
                       11,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       NULL};
