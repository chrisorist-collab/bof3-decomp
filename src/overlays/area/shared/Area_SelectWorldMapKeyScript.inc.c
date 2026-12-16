#include "overlays/area/shared/WorldMap_SelectKeyScript.inc.c"

/* func_801F30EC */
MATCH void Area_SelectWorldMapKeyScript(void) {
    Actor* scratch;
    s32    i;
    u32    key;
    u8     state;
    u8     next_step;
    s32    full_scale;

    WORLD_MAP_SELECT_KEY_SCRIPT(AREA_WORLD_MAP_KEYS);
}
