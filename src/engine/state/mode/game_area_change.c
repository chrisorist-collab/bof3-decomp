/* The request and the entry of an area change. */
#include "engine/game/00/game_00.h"
#include "hooks/online.h"

static void Game_SetAreaEntry(s32 entry_mode, s32 entry_index, s32 entry_flags);

/* func_8019FA28 */
MATCH void Game_RequestAreaChange(u16 area_id, u32 entry_x, u32 entry_y, u8 entry_facing) {
    PORT(if (area_id >= AREA_COUNT) return;)
    g_GameEntryAreaId = area_id;
    g_GameEntryPosX   = entry_x;
    g_GameEntryPosY   = entry_y;
    g_GameEntryFacing = entry_facing;
    Area_PickEntryRequestType();
    Area_SelectEntryMusic(FIX_INT(entry_x), FIX_INT(entry_y), g_GameEntryAreaId);
    g_GameRequest = GAME_REQUEST_AREA_CHANGE;
}

/* Enters an area: keeps the last position, starts its music, loads it when it changed, then sets up the view, party and entry walk. */
/* func_8019FAA0 */
MATCH void Game_EnterArea(u16 area_id, u32 entry_x, u32 entry_y, u8 entry_facing) {
    AreaLoad* entry;
    u16       world_flags;
    u8        seed;
    u8        counter;
    u8        size;

    if ((entry_facing & 0x80u) != 0)
        g_AreaWalkFlags |= AREA_WALK_MAP_LOADING;
    else
        g_AreaWalkFlags &= ~AREA_WALK_MAP_LOADING;
    Actor_ClearAll();
    GFX_PaletteResetFades();

    g_GameLastAreaId   = g_GameAreaId;
    g_GameLastCellType = g_GameCellType;
    g_GameLastX        = g_AreaScrollTargetX;
    g_GameLastY        = g_AreaScrollTargetY;
    seed               = g_GamePrevSelection;
    if (seed != BGM_NONE)
        SND_BGMStart(seed, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
    else
        g_SaveData.snd_bgm_id = BGM_NONE;

    if ((g_GameAreaId != area_id || HOOK_ONLINE_FORCE_CARRIER_RELOAD(area_id)) && g_GameRequest == GAME_REQUEST_AREA_CHANGE) {
        g_GameAreaId = area_id;
        EMI_ArchiveLoad((u32)(area_id + EMI_SLOT_AREA));
        while (EMI_IsReady() == 0)
            SYS_ThreadWait(1u);
        entry              = (AreaLoad*)g_AreaLoads[g_GameAreaId];
        g_GameRequestFlags = entry->flags;
        GFX_PaletteReset();
        g_GfxPalettePending = 1u;
    }

    PORT(if (!HOOK_ONLINE_SELECT_SPAWN(&entry_x, &entry_y, &entry_facing)) return;)
    Game_SpawnParty(entry_x, entry_y, (u32)entry_facing);
    g_GameCellType = Area_GetZoneType(COORD_INT(g_AreaScrollTargetCoordX), COORD_INT(g_AreaScrollTargetCoordY));
    Area_InitMapRenderer();

    entry = (AreaLoad*)g_AreaLoads[g_GameAreaId];
    if (entry->matrix != 0) {
        SetColorMatrix((MATRIX*)entry->matrix);
        entry            = (AreaLoad*)g_AreaLoads[g_GameAreaId];
        g_AreaCameraBias = *(CameraAngle*)((u8*)entry->matrix + 0x20);
    } else {
        SetColorMatrix((MATRIX*)&g_AreaDefaultColorMatrix);
        g_AreaCameraBias = g_AreaDefaultCameraBias;
    }

    if (!HOOK_ONLINE_BLANK_ACTIVE() && ((s8)g_ScenarioState.flags_01 & SCENARIO_STATE_CHAPTER_ADVANCE) != 0) {
        counter                     = g_ScenarioState.scenario_id;
        g_ScenarioState.scenario_id = (u8)(counter + 1);
        if ((s8)(counter + 1) == 16)
            g_ScenarioState.scenario_id = (u8)(counter + 2);
        Scene_Start(g_ScenarioState.scenario_id);
    }

    entry = (AreaLoad*)g_AreaLoads[g_GameAreaId];
    Area_RunSetupStream(HOOK_ONLINE_BLANK_ACTIVE()?NULL:entry->setup_stream);
    entry = (AreaLoad*)g_AreaLoads[g_GameAreaId];
    if (!HOOK_ONLINE_BLANK_ACTIVE() && entry->callback != 0)
        entry->callback();

    PORT(if (!HOOK_ONLINE_CHECK_SPAWN(&entry_x, &entry_y, entry_facing)) return;)
    SYS_ClearFlag(g_SaveData.scene_event_flags, 0x1Cu);
    g_ScenarioState.mode = 1u;
    PORT(if (!HOOK_ONLINE_DEBUG_SCENARIO_ENTRY())) Game_ScenarioUpdate();
    Game_UpdatePartyMembers();

    world_flags = g_AreaWalkFlags;
    if (!(world_flags & AREA_WALK_MAP_LOADING)) {
        if (!(g_GameFlags & 0x800u)) {
            if (world_flags & 0x80u) {
                Game_SetAreaEntry(1, entry_x, entry_y);
            } else if (world_flags & 0x100u) {
                Game_SetAreaEntry(2, entry_x, entry_y);
            } else if (world_flags & 0x200u) {
                Game_SetAreaEntry(3, entry_x, entry_y);
            } else {
                if (g_PartySize < 2u)
                    goto end;
                Game_SetAreaEntry(0, entry_x, entry_y);
                if (!(g_GameFlags & 0x800u) && !(g_AreaWalkFlags & AREA_WALK_MAP_LOADING))
                    Area_CellSetPalette(COORD_INT(g_AreaScrollTargetCoordX), COORD_INT(g_AreaScrollTargetCoordY));
            }
            size = g_PartySize;
            if (size >= 2u) {
                world_flags     = g_AreaWalkFlags;
                g_AreaWalkFlags = world_flags | 0x12u;
                if (size == 3u)
                    g_AreaWalkFlags = world_flags | 0x16u;
            }
        }
    } else if (entry_facing & 0x80u) {
        g_Game.gather.active = 0u;
        Scene_SetupParty((u32)(entry_facing & 0x7Fu));
        g_AreaWalkFlags &= ~AREA_WALK_ACCEPT_LOCK;
        Party_RunFrame();
    }
end:
    g_AreaWalkFlags &= 0xEE7Fu;
}

/* func_8019FF88 */
MATCH static void Game_SetAreaEntry(s32 entry_mode, s32 entry_index, s32 entry_flags) {
    s32 i;

    if (entry_mode & BYTE_MASK) {
        g_AreaWalkFlags |= AREA_WALK_ENTRY_ACTIVE;
    }
    g_PartyGatherActive      = 1;
    g_PartyGatherMode        = entry_mode;
    g_PartyGatherMemberIndex = 0;
    g_PartyGatherOriginX     = entry_index;
    g_PartyGatherOriginY     = entry_flags;
    for (i = 0; i < g_PartySize; i++) {
        g_Game.members[i].u.field.mode.unsigned_value = s_EntityModes[entry_mode & BYTE_MASK];
        g_Game.members[i].status.field.flags.unsigned_value |= 0x2;
    }
}
