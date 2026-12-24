/* The scene object dispatch and the handlers beside it. */
#include "engine/game/00/game_00.h"

/* func_801A8A98 */
MATCH bool Scene_TestReturnPoint(s32 candidate_x, s32 candidate_y) {
    s32 value;
    u8* buf;

    value = candidate_y;
    if (LOHU(g_GameAreaId) != AREA_ID_ADULT_CAMP) {
        if ((LOBU(g_GameRequestFlags) == 0x40) && (g_GameCellType == 1) &&
            ((Area_CellGetCode((candidate_x >> 0x10), ((value + 0x8000) >> 0x10)) & BYTE_MASK) == 0xA1) &&
            (value > 0x107FFF)) {
            buf = g_SaveData.scene_event_flags;
            if (SYS_TestFlag(buf, 119U) != 0) {
                g_SaveData.return_point.pending = 0;
                SYS_ClearFlag(buf, 119U);
                Game_RequestAreaChange(g_SaveData.return_point.area_id, g_SaveData.return_point.x,
                                       g_SaveData.return_point.y, FACING_DOWN_RIGHT);
                return 1;
            }
        }
    }
    return 0;
}

/* func_801A8B84 */
MATCH s8 Scene_RunReturnPointHook(s32 handler_x, s32 handler_y) {
    s32 type;

    type = LOHU(g_GameAreaId);
    switch (type) {
        case AREA_ID_MOMO_TOWER_FIRST_FLOOR:
            return func_801F3400(handler_x, handler_y);
        case AREA_ID_MOMO_TOWER_TOP:
            return func_801F4C28(handler_x, handler_y);
        case AREA_ID_RELAY_POINT_A_PLATFORM:
            return func_801F4140(handler_x, handler_y);
        case AREA_ID_CAER_XHAN_LIFT_AREA:
            return func_801F4108(handler_x, handler_y);
        case AREA_ID_MYRIA_STATION_WORKERS:
            return func_801F48B4(handler_x, handler_y);
        case AREA_ID_MYRIA_STATION_HEAL:
            return func_801F3A28();
        case AREA_ID_MYRIA_STATION_PLANT_ROOM:
            return func_801F3EBC();
        case AREA_ID_MYRIA_STATION_AFTER_SAMPLES:
            return func_801F4DF8(handler_x, handler_y);
        default:
            return 0;
    }
}
