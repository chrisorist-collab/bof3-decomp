/* The scenario dispatch. */
#include "engine/game/00/game_00.h"

#define FAIRY_ACTIVE_THRESHOLD_COUNT 10

/* func_801C1E3C */
MATCH void Game_ScenarioDispatch(s32 handler_index) {
    /* Native builds skip scenario 0, whose dispatch table retail leaves NULL. */
    PORT(if (g_ScenarioState.scenario_id == 0) return;)
    g_ScenarioDispatchHandlers[g_ScenarioState.scenario_id][handler_index & BYTE_MASK]();
}

/* func_801C1E88 */
MATCH static void Game_CountEmptyFairyRooms(s32 key, s32* counter) {
    s32 room_index;
    s32 outer;
    s32 total;
    s32 inner;
    s32 next;
    s32 val;

    total = 0;
    outer = 0;
    val   = 4;
    key &= BYTE_MASK;
    room_index = 0;
    do {
        if ((g_FairyRooms[room_index] == val) && (g_FairyRooms[1 + room_index] == key)) {
            next  = outer + 1;
            inner = 0;
            do {
                if ((((u8*)g_SaveData.fairy_jobs)[inner] != 0) && (((u8*)g_SaveData.fairy_jobs)[inner + 1] == next)) {
                    total += 1;
                }
                inner += FAIRY_JOB_STRIDE;
            } while (inner < FAIRY_JOB_COUNT * FAIRY_JOB_STRIDE);
        }
        outer += 1;
        room_index += 8;
    } while (outer < 8);
    if (!(total & BYTE_MASK)) {
        *counter += 1;
    }
}

/* func_801C1F4C */
MATCH static void Game_TickEmptyFairyRoomTimers(s32 key) {
    s8* counter;
    s32 step;
    s32 outer;
    s32 next;
    s32 total;
    s32 inner;

    outer = 0;
    key &= BYTE_MASK;
    counter = &g_SaveData.scene_state.scenario_id;
    step    = 0;
    do {
        total = 0;
        if ((g_FairyRooms[step] == key) && (g_FairyRoomLevels[step] != 0)) {
            next  = outer + 1;
            inner = 0;
            do {
                if ((((u8*)g_SaveData.fairy_jobs)[inner] != 0) && (((u8*)g_SaveData.fairy_jobs)[inner + 1] == next)) {
                    total += 1;
                }
                inner += FAIRY_JOB_STRIDE;
            } while (inner < FAIRY_JOB_COUNT * FAIRY_JOB_STRIDE);
            if (!(total & BYTE_MASK)) {
                *(s32*)(counter + 0xED4) = *(s32*)((u8*)&g_FairyRoomTimers + step) + 1;
            }
        }
        counter += 8;
        outer += 1;
        step += 8;
    } while (outer < 8);
}

