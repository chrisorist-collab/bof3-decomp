#include "area193_13.h"

/* Loader-verified payload id: 52 + area. */
/* D_801F2C00 */
u32 g_AreaModuleId = 245;

/* D_801F2C04 */
DesertRoutes g_DesertRoutes = {
    {
     {29, CAMP_ENTER_DESERT},
     {30, CAMP_RETURN_TO_MAP},
     {0xFFFF, CAMP_STAY},
     }
};
static u8 s_gap_801F2C10[AREA193_HEADER_GAP_BYTES] = {0};
