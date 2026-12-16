#include "area189_13.h"

/* D_801F62F4 */
PORT(const)
Callback g_AreaDesertMapLeaderStepHandlers[AREA189_LEADER_STEP_COUNT] = {
    Area_DesertMapLeaderStart, Area_DesertMapLeaderProject, Area_DesertMapLeaderControl, Area_DesertMapLeaderMove,
    Area_DesertMapLeaderTurn};
