/* The encounter zone lookup and the roll that decides a battle. */
#include "engine/game/00/game_00.h"
#include "hooks/online.h"

#define ENCOUNTER_THRESHOLD_PAD_BYTES 16

static u8 Area_TestCellCodeAheadWide(u8 wanted_code);

static s32 Area_FindInteractTargetAt(s32 x, s32 y, s32 dir);
static u8  Area_TestCellCodeAheadSingle(u8 wanted_code);

/* Returns the encounter zone entry of the current area that contains the cell. */
/* func_801B3C3C */
MATCH static u8* Area_EncounterFindZone(s32 bounds_x, s32 bounds_y) {
    s32 x;
    s32 y;
    u8* entry;
    u8* cursor;

    entry  = (u8*)g_EncounterZones[g_GameArea.area_id];
    x      = bounds_x & BYTE_MASK;
    y      = bounds_y & BYTE_MASK;
    cursor = entry + 3;
scan_loop: /* scan each 8-byte bounds entry until one contains (x, y) */
    if (x < *entry) {
        goto next_step;
    }
    if (y < cursor[-2]) {
        goto next_step;
    }
    if (cursor[-1] < x) {
        goto next_step;
    }
    if (*cursor < y) {
        goto next_step;
    }
    return entry;
next_step:
    cursor += MAP_ZONE_SIZE;
    entry += MAP_ZONE_SIZE;
    goto scan_loop;
}

/* func_801B3CCC */
MATCH void Area_EncounterRollThreshold(u32 keep_armed) {
    const EncounterZone* entry;
    u32                  total;
    u8                   avail;
    s32                  match;
    s32                  off;
    u8                   cap;
    u32                  roll;
    u8                   dummy[ENCOUNTER_THRESHOLD_PAD_BYTES];
    s16                  limit;
    s32                  bound_a;
    s32                  bound_b;
#ifdef BOF3_GODOT_ONLINE
    s32                  authored_rate;
#endif

    if (g_Game.flags & 0x20) {
        g_EncounterStepThreshold = 0;
        return;
    }
#ifdef BOF3_GODOT_ONLINE
    authored_rate=Online_BlankEncounterRate(COORD_INT(g_Game.members[0].pos.x),COORD_INT(g_Game.members[0].pos.y));
    if(authored_rate>=0){
        entry=NULL;
    }else
#endif
    entry = (const EncounterZone*)Area_EncounterFindZone(COORD_INT(g_Game.members[0].pos.x),
                                                         COORD_INT(g_Game.members[0].pos.y));
#ifdef BOF3_GODOT_ONLINE
    total=s_EncounterStepThresholds[(authored_rate>=0?authored_rate:entry->rate)*2];
#else
    total = s_EncounterStepThresholds[entry->rate * 2];
#endif
    if (total == 0) {
        g_EncounterStepThreshold = 0;
        return;
    }
    if ((keep_armed & BYTE_MASK) != 0) {
        if (g_EncounterStepThreshold == 0)
            keep_armed = 0;
        if ((keep_armed & BYTE_MASK) != 0)
            goto check;
    }
    roll = rand();
#ifdef BOF3_GODOT_ONLINE
    cap=s_EncounterStepThresholds[(authored_rate>=0?authored_rate:entry->rate)*2+1];
#else
    cap  = s_EncounterStepThresholds[entry->rate * 2 + 1];
#endif
    roll &= 0x1F;
    if (cap < roll)
        roll = cap;
    total += roll;
    avail = Party_CountOrder(PARTY_ORDER_FIELD);
    limit = avail & BYTE_MASK;
    if (limit > 0) {
        match   = 0;
        bound_a = limit;
        off     = 0;
        do {
            if ((Char_CountEquipped((&g_Game.members[0].character_index)[off], EQUIP_GROUP_ACCESSORY,
                                    ACCESSORY_HOLY_MANTLE) &
                 BYTE_MASK) != 0)
                break;
            match++;
            off += sizeof(PartyMember);
        } while (match < bound_a);
        if (match < (avail & BYTE_MASK))
            total *= 2;
    }
    limit = avail & BYTE_MASK;
    if (limit > 0) {
        match   = 0;
        bound_b = limit;
        off     = 0;
        do {
            if ((Char_CountEquipped((&g_Game.members[0].character_index)[off], EQUIP_GROUP_ACCESSORY,
                                    ACCESSORY_BELL_COLLAR) &
                 BYTE_MASK) != 0)
                break;
            match++;
            off += sizeof(PartyMember);
        } while (match < bound_b);
        if (match < (avail & BYTE_MASK))
            total = (total & BYTE_MASK) >> 1;
    }
    goto store;
check:
    if (g_EncounterStepThreshold < (total & BYTE_MASK))
        return;
store:
    g_EncounterStepThreshold = total & BYTE_MASK;
}

