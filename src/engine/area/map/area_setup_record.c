/* The cell code write and the setup record run. */
#include "engine/game/00/game_00.h"

/* func_801A4BC0 */
MATCH void Area_CellSetCode(s32 column, s32 row, s32 code) {
    u8* codes = g_AreaMap.cell_codes + (s16)row * g_AreaMapBundle.width;

    codes[(s16)column] = code;
}
