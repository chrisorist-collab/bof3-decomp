/* area141: a second object, set off by its own .rodata. */
#include "area141_13.h"

/* Runs the area 141 cell-band scene: the two messages, the timed beat and the three bands the script retires. */
/* func_801F3D28 */
MATCH void Area_RyuDreamEvent(void) {
    u8* request;

    switch (g_SaveData.scene_event.step) {
        case 0:
            /* Wait for an open message to close, then unwind the event. */
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                Scene_SetupParty(5);
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 10:
            UI_MessageStartArea(MSG_AREA141_003);
            g_GameRequest                = GAME_REQUEST_MESSAGE;
            g_SaveData.scene_event_timer = 0;
            g_SaveData.scene_event.step  = 11;
            g_GameFlags |= AREA_WALK_BUSY_ALL;
            break;
        case 11:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_SaveData.scene_event.step = 12;
            }
            break;
        case 12:
            /* Hold the beat for 450 frames; any button skips to the cancel step. */
            if (++g_SaveData.scene_event_timer < 450) {
                if (g_PadStates[0].pressed != 0) {
                    g_SaveData.scene_event.step = 20;
                }
            } else {
                g_SaveData.scene_event.step = 13;
            }
            break;
        case 13:
            request = &g_GameRequest;
            if (*request == GAME_REQUEST_MESSAGE) {
                break;
            }
            UI_MessageStartArea(MSG_AREA141_004);
            *request = GAME_REQUEST_MESSAGE;
            Area_ScrollStartRoute(2);
            g_SaveData.scene_event.step = 14;
            break;
        case 14:
            /* The script releases the row-2 cell band and starts a 60-frame beat. */
            if (g_ScriptVars[0] == 1) {
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x7A);
                Area_CellSetRun(g_AreaRyuDreamCellRuns[2], 0);
                Area_CellSetRun(g_AreaRyuDreamCellRuns[3], 0);
                g_SaveData.scene_event_timer = 60;
                g_SaveData.scene_event.step  = 15;
            }
            break;
        case 15:
            /* The beat ends: recentre the camera scroll on the leader. */
            if (--g_SaveData.scene_event_timer == 0) {
                g_SaveData.scene_event.step = 16;
                g_AreaScrollTargetX         = g_Game.members[0].pos.x.fixed;
                g_AreaScrollTargetY         = g_Game.members[0].pos.y.fixed;
            }
            break;
        case 16:
            /* Wait for the scroll to stop, then latch the window mode and end. */
            if (g_AreaCameraMoving != 0) {
                break;
            }
            LOHU(g_UIMessageState.flags) |= FRONTEND_FLAG_MODE_LATCH;
            g_SaveData.scene_event.step = 20;
            break;
        case 20:
            /* Cancel: hand the field back and drop the three low flag bits. */
            Game_ClearScriptActive();
            g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step = 0;
            g_GameFlags &= ~AREA_WALK_BUSY_ALL;
            break;
        case 30:
            /* Retire the row-4 cell band, or cancel if a flag already retired it. */
            if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x7B) != 0) {
                g_SaveData.scene_event.step = 20;
                break;
            }
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x7B);
            Area_CellSetRun(g_AreaRyuDreamCellRuns[4], 0);
            Area_CellSetRun(g_AreaRyuDreamCellRuns[5], 0);
            g_SaveData.scene_event_timer = 60;
            g_SaveData.scene_event.step  = 31;
            break;
        case 40:
            /* Retire the row-6 cell band, or cancel if a flag already retired it. */
            if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x7C) != 0) {
                g_SaveData.scene_event.step = 20;
                break;
            }
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x7C);
            Area_CellSetRun(g_AreaRyuDreamCellRuns[6], 0);
            Area_CellSetRun(g_AreaRyuDreamCellRuns[7], 0);
            g_SaveData.scene_event_timer = 60;
            g_SaveData.scene_event.step  = 41;
            break;
        case 31:
        case 41:
            if (--g_SaveData.scene_event_timer == 0) {
                g_SaveData.scene_event.step = 20;
            }
            break;
        case 50:
            /* The script asks for the area scene mode; hold 60 frames first. */
            if (g_ScriptVars[0] != 1) {
                break;
            }
            g_AreaSceneMode              = 1;
            g_SaveData.scene_event_timer = 60;
            g_SaveData.scene_event.step  = 51;
            break;
        case 51:
            if (--g_SaveData.scene_event_timer != 0) {
                break;
            }
            g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step = 0;
            g_ScriptVars[0]++;
            break;
    }
}

/* Area_StartSceneTrigger */
/* Area_StartSceneTrigger */
/* func_801F4158 */
MATCH static u8 Area_StartSceneTrigger(u8 x, u8 y) {
    AREA_START_SCENE_TRIGGER(g_AreaRyuDreamTriggers, 2, 0x34);
}

