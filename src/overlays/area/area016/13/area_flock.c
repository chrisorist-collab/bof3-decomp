/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area016_13.h"
#include "overlays/area/shared/world_cloud.h"

/* Holds the text stream's offset in the 0x80010000 block. */

/* func_801F40C4 */
MATCH void Area_DrawHUDValue(s16 x, s16 y) {
    if ((g_AreaDrawFlags & (AREA_DRAW_SORTED_RECORDS | AREA_DRAW_NEGATIVE_DEPTH | AREA_DRAW_APPEND_ACTOR_PRIMITIVES |
                            AREA_DRAW_APPEND_AREA_PRIMITIVES)) == 0) {
        return;
    }
    Area_DrawHUDSprite(x, y, 4);
    Area_DrawHUDSprite((s16)(x + 0x80), y, 5);
    UI_TextDraw(x + 4, y + 4, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, (u8*)AREA_MESSAGE_TABLE + g_TextArenaOffset4);
}

/* func_801F4178 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F45CC */
#include "overlays/area/shared/Area_UpdateMode2.inc.c"

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */

#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F4610 */
MATCH void Area_InitMapMarker(void){AREA_START_MAP_POINT_ACTOR(g_AreaMapPoints)}
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateCloudsBody.inc.c"

/* func_801F4768 */
MATCH static void Area_UpdateMapCloud(void) {
    AREA_WORLDMAP_UPDATE_CLOUDS_BODY(g_WorldMapCloudTexture.u_origin, g_WorldMapCloudTexture.v_origin,
                                     g_WorldMapCloudTexture.cell_size)
}
