/* The world map region lookup and steps, the clouds and the map actors. */
#include "engine/game/00/game_00.h"
#include "platform/seams.h"

/* returns the index of the handler row of g_GameAreaId, or WORLD_MAP_REGION_COUNT when no row matches. */
/* func_8019A194 */
MATCH u8 WorldMap_FindRegion(void) {
    s32 count;
    s32 offset;
    u16 current;

    /* FAKE: statement boundary keeps the retail register order and schedule. */
    do {
        count = 0;
    } while (0);
    current = g_GameArea.area_id;
    offset  = 0;
loop:
    if (current != g_WorldMapRegionAreaIds[offset]) {
        count += 1;
        offset += sizeof(WorldMapRegion);
        if (count < WORLD_MAP_REGION_COUNT) {
            goto loop;
        }
    }
    return count;
}

/* func_8019A1D4 */
MATCH WorldMapPoint* WorldMap_GetPoints(void) {
    return g_WorldMapRegions[Seam_WorldMapRegionIndex(WorldMap_FindRegion() & BYTE_MASK, WORLD_MAP_REGION_COUNT)]
        .map_points;
}

/* func_8019A210 */
MATCH void WorldMap_StepWalk(void) {
    g_WorldMapRegions[Seam_WorldMapRegionIndex(WorldMap_FindRegion(), WORLD_MAP_REGION_COUNT)].walk();
}

/* func_8019A258 */
MATCH void WorldMap_StepEntry(void) {
    g_WorldMapRegions[Seam_WorldMapRegionIndex(WorldMap_FindRegion(), WORLD_MAP_REGION_COUNT)].entry();
}

/* func_8019A2A0 */
MATCH void WorldMap_StepFlock(void) {
    g_WorldMapRegions[Seam_WorldMapRegionIndex(WorldMap_FindRegion(), WORLD_MAP_REGION_COUNT)].flock();
}

/* func_8019A2E8 */
MATCH void WorldMap_StepScript(void) {
    g_WorldMapRegions[Seam_WorldMapRegionIndex(WorldMap_FindRegion() & BYTE_MASK, WORLD_MAP_REGION_COUNT)].script();
}

/* func_8019A330 */
MATCH void WorldMap_DispatchTidalCaves(void) {
    AREA_DISPATCH_TIDAL_CAVES(func_801F53D4, func_801F5918);
}

/* func_8019A370 */
MATCH void WorldMap_DrawClouds(void) {
    g_WorldMapRegions[Seam_WorldMapRegionIndex(WorldMap_FindRegion() & BYTE_MASK, WORLD_MAP_REGION_COUNT)].clouds();
}
