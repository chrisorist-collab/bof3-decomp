#ifndef PLCHAR_FAMILY_H
#define PLCHAR_FAMILY_H

#include "game.h"
#include "hooks/mods.h"

/* The two route directions a character program turns between; an image that turns between other directions defines both before including this file. */
#ifndef CHARACTER_FACING_AWAY
  #define CHARACTER_FACING_AWAY FACING_DOWN
  #define CHARACTER_FACING_BACK FACING_RIGHT
#endif

/* Runs one route step's script: when the facing index has reached the direction byte, it selects the script id for the turn (0x40 at the back facing, 0x41 at the away facing) and advances the task state. */
#define CHAR_RUN_STEP_SCRIPT(FACING_SCRIPT_40, FACING_SCRIPT_41)        \
    CHAR_RUN_STEP_CASES(FACING_SCRIPT_40, 0x40, FACING_SCRIPT_41, 0x41)

/* The same step with the two switch cases written in the given order: a member whose retail switch tests the 0x41 facing first passes the 0x41 case first. */
#define CHAR_RUN_STEP_CASES(FIRST_FACING, FIRST_SCRIPT, SECOND_FACING, SECOND_SCRIPT)        \
    if (SELF(Actor)->direction == SELF(Actor)->vars[0]) {                                    \
        switch (SELF(Actor)->direction) {                                                    \
            case FIRST_FACING:                                                               \
                Script_Request(FIRST_SCRIPT);                                                \
                break;                                                                       \
            case SECOND_FACING:                                                              \
                Script_Request(SECOND_SCRIPT);                                               \
                break;                                                                       \
        }                                                                                    \
        SELF(Actor)->header.step++;                                                          \
    } else {                                                                                 \
        SELF(Actor)->timer--;                                                                \
        if (SELF(Actor)->timer == 0) {                                                       \
            SELF(Actor)->timer     = 2;                                                      \
            SELF(Actor)->direction = SELF(Actor)->direction + SELF(Actor)->param.turn_delta; \
            SELF(Actor)->direction &= 7;                                                     \
            Script_Request(SELF(Actor)->direction);                                          \
        }                                                                                    \
    }

/* Starts the character's walk route: picks the direction away from the work record's current route index with the resident selector (Actor_GetTurnStep), stores it in the direction byte at +0x03, arms the step timer at +0x09 and advances the task state at +0x02. */
#define CHAR_START_TURN(FACING_BACK, FACING_AWAY)                                                \
    if (abs(SELF(Actor)->direction - FACING_BACK) > abs(SELF(Actor)->direction - FACING_AWAY)) { \
        SELF(Actor)->param.turn_delta = Actor_GetTurnStep(FACING_AWAY);                          \
        SELF(Actor)->vars[0]          = FACING_AWAY;                                             \
    } else {                                                                                     \
        SELF(Actor)->param.turn_delta = Actor_GetTurnStep(FACING_BACK);                          \
        SELF(Actor)->vars[0]          = FACING_BACK;                                             \
    }                                                                                            \
    SELF(Actor)->timer = 2;                                                                      \
    SELF(Actor)->header.step++

/* Runs this image's turn preparation, requests the script of the character's current facing and sets the task to state 0xB, step 1. */
#define CHAR_START_FACING_TURN(PREPARE)                      \
    PREPARE();                                               \
    Script_Request((SELF(Actor)->direction - 1) / 2 + 0x42); \
    SELF(Actor)->counter = 0xB;                              \
    SELF(Actor)->vars[0] = 1

/* Chooses a direction and requests its script. */
/* PlChar_FaceFreeDirection (plp016 0x801CF7B4, plp026 0x801CFBD8, plp056 0x801CF9DC, plp267 0x801CEEB0, plp467
 * 0x801CE8D4, plp567 0x801CECB4, plp678 0x801CE6B8) */