/* func_801B3EB0 */
MATCH s32 Area_EncounterCanStart(void) {
    Actor* rec;
    Actor* work;
    s32    i;
    u32    value;
    u8     ok;
    s32    x;
    s32    dy;

    PORT(if (HOOK_ONLINE_ENCOUNTERS_BLOCKED()) return 0;)
    if (g_Game.flags & 0x20) {
        g_EncounterStepThreshold = 0;
    }
#ifdef BOF3_GODOT_ONLINE
    {
        s32 authored=Online_BlankEncounterRate(COORD_INT(g_Game.members[0].pos.x),COORD_INT(g_Game.members[0].pos.y));
        if(authored>=0){
            if(Online_BlankEncounterChanged(authored)){g_EncounterSteps=0;Area_EncounterRollThreshold(0);}
            if(!authored)g_EncounterStepThreshold=0;
        }else
#endif
    if (((EncounterZone*)Area_EncounterFindZone(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y)))
            ->rate == 0) {
        g_EncounterStepThreshold = 0;
    }
#ifdef BOF3_GODOT_ONLINE
    }
#endif
    if (g_EncounterStepThreshold == 0) {
        return 0;
    }
    if (g_Game.members[0].u.field.counter.unsigned_value < 4) {
        value = ((u16)g_EncounterSteps * 7) / 10;
    } else {
        value = (u16)g_EncounterSteps;
    }
    if (value < g_EncounterStepThreshold) {
        return 0;
    }
    if (g_Game.members[0].status.field.flags.unsigned_value & AREA_LOAD_FLAG_WORLD_MAP) {
        return 0;
    }
    if (!(g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) && g_SysDrawTime >= 0xF1) {
        return 0;
    }
    for (i = 0; i < g_Game.party_size; i++) {
        if (g_Game.members[i].header.flags & ACTOR_FLAG_HIDDEN) {
            return 0;
        }
    }
    if (!(g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP)) {
        work = SELF(Actor);
        ok   = Area_EncounterBuild(4, 0);
        SELF_SET(work);
        if (ok != 0) {
            for (i = 0; i < g_Game.party_size; i++) {
                ok = Area_CellTestCorners(g_AreaEncounterPlacement.party[i].x.fixed,
                                          g_AreaEncounterPlacement.party[i].y.fixed,
                                          g_CharFootprintFlags[g_SaveData.party.order[PARTY_ORDER_BATTLE][i]], 0x10, 1);
                if (ok == 0) {
                    break;
                }
            }
        }
        return ok;
    }
    rec   = SELF(Actor);
    value = rec->pos.y.fixed;
    /* x holds the step count, then the x sum. */
    x     = rec->timer;
    dy    = rec->vel.y * x;
    x     = rec->pos.x.fixed + rec->vel.x * x;
    return (AREA_CELL_CODE_S16(FIX_INT(x), FIX_INT(value + dy)) & BYTE_MASK) == 0;
}