/* func_801C2018 */
MATCH void Game_UpdatePostBattleProgress(void) {
    s32 selected_record_count;
    s32 type_10_count;
    s32 record_type_11;
    s32 record_type_10;
    s32 counter_threshold;
    s32 record_byte_offset;
    u8* input_bits;
    s32 bit_index;
    u8* status_byte_ptr;
    u8* counter_word;
    u8  record_type;
    u8  selector_thresholds[FAIRY_ACTIVE_THRESHOLD_COUNT];
    u8* party_state;
    u8* gate_byte_ptr;

    memcpy(selector_thresholds, s_FairyConstructionThresholds, sizeof(selector_thresholds));
    input_bits  = g_MastersMet;
    party_state = PARTY_FAIRY_EVENT_BASE();
    if ((SYS_TestFlag(input_bits, 4U) != 0) && (SYS_TestFlag(input_bits + 3, 4U) == 0) &&
        (PARTY_FAIRY_EVENT_COUNTER(party_state) < 30U)) {
        PARTY_FAIRY_EVENT_COUNTER(party_state) = (PARTY_FAIRY_EVENT_COUNTER(party_state) + 1);
    }
    if (g_ScenarioState.scenario_id >= SCENARIO_ADULT_DAUNA) {
        bit_index     = 246;
        gate_byte_ptr = &g_SaveData.fairy_job_progress;
        if (*gate_byte_ptr != 0) {
            record_type_10 = 0xA;
            record_type_11 = 0xB;
            counter_word   = gate_byte_ptr - 0x1B;
        scan_loop:
            if (SYS_TestFlag(&g_SaveData.scene_event_flags, bit_index) == 0) {
                type_10_count         = 0;
                selected_record_count = 0;
                for (record_byte_offset = 0; record_byte_offset < FAIRY_JOB_COUNT * FAIRY_JOB_STRIDE;
                     record_byte_offset += FAIRY_JOB_STRIDE) {
                    if (((u8*)g_SaveData.fairy_jobs)[record_byte_offset] != 0) {
                        record_type = ((u8*)g_SaveData.fairy_jobs)[record_byte_offset + 1];
                        if (record_type == record_type_10) {
                            type_10_count += 1;
                        } else if (record_type == record_type_11) {
                            selected_record_count += 1;
                        }
                    }
                }
                if ((bit_index == 246) || (bit_index == 249) || (bit_index == 252)) {
                    selected_record_count = type_10_count;
                }
                if ((u8)selected_record_count != 0) {
                    *(u32*)counter_word = (*(u32*)counter_word + 1);
                    if ((bit_index == 246) || (bit_index == 249) || (bit_index == 252)) {
                        counter_threshold = (s8)selector_thresholds[bit_index - 0xF6u] - g_FairyJobSum;
                    } else {
                        counter_threshold = (s8)selector_thresholds[bit_index - 0xF6u] - counter_word[0x1E];
                    }
                    CLAMP_MIN(counter_threshold, 5);
                    if (*(u32*)counter_word >= counter_threshold) {
                        SYS_SetFlag(counter_word - 0x680, bit_index);
                        *(u32*)counter_word = 0U;
                    }
                }
            } else {
                bit_index += 1;
                if (bit_index < 256) {
                    goto scan_loop;
                }
            }
            status_byte_ptr = &g_SaveData.fairy_culture;
            if (*status_byte_ptr < 7U) {
                Game_CountEmptyFairyRooms(1, (s32*)(status_byte_ptr - 0xC));
            }
            if (*(u8*)(&g_SaveData.fairy_job_progress) < 0xAU) {
                Game_CountEmptyFairyRooms(0, (s32*)(status_byte_ptr - 8));
            }
            Game_TickEmptyFairyRoomTimers(5);
            Game_TickEmptyFairyRoomTimers(0xB);
        }
    }
    if ((SYS_TestFlag(g_SaveData.scene_event_flags, 245U) == 0) && (g_FairyCulture >= 4U)) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 245U);
    }
}

/* func_801C22D8 */
MATCH void Game_PartyFaceSceneCamera(void) {
    s32    dx;
    s32    dy;
    Actor* work;

    if (g_GameRequest != GAME_REQUEST_SCENE_CAMERA) {
        SELF(Actor)->header.mode = 1;
        return;
    }
    work = SELF(Actor);
    dx   = g_Game.indicator.pos.x.fixed - work->pos.x.fixed;
    dy   = g_Game.indicator.pos.y.fixed - work->pos.y.fixed;
    if (dx < 0 && dy < 0) {
        work->direction = FACING_UP_LEFT;
    } else if (dx > 0 && dy > 0) {
        SELF(Actor)->direction = FACING_DOWN_RIGHT;
    } else if (dx < 0 && dy > 0) {
        SELF(Actor)->direction = FACING_DOWN_LEFT;
    } else if (dx > 0 && dy < 0) {
        SELF(Actor)->direction = FACING_UP_RIGHT;
    } else if (dx > 0 && dy == 0) {
        SELF(Actor)->direction = FACING_RIGHT;
    } else if (dx < 0 && dy == 0) {
        SELF(Actor)->direction = FACING_LEFT;
    } else if (dx == 0) {
        if (dy > 0) {
            SELF(Actor)->direction = FACING_DOWN;
        } else if (dy < 0) {
            SELF(Actor)->direction = FACING_UP;
        }
    }
    Script_Request(SELF(Actor)->direction);
}
