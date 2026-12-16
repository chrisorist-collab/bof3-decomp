/* area033: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area033_13.h"

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

/* func_801F2C38 */
MATCH void Area_ClearBridgeCellCodes(void) {
    Area_CellSetRect2x2Row(58, 28, 29, 0, 0);
    Area_CellSetRect2x2Row(58, 31, 32, 0, 0);
}

/* func_801F2CD0 */
MATCH void Area_ClearCellCodes(void) {
    Area_CellSetCode(17, 21, 0);
    Area_CellSetCode(17, 22, 0);
    Area_CellSetCode(18, 22, 0);
}

/* func_801F2D18 */
MATCH void Area_WorldMapShowMessage(void){
    WORLD_MAP_SHOW_MESSAGE(g_AreaYraalBeforeNueWorldMapMessages, WORLD_MAP_MESSAGE_ROWS)}
#include "overlays/area/shared/Area_StepWorldMapCell.inc.c"

/* func_801F2E20 */
MATCH void Area_StepWorldMapCell(void) {
    AREA_STEP_WORLDMAP_CELL(g_AreaYraalBeforeNueCellStepHandlers);
}