/* func_801B4150 */
MATCH s32 Area_FindInteractTarget(void) {
    s32 x;
    s32 y;
    s32 slot;
    s32 first;
    u8  dir;

    dir = SELF(Actor)->direction;
    if (!(dir & 0x1)) {
        first = Area_FindInteractTargetAt(SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[(u8)(dir - 1) & 0x7].x,
                                          SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[(u8)(dir - 1) & 0x7].y,
                                          (dir - 1) & 0x7);
        first = (s8)first;
        if (first != -1) {
            SELF(Actor)->direction = (SELF(Actor)->direction - 1) & 0x7;
            return first;
        }
        slot = Area_FindInteractTargetAt(
            SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[(u8)(SELF(Actor)->direction + 1) & 0x7].x,
            SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[(u8)(SELF(Actor)->direction + 1) & 0x7].y,
            (SELF(Actor)->direction + 1) & 0x7);
        slot = (s8)slot;
        if (slot != first) {
            SELF(Actor)->direction = (SELF(Actor)->direction + 1) & 0x7;
            return slot;
        }
        dir = SELF(Actor)->direction;
        return (s8)Area_FindInteractTargetAt(SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[dir].x,
                                             SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[dir].y, dir);
    } else {
        s32 step = SELF(Actor)->voice_flags.scene_flag + 2;
        x        = SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[dir].x * step;
        y        = SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[dir].y * step;
        if ((Area_CellGetCode(FIX_INT(x), FIX_INT(y)) & BYTE_MASK) != 0x30) {
            dir = SELF(Actor)->direction;
            x   = SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[dir].x;
            y   = SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[dir].y;
        } else if (SELF(Actor)->voice_flags.scene_flag == 0) {
            dir = SELF(Actor)->direction;
            x += g_FacingStepOffsets[dir].x;
            y += g_FacingStepOffsets[dir].y;
        }
    }
    return (s8)Area_FindInteractTargetAt(x, y, SELF(Actor)->direction);
}

/* func_801B43D0 */
MATCH static s32 Area_FindInteractTargetAt(s32 x, s32 y, s32 dir) {
    s8  slot;
    s32 diff;

    slot = Actor_FindInRange(x, y, SELF(Actor)->voice_flags.scene_flag);
    if (slot != -1) {
        if ((g_Actors[slot].vars[3] != 8) && (g_Actors[slot].message_id != 0xFFFF)) {
            diff = COORD_INT(g_Actors[slot].pos.z);
            diff -= COORD_INT(SELF(Actor)->pos.z);
            diff = ABS(diff);
            if (diff >= 0x101) {
                slot = -1;
            }
        } else {
            slot = -1;
        }
    }
    return slot & BYTE_MASK;
}

/* func_801B4494 */
MATCH s32 Area_TestCellCodeAhead(u8 wanted_code) {
    u8 result;

    if (SELF(Actor)->voice_flags.scene_flag != 0) {
        result = Area_TestCellCodeAheadWide(wanted_code);
    } else {
        result = Area_TestCellCodeAheadSingle(wanted_code);
    }
    return result;
}