#define CHAR_FACE_FREE_DIRECTION(CHECK, PREPARE)                                  \
    u8 direction;                                                                 \
                                                                                  \
    direction = SELF(Actor)->direction;                                           \
    if (!(direction & 1)) {                                                       \
        SELF(Actor)->direction = (direction - 1) & 7;                             \
        if (!(CHECK() & BYTE_MASK)) {                                             \
            SELF(Actor)->direction = (SELF(Actor)->direction + 2) & 7;            \
            if (!(CHECK() & BYTE_MASK)) {                                         \
                SELF(Actor)->direction = (SELF(Actor)->direction - 2) & 7;        \
            }                                                                     \
        }                                                                         \
    }                                                                             \
    PREPARE();                                                                    \
    Script_Request((((s32)(SELF(Actor)->direction - 1) / 2) + 0x42) & BYTE_MASK); \
    SELF(Actor)->param.value = 0;                                                 \
    SELF(Actor)->counter     = 0xB;                                               \
    SELF(Actor)->vars[0]     = 1

/* Probes facing clearance for the character's free-direction choice; sets SELF(Actor)->rotation to 0 when blocked. */
#define CHAR_PROBE_FACING_CLEARANCE(dist, x, y)                                                                        \
    {                                                                                                                  \
        SELF(Actor)->rotation = 1;                                                                                     \
        x                     = SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[FACING_RIGHT].x;                        \
        y                     = SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[FACING_RIGHT].y;                        \
        dist                  = Area_HeightReadStep(x, y, FACING_RIGHT);                                               \
        if (g_ScratchPad.cells.bytes[0] != 0 && dist >= 65 && COORD_INT(SELF(Actor)->pos.z) < Area_HeightRead(x, y)) { \
            SELF(Actor)->rotation = 0;                                                                                 \
        }                                                                                                              \
        x    = SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[FACING_DOWN].x;                                          \
        y    = SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[FACING_DOWN].y;                                          \
        dist = Area_HeightReadStep(x, y, FACING_DOWN);                                                                 \
        if (g_ScratchPad.cells.bytes[0] != 0 && dist >= 65 && COORD_INT(SELF(Actor)->pos.z) < Area_HeightRead(x, y)) { \
            SELF(Actor)->rotation = 0;                                                                                 \
        }                                                                                                              \
    }

/* Turns an even facing one step back, probes the clearance ahead and requests the script of the facing the character now holds, then advances the step. */
/* func_801CF750 (plp015), func_801CEE4C (plp257), func_801CE870 (plp457), func_801CF37C (plp056), func_801CE654 (plp567 and plp578), func_801CFB74 (plp025) */
#define CHAR_START_FREE_FACING                            \
    s16 dist;                                             \
    s32 x;                                                \
    s32 y;                                                \
    u8  direction;                                        \
                                                          \
    direction = SELF(Actor)->direction;                   \
    if (!(direction & 1)) {                               \
        SELF(Actor)->direction = (direction - 1) & 7;     \
    }                                                     \
    CHAR_PROBE_FACING_CLEARANCE(dist, x, y)               \
    Script_Request((SELF(Actor)->direction >> 1) + 0x42); \
    SELF(Actor)->header.step++

void PlChar_SpawnActor(u8 type, s32 x, s32 y);

#define CHAR_CELL_CODE_BLOCKS_CHARACTER(cell)                                           \
    ((u8)((cell) + 0x10) < 2 || ((cell) & BYTE_MASK) == 0xF4 || (u8)((cell) + 0xA) < 2)

