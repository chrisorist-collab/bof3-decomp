#include "engine/game/00/game_00.h"

/* D_80195F0C */
char g_AreaActionFindFormat[AREA_ACTION_FIND_FORMAT_SIZE] = "%d";

/* D_80195F10 */
AreaActionStepHandlers g_AreaActionAltStepHandlers = {
    AreaAction_RollAltStep, AreaAction_ShowSmallZenny, AreaAction_ShowLargeZenny,
    AreaAction_End,         AreaAction_WaitMessage,
};