/* Whether a cell beside the actor's step holds wanted_code; turns a diagonal facing onto it. */
/* func_801B44DC */
MATCH static u8 Area_TestCellCodeAheadSingle(u8 wanted_code) {
    s32 i;
    u8  dir;
    s16 x;
    s16 y;

    if (COORD_FRAC(SELF(Actor)->pos.x) != 0 && COORD_FRAC(SELF(Actor)->pos.y) != 0)
        return false;
    dir = SELF(Actor)->direction;
    x   = COORD_INT(SELF(Actor)->pos.x) + g_FacingCellSteps[dir].x;
    y   = COORD_INT(SELF(Actor)->pos.y) + g_FacingCellSteps[dir].y;
    if (COORD_FRAC(SELF(Actor)->pos.x) == 0 && COORD_FRAC(SELF(Actor)->pos.y) == 0) {
        g_ScratchPad.cells.halves[0] = COORD_INT(SELF(Actor)->pos.x);
        g_ScratchPad.cells.halves[1] = y;
        if ((Area_CellGetCode(COORD_INT(SELF(Actor)->pos.x), y) & BYTE_MASK) == wanted_code) {
            g_ScratchPad.cells.halves[0] = COORD_INT(SELF(Actor)->pos.x);
            g_ScratchPad.cells.halves[1] = y;
            dir                          = SELF(Actor)->direction;
            if (dir & 1) {
                if (dir == FACING_UP || dir == FACING_DOWN)
                    return true;
            } else {
                SELF(Actor)->direction = (dir == FACING_UP_LEFT || dir == FACING_UP_RIGHT) ? FACING_UP : FACING_DOWN;
                return true;
            }
        } else if ((Area_CellGetCode(x, COORD_INT(SELF(Actor)->pos.y)) & BYTE_MASK) == wanted_code) {
            g_ScratchPad.cells.halves[0] = x;
            g_ScratchPad.cells.halves[1] = COORD_INT(SELF(Actor)->pos.y);
            dir                          = SELF(Actor)->direction;
            if (dir & 1) {
                if (dir == FACING_LEFT || dir == FACING_RIGHT)
                    return true;
            } else {
                SELF(Actor)->direction =
                    (dir == FACING_UP_LEFT || dir == FACING_DOWN_LEFT) ? FACING_LEFT : FACING_RIGHT;
                return true;
            }
        } else if (SELF(Actor)->direction & 1) {
            i                            = (SELF(Actor)->direction + 2) & 7;
            g_ScratchPad.cells.halves[0] = COORD_INT(SELF(Actor)->pos.x) + g_FacingCellSteps[i].x;
            g_ScratchPad.cells.halves[1] = COORD_INT(SELF(Actor)->pos.y) + g_FacingCellSteps[i].y;
            if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) !=
                wanted_code) {
                i                            = (SELF(Actor)->direction - 2) & 7;
                g_ScratchPad.cells.halves[0] = COORD_INT(SELF(Actor)->pos.x) + g_FacingCellSteps[i].x;
                g_ScratchPad.cells.halves[1] = COORD_INT(SELF(Actor)->pos.y) + g_FacingCellSteps[i].y;
                if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) !=
                    wanted_code)
                    return false;
            }
            SELF(Actor)->direction = i;
            return true;
        }
        return false;
    }
    if (COORD_FRAC(SELF(Actor)->pos.x) != 0) {
        if (dir != FACING_LEFT && dir != FACING_RIGHT) {
            g_ScratchPad.cells.halves[0] = COORD_INT(SELF(Actor)->pos.x);
            g_ScratchPad.cells.halves[1] = y;
            for (i = 0; i < 2; i++) {
                if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) ==
                    wanted_code) {
                    dir = SELF(Actor)->direction;
                    if (dir & 1) {
                        if (dir == FACING_UP || dir == FACING_DOWN)
                            return true;
                    } else {
                        if (dir == FACING_UP_LEFT || dir == FACING_UP_RIGHT)
                            SELF(Actor)->direction = FACING_UP;
                        else
                            SELF(Actor)->direction = FACING_DOWN;
                        return true;
                    }
                }
                g_ScratchPad.cells.halves[0]++;
            }
            return false;
        }
        g_ScratchPad.cells.halves[0] = COORD_INT(SELF(Actor)->pos.x);
        g_ScratchPad.cells.halves[1] = COORD_INT(SELF(Actor)->pos.y) - 1;
        for (i = 0; i < 2; i++) {
            if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) ==
                wanted_code) {
                SELF(Actor)->direction = FACING_UP;
                return true;
            }
            g_ScratchPad.cells.halves[0]++;
        }
        g_ScratchPad.cells.halves[0] = COORD_INT(SELF(Actor)->pos.x);
        g_ScratchPad.cells.halves[1] = COORD_INT(SELF(Actor)->pos.y) + 1;
        for (i = 0; i < 2; i++) {
            if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) ==
                wanted_code) {
                SELF(Actor)->direction = FACING_DOWN;
                return true;
            }
            g_ScratchPad.cells.halves[0]++;
        }
        return false;
    }
    if (dir != FACING_UP && dir != FACING_DOWN) {
        g_ScratchPad.cells.halves[0] = x;
        g_ScratchPad.cells.halves[1] = COORD_INT(SELF(Actor)->pos.y);
        for (i = 0; i < 2; i++) {
            if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) ==
                wanted_code) {
                dir = SELF(Actor)->direction;
                if (dir & 1) {
                    if (dir == FACING_LEFT || dir == FACING_RIGHT)
                        return true;
                } else {
                    if (dir == FACING_UP_LEFT || dir == FACING_DOWN_LEFT)
                        SELF(Actor)->direction = FACING_LEFT;
                    else
                        SELF(Actor)->direction = FACING_RIGHT;
                    return true;
                }
            }
            g_ScratchPad.cells.halves[1]++;
        }
        return false;
    }
    g_ScratchPad.cells.halves[0] = COORD_INT(SELF(Actor)->pos.x) - 1;
    g_ScratchPad.cells.halves[1] = COORD_INT(SELF(Actor)->pos.y);
    for (i = 0; i < 2; i++) {
        if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) == wanted_code) {
            SELF(Actor)->direction = FACING_LEFT;
            return true;
        }
        g_ScratchPad.cells.halves[1]++;
    }
    g_ScratchPad.cells.halves[0] = COORD_INT(SELF(Actor)->pos.x) + 1;
    g_ScratchPad.cells.halves[1] = COORD_INT(SELF(Actor)->pos.y);
    for (i = 0; i < 2; i++) {
        if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) == wanted_code) {
            SELF(Actor)->direction = FACING_RIGHT;
            return true;
        }
        g_ScratchPad.cells.halves[1]++;
    }
    return false;
}