#define CHAR_PROBE_CELL_CODE(CALLEE)                                                                                  \
    s32 cell;                                                                                                         \
    s32 i;                                                                                                            \
    u32 roll;                                                                                                         \
    u8* record;                                                                                                       \
                                                                                                                      \
    cell = Area_CellGetCode(x, y);                                                                                    \
    if ((u8)(cell + 0x10) < 2 || (cell & BYTE_MASK) == 0xF4) {                                                        \
        CALLEE(0, x, y, cell & BYTE_MASK);                                                                            \
        if ((RANDOM_MASK(7)) >= 6) {                                                                                  \
            CALLEE(4, x, y, cell & BYTE_MASK);                                                                        \
        }                                                                                                             \
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 11));                                                                   \
        return 1;                                                                                                     \
    }                                                                                                                 \
    if ((u8)(cell + 0xA) < 2) {                                                                                       \
        CALLEE(0, x, y, cell & BYTE_MASK);                                                                            \
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 11));                                                                   \
        roll = RANDOM_MASK(0xF);                                                                                      \
        if (roll < 7) {                                                                                               \
            CALLEE(3, x, y, cell & BYTE_MASK);                                                                        \
            record = Item_GetRecord(ITEM_CATEGORY_ITEM, ITEM_BERRIES);                                                \
            for (i = 0; i < 12; i++) {                                                                                \
                g_TextVariables[0][i] = record[i];                                                                    \
            }                                                                                                         \
            g_TextVariableNameEnd[0] = 0;                                                                             \
            if (Item_Add(ITEM_CATEGORY_ITEM, ITEM_BERRIES,                                                            \
                         HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_FORAGE, ITEM_CATEGORY_ITEM, ITEM_BERRIES), 0) & \
                BYTE_MASK) {                                                                                          \
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));                                                            \
                UI_MessageRequest(MSG_SYSTEM_FOUND_ITEM);                                                             \
            } else {                                                                                                  \
                UI_MessageRequest(MSG_SYSTEM_FOUND_ITEM_NO_ROOM);                                                     \
            }                                                                                                         \
            SELF(Actor)->param.value = 2;                                                                             \
        } else if (roll >= 12) {                                                                                      \
            CALLEE(2, x, y, cell & BYTE_MASK);                                                                        \
            Party_FlashDamage(PARTY_DAMAGE_COLOR_RED);                                                                \
            Char_HPLose(1, g_Game.current->chr.character_id);                                                         \
            UI_MessageRequest(MSG_SYSTEM_STUNG_BY_CATERPILLAR);                                                       \
            g_GameRequest            = GAME_REQUEST_MESSAGE;                                                          \
            SELF(Actor)->param.value = 1;                                                                             \
        }                                                                                                             \
        g_GameRequest = GAME_REQUEST_MESSAGE;                                                                         \
        return 1;                                                                                                     \
    }                                                                                                                 \
    return 0;

#define CHAR_LAUNCH_SCRIPT_PC 10

enum {
    PLCHAR_ROUTE_STEPS              = 3,
    PLCHAR_WALK_INTERACT_STEPS      = 3,
    PLCHAR_SPAWN_TURN_STEPS         = 2,
    PLCHAR_GARR_FIELD_STEPS         = 2,
    PLCHAR_ROUTE_MODES              = 3,
    PLCHAR_CHARACTER_MODES          = 3,
    PLCHAR_LINK_SLOT_STEPS          = 3,
    PLCHAR_PERSONAL_ACTION_STEPS    = 2,
    PLCHAR_PERSONAL_ACTION_SUBSTEPS = 5,
    PLCHAR_FACING_TURN_SUBSTEPS     = 3,
};

/* func_801CF148 (plp478), func_801CF528 (plp578), func_801CF724 (plp278), func_801CF724 (plp27a), func_801CF744
   (plp457), func_801CF940 (plp247), func_801CFD20 (plp257), func_801CFFD4 (plp678), func_801D01F0 (plp467),
   func_801D05D0 (plp567), func_801D07CC (plp267) */
s32 PlChar_CheckFacingCell(void);
/* func_801CF184 (plp349), func_801CF1A4 (plp678), func_801CF3C0 (plp467), func_801CF7A0 (plp567), func_801CF99C (plp267), func_801CFEAC (plp034), func_801D02A0 (plp016), func_801D04C8 (plp056), func_801D06C4 (plp026) */
s32 PlChar_CheckFacingBlocked(void);
s32 PlChar_PickUpCell(s16 x, s16 y);

