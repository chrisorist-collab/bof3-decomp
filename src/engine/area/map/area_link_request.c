/* The area link request at a cell and the checks that follow it. */
#include "engine/game/00/game_00.h"
#include "hooks/online.h"

/* Finds the area link at a map cell and makes its destination the pending area change; true when none. */
/* func_801A0048 */
MATCH bool Area_RequestLinkAtCell(s32 cell_x, s32 cell_y) {
    GameLocale*       link;
    GameLocaleChoice* choice;
    s32               n;
    s32               i;
    s32               count;
    AreaLoad*         bank;
    u32               x;
    u32               y;
#ifdef BOF3_GODOT_ONLINE
    s32               exit_row, exit_choice;
    if (Online_BlankActive()) {
        if (!Online_BlankLink(cell_x,cell_y)) return true;
        goto selected;
    }
#endif

    n = ((AreaLoad**)g_AreaLoads)[g_GameAreaId]->last_exit;
    for (; n >= 0; n--) {
        link = &((GameLocale*)((AreaLoad**)g_AreaLoads)[g_GameAreaId]->exits)[n];
        for (i = link->span - 1; i >= 0; i--) {
            if (link->mode != 0) {
                if ((cell_x & BYTE_MASK) == link->cx && (cell_y & BYTE_MASK) == link->cy + i) {
                    goto found;
                }
            } else if ((cell_x & BYTE_MASK) == link->cx + i && (cell_y & BYTE_MASK) == link->cy) {
                goto found;
            }
            continue;
        found:
#ifdef BOF3_GODOT_ONLINE
            exit_row=n;
            exit_choice=-1;
#endif
            if (link->key == 0xFFFF) {
                bank   = ((AreaLoad**)g_AreaLoads)[g_GameAreaId];
                choice = ((GameLocaleChoice**)bank->exit_lists)[link->index];
                count  = bank->exit_counts[link->index];
                for (n = 0; n < count; n++, choice++) {
                    if (SYS_TestFlag(g_SaveData.scene_flag_rows[choice->flag_row], choice->flag_bit) != 0) {
                        break;
                    }
                }
#ifdef BOF3_GODOT_ONLINE
                exit_choice=n; /* count itself is the native fallback */
#endif
                x                 = choice->x;
                g_GameEntryAreaId = choice->area_id;
                y                 = choice->y;
                g_GameEntryPosX   = (x << 8) & 0xFF8000;
                g_GameEntryPosY   = (y << 8) & 0xFF8000;
                g_GameEntryFacing = choice->facing;
            } else {
                g_GameEntryAreaId = link->key;
                g_GameEntryPosX   = (link->index << 8) & 0xFF8000;
                g_GameEntryPosY   = (link->alt << 8) & 0xFF8000;
                g_GameEntryFacing = link->type;
            }
#ifdef BOF3_GODOT_ONLINE
            Online_OverrideAreaExit(exit_row,exit_choice);
#endif
#ifdef BOF3_GODOT_ONLINE
        selected:
#endif
            g_ScratchPad.cells.bytes[1] = (g_GameEntryFacing >> 4) & 7;
            g_GameEntryFacing &= 0x8F;
            Area_PickEntryRequestType();
            Area_SelectEntryMusic(g_GameEntryCellX, g_GameEntryCellY, g_GameEntryAreaId);
            return false;
        }
    }
    return true;
}

/* func_801A02E8 */
MATCH void Area_PickEntryRequestType(void) {
    u16* seed;
    s32  i;

    seed = (u16*)&g_GameEntryAreaId;
    for (i = 0; i < 11; i++) {
        if (*seed == g_WorldMapEntryAreaIds[i]) {
            g_GameRequestType = 11;
            return;
        }
    }
    if (i == 11) {
        g_GameRequestType = UI_MODE_FADE_IN;
    }
}

/* func_801A0348 */
MATCH u8 Area_GetZoneType(s16 map_x, s16 map_y) {
#ifdef BOF3_GODOT_ONLINE
    if(Online_BlankActive())return g_EncounterZones[9][0].type;
#endif
    return ((const EncounterZone*)Area_EncounterFindZoneOf(map_x, map_y, g_GameAreaId))->type;
}

/* func_801A0380 */
MATCH void Area_SelectEntryMusic(s16 x, s16 y, u16 type) {
    u8*                  cursor;
    u8*                  entry;
    s32                  done;
    const EncounterZone* record;
    u8                   result;
    s32                  count;
    s32                  limit;
    u8*                  table;
    s32                  index;
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);

#ifdef BOF3_GODOT_ONLINE
    {
        s32 cue=Online_BlankMusic(type);
        if(cue>=0){g_GamePrevSelection=(u8)cue;return;}
    }
#endif
    if (g_Game.flags & 0x80) {
        result = g_SaveData.snd_bgm_id;
    } else {
        record = (const EncounterZone*)Area_EncounterFindZoneOf(x, y, type);
        if (record->pick == 0) {
            result = record->seed;
        } else {
            index = record->seed;
            count = (u8)g_AreaMusicChoices[index].count;
            /* FAKE: statement boundary keeps the retail register order and schedule. */
            do {
                done = 0;
            } while (0);
            entry = (u8*)g_AreaMusicChoices[index].list;
            if (count > 0) {
                table  = (u8*)g_SaveData.scene_flag_rows; /* the row offset is added first: retail's addu order */
                limit  = count;
                cursor = entry + 2;
                do {
                    if (SYS_TestFlag((void*)((*(cursor - 1) * SCENE_FLAG_ROW_BYTES) + (uptr)table), *cursor) != 0) {
                        break;
                    }
                    done += 1;
                    cursor += 3;
                    entry += 3;
                } while (done < limit);
            }
            result = *entry;
        }
    }
    g_GamePrevSelection = result;
}