/* func_801F4230 */
MATCH void Area_RyuDreamDispatchTrigger(Actor* actor) {
    switch (actor->message_id) {
        case 0xC000:
            Area_CellSetRun(g_AreaRyuDreamCellRuns[0], 0);
            Area_CellSetRun(g_AreaRyuDreamCellRuns[1], 0);
            break;
        case 0xC001:
            Game_SetScriptActive();
            Char_RebuildPartyStats();
            g_SaveData.scene_event.mode = 0x34;
            g_SaveData.scene_event.step = 0;
            break;
        case 0xC002:
            Game_SetScriptActive();
            g_SaveData.scene_event.mode = 0x34;
            g_SaveData.scene_event.step = 10;
            break;
    }
}

/* func_801F4300 */
MATCH void Area_CellSetRun(u8* table, u8 arg) {
    u8 count;
    u8 i;

    count = table[2] & 0x7F;
    if ((table[2] & 0x80) != 0) {
        for (i = 0; i < count; i++) {
            Area_CellSetCode(table[0] + i, table[1], (arg != 0) ? table[3] : table[4]);
        }
    } else {
        for (i = 0; i < count; i++) {
            Area_CellSetCode(table[0], table[1] + i, (arg != 0) ? table[3] : table[4]);
        }
    }
}

/* func_801F4400 */
MATCH static void Area_SpawnPairAnimated(void) {
    s32 first;
    s32 second;
    s32 first_index;
    s32 second_index;

    first       = Actor_FindFreeField();
    first_index = first & BYTE_MASK;
    if (first_index != GAME_NONE) {
        g_Actors[first_index].header.flags = ACTOR_FLAG_IN_USE;
        second                             = Actor_FindFreeField();
        second_index                       = second & BYTE_MASK;
        if (second_index == GAME_NONE) {
            g_Actors[first_index].header.flags = 0;
            return;
        }
        g_Actors[second_index].header.flags = ACTOR_FLAG_IN_USE;
        g_ScratchPad.cells.halves[0]        = (u8)first;
        Actor_SpawnPartyFromRecord(g_AreaRyuDreamPairAnimatedSpawns[0]);
        Script_Begin(107, 0);
        g_ScratchPad.cells.halves[0] = (u8)second;
        Actor_SpawnPartyFromRecord(g_AreaRyuDreamPairAnimatedSpawns[1]);
        Script_Begin(88, 0);
    }
}

/* func_801F4508 */
MATCH void Area_SpawnOneAnimated(void) {
    u8 slot;

    slot = Actor_FindFreeField();
    if (slot != GAME_NONE) {
        g_Actors[slot].header.flags  = ACTOR_FLAG_IN_USE;
        g_ScratchPad.cells.halves[0] = slot;
        Actor_SpawnPartyFromRecord(g_AreaRyuDreamSoloAnimatedSpawn);
        Script_Begin(3, 0);
    }
}

/* func_801F4584 */
MATCH void Area_SpawnPair(void) {
    s32 first;
    s32 second;
    s32 first_index;
    s32 second_index;

    first       = Actor_FindFreeField();
    first_index = first & BYTE_MASK;
    if (first_index != GAME_NONE) {
        g_Actors[first_index].header.flags = ACTOR_FLAG_IN_USE;
        second                             = Actor_FindFreeField();
        second_index                       = second & BYTE_MASK;
        if (second_index == GAME_NONE) {
            g_Actors[first_index].header.flags = 0;
            return;
        }
        g_Actors[second_index].header.flags = ACTOR_FLAG_IN_USE;
        g_ScratchPad.cells.halves[0]        = (u8)first;
        Actor_SpawnPartyFromRecord(g_AreaRyuDreamPairSpawns[0]);
        g_ScratchPad.cells.halves[0] = (u8)second;
        Actor_SpawnPartyFromRecord(g_AreaRyuDreamPairSpawns[1]);
    }
}

/* func_801F4674 */
MATCH void Area_SpawnPairFromRecord(void) {
    s32 first;
    s32 second;
    s32 first_index;
    s32 second_index;

    first       = Actor_FindFreeField();
    first_index = first & BYTE_MASK;
    if (first_index != GAME_NONE) {
        g_Actors[first_index].header.flags = ACTOR_FLAG_IN_USE;
        second                             = Actor_FindFreeField();
        second_index                       = second & BYTE_MASK;
        if (second_index == GAME_NONE) {
            g_Actors[first_index].header.flags = 0;
            return;
        }
        g_Actors[second_index].header.flags = ACTOR_FLAG_IN_USE;
        g_ScratchPad.cells.halves[0]        = (u8)first;
        Actor_SpawnFromRecord(g_AreaRyuDreamRecordPairSpawns[0]);
        g_ScratchPad.cells.halves[0] = (u8)second;
        Actor_SpawnFromRecord(g_AreaRyuDreamRecordPairSpawns[1]);
    }
}

/* func_801F4764 */
MATCH void Area_SpawnOne(void) {
    u8 slot;

    slot = Actor_FindFreeField();
    if (slot != GAME_NONE) {
        g_Actors[slot].header.flags  = ACTOR_FLAG_IN_USE;
        g_ScratchPad.cells.halves[0] = slot;
        Actor_SpawnFromRecord(g_AreaRyuDreamRecordSoloSpawn);
    }
}