/* FAKE: single-pass blocks keep the scan counter in its retail allocation without a pin. */
/* func_801B4BE4 */
MATCH static u8 Area_CheckAdjacentCellCode(u8 mode, u8 code) {
    s16* cells;
    s32  count;
    s32  index;
    s32  want;
    s8   delta;

    delta                         = g_FacingCellSteps[mode].x;
    /* FAKE: the scratchpad cell is stored through a volatile halfword view, as retail. */
    *(volatile s16*)&g_ScratchPad = (COORD_INT(SELF(Actor)->pos.x) + ((delta == 1) ? 2 : delta));

    delta              = g_FacingCellSteps[mode].y;
    g_ScratchEntryWord = (COORD_INT(SELF(Actor)->pos.y) + ((delta == 1) ? 2 : delta));

    index = mode;
    if ((index == 1) || (index == 5)) {
        do {
            count = 0;
        } while (0);
        cells = g_ScratchPad.cells.halves;
        want  = code;
        do {
            if ((Area_CellGetCode(cells[0], cells[1]) & BYTE_MASK) == want) {
                SELF(Actor)->direction = mode;
                return true;
            }
            cells[0] = cells[0] + 1;
            do {
                count += 1;
            } while (0);
        } while (count < 2);
        return false;
    }
    if ((index == 3) | (index == 7)) {
        do {
            count = 0;
        } while (0);
        cells = g_ScratchPad.cells.halves;
        want  = code;
        do {
            if ((Area_CellGetCode(cells[0], cells[1]) & BYTE_MASK) == want) {
                SELF(Actor)->direction = mode;
                return true;
            }
            cells[1] = cells[1] + 1;
            do {
                count += 1;
            } while (0);
        } while (count < 2);
    }
    return false;
}

