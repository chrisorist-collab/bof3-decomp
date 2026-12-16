/* area095: one source file; the bytes show no boundary inside this image. */
#include "area095_13.h"

static void Area_FloorTilesDraw(s32 depth, s32 height);

/* area095's code in link order: one translation unit for the whole .text run. */
/* func_801F2C04 */
#include "overlays/area/shared/Area_RunStep.inc.c"

/* func_801F2C48 */
MATCH void Area_FloorTilesStart(void) {
    u8* width;

    if ((SYS_TestFlag(g_SaveData.scene_event_flags, 34) != 0) ||
        ((SYS_TestFlag(g_SaveData.scene_event_flags, 33) != 0) &&
         (g_ScenarioState.scenario_id < SCENARIO_ADULT_DAUNA))) {
        g_AreaSceneMode = 1;
        Actor_Clear();
    } else {
        width                               = &AREA_MAP_BUNDLE->width;
        g_AreaCellCodes[*width * 60 + 0x45] = 0x10;
        g_AreaCellCodes[*width * 60 + 0x46] = 0x10;
        Area_FloorTilesDraw(-0x100, 0x80);
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F2D3C */
MATCH void Area_FloorTilesWait(void) {
    if ((SYS_TestFlag(g_SaveData.scene_event_flags, 34) != 0) ||
        ((SYS_TestFlag(g_SaveData.scene_event_flags, 33) != 0) &&
         (g_ScenarioState.scenario_id < SCENARIO_ADULT_DAUNA))) {
        g_AreaSceneMode          = 1;
        SELF(Actor)->pos.z.fixed = -0x100;
        SELF(Actor)->param.value = 0x80;
        SELF(Actor)->timer       = 10;
        SELF(Actor)->header.step += 1;
        Area_FloorTilesDraw(-0x100, 0x80);
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FloorSweep.inc.c"

/* Area_SweepDepthStep */
/* Area_SweepDepthStep */
/* func_801F2EC0 */
MATCH void Area_SweepDepthStep(void) {
    AREA_DEPTH_SWEEP_STEP(Area_FloorTilesDraw);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FloorTiles.inc.c"

/* func_801F30E8 */
MATCH void Area_RewindCursorForSpawnedActor(void) {
    AREA_REWIND_CURSOR_FOR_SPAWNED_ACTOR_BODY();
}

/* Spawns the area's object on the first free spawned-actor row and sets the
 * event flag for the region it stands in. */
/* func_801F31F8 */
MATCH void Area_MountGlausSpawnBoulder(void) {
    /* kept: area096 Area_MountGlausSpawnBoulder has the same body over the same engine globals; the spawn step is per area. */
    u8 index;

    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        g_SpawnedActors[index].header.flags   = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[index].type           = 0x37;
        g_SpawnedActors[index].pos.x.fixed    = 0x410000;
        g_SpawnedActors[index].pos.y.fixed    = 0x3C8000;
        g_SpawnedActors[index].pos.z.fixed    = TO_COORD(512);
        g_SpawnedActors[index].script_section = 0x58;
        g_SpawnedActors[index].owner_slot     = 0x12;
        g_SpawnedActors[index].layer          = 1;
        g_SpawnedActors[index].area_slot      = 0;
        g_SpawnedActors[index].draw_layer     = 6;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        if (g_GameArea.area_id == AREA_ID_BEFORE_MOUNT_GLAUS_BEFORE_NUE) {
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x20);
        } else if (g_ScenarioState.scenario_id < SCENARIO_ANGEL_TOWER) {
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x21);
        } else {
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x22);
        }
    } else {
        g_CurrentActor->script_cursor -= 2;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StepToGround.inc.c"

/* func_801F336C */
MATCH void Area_StepToGround(void) {
    Actor* work;
    s32    steps;
    s32    x;
    s32    y;
    s16    ground;
    s32    floor_height;

    AREA_STEP_TO_GROUND();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_CellScripts.inc.c"

/* D_801F3684 */
PORT(const)
Callback g_AreaStepHandlers[AREA095_STEP_HANDLER_COUNT] = {Area_FloorTilesStart, Area_FloorTilesWait,
                                                           Area_FloorTilesCountdown, Area_SweepDepthStep};
