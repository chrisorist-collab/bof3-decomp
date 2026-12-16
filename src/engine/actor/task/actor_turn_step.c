/* The actor turn step and the area scripts that follow it. */
#include "engine/game/00/game_00.h"
#include "hooks/mods.h"
#include "platform/seams.h"

#define GAME_SELECTION_PAD_SIZE 4

/* func_801B2D00 */
MATCH s32 Actor_GetTurnStep(s32 target_facing) {
    s32 field;
    s32 facing;

    field = SELF(Actor)->direction;
    target_facing &= BYTE_MASK;
    facing = field & BYTE_MASK;
    if ((u32)field < target_facing) {
        field += 8;
        facing = field & BYTE_MASK;
    }
    if ((facing >= target_facing + 1) && (target_facing + 4 >= facing)) {
        return -1;
    }
    return 1;
}

/* func_801B2D54 */
MATCH void Actor_EndRoute(void) {
    if (Script_AnimStepOnce() & BYTE_MASK) {
        g_Game.current->u.field.mode.value = 0;
    }
}

/* func_801B2D90 */
MATCH void Actor_LeaderExamineRun(void) {
    Callback handler = g_ActorLeaderExamineStepHandlers[SELF(Actor)->header.step];

    handler();
    Script_AnimStepLoop();
}

/* Active selector record Actor_FindExamineRecord returns: four header bytes followed by a Chest
 * record (also read as a 16-bit key halfword for area/message examine records). */
typedef struct GameSelection {
    u8 pad_00[GAME_SELECTION_PAD_SIZE];

    union {
        Chest chest;
        u16   raw;
        s16   signed_raw;
    } key;
} GameSelection;

/* func_801B2DDC */
MATCH void Actor_LeaderExamineStart(void) {
    Actor          rec;
    Actor*         state;
    Actor*         work;
    GameSelection* sel;
    AreaLoad*      base;
    u8**           list;
    u8*            entry;
    s16            value;
    u8             type;
    u16            result;

    sel = Actor_FindExamineRecord();
    if (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) {
        Actor_RequestRoute(SELF(Actor)->direction);
    } else {
        work = SELF(Actor);
        Script_Request(((work->direction >> 1) + 0x10));
    }
    Psx_ActorExamineNullOrContinue(sel, MSG_SYSTEM_000, &g_GameRequest, GAME_REQUEST_MESSAGE, &SELF(Actor)->header.step,
                                   -1, UI_MessageRequest);
    value = sel->key.signed_raw;
    if (((value & 0x8000) != 0) && ((type = sel->key.chest.item_type) != GAME_NONE)) {
        switch (type) {
            case 0:
                UI_MessageRequest(value & 0xFFF);
                break;
            case 1:
                UI_MessageStartArea(value & 0xFFF);
                break;
            case 2:
                rec.callback_index = GAME_NONE;
                base               = g_AreaLoads[LOHU(g_GameArea.area_id)];
                list               = base->setup_lists;
                entry              = list[sel->key.raw & 0xFFF];
                g_CurrentActor     = &rec;
                Area_RunSetupRecords(entry);
                result = rec.message_id;
                if (result != 0xFFFF) {
                    UI_MessageStartArea(result & 0xFFF);
                }
                g_Game.current->u.field.type  = g_CurrentActor->callback_index;
                state                         = SELF(Actor);
                g_Game.current->u.field.value = sel->key.raw;
                state->header.step++;
        }
        SELF(Actor)->header.step++;
    } else {
        UI_MessageRequest(MSG_SYSTEM_000);
    }
    g_GameRequest = GAME_REQUEST_MESSAGE;
    SELF(Actor)->header.step++;
}

/* func_801B2FC8 */
MATCH void Actor_LeaderExamineChest(void) {
    GameSelection* sel;
    u8*            marks;
    u8*            item;
    s32            marked;
    s32            resource;
    s32            i;

    if (g_GameRequest == GAME_REQUEST_IDLE) {
        sel = Actor_FindExamineRecord();
        Psx_ActorExamineNullOrContinue(sel, 1, &g_GameRequest, GAME_REQUEST_MESSAGE, &SELF(Actor)->header.step, 2,
                                       UI_MessageRequest);
        marks    = (u8*)&g_ChestFlags;
        marked   = SYS_TestFlag(marks, sel->key.chest.memory);
        resource = 1;
        if (marked == 0) {
            if (sel->key.chest.item_type == GAME_NONE) {
                g_ChestsOpened += 1;
                if (sel->key.chest.memory != GAME_NONE) {
                    SYS_SetFlag(marks, sel->key.chest.memory);
                }
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                Game_RewardZenny(HOOK_VALUE(HOOK_REWARD_ZENNY, (sel->key.raw >> 8) * 0x28, SOURCE_CHEST));
                goto state;
            }
            item = Item_GetRecord(sel->key.chest.item_type, sel->key.raw >> 8);
            for (i = 0; i < 12; i++) {
                g_TextVariables[0][i] = item[i];
            }
            g_TextVariableNameEnd[0] = 0;
            if (Item_Add(
                    sel->key.chest.item_type, sel->key.raw >> 8,
                    HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_CHEST, sel->key.chest.item_type, sel->key.raw >> 8),
                    0) &
                BYTE_MASK) {
                if (sel->key.chest.memory != GAME_NONE) {
                    SYS_SetFlag(g_ChestFlags, sel->key.chest.memory);
                    g_ChestsOpened += 1;
                }
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                resource = 2;
            } else {
                resource = 3;
            }
        }
        UI_MessageRequest(resource);
    state:
        g_GameRequest            = GAME_REQUEST_MESSAGE;
        SELF(Actor)->header.step = 2;
    }
}

/* func_801B315C */
MATCH void Actor_LeaderExamineEnd(void) {
    if (g_GameRequest == GAME_REQUEST_IDLE) {
        if (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) {
            Actor_RequestRoute(SELF(Actor)->direction);
        } else {
            Script_Request(SELF(Actor)->direction);
        }
        SELF(Actor)->header.mode = 1;
        ACTOR_CLEAR_STEP();
    }
}

/* func_801B31F0 */
MATCH void Actor_LeaderExamineRecord(void) {
    Actor record;
    u8    type;

    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        type                  = g_Game.current->u.field.type;
        record.callback_index = type;
        record.message_id     = g_Game.current->u.field.value;
        if (type != GAME_NONE) {
            Game_ScenarioDispatchRecord(&record);
        }
        SELF(Actor)->header.step = 2;
    }
}