/* Probes the cell one facing step (doubled) from the indexed route record for a party member. */
#define PLCHAR_CHECK_FACING_FOLLOWER(index)                                                                     \
    {                                                                                                           \
        s32 i;                                                                                                  \
        s32 x = g_SpawnedActors[index].pos.x.fixed + g_FacingStepOffsets[SELF(Actor)->direction].x * 2;         \
        s32 y = g_SpawnedActors[index].pos.y.fixed + g_FacingStepOffsets[SELF(Actor)->direction].y * 2;         \
        for (i = 1; i < g_PartySize; i++) {                                                                     \
            if (Actor_IsInRange(x, y, COORD_INT(g_SpawnedActors[index].pos.z), 1, (Actor*)&g_Game.members[i]) & \
                BYTE_MASK) {                                                                                    \
                return 1;                                                                                       \
            }                                                                                                   \
        }                                                                                                       \
        return 0;                                                                                               \
    }

extern PORT(const) Callback g_PlCharRyuRouteModeStepHandlers[PLCHAR_ROUTE_STEPS];
extern PORT(const) Callback g_PlCharWalkInteractStepHandlers[PLCHAR_WALK_INTERACT_STEPS];
extern PORT(const) Callback g_PlCharNinaRouteStepHandlers[PLCHAR_ROUTE_STEPS];
extern PORT(const) Callback g_PlCharSpawnedActorTurnStepHandlers[PLCHAR_SPAWN_TURN_STEPS];
extern PORT(const) Callback g_PlCharGarrRouteStepHandlers[PLCHAR_ROUTE_STEPS];
extern PORT(const) Callback g_PlCharGarrFieldTaskStepHandlers[PLCHAR_GARR_FIELD_STEPS];
extern PORT(const) Callback g_PlCharRouteModeHandlers[PLCHAR_ROUTE_MODES];
extern PORT(const) Callback g_PlCharCharacterModeHandlers[PLCHAR_CHARACTER_MODES];
extern PORT(const) Callback g_PlCharMomoRouteStepHandlers[PLCHAR_ROUTE_STEPS];
extern PORT(const) Callback g_PlCharLinkSlotStepHandlers[PLCHAR_LINK_SLOT_STEPS];
extern PORT(const) Callback g_PlCharPecoRouteStepHandlers[PLCHAR_ROUTE_STEPS];
extern PORT(const) Callback g_PlCharPersonalActionStepHandlers[PLCHAR_PERSONAL_ACTION_STEPS];
extern PORT(const) Callback g_PlCharPersonalActionSubStepHandlers[PLCHAR_PERSONAL_ACTION_SUBSTEPS];
extern PORT(const) Callback g_PlCharFacingTurnSubStepHandlers[PLCHAR_FACING_TURN_SUBSTEPS];
extern PORT(const) Callback g_PlCharReiRouteStepHandlers[PLCHAR_ROUTE_STEPS];
extern PORT(const) Callback g_PlCharRyuAdultRouteStepHandlers[PLCHAR_ROUTE_STEPS];
extern PORT(const) Callback g_PlCharNinaAdultRouteStepHandlers[PLCHAR_ROUTE_STEPS];

/* The retail caller passes the cue word unmasked (the delay slot holds the add, not a zero-extend), so this unit sees the resident dispatcher's argument as a full word. */

#define PLCHAR_START_PERSONAL_SWING(check_step)                                   \
    u8 direction;                                                                 \
    direction = SELF(Actor)->direction;                                           \
    if (!(direction & 1)) {                                                       \
        SELF(Actor)->direction = (direction - 1) & 7;                             \
        if (!((check_step)() & BYTE_MASK)) {                                      \
            SELF(Actor)->direction = (SELF(Actor)->direction + 2) & 7;            \
            if (!((check_step)() & BYTE_MASK)) {                                  \
                SELF(Actor)->direction = (SELF(Actor)->direction - 2) & 7;        \
            }                                                                     \
        }                                                                         \
    }                                                                             \
    SND_PlaySectionSE(SELF(Actor)->script_section);                               \
    Script_Request((((s32)(SELF(Actor)->direction - 1) / 2) + 0x42) & BYTE_MASK); \
    SELF(Actor)->param.value = 0;                                                 \
    SELF(Actor)->vars[3]     = 0;                                                 \
    SELF(Actor)->counter     = 8;                                                 \
    SELF(Actor)->vars[0]     = 1

#endif
