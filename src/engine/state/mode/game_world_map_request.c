#include "engine/game/00/game_00.h"

/* func_801B6674 */
MATCH bool Game_WorldMapRequest(void) {
    s32 cell;
    u8  flags;
    u16 pressed;

    cell  = Area_CellGetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
    flags = g_GameRequestFlags;
    if (!(flags & AREA_LOAD_FLAG_WORLD_MAP)) {
        return 0;
    }
    pressed = g_PadStates[0].pressed;
    if (pressed & g_InputMasks[WORLD_INPUT_ENTER]) {
        if ((cell & BYTE_MASK) != 0xAE) {
            if ((cell & 0xF0) != 0xA0 && !(g_AreaWalkFlags & AREA_WALK_TRANSITION)) {
                return 0;
            }
            if (!(flags & AREA_LOAD_FLAG_NO_ACTOR_SCRIPT)) {
                Actor_RequestRoute(SELF(Actor)->direction);
            }
            Game_SetEntryFromWorldMapPoint();
            g_AreaWalkFlags &= ~AREA_WALK_TRANSITION;
            Game_RequestAreaChange(g_GameEntryAreaId, g_GameEntryPosX, g_GameEntryPosY, g_GameEntryFacing);
            return 1;
        }
        g_SaveData.scene_event.mode = 0x37;
        ACTOR_CLEAR_STEP();
        return 1;
    }
    if (pressed & PADselect) {
        u8* counter = &g_WorldBannerState;

        *counter += 1;
        if ((u8)*counter >= 3) {
            *counter = 0;
        }
        return 0;
    }
    if (pressed & PADstart) {
        if (!(Game_TryWorldMapExit(cell) & BYTE_MASK)) {
            return 0;
        }
        if (!(g_GameRequestFlags & AREA_LOAD_FLAG_NO_ACTOR_SCRIPT)) {
            Actor_RequestRoute(SELF(Actor)->direction);
        }
        {
            u8 pending;

            g_SaveData.return_point.x = SELF(Actor)->pos.x.fixed;
            pending                   = g_SaveData.return_point.pending + 1;
            g_SaveData.return_point.y = SELF(Actor)->pos.y.fixed;
            g_AreaWalkFlags &= ~AREA_WALK_TRANSITION;
            g_SaveData.return_point.area_id = g_GameAreaId;
            g_SaveData.return_point.pending = pending;
            Game_RequestAreaChange(g_GameEntryAreaId, g_GameEntryPosX, g_GameEntryPosY, g_GameEntryFacing);
        }
        return 1;
    }
    if ((pressed & g_InputMasks[WORLD_INPUT_LOCATION_GUIDE]) && (u8)(cell + 0x60) < 2) {
        g_SaveData.scene_event.mode = 0x1B;
        if (!(flags & AREA_LOAD_FLAG_NO_ACTOR_SCRIPT)) {
            Actor_RequestRoute(SELF(Actor)->direction);
        }
        ACTOR_CLEAR_STEP();
        return 1;
    }
    return 0;
}
