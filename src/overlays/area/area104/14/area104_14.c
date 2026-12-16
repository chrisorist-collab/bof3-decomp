/* area104: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area104_14.h"

#define AREA_CELL_CORNERS ((u8*)(AREA_MAP_BUNDLE + 1))

/* The sine wave that ripples through the map's cell heights around the target cell. */
/* func_801F2C14 */
MATCH void Area_RippleWaterCells(void) {
    u8* map_width;
    s32 cell_x;
    s32 cell_y;
    s32 offset_x;
    s32 offset_y;
    s32 delta_0;
    s32 delta_1;
    s32 angle_0;
    s32 angle_1;
    s32 width;

    if (g_AreaSceneMode == 0) {
        return;
    }

    offset_y  = 0;
    map_width = &AREA_MAP_BUNDLE->width;
    angle_1   = 0x180;
    angle_0   = 0;
    cell_x    = COORD_INT(g_AreaCamera.scroll_x) - 20;
    cell_y    = COORD_INT(g_AreaCamera.scroll_y) - 20;
    for (offset_y = 0; offset_y < 35; offset_y++) {
        delta_0 = (rsin(((g_FrameCount << 7) + angle_0) & ANGLE_MASK) >> 10) -
                  (rsin((((g_FrameCount - 1) << 7) + angle_0) & ANGLE_MASK) >> 10);
        delta_1 = (rsin(((g_FrameCount << 7) + angle_1) & ANGLE_MASK) >> 10) -
                  (rsin((((g_FrameCount - 1) << 7) + angle_1) & ANGLE_MASK) >> 10);
        for (offset_x = 0; offset_x < 35; offset_x++) {
            if (cell_y + offset_y < 0 || cell_y + offset_y >= g_AreaMapBundle.height || cell_x + offset_x < 0) {
                continue;
            }
            width = *map_width;
            if (cell_x + offset_x >= (u8)width) {
                continue;
            }
            /* The cell's four corner heights. */
            AREA_CELL_CORNERS[((cell_y + offset_y) * *map_width << 2) + ((cell_x + offset_x) << 2)] += delta_0;
            (AREA_CELL_CORNERS + 1)[((cell_y + offset_y) * *map_width << 2) + ((cell_x + offset_x) << 2)] += delta_0;
            (AREA_CELL_CORNERS + 2)[((cell_y + offset_y) * *map_width << 2) + ((cell_x + offset_x) << 2)] += delta_1;
            (AREA_CELL_CORNERS + 3)[((cell_y + offset_y) * *map_width << 2) + ((cell_x + offset_x) << 2)] += delta_1;
        }
        angle_1 += 0x180;
        angle_0 += 0x180;
    }

    COORD_INT(g_Game.members[0].pos.z) =
        Area_HeightSample(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed);
    g_AreaCameraRefreshCount = 2;
}

/* func_801F2E8C */
MATCH void Area_TidalCavesInit(void) {
    g_SaveData.scene_event.mode = 0x28;
    g_GameFlags |= (GAME_FLAG_MENU_LOCK | GAME_FLAG_SCRIPT_ACTIVE);
    if (!Item_VitalHas(VITAL_ITEM_SEA_CHARTS)) {
        g_SaveData.scene_event.step = 0;
        g_AreaSceneMode++;
    } else {
        Area_BuildMinimap();
        g_SaveData.scene_event.step = 2;
    }
}

/* Shared code, placed here for link order. */
#include "shared/UI_MessageRunArea.inc.c"

/* func_801F2FB0 */
MATCH void Area_UpdateCellMarker(void) {
    s32    x;
    s32    y;
    s32    scaled;
    Actor* work;

    scaled = g_Game.members[0].vars[0] * g_Game.members[0].arg.count;
    x      = FIX_INT(g_Game.members[0].pos.x.fixed + scaled);
    y      = FIX_INT(g_Game.members[0].pos.y.fixed + g_Game.members[0].vars[1] * g_Game.members[0].arg.count);

    work        = SELF(Actor);
    work->vel.x = x;
    work->vel.y = y;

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

    g_AreaTidalCavesScreenModeHandlers[SELF(Actor)->header.mode]();
}
