/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area033_13.h"

/* func_801F3FF8 */
MATCH void Area_WorldMapDrawHUD(s16 x, s16 y) {
    if ((g_AreaDrawFlags & (AREA_DRAW_SORTED_RECORDS | 0x2 | AREA_DRAW_APPEND_ACTOR_PRIMITIVES |
                            AREA_DRAW_APPEND_AREA_PRIMITIVES)) == 0) {
        return;
    }
    Area_DrawHUDSprite(x, y, 4);
    Area_DrawHUDSprite((s16)(x + 0x80), y, 5);
    UI_TextDraw(x + 4, y + 4, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, (u8*)AREA_MESSAGE_TABLE + D_80010008);
}

/* func_801F40AC */
MATCH static void Area_RunFlockMode(void) {
    SYS_DISPATCH_BYTE(g_AreaFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F4500 */
#include "overlays/area/shared/Area_UpdateMode2.inc.c"

#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F4544 */
MATCH void Area_StartCellActor(void) {
    AREA_START_CELL_ACTOR(D_801F4CC8, (D_801F4CC8 + 1))
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"