/* Turns the work actor towards a neighbouring cell carrying the wanted code. */
/* func_801B4D7C */
MATCH static u8 Area_TestCellCodeAheadWide(u8 wanted_code) {
    s8  delta;
    s32 x;
    s32 y;
    s32 i;

    if ((COORD_FRAC(SELF(Actor)->pos.x) == 0) && (COORD_FRAC(SELF(Actor)->pos.y) == 0)) {
        return 0;
    }
    delta = g_FacingCellSteps[SELF(Actor)->direction].x;
    x     = COORD_INT(SELF(Actor)->pos.x) + ((delta == 1) ? 2 : delta);
    delta = g_FacingCellSteps[SELF(Actor)->direction].y;
    y     = COORD_INT(SELF(Actor)->pos.y) + ((delta == 1) ? 2 : delta);

    i = 0;
    if ((COORD_FRAC(SELF(Actor)->pos.x) != 0) && (COORD_FRAC(SELF(Actor)->pos.y) != 0)) {
        g_ScratchPad.cells.halves[0] = COORD_INT(SELF(Actor)->pos.x);
        g_ScratchEntryWord           = y;
        for (; i < 2; i++) {
            if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) ==
                wanted_code) {
                if (SELF(Actor)->direction & 1) {
                    if ((SELF(Actor)->direction == FACING_UP) || (SELF(Actor)->direction == FACING_DOWN)) {
                        return 1;
                    }
                } else {
                    if ((SELF(Actor)->direction == FACING_UP_LEFT) || (SELF(Actor)->direction == FACING_UP_RIGHT)) {
                        SELF(Actor)->direction = FACING_UP;
                    } else {
                        SELF(Actor)->direction = FACING_DOWN;
                    }
                    return 1;
                }
            }
            g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[0] + 1;
        }
        i                            = 0;
        g_ScratchPad.cells.halves[0] = x;
        g_ScratchEntryWord           = COORD_INT(SELF(Actor)->pos.y);
        for (; i < 2; i++) {
            if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) ==
                wanted_code) {
                if (SELF(Actor)->direction & 1) {
                    if ((SELF(Actor)->direction == FACING_LEFT) || (SELF(Actor)->direction == FACING_RIGHT)) {
                        return 1;
                    }
                } else {
                    if ((SELF(Actor)->direction == FACING_UP_LEFT) || (SELF(Actor)->direction == FACING_DOWN_LEFT)) {
                        SELF(Actor)->direction = FACING_LEFT;
                    } else {
                        SELF(Actor)->direction = FACING_RIGHT;
                    }
                    return 1;
                }
            }
            g_ScratchPad.cells.ray.y = g_ScratchPad.cells.ray.y + 1;
        }
        if (Area_CheckAdjacentCellCode((SELF(Actor)->direction + 2) & 7, wanted_code)) {
            return 1;
        }
        if (Area_CheckAdjacentCellCode((SELF(Actor)->direction - 2) & 7, wanted_code)) {
            return 1;
        }
    } else if (COORD_FRAC(SELF(Actor)->pos.x) == 0) {
        g_ScratchPad.cells.halves[0] = COORD_INT(SELF(Actor)->pos.x) - 1;
        g_ScratchEntryWord           = y;
        for (; i < 3; i++) {
            if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) ==
                wanted_code) {
                if (SELF(Actor)->direction & 1) {
                    if ((SELF(Actor)->direction == FACING_UP) || (SELF(Actor)->direction == FACING_DOWN)) {
                        return 1;
                    }
                } else {
                    if ((SELF(Actor)->direction == FACING_UP_LEFT) || (SELF(Actor)->direction == FACING_UP_RIGHT)) {
                        SELF(Actor)->direction = FACING_UP;
                    } else {
                        SELF(Actor)->direction = FACING_DOWN;
                    }
                    return 1;
                }
            }
            g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[0] + 1;
        }
        if ((SELF(Actor)->direction == FACING_LEFT) || (SELF(Actor)->direction == FACING_RIGHT)) {
            i                            = 0;
            g_ScratchPad.cells.halves[0] = COORD_INT(SELF(Actor)->pos.x) - 1;
            g_ScratchEntryWord           = COORD_INT(SELF(Actor)->pos.y) - 1;
            for (; i < 3; i++) {
                if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) ==
                    wanted_code) {
                    SELF(Actor)->direction = FACING_UP;
                    return 1;
                }
                g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[0] + 1;
            }
            i                            = 0;
            g_ScratchPad.cells.halves[0] = COORD_INT(SELF(Actor)->pos.x) - 1;
            g_ScratchEntryWord           = COORD_INT(SELF(Actor)->pos.y) + 2;
            for (; i < 3; i++) {
                if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) ==
                    wanted_code) {
                    SELF(Actor)->direction = FACING_DOWN;
                    return 1;
                }
                g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[0] + 1;
            }
        }
    } else {
        g_ScratchPad.cells.halves[0] = x;
        g_ScratchEntryWord           = COORD_INT(SELF(Actor)->pos.y) - 1;
        for (; i < 3; i++) {
            if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) ==
                wanted_code) {
                if (SELF(Actor)->direction & 1) {
                    if ((SELF(Actor)->direction == FACING_LEFT) || (SELF(Actor)->direction == FACING_RIGHT)) {
                        return 1;
                    }
                } else {
                    if ((SELF(Actor)->direction == FACING_UP_LEFT) || (SELF(Actor)->direction == FACING_DOWN_LEFT)) {
                        SELF(Actor)->direction = FACING_LEFT;
                    } else {
                        SELF(Actor)->direction = FACING_RIGHT;
                    }
                    return 1;
                }
            }
            g_ScratchPad.cells.ray.y = g_ScratchPad.cells.ray.y + 1;
        }
        if ((SELF(Actor)->direction == FACING_UP) || (SELF(Actor)->direction == FACING_DOWN)) {
            i                            = 0;
            g_ScratchPad.cells.halves[0] = COORD_INT(SELF(Actor)->pos.x) - 1;
            g_ScratchEntryWord           = COORD_INT(SELF(Actor)->pos.y) - 1;
            for (; i < 3; i++) {
                if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) ==
                    wanted_code) {
                    SELF(Actor)->direction = FACING_LEFT;
                    return 1;
                }
                g_ScratchPad.cells.halves[1] = g_ScratchPad.cells.halves[1] + 1;
            }
            i                            = 0;
            g_ScratchPad.cells.halves[0] = COORD_INT(SELF(Actor)->pos.x) + 2;
            g_ScratchEntryWord           = COORD_INT(SELF(Actor)->pos.y) - 1;
            for (; i < 3; i++) {
                if ((Area_CellGetCode(g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1]) & BYTE_MASK) ==
                    wanted_code) {
                    SELF(Actor)->direction = FACING_RIGHT;
                    return 1;
                }
                g_ScratchPad.cells.halves[1] = g_ScratchPad.cells.halves[1] + 1;
            }
        }
    }
    return 0;
}

/* func_801B544C */
MATCH bool Area_TryLeaderIdleAction(void) {
    bool found = false;
    s32  i;
    u8   index;

    index = g_Game.current->character_index;
    if (g_SaveData.characters[index].status & STATUS_CONFUSED) {
        return false;
    }
    if (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) {
        return false;
    }
    g_Game.current->u.field.step.unsigned_value++;
    if (g_Game.current->u.field.step.unsigned_value < 0xF1U) {
        return false;
    }
    g_Game.current->u.field.step.unsigned_value = 0;
    for (i = 1; i < g_Game.party_size; i++) {
        if (g_Game.members[i].u.field.mode.unsigned_value == 9) {
            found = true;
        }
    }
    if (!(found & BYTE_MASK)) {
        if RANDOM_MASK (1) {
            g_Game.current->u.field.mode.unsigned_value = 9;
            Script_Request(SELF(Actor)->direction);
            SELF(Actor)->timer       = 2;
            SELF(Actor)->header.mode = 6;
            ACTOR_CLEAR_STEP();
            return true;
        }
    }
    return false;
}
