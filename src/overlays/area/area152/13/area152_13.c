/* area152: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area152_13.h"

#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

/* func_801F2C38 */
MATCH void Area_Init(void) {
    SYS_ClearFlag(g_SaveData.scene_event_flags, 117U);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 118U);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 139U);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 140U);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 141U);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 142U);
}

/* func_801F2CA8 */
MATCH void Area_WorldMapShowMessage(void){
    WORLD_MAP_SHOW_MESSAGE(g_AreaDragnierWorldMapMessages, WORLD_MAP_MESSAGE_ROWS)}

/* func_801F2DB0 */
MATCH void Area_WorldMapUpdateCellType(void) {
    s32 x;
    s32 y;
    s32 scaled;
    u8* scratch;

    scaled = g_Game.members[0].vars[0] * g_Game.members[0].arg.count;
    x      = FIX_INT(g_Game.members[0].pos.x.fixed + scaled);
    y      = FIX_INT(g_Game.members[0].pos.y.fixed + g_Game.members[0].vars[1] * g_Game.members[0].arg.count);

    scratch                 = SELF(u8);
    *(s32*)(scratch + 0x0C) = x;
    *(s32*)(scratch + 0x10) = y;

    /* The step stores re-read the work cell: the compiler must assume a call
     * may have changed it. */
    if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xA1) {
        SELF(Actor)->param.value = 1;
    } else if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xA0) {
        SELF(Actor)->param.value = 2;
    } else if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xAE) {
        SELF(Actor)->param.value = 3;
    } else if (g_Game.walk_flags & AREA_WALK_TRANSITION) {
        SELF(Actor)->param.value = 4;
    } else {
        SELF(Actor)->param.value = 0;
    }

    g_AreaDragnierWorldMapCellTypeStepHandlers[SELF(Actor)->header.mode]();
}
