/* Shows the world-map region or fishing-spot message for the party's current cell. */
/* area016, area045, area065, area087, area088, area115 */
#define AREA_SHOW_WORLDMAP_SPOT_COMMON(regions, region_count, map_points, find_spot, fish_max, manillo_name) \
    s8*            state;                                                                                    \
    s16*           pos;                                                                                      \
    s16*           at;                                                                                       \
    WorldMapPoint* point;                                                                                    \
    u8*            dest;                                                                                     \
    u8*            src;                                                                                      \
    u8*            from;                                                                                     \
    s32            slot;                                                                                     \
    s32            offset;                                                                                   \
    s32            index;                                                                                    \
    s32            count;                                                                                    \
    s32            i;                                                                                        \
    s32            value;                                                                                    \
    u8             blank;                                                                                    \
    u32            id;                                                                                       \
    state = &g_SaveData.scene_event.step;                                                                    \
    switch (*state) {                                                                                        \
        case 0:                                                                                              \
            Game_SetScriptActive();                                                                          \
            pos = &COORD_INT(g_Game.members[0].pos.x);                                                       \
            if ((Area_CellGetCode(pos[0], COORD_INT(g_Game.members[0].pos.y)) & BYTE_MASK) == 0xA1) {        \
                for (index = 0; index < (region_count); index++) {                                           \
                    if (g_GameArea.request_area_id == (regions)[index][0]) {                                 \
                        break;                                                                               \
                    }                                                                                        \
                }                                                                                            \
                UI_MessageStartArea((s16)(regions)[index][g_ScenarioState.scenario_id]);                     \
            } else {                                                                                         \
                at    = pos;                                                                                 \
                point = (WorldMapPoint*)(map_points);                                                        \
                for (;;) {                                                                                   \
                    s16 x = at[0];                                                                           \
                    if (x == point->x && at[2] == point->y) {                                                \
                        break;                                                                               \
                    }                                                                                        \
                    point++;                                                                                 \
                }                                                                                            \
                find_spot;                                                                                   \
            next:                                                                                            \
                id = *from;                                                                                  \
                if ((id & BYTE_MASK) != GAME_NONE) {                                                         \
                    if (g_SaveData.fish_best_catch[id & BYTE_MASK] != 0) {                                   \
                        if ((id & BYTE_MASK) == 0x16) {                                                      \
                            src = (manillo_name);                                                            \
                        } else {                                                                             \
                            src = Item_GetRecord(ITEM_CATEGORY_ITEM, (id + 0x38) & BYTE_MASK);               \
                        }                                                                                    \
                        for (i = 0; i < 12; i++) {                                                           \
                            dest[i] = src[i];                                                                \
                        }                                                                                    \
                    } else {                                                                                 \
                        blank = 0x5C;                                                                        \
                        for (i = 11; i >= 0; i--) {                                                          \
                            dest[i] = blank;                                                                 \
                        }                                                                                    \
                    }                                                                                        \
                    g_TextVariableNameEnd[slot] = 0;                                                         \
                    slot += 32;                                                                              \
                    dest += 0x20;                                                                            \
                    count++;                                                                                 \
                    from++;                                                                                  \
                    if (count < (fish_max)) {                                                                \
                        goto next;                                                                           \
                    }                                                                                        \
                }                                                                                            \
                UI_MessageStartArea((s16)(index + 22));                                                      \
            }                                                                                                \
            g_GameRequest = GAME_REQUEST_MESSAGE;                                                            \
            (LOBU(g_SaveData.scene_event.step))++;                                                           \
            break;                                                                                           \
        case 1:                                                                                              \
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {                                                     \
                Game_ClearScriptActive();                                                                    \
                g_SaveData.scene_event.mode      = SCENE_EVENT_NONE;                                         \
                *state                           = 0;                                                        \
                g_SaveData.scene_event.selection = 0;                                                        \
            }                                                                                                \
            break;                                                                                           \
    }

#define AREA_SHOW_WORLDMAP_SPOT_STRIDED(regions, region_count, map_points, spots, spot_fish, spot_count, spot_stride, \
                                        fish_max, manillo_name)                                                       \
    AREA_SHOW_WORLDMAP_SPOT_COMMON(                                                                                   \
        regions, region_count, map_points,                                                                            \
        for (offset = 0, index = 0; index < (spot_count); index++, offset += (spot_stride)) {                         \
            if (point->type == (spots)[offset]) {                                                                     \
                break;                                                                                                \
            }                                                                                                         \
        } count = 1;                                                                                                  \
        slot = 0; dest = (u8*)g_TextVariables; from = (spot_fish) + index * (spot_stride), fish_max, manillo_name)

#define AREA_SHOW_WORLDMAP_SPOT_RECORDS(regions, region_count, map_points, spots, spot_count, fish_max, manillo_name) \
    AREA_SHOW_WORLDMAP_SPOT_COMMON(                                                                                   \
        regions, region_count, map_points,                                                                            \
        for (index = 0; index < (spot_count); index++) {                                                              \
            if (point->type == (spots)[index].type) {                                                                 \
                break;                                                                                                \
            }                                                                                                         \
        } count = 1;                                                                                                  \
        slot = 0; dest = (u8*)g_TextVariables; from = (spots)[index].fish_id, fish_max, manillo_name)
