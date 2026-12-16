/* area049: one source file; the bytes show no boundary inside this image. */
#include "area049_14.h"
#include "overlays/area/shared/Area_FindTriggerBox.h"

#define AREA049_EXITS_BYTES           96
#define AREA049_UNK_2_C_BYTES         64
#define AREA049_SETUP_STREAM_BYTES    1888
#define AREA049_SCRIPT_0_BYTES        4
#define AREA049_SCRIPT_1_BYTES        24
#define AREA049_SCRIPT_2_BYTES        80
#define AREA049_SCRIPT_3_BYTES        20
#define AREA049_SCRIPT_4_BYTES        28
#define AREA049_SCRIPT_5_BYTES        28
#define AREA049_SCRIPT_6_BYTES        4
#define AREA049_SCRIPT_7_BYTES        80
#define AREA049_SCRIPT_8_BYTES        52
#define AREA049_SCRIPT_9_BYTES        112
#define AREA049_SCRIPT_10_BYTES       96
#define AREA049_SCRIPT_11_BYTES       40
#define AREA049_SCRIPT_12_BYTES       12
#define AREA049_SCRIPT_13_BYTES       4
#define AREA049_SCRIPT_14_BYTES       4
#define AREA049_SCRIPT_15_BYTES       8
#define AREA049_SCRIPT_16_BYTES       8
#define AREA049_SCRIPT_17_BYTES       4
#define AREA049_SCRIPT_18_BYTES       4
#define AREA049_SCRIPT_19_BYTES       4
#define AREA049_SCRIPTS_COUNT         20
#define AREA049_SCRIPT_14_0_BYTES     8
#define AREA049_SCRIPT_14_1_BYTES     8
#define AREA049_SCRIPT_14_2_BYTES     8
#define AREA049_SCRIPT_14_3_BYTES     8
#define AREA049_SCRIPT_14_4_BYTES     8
#define AREA049_SCRIPT_14_5_BYTES     8
#define AREA049_SCRIPT_14_6_BYTES     8
#define AREA049_SCRIPT_14_7_BYTES     8
#define AREA049_SCRIPT_14_8_BYTES     4
#define AREA049_SCRIPT_14_9_BYTES     4
#define AREA049_SCRIPT_14_10_BYTES    8
#define AREA049_SCRIPT_14_11_BYTES    8
#define AREA049_SCRIPT_14_12_BYTES    8
#define AREA049_SCRIPT_14_13_BYTES    8
#define AREA049_SCRIPT_14_14_BYTES    8
#define AREA049_SCRIPT_14_15_BYTES    96
#define AREA049_SCRIPT_14_16_BYTES    80
#define AREA049_SCRIPT_14_17_BYTES    52
#define AREA049_SCRIPT_14_18_BYTES    4
#define AREA049_SCRIPT_14_19_BYTES    4
#define AREA049_SCRIPT_14_20_BYTES    4
#define AREA049_SCRIPT_14_21_BYTES    4
#define AREA049_SCRIPT_14_22_BYTES    4
#define AREA049_SCRIPT_14_23_BYTES    4
#define AREA049_SCRIPT_14_24_BYTES    148
#define AREA049_SCRIPT_14_25_BYTES    108
#define AREA049_SCRIPT_14_26_BYTES    180
#define AREA049_SCRIPT_14_27_BYTES    204
#define AREA049_SCRIPT_14_28_BYTES    108
#define AREA049_SCRIPT_14_29_BYTES    112
#define AREA049_SCRIPT_14_30_BYTES    68
#define AREA049_SCRIPT_14_31_BYTES    68
#define AREA049_SCRIPT_14_32_BYTES    68
#define AREA049_SCRIPT_14_33_BYTES    28
#define AREA049_SCRIPT_14_34_BYTES    76
#define AREA049_SCRIPT_14_35_BYTES    160
#define AREA049_SCRIPT_14_36_BYTES    44
#define AREA049_SCRIPT_14_37_BYTES    100
#define AREA049_SCRIPT_14_38_BYTES    88
#define AREA049_SCRIPT_14_39_BYTES    36
#define AREA049_SCRIPT_14_40_BYTES    12
#define AREA049_SCRIPT_14_41_BYTES    12
#define AREA049_SCRIPT_14_42_BYTES    12
#define AREA049_SCRIPT_14_43_BYTES    8
#define AREA049_SCRIPT_14_44_BYTES    8
#define AREA049_SCRIPT_14_45_BYTES    12
#define AREA049_SCRIPT_14_46_BYTES    12
#define AREA049_SCRIPT_14_47_BYTES    12
#define AREA049_SCRIPT_14_48_BYTES    52
#define AREA049_SCRIPT_14_49_BYTES    44
#define AREA049_SCRIPT_14_50_BYTES    12
#define AREA049_SCRIPT_14_51_BYTES    52
#define AREA049_SCRIPT_14_52_BYTES    44
#define AREA049_SCRIPT_14_53_BYTES    12
#define AREA049_SCRIPT_14_54_BYTES    28
#define AREA049_SCRIPT_14_55_BYTES    4
#define AREA049_SCRIPT_14_56_BYTES    4
#define AREA049_SCRIPT_14_57_BYTES    4
#define AREA049_SCRIPT_14_58_BYTES    4
#define AREA049_SCRIPT_14_59_BYTES    4
#define AREA049_SCRIPTS_14_COUNT      60
#define AREA049_CAMERA_SCRIPT_0_BYTES 20
#define AREA049_CAMERA_SCRIPT_1_BYTES 16
#define AREA049_CAMERA_SCRIPT_2_BYTES 16
#define AREA049_CAMERA_SCRIPT_3_BYTES 24
#define AREA049_CAMERA_SCRIPTS_COUNT  4
#define AREA049_SETUP_CHAIN_0_BYTES   16
#define AREA049_SETUP_CHAIN_1_BYTES   24
#define AREA049_SETUP_CHAIN_2_BYTES   28
#define AREA049_SETUP_CHAIN_3_BYTES   12
#define AREA049_SETUP_CHAIN_4_BYTES   16
#define AREA049_SETUP_CHAIN_5_BYTES   16
#define AREA049_SETUP_CHAIN_6_BYTES   16
#define AREA049_SETUP_CHAIN_7_BYTES   16
#define AREA049_SETUP_CHAIN_8_BYTES   16
#define AREA049_SETUP_CHAIN_9_BYTES   16
#define AREA049_SETUP_CHAIN_10_BYTES  16
#define AREA049_SETUP_CHAIN_11_BYTES  32
#define AREA049_SETUP_CHAIN_12_BYTES  32
#define AREA049_SETUP_CHAIN_13_BYTES  32
#define AREA049_SETUP_CHAIN_14_BYTES  16
#define AREA049_SETUP_CHAIN_15_BYTES  16
#define AREA049_SETUP_CHAIN_16_BYTES  28
#define AREA049_SETUP_CHAIN_17_BYTES  16
#define AREA049_SETUP_CHAIN_18_BYTES  16
#define AREA049_SETUP_CHAIN_19_BYTES  24
#define AREA049_SETUP_CHAIN_20_BYTES  16
#define AREA049_SETUP_CHAIN_21_BYTES  24
#define AREA049_SETUP_LISTS_COUNT     22
#define AREA049_DEF_TARGET_0_COUNT    72
#define AREA049_DEF_ROWS_COUNT        1
#define AREA049_STEPS_COUNT           23

/* func_801F2C04 */
MATCH static void Area_AnswerPickMessageFlag59(void) {
    s8 sel;

    sel                      = g_UIMessageChoice;
    g_UIMessageState.request = g_AreaPlantChoiceMessages[sel];
    if (sel == 0) {
        SYS_SetFlag(g_SceneFlags, 59);
    }
}

/* func_801F2C54 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageAnswerSetFromAnswerMessages.inc.c"

/* func_801F2C80 */
MATCH static void Area_MoveEventFlag2To3(void) {
    SYS_ClearFlag(g_SaveData.scene_event_flags, 2U);
    SYS_SetFlag(g_SaveData.scene_event_flags, 3U);
}

void Area_MoveEventFlag2To3(void); /* extern */

/* func_801F2CC0 */
MATCH static s32 Area_TestEntryTrigger(s32 entry_x) {
    if ((entry_x == TO_COORD(77) + COORD_HALF) && (g_GameArea.cell_type == 0)) {
        Area_MoveEventFlag2To3();
    }
    return 0;
}

/* func_801F2D00 */
MATCH static s32 Area_TestTriggerBoxes(u8 member) {
    AREA_FIND_FLAGGED_TRIGGER_BOX_WHILE(member, g_AreaPlantConveyorBoxes, AREA049_CONVEYOR_BOX_COUNT);
}

/* func_801F2DCC */
MATCH void Area_PlantSyncConveyorWalk(void) {
    PartyMember* saved;
    PartyMember* record;
    u32          index;
    s32          i;
    u8           bounds;
    u8           type;
    u16          one;

    if (g_GameRequest == GAME_REQUEST_AREA_CHANGE && g_GameArea.area_id != g_GameArea.request_area_id) {
        Area_MoveEventFlag2To3();
        return;
    }

    g_GameFlags &= 0xDFFF;
    saved = SELF(PartyMember);
    i     = 0;
    if (g_PartySize != 0) {
        do {
            one         = 1;
            index       = i & BYTE_MASK;
            record      = &g_Game.members[index];
            g_GameState = record;
            SELF_SET(record);
            if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_HIDDEN_FACTORY], 0x25) != 0 ||
                SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_CONTEST], 0x3A) != 0 ||
                (bounds = Area_TestTriggerBoxes((u8)index)) == 0xFF) {
                if (((saved->param.vars >> index) & 1) != 0) {
                    /* FAKE: the loop weight lifts the mask 1 over the flag table base in the allocator (s3 above s4); pure C best 10 rows. */
                    do {
                        do {
                            do {
                                do {
                                    saved->param.vars &= ~(one << index);
                                    g_AreaWalkFlags &= ~(one << index);
                                } while (0);
                            } while (0);
                        } while (0);
                    } while (0);
                }
                goto next_record;
            }
            if (((saved->param.vars >> index) & 1) == 0) {
                if ((((g_GameFlags | g_AreaWalkFlags) >> index) & 1) != 0) {
                    goto next_record;
                }
                g_GameState->u.field.counter.unsigned_value = 2;
                SELF(PartyMember)->arg.count                = 0;
                saved->param.vars |= (one << index);
                g_AreaWalkFlags |= (one << index);
                SELF(PartyMember)->facing = g_AreaPlantConveyorBoxes[bounds].facing;
                if (SYS_TestFlag(g_SaveData.scene_event_flags, g_AreaPlantConveyorBoxes[bounds].flag_id) != 0) {
                    SELF(PartyMember)->facing ^= 4;
                }
                Script_Request(SELF(PartyMember)->facing);
                goto next_record;
            }
            if (SELF(PartyMember)->arg.count == 0) {
                Area_SetWalkVelocity();
                if (index == 0) {
                    Area_ScrollUpdateWalk();
                }
            } else {
                type = g_AreaPlantConveyorBoxes[bounds].facing;
                if (SYS_TestFlag(g_SaveData.scene_event_flags, g_AreaPlantConveyorBoxes[bounds].flag_id) != 0) {
                    type ^= 4;
                }
                if (SELF(PartyMember)->facing != type) {
                    SELF(PartyMember)->facing    = type;
                    SELF(PartyMember)->vars[0]   = -SELF(PartyMember)->vars[0];
                    SELF(PartyMember)->vars[1]   = -SELF(PartyMember)->vars[1];
                    SELF(PartyMember)->vars[2]   = -SELF(PartyMember)->vars[2];
                    SELF(PartyMember)->arg.count = 8 - SELF(PartyMember)->arg.count;
                }
            }
            Actor_MovementUpdate();
            SELF(PartyMember)->arg.count--;
            Script_AnimStepLoop();
            g_GameFlags |= 0x2000;
        next_record:
            i++;
        } while ((u32)(i & BYTE_MASK) < g_PartySize);
    }

    if (g_GameRequest == GAME_REQUEST_AREA_CHANGE) {
        g_GameFlags &= 0xDFFF;
    }

    SELF_SET(saved);
}

/* func_801F3194 */
MATCH s32 Area_PlantToggleSwitch(s32 x, s32 y) {
    s32 i;
    u8* mode;

    i    = 0;
    x    = x & BYTE_MASK;
    y    = y & BYTE_MASK;
    mode = &g_Game.members[0].facing;
    for (; i < AREA049_SWITCH_COUNT; i++) {
        if (x == g_AreaPlantSwitchTriggers[i].x && y == g_AreaPlantSwitchTriggers[i].y &&
            g_AreaPlantSwitchTriggers[i].facing == *mode) {
            break;
        }
    }
    if (i == AREA049_SWITCH_COUNT) {
        return 0;
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x1C) != 0) {
        return 0;
    }
    SYS_ToggleFlag(g_SaveData.scene_event_flags, g_AreaPlantSwitchTriggers[i].flag);
    Scene_StartToggleLock(15);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
    return 1;
}

/* func_801F3288 */
MATCH static void Area_SetSceneFlag63(void) {
    SYS_SetFlag(g_SceneFlags, 63U);
}

/* func_801F32B0 */
MATCH static void Area_ClearCellCodes(void) {
    Area_CellSetCode(41, 91, 0);
    Area_CellSetCode(42, 91, 0);
    Area_CellSetCode(43, 91, 0);
    Area_CellSetCode(41, 92, 0);
    Area_CellSetCode(42, 92, 0);
    Area_CellSetCode(43, 92, 0);
}

/* func_801F3328 */
MATCH static void Area_SetCellCodes(void) {
    Area_CellSetCode(41, 91, 192);
    Area_CellSetCode(42, 91, 192);
    Area_CellSetCode(43, 91, 192);
    Area_CellSetCode(41, 92, 161);
    Area_CellSetCode(42, 92, 161);
    Area_CellSetCode(43, 92, 161);
}

/* func_801F33A0 */
MATCH static void Area_PlantCheckSlot1Rei(void) {
    if (g_SaveData.party.order[PARTY_ORDER_FIELD][1] == CHAR_ID_REI) {
        g_ScriptVars[1] = 1;
    }
}

/* func_801F33C4 */
MATCH static void Area_PlantCheckSlot2Rei(void) {
    if (g_SaveData.party.order[PARTY_ORDER_FIELD][2] == CHAR_ID_REI) {
        g_ScriptVars[2] = 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_AddCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_SubCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

/* Area_ClaimPartySlot0Type4 */
/* Area_ClaimPartySlot0Type4 */
/* func_801F3454 */
MATCH static void Area_ClaimPartySlot0Type4(void) {
    Area_ClaimPartyActor(0, g_AreaPlantActorSelections, 4);
}

/* Area_ClaimPartySlot1Type4 */
/* Area_ClaimPartySlot1Type4 */
/* func_801F34D4 */
MATCH static void Area_ClaimPartySlot1Type4(void) {
    Area_ClaimPartyActor(1, g_AreaPlantActorSelections, 4);
}

/* Area_ClaimPartySlot2Type4 */
/* Area_ClaimPartySlot2Type4 */
/* func_801F3554 */
MATCH static void Area_ClaimPartySlot2Type4(void) {
    Area_ClaimPartyActor(2, g_AreaPlantActorSelections, 4);
}

/* func_801F35D4 */
MATCH static void Area_ClearMomoCells(void) {
    Area_CellSetCode(11, 85, 0);
    Area_CellSetCode(12, 85, 0);
}

/* func_801F360C */
MATCH static void Area_SpawnSparksForMomo(void) {
    SpawnedActor* actor_slot;
    s32           actor_index;

    if (g_Game.members[0].chr.character_id == CHAR_ID_MOMO) {
        actor_index = Actor_FindFreeSpawned() & BYTE_MASK;
        if (actor_index != GAME_NONE) {
            actor_slot               = &g_SpawnedActors[actor_index];
            actor_slot->header.flags = ACTOR_FLAG_IN_USE;
            actor_slot->type         = 0x6C;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x09));
        g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
        Area_CellSetCode(11, 85, 0xC0);
        Area_CellSetCode(12, 85, 0xC0);
        g_ScenarioState.step     = 4;
        *g_ScriptVars            = 0;
        g_ScenarioState.sub_step = 0x1E;
        return;
    }
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
}

/* func_801F36F8 */
MATCH static void Area_DoNothing(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SubCameraOffsetY4.inc.c"

#include "overlays/area/shared/Area_AddCameraOffsetY4.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetYStatements.inc.c"

/* func_801F3750 */
MATCH static void Area_ResetCameraAlt(void) {
    AREA_RESET_CAMERA_OFFSET_Y();
}

/* Area_ClaimPartySlot2Type3 */
/* Area_ClaimPartySlot2Type3 */
/* func_801F376C */
MATCH static void Area_ClaimPartySlot2Type3(void) {
    Area_ClaimPartyActor(2, g_AreaPlantActorSelections, 3);
}

/* func_801F37EC */
MATCH static void Area_ClearCellCodeBlock(void) {
    Area_CellSetCode(77, 34, 0);
    Area_CellSetCode(77, 35, 0);
    Area_CellSetCode(77, 36, 0);
    Area_CellSetCode(77, 37, 0);
    Area_CellSetCode(78, 34, 0);
    Area_CellSetCode(78, 35, 0);
    Area_CellSetCode(78, 36, 0);
    Area_CellSetCode(78, 37, 0);
}

/* Area_ConfirmInteract */
/* Area_ConfirmInteract */
/* func_801F3884 */
MATCH static void Area_ConfirmInteract(void) {
    AREA_INTERACT_CONFIRM(5);
}

/* Area_ConfirmInteract6 */
/* Area_ConfirmInteract6 */
/* func_801F3908 */
MATCH static void Area_ConfirmInteract6(void) {
    AREA_INTERACT_CONFIRM(6);
}

/* D_801F398C */
u8 g_AreaPlantActorSelections[AREA049_PLANT_ACTOR_SELECTIONS_BYTES] = {0, 0, 40, 0, 40, 38, 18, 32, 32, 0, 0, 0};

u8 g_AreaExits[AREA049_EXITS_BYTES] = {
    78, 34, 65, 0, 0,   40, 0, 49, 1, 4, 4, 0, 38, 41, 49,  0, 0,   12, 0, 93, 0, 2, 17, 0,
    11, 94, 49, 0, 128, 38, 0, 42, 0, 3, 5, 0, 63, 19, 49,  0, 0,   42, 0, 91, 0, 2, 17, 0,
    41, 92, 49, 0, 128, 63, 0, 20, 0, 3, 5, 0, 37, 85, 49,  0, 128, 64, 0, 87, 0, 2, 1,  0,
    64, 88, 49, 0, 128, 37, 0, 86, 0, 2, 5, 0, 11, 84, 117, 0, 128, 64, 0, 8,  0, 2, 1,  0};

u8 g_AreaUnk2C[AREA049_UNK_2_C_BYTES] = {3,  86, 135, 2, 54, 20,  0,   0, 3,  90, 135, 2, 55, 3,   0, 0,
                                         37, 89, 135, 2, 1,  128, 0,   0, 40, 83, 1,   2, 1,  128, 0, 0,
                                         42, 83, 1,   2, 1,  128, 0,   0, 44, 83, 1,   2, 1,  128, 0, 0,
                                         64, 83, 1,   2, 56, 2,   255, 0, 72, 83, 1,   2, 57, 3,   0, 0};

u8 g_AreaSetupStream[AREA049_SETUP_STREAM_BYTES] = {
    240, 8,   0,   224, 112, 0,   0,   0,   0,   0,   254, 244, 0,   246, 5,   16,  0,   183, 0,   3,   3,   0,   54,
    0,   42,  6,   0,   0,   72,  128, 10,  244, 8,   246, 0,   17,  0,   132, 0,   3,   3,   0,   46,  0,   47,  6,
    0,   0,   8,   128, 0,   16,  0,   133, 0,   3,   3,   0,   52,  0,   54,  6,   0,   0,   24,  0,   2,   16,  0,
    137, 0,   3,   3,   0,   45,  0,   36,  6,   0,   0,   8,   0,   3,   17,  0,   132, 0,   3,   3,   0,   73,  0,
    7,   6,   0,   0,   8,   128, 1,   16,  0,   165, 0,   3,   3,   0,   25,  0,   26,  6,   0,   0,   88,  0,   7,
    21,  0,   2,   0,   5,   5,   0,   17,  0,   20,  3,   2,   1,   0,   0,   8,   16,  0,   133, 0,   3,   3,   0,
    10,  0,   32,  6,   0,   0,   24,  0,   6,   16,  0,   133, 0,   3,   3,   0,   63,  0,   25,  6,   0,   0,   24,
    128, 5,   16,  0,   122, 0,   3,   3,   0,   63,  0,   53,  6,   0,   0,   8,   128, 6,   21,  0,   132, 0,   3,
    3,   0,   66,  0,   41,  3,   2,   1,   0,   128, 7,   17,  0,   132, 0,   3,   3,   0,   47,  0,   28,  6,   0,
    0,   8,   128, 8,   21,  0,   132, 0,   3,   3,   0,   67,  0,   60,  3,   2,   1,   0,   128, 9,   240, 2,   9,
    241, 2,   11,  3,   0,   174, 0,   3,   3,   0,   68,  0,   35,  4,   2,   0,   0,   0,   13,  8,   253, 254, 253,
    254, 241, 2,   11,  253, 241, 2,   12,  1,   0,   174, 0,   2,   2,   0,   67,  0,   35,  4,   2,   0,   0,   255,
    255, 1,   3,   0,   35,  0,   2,   2,   0,   75,  0,   35,  4,   2,   0,   64,  255, 255, 3,   35,  0,   57,  0,
    2,   2,   0,   73,  5,   35,  7,   2,   0,   192, 255, 255, 4,   0,   0,   179, 5,   72,  5,   35,  4,   2,   0,
    128, 0,   2,   0,   255, 255, 253, 254, 254, 248, 246, 1,   21,  0,   132, 0,   3,   3,   5,   11,  0,   85,  6,
    0,   0,   64,  0,   18,  16,  0,   138, 0,   3,   3,   0,   15,  0,   92,  6,   0,   0,   72,  0,   4,   248, 246,
    2,   85,  0,   132, 3,   3,   0,   44,  0,   85,  6,   0,   0,   64,  0,   50,  0,   0,   9,   241, 2,   10,  85,
    0,   156, 3,   3,   0,   41,  0,   85,  6,   0,   0,   64,  0,   49,  0,   1,   3,   253, 241, 2,   12,  5,   0,
    156, 0,   2,   2,   0,   41,  0,   85,  4,   2,   0,   64,  128, 3,   0,   253, 85,  0,   156, 3,   3,   0,   41,
    0,   85,  6,   0,   0,   64,  0,   49,  0,   1,   3,   254, 254, 248, 246, 3,   16,  0,   33,  0,   3,   3,   0,
    67,  0,   85,  6,   0,   0,   88,  128, 4,   248, 245, 240, 2,   1,   241, 2,   9,   3,   0,   174, 0,   3,   3,
    0,   44,  0,   45,  4,   2,   0,   0,   128, 2,   7,   254, 253, 254, 248, 246, 6,   16,  0,   183, 0,   3,   3,
    0,   54,  0,   42,  6,   0,   0,   72,  128, 10,  244, 8,   246, 0,   17,  0,   132, 0,   3,   3,   0,   46,  0,
    47,  6,   0,   0,   8,   128, 0,   16,  0,   133, 0,   3,   3,   0,   52,  0,   54,  6,   0,   0,   24,  0,   2,
    16,  0,   137, 0,   3,   3,   0,   45,  0,   36,  6,   0,   0,   8,   0,   3,   17,  0,   132, 0,   3,   3,   0,
    73,  0,   7,   6,   0,   0,   8,   128, 1,   16,  0,   165, 0,   3,   3,   0,   25,  0,   26,  6,   0,   0,   88,
    0,   7,   21,  0,   2,   0,   5,   5,   0,   17,  0,   20,  3,   2,   1,   0,   0,   8,   16,  0,   133, 0,   3,
    3,   0,   10,  0,   32,  6,   0,   0,   24,  0,   6,   16,  0,   133, 0,   3,   3,   0,   63,  0,   25,  6,   0,
    0,   24,  128, 5,   16,  0,   122, 0,   3,   3,   0,   63,  0,   53,  6,   0,   0,   8,   128, 6,   21,  0,   132,
    0,   3,   3,   0,   66,  0,   41,  3,   2,   1,   0,   128, 7,   17,  0,   132, 0,   3,   3,   0,   47,  0,   28,
    6,   0,   0,   8,   128, 8,   21,  0,   132, 0,   3,   3,   0,   67,  0,   60,  3,   2,   1,   0,   128, 9,   248,
    246, 1,   21,  0,   132, 0,   3,   3,   5,   11,  0,   85,  6,   0,   0,   64,  0,   18,  16,  0,   138, 0,   3,
    3,   0,   15,  0,   92,  6,   0,   0,   72,  0,   4,   248, 246, 2,   85,  0,   132, 3,   3,   0,   44,  0,   85,
    6,   0,   0,   64,  0,   50,  0,   0,   9,   85,  0,   156, 3,   3,   0,   41,  0,   85,  6,   0,   0,   64,  0,
    49,  0,   1,   3,   248, 246, 3,   16,  0,   33,  0,   3,   3,   0,   67,  0,   85,  6,   0,   0,   88,  128, 4,
    248, 245, 248, 246, 7,   246, 8,   244, 8,   246, 0,   248, 246, 1,   21,  0,   132, 0,   3,   3,   5,   11,  0,
    85,  6,   0,   0,   64,  0,   18,  16,  0,   138, 0,   3,   3,   0,   15,  0,   92,  6,   0,   0,   72,  0,   4,
    248, 246, 2,   85,  0,   132, 3,   3,   0,   44,  0,   85,  6,   0,   0,   64,  0,   50,  0,   0,   9,   85,  0,
    156, 3,   3,   0,   41,  0,   85,  6,   0,   0,   64,  0,   49,  0,   1,   3,   248, 246, 3,   248, 245, 248, 246,
    9,   244, 8,   246, 0,   241, 2,   6,   19,  0,   132, 0,   3,   3,   0,   66,  0,   39,  3,   2,   1,   0,   0,
    97,  16,  0,   133, 0,   1,   1,   0,   64,  0,   30,  6,   0,   0,   24,  0,   96,  16,  0,   122, 0,   1,   1,
    0,   55,  0,   27,  6,   0,   0,   8,   0,   98,  19,  0,   2,   0,   3,   3,   0,   22,  0,   26,  3,   2,   1,
    0,   0,   102, 16,  0,   165, 0,   3,   3,   0,   14,  0,   19,  6,   0,   0,   88,  0,   101, 16,  0,   133, 0,
    1,   1,   0,   10,  0,   32,  6,   0,   0,   24,  0,   105, 16,  0,   33,  0,   1,   1,   0,   11,  0,   44,  6,
    0,   0,   88,  0,   106, 19,  0,   132, 0,   1,   1,   0,   25,  0,   46,  6,   0,   0,   0,   0,   107, 16,  0,
    133, 0,   1,   1,   0,   10,  0,   32,  6,   0,   0,   24,  0,   105, 21,  0,   156, 0,   3,   3,   0,   64,  0,
    34,  3,   2,   1,   0,   0,   110, 16,  0,   155, 0,   1,   1,   0,   19,  0,   19,  6,   0,   0,   8,   0,   108,
    19,  0,   225, 0,   3,   3,   0,   54,  0,   22,  3,   2,   1,   0,   0,   109, 16,  0,   148, 0,   1,   1,   0,
    23,  0,   38,  6,   0,   0,   8,   0,   111, 19,  0,   132, 0,   1,   1,   0,   73,  0,   58,  6,   0,   0,   0,
    0,   112, 253, 16,  0,   122, 0,   3,   3,   0,   12,  0,   43,  6,   0,   0,   8,   128, 21,  16,  0,   137, 0,
    3,   3,   0,   44,  0,   39,  6,   0,   0,   24,  128, 20,  17,  0,   132, 0,   1,   1,   5,   25,  0,   18,  6,
    0,   0,   0,   128, 19,  254, 241, 2,   30,  16,  0,   133, 0,   1,   1,   0,   49,  0,   26,  6,   0,   0,   8,
    128, 12,  19,  0,   132, 0,   1,   1,   0,   2,   0,   31,  6,   0,   0,   0,   128, 14,  224, 24,  0,   0,   0,
    0,   20,  254, 16,  0,   161, 0,   1,   1,   0,   49,  0,   25,  6,   0,   0,   24,  128, 11,  17,  0,   132, 0,
    1,   1,   0,   67,  0,   49,  6,   0,   0,   0,   128, 13,  241, 2,   9,   241, 2,   6,   253, 19,  0,   132, 0,
    1,   1,   0,   29,  0,   58,  6,   0,   0,   0,   128, 16,  241, 2,   8,   3,   0,   132, 0,   1,   1,   0,   27,
    0,   56,  4,   2,   0,   129, 128, 17,  5,   224, 23,  0,   6,   0,   60,  74,  224, 23,  0,   9,   0,   58,  74,
    224, 23,  0,   8,   0,   61,  74,  224, 23,  0,   5,   0,   55,  74,  224, 23,  0,   27,  0,   55,  74,  224, 23,
    0,   29,  0,   61,  74,  224, 23,  0,   38,  0,   59,  74,  224, 23,  0,   35,  0,   59,  74,  224, 23,  0,   33,
    0,   60,  74,  241, 2,   38,  224, 24,  0,   0,   0,   0,   30,  254, 241, 2,   39,  224, 24,  0,   1,   0,   0,
    30,  254, 241, 2,   39,  3,   0,   132, 0,   1,   1,   5,   8,   5,   50,  4,   2,   0,   1,   255, 255, 18,  254,
    241, 2,   38,  3,   0,   132, 0,   1,   1,   5,   19,  5,   47,  4,   2,   0,   1,   255, 255, 19,  254, 254, 254,
    254, 241, 2,   30,  253, 241, 2,   46,  7,   0,   204, 0,   2,   2,   0,   77,  0,   38,  4,   2,   0,   65,  255,
    255, 17,  254, 254, 241, 2,   2,   7,   1,   231, 0,   2,   2,   0,   50,  0,   53,  4,   2,   0,   72,  255, 255,
    9,   7,   0,   204, 0,   2,   2,   0,   51,  0,   45,  4,   2,   0,   64,  255, 255, 10,  254, 248, 246, 1,   241,
    2,   8,   5,   0,   132, 0,   1,   1,   0,   15,  0,   38,  4,   2,   0,   1,   255, 255, 14,  0,   0,   138, 0,
    1,   1,   0,   11,  0,   84,  4,   2,   0,   9,   0,   194, 15,  0,   0,   138, 0,   1,   1,   0,   12,  0,   84,
    4,   2,   0,   9,   0,   194, 15,  253, 241, 2,   10,  241, 2,   11,  5,   0,   132, 0,   1,   1,   0,   15,  0,
    38,  4,   2,   0,   1,   255, 255, 14,  0,   0,   138, 0,   1,   1,   0,   11,  0,   84,  4,   2,   0,   9,   0,
    190, 16,  0,   0,   138, 0,   1,   1,   0,   12,  0,   84,  4,   2,   0,   9,   0,   190, 16,  254, 254, 254, 248,
    246, 2,   80,  0,   161, 3,   3,   0,   44,  0,   85,  6,   0,   0,   88,  0,   50,  0,   0,   9,   81,  0,   156,
    3,   3,   0,   41,  0,   85,  6,   0,   0,   88,  128, 18,  0,   1,   3,   241, 2,   2,   253, 241, 2,   4,   0,
    0,   204, 0,   1,   1,   5,   37,  0,   91,  4,   2,   0,   137, 255, 255, 13,  254, 254, 248, 246, 3,   241, 2,
    2,   253, 241, 2,   3,   9,   0,   204, 0,   1,   1,   5,   65,  0,   87,  4,   2,   0,   200, 255, 255, 11,  11,
    0,   204, 0,   1,   1,   5,   65,  0,   87,  4,   2,   0,   201, 255, 255, 12,  254, 254, 248, 245, 248, 246, 10,
    246, 11,  246, 12,  246, 13,  246, 14,  246, 15,  244, 8,   246, 0,   16,  0,   122, 0,   3,   3,   0,   12,  0,
    43,  6,   0,   0,   8,   0,   204, 16,  0,   137, 0,   3,   3,   0,   44,  0,   39,  6,   0,   0,   24,  0,   205,
    17,  0,   132, 0,   1,   1,   5,   25,  0,   18,  6,   0,   0,   0,   0,   202, 16,  0,   161, 0,   1,   1,   0,
    49,  0,   25,  6,   0,   0,   24,  0,   203, 17,  0,   132, 0,   1,   1,   0,   67,  0,   49,  6,   0,   0,   0,
    0,   196, 19,  0,   132, 0,   1,   1,   0,   29,  0,   58,  6,   0,   0,   0,   0,   201, 248, 246, 1,   248, 246,
    2,   80,  0,   161, 3,   3,   0,   44,  0,   85,  6,   0,   0,   88,  0,   50,  0,   0,   9,   81,  0,   156, 3,
    3,   0,   41,  0,   85,  6,   0,   0,   88,  128, 18,  0,   1,   3,   248, 246, 3,   248, 245, 248, 245, 255, 0,
    0,   0};

u8 g_AreaScript0[AREA049_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA049_SCRIPT_1_BYTES] = {95,  95,  95, 95, 40, 227, 19,  162, 161, 5,  32,  24,
                                            162, 161, 20, 32, 40, 95,  227, 37,  160, 40, 255, 0};

u8 g_AreaScript2[AREA049_SCRIPT_2_BYTES] = {161, 8,   212, 0,  0,   0,   16,  0,   0,  2,   95,  95, 212, 0,   0,   255,
                                            240, 0,   0,   2,  162, 161, 10,  212, 0,  0,   0,   16, 0,   0,   2,   95,
                                            95,  212, 0,   0,  255, 240, 0,   0,   2,  162, 161, 12, 212, 0,   0,   0,
                                            16,  0,   0,   2,  95,  95,  212, 0,   0,  255, 240, 0,  0,   2,   95,  95,
                                            95,  162, 161, 19, 222, 0,   47,  47,  44, 227, 36,  95, 95,  162, 255, 0};

u8 g_AreaScript3[AREA049_SCRIPT_3_BYTES] = {161, 3,  32,  24, 16, 72, 161, 5,   16, 24,
                                            32,  40, 161, 19, 47, 47, 44,  255, 0,  0};

u8 g_AreaScript4[AREA049_SCRIPT_4_BYTES] = {161, 2,  14,  7,  0, 0, 253, 161, 5,  14, 7,   0, 0, 253,
                                            161, 19, 238, 14, 5, 0, 1,   47,  47, 44, 255, 0, 0, 0};

u8 g_AreaScript5[AREA049_SCRIPT_5_BYTES] = {161, 5, 95, 95, 160, 6,  178, 7,  10, 2,   222, 5,   222, 6,
                                            4,   7, 3,  64, 3,   64, 2,   10, 3,  222, 7,   178, 8,   255};

u8 g_AreaScript6[AREA049_SCRIPT_6_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript7[AREA049_SCRIPT_7_BYTES] = {
    161, 4,   147, 0,   44,  159, 56,  162, 161, 7,   40,  162, 161, 12,  147, 0,  44,  159, 24, 227,
    44,  162, 161, 16,  40,  95,  227, 46,  162, 161, 18,  149, 0,   40,  159, 24, 162, 227, 58, 160,
    21,  161, 22,  147, 0,   44,  159, 95,  147, 0,   44,  159, 227, 60,  95,  95, 162, 161, 24, 147,
    0,   44,  159, 162, 161, 26,  149, 0,   40,  159, 227, 62,  162, 226, 0,   0,  255, 0,   0,  0};

u8 g_AreaScript8[AREA049_SCRIPT_8_BYTES] = {161, 2,   147, 0,   40,  159, 227, 72,  162, 161, 5,   147, 0,
                                            40,  159, 227, 74,  162, 161, 8,   147, 0,   40,  159, 227, 75,
                                            162, 161, 10,  145, 0,   40,  159, 227, 77,  162, 161, 16,  147,
                                            0,   40,  159, 162, 227, 78,  162, 226, 0,   13,  255, 0,   0};

u8 g_AreaScript9[AREA049_SCRIPT_9_BYTES] = {
    161, 5,  14,  0,   1,   0,   253, 14,  2,   1,   0,   253, 227, 129, 162, 161, 7,   14,  0,   1,   0,   253, 14,
    1,   1,  0,   253, 162, 161, 9,   14,  0,   1,   0,   253, 14,  3,   1,   0,   253, 227, 131, 14,  0,   0,   0,
    253, 14, 7,   0,   0,   253, 162, 161, 11,  14,  0,   1,   0,   253, 14,  4,   1,   0,   253, 227, 132, 162, 161,
    13,  14, 5,   1,   0,   253, 227, 133, 162, 161, 15,  14,  1,   1,   0,   253, 14,  0,   1,   0,   253, 14,  6,
    1,   0,  253, 14,  1,   1,   0,   253, 227, 134, 162, 161, 17,  227, 136, 162, 255, 0,   0,   0};

u8 g_AreaScript10[AREA049_SCRIPT_10_BYTES] = {
    161, 1,  145, 0,   14,  159, 56, 162, 60, 60,  60,  60,  72, 227, 128, 162, 161, 4,   14,  8,  1,   0,   253, 14,
    3,   1,  0,   253, 162, 161, 6,  14,  8,  1,   0,   253, 14, 3,   1,   0,   253, 162, 161, 10, 148, 0,   8,   159,
    228, 72, 233, 0,   0,   0,   48, 248, 0,  255, 0,   233, 0,  0,   0,   48,  248, 0,   255, 0,  14,  8,   1,   0,
    253, 14, 3,   1,   0,   253, 2,  246, 3,  162, 161, 12,  14, 8,   1,   0,   253, 14,  3,   1,  0,   162, 255, 0};

u8 g_AreaScript11[AREA049_SCRIPT_11_BYTES] = {232, 1, 14,  9,  0,  1,   161, 10,  26,  161, 12,  58, 161, 14,
                                              201, 1, 14,  10, 0,  0,   253, 162, 228, 232, 3,   58, 43,  32,
                                              233, 2, 254, 0,  64, 248, 0,   255, 0,   162, 230, 0};

u8 g_AreaScript12[AREA049_SCRIPT_12_BYTES] = {161, 15, 201, 1, 235, 161, 16, 227, 146, 162, 255, 0};

u8 g_AreaScript13[AREA049_SCRIPT_13_BYTES] = {222, 1, 255, 0};

u8 g_AreaScript14[AREA049_SCRIPT_14_BYTES] = {222, 11, 255, 0};

u8 g_AreaScript15[AREA049_SCRIPT_15_BYTES] = {244, 0, 0, 0, 202, 13, 255, 0};

u8 g_AreaScript16[AREA049_SCRIPT_16_BYTES] = {244, 0, 0, 0, 202, 12, 255, 0};

u8 g_AreaScript17[AREA049_SCRIPT_17_BYTES] = {222, 18, 255, 0};

u8 g_AreaScript18[AREA049_SCRIPT_18_BYTES] = {202, 19, 255, 0};

u8 g_AreaScript19[AREA049_SCRIPT_19_BYTES] = {202, 20, 255, 0};

u8* g_AreaScripts[AREA049_SCRIPTS_COUNT] = {
    g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,  g_AreaScript4,  g_AreaScript5,  g_AreaScript6,
    g_AreaScript7,  g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11, g_AreaScript12, g_AreaScript13,
    g_AreaScript14, g_AreaScript15, g_AreaScript16, g_AreaScript17, g_AreaScript18, g_AreaScript19};

u8 g_AreaScript14_0[AREA049_SCRIPT_14_0_BYTES] = {3, 0, 5, 1, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA049_SCRIPT_14_1_BYTES] = {3, 0, 6, 1, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA049_SCRIPT_14_2_BYTES] = {3, 0, 5, 6, 6, 7, 8, 0};

u8 g_AreaScript14_3[AREA049_SCRIPT_14_3_BYTES] = {3, 5, 0, 1, 9, 10, 11, 0};

u8 g_AreaScript14_4[AREA049_SCRIPT_14_4_BYTES] = {3, 5, 0, 1, 12, 13, 14, 0};

u8 g_AreaScript14_5[AREA049_SCRIPT_14_5_BYTES] = {3, 7, 128, 128, 15, 16, 17, 0};

u8 g_AreaScript14_6[AREA049_SCRIPT_14_6_BYTES] = {3, 7, 128, 128, 18, 19, 20, 0};

u8 g_AreaScript14_7[AREA049_SCRIPT_14_7_BYTES] = {3, 7, 8, 5, 21, 22, 23, 0};

u8 g_AreaScript14_8[AREA049_SCRIPT_14_8_BYTES] = {131, 24, 25, 26};

u8 g_AreaScript14_9[AREA049_SCRIPT_14_9_BYTES] = {131, 27, 28, 29};

u8 g_AreaScript14_10[AREA049_SCRIPT_14_10_BYTES] = {3, 6, 128, 128, 30, 31, 32, 0};

u8 g_AreaScript14_11[AREA049_SCRIPT_14_11_BYTES] = {3, 6, 128, 128, 33, 34, 35, 0};

u8 g_AreaScript14_12[AREA049_SCRIPT_14_12_BYTES] = {3, 6, 128, 128, 36, 37, 38, 0};

u8 g_AreaScript14_13[AREA049_SCRIPT_14_13_BYTES] = {3, 5, 7, 128, 39, 40, 41, 0};

u8 g_AreaScript14_14[AREA049_SCRIPT_14_14_BYTES] = {3, 6, 128, 128, 42, 43, 44, 0};

u8 g_AreaScript14_15[AREA049_SCRIPT_14_15_BYTES] = {
    13,  66,  0,   33, 0,  48, 161, 1,   40,  95, 95, 162, 161, 7,   32,  14,  30,  0,  0,   90,  14,  2,   0,  0,
    95,  228, 232, 4,  52, 44, 235, 162, 161, 13, 13, 72,  5,   36,  5,   244, 1,   64, 0,   14,  92,  0,   0,  235,
    10,  0,   254, 4,  6,  4,  6,   10,  64,  1,  64, 0,   10,  1,   14,  93,  0,   0,  253, 162, 161, 15,  95, 95,
    162, 161, 18,  14, 94, 0,  0,   253, 235, 95, 95, 178, 3,   162, 161, 19,  232, 2,  47,  47,  44,  161, 99, 239};

u8 g_AreaScript14_16[AREA049_SCRIPT_14_16_BYTES] = {
    13,  67,  0,  32, 0,   56, 161, 2,   14, 49,  0,   0,   227, 20,  162, 161, 4,   14,  5,   0,
    0,   95,  95, 14, 33,  0,  0,   90,  14, 5,   0,   0,   82,  14,  41,  0,   0,   95,  227, 22,
    162, 161, 6,  14, 49,  0,  0,   227, 23, 162, 161, 9,   228, 232, 4,   54,  235, 162, 161, 14,
    162, 161, 15, 81, 161, 16, 162, 161, 18, 161, 19,  232, 2,   47,  47,  44,  161, 99,  239, 0};

u8 g_AreaScript14_17[AREA049_SCRIPT_14_17_BYTES] = {
    13, 68, 0, 31, 0,  64, 161, 3, 14, 42, 0,  0,   227, 21,  162, 14,  6,   0,  0,   161, 11, 228, 232, 4,   60, 50,
    14, 32, 0, 0,  84, 14, 4,   0, 0,  88, 50, 235, 162, 161, 17,  162, 161, 19, 232, 2,   47, 47,  44,  161, 99, 239};

u8 g_AreaScript14_18[AREA049_SCRIPT_14_18_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_19[AREA049_SCRIPT_14_19_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_20[AREA049_SCRIPT_14_20_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_21[AREA049_SCRIPT_14_21_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_22[AREA049_SCRIPT_14_22_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_23[AREA049_SCRIPT_14_23_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_24[AREA049_SCRIPT_14_24_BYTES] = {
    161, 1,   98, 84,  228, 82, 98, 84,  228, 82,  227, 39,  162, 161, 3,   100, 84,  228, 82,  99,  84,  228,
    82,  100, 84, 228, 82,  99, 84, 228, 82,  227, 40,  162, 161, 6,   146, 0,   42,  159, 162, 161, 8,   40,
    161, 10,  13, 44,  0,   44, 0,  14,  104, 0,   0,   253, 161, 14,  228, 48,  56,  227, 45,  162, 161, 17,
    14,  33,  0,  0,   88,  14, 5,  0,   0,   84,  2,   246, 2,   227, 47,  162, 161, 21,  14,  49,  0,   0,
    88,  14,  5,  0,   0,   84, 14, 41,  0,   0,   88,  14,  5,   0,   0,   84,  2,   236, 2,   227, 59,  160,
    22,  161, 23, 14,  25,  0,  0,  162, 161, 25,  14,  77,  0,   0,   253, 227, 61,  162, 161, 27,  14,  33,
    0,   0,   88, 14,  5,   0,  0,  84,  160, 28,  161, 28,  239, 0,   0,   0};

u8 g_AreaScript14_25[AREA049_SCRIPT_14_25_BYTES] = {
    161, 2,   147, 0,   28,  159, 161, 5,   100, 84,  100, 84, 228, 82, 99, 84,  228, 82,  100, 84, 228, 82,
    99,  84,  228, 82,  161, 8,   40,  161, 10,  13,  44,  0,  47,  0,  40, 161, 13,  145, 0,   28, 159, 32,
    24,  146, 0,   28,  159, 161, 15,  14,  31,  0,   0,   84, 14,  3,  0,  0,   82,  2,   246, 2,  161, 19,
    146, 0,   28,  159, 162, 161, 20,  228, 24,  161, 21,  90, 14,  74, 0,  0,   253, 95,  14,  79, 0,   0,
    253, 14,  80,  0,   0,   253, 228, 32,  24,  95,  95,  14, 52,  0,  0,  253, 161, 28,  239, 0};

u8 g_AreaScript14_26[AREA049_SCRIPT_14_26_BYTES] = {
    161, 2,   147, 0,   28,  159, 162, 161, 5,   100, 84,  228, 82,  99,  84,  228, 82, 100, 84,  228, 82, 99,  84,
    228, 82,  227, 41,  162, 161, 8,   40,  227, 42,  162, 161, 10,  13,  44,  0,   46, 0,   40,  161, 11, 227, 43,
    162, 161, 13,  145, 0,   28,  159, 32,  24,  146, 0,   28,  159, 162, 161, 15,  14, 31,  0,   0,   84, 14,  3,
    0,   0,   82,  2,   246, 3,   162, 161, 20,  228, 48,  56,  14,  49,  0,   0,   84, 14,  5,   0,   0,  82,  14,
    41,  0,   0,   84,  14,  5,   0,   0,   82,  2,   236, 2,   161, 21,  14,  84,  0,  0,   253, 14,  85, 0,   0,
    253, 14,  5,   0,   0,   253, 95,  95,  95,  88,  14,  18,  0,   0,   253, 14,  5,  0,   0,   14,  49, 0,   0,
    84,  14,  5,   0,   0,   82,  14,  41,  0,   0,   84,  14,  5,   0,   0,   82,  2,  236, 2,   14,  84, 0,   0,
    253, 14,  85,  0,   0,   253, 14,  5,   0,   0,   253, 14,  33,  0,   0,   161, 28, 239, 0};

u8 g_AreaScript14_27[AREA049_SCRIPT_14_27_BYTES] = {
    13, 78,  0,   35,  0,   72,  79,  74, 79,  74,  227, 16,  14,  35,  0,   0,   84,  14,  7,   0,   0,   82,  14,
    35, 0,   0,   84,  14,  7,   0,   0,  82,  227, 71,  162, 161, 3,   14,  51,  0,   0,   84,  14,  7,   0,   0,
    82, 14,  43,  0,   0,   84,  14,  7,  0,   0,   82,  2,   236, 3,   227, 73,  228, 16,  24,  32,  40,  162, 161,
    6,  146, 0,   40,  159, 95,  48,  56, 64,  72,  162, 161, 9,   14,  35,  0,   0,   84,  14,  7,   0,   0,   82,
    2,  246, 2,   227, 76,  162, 161, 11, 146, 0,   44,  159, 162, 228, 16,  24,  32,  40,  161, 13,  14,  47,  0,
    0,  84,  14,  3,   0,   0,   82,  14, 39,  0,   0,   84,  14,  3,   0,   0,   82,  162, 161, 17,  228, 32,  24,
    16, 72,  161, 18,  16,  24,  32,  40, 14,  47,  0,   0,   84,  14,  3,   0,   0,   82,  14,  39,  0,   0,   84,
    14, 3,   0,   0,   82,  162, 161, 21, 14,  31,  0,   0,   84,  14,  3,   0,   0,   82,  162, 161, 23,  228, 32,
    24, 16,  72,  14,  35,  0,   0,   84, 14,  7,   0,   0,   82,  227, 79,  162, 161, 24,  239, 0};

u8 g_AreaScript14_28[AREA049_SCRIPT_14_28_BYTES] = {
    13,  78,  0,   36, 0,   72, 79, 79, 161, 1,   14,  35,  0,  0,  84, 14,  7,   0,   0,   82,  2,  246,
    2,   162, 161, 4,  228, 16, 24, 32, 40,  161, 7,   48,  56, 64, 72, 161, 12,  16,  161, 14,  14, 29,
    0,   0,   84,  14, 1,   0,  0,  82, 162, 161, 17,  228, 16, 72, 72, 72,  161, 18,  16,  161, 19, 14,
    29,  0,   0,   84, 14,  1,  0,  0,  82,  162, 161, 22,  14, 29, 0,  0,   84,  14,  1,   0,   0,  82,
    161, 23,  228, 16, 72,  72, 72, 14, 35,  0,   0,   84,  14, 7,  0,  0,   82,  161, 24,  239};

u8 g_AreaScript14_29[AREA049_SCRIPT_14_29_BYTES] = {
    13,  78,  0,   34, 0,  72, 79, 79,  161, 1,   14, 35,  0,   0,  84,  14,  7,  0,   0,   82,  2,  246, 2,
    161, 4,   228, 16, 24, 32, 40, 162, 161, 7,   48, 56,  64,  72, 162, 161, 12, 64,  162, 161, 15, 14,  34,
    0,   0,   84,  14, 6,  0,  0,  82,  2,   246, 2,  162, 161, 17, 228, 72,  72, 72,  72,  161, 18, 64,  161,
    20,  14,  34,  0,  0,  84, 14, 6,   0,   0,   82, 162, 161, 22, 14,  34,  0,  0,   84,  14,  6,  0,   0,
    82,  162, 228, 72, 72, 72, 72, 14,  35,  0,   0,  84,  14,  7,  0,   0,   82, 161, 24,  239};

u8 g_AreaScript14_30[AREA049_SCRIPT_14_30_BYTES] = {
    161, 2,   211, 95,  95,  13,  41,  0,   44,  0,   48, 201, 1,   161, 3,   54,  54,  201, 0,   52,  42, 48,  56,
    162, 161, 8,   145, 0,   34,  159, 227, 130, 148, 0,  30,  159, 95,  95,  162, 161, 10,  148, 0,   30, 159, 161,
    14,  148, 0,   30,  159, 162, 161, 16,  148, 0,   30, 159, 227, 135, 148, 0,   30,  159, 162, 161, 99, 239};

u8 g_AreaScript14_31[AREA049_SCRIPT_14_31_BYTES] = {
    161, 2,  211, 95, 95, 13, 39, 5,   44,  0,  48, 201, 1,   161, 3,   54,  54, 52,  40,  222, 3, 4,   1,
    4,   64, 6,   64, 5,  10, 5,  14,  65,  0,  0,  253, 161, 10,  14,  65,  0,  0,   253, 201, 0, 161, 99,
    239, 10, 6,   14, 64, 0,  0,  253, 161, 10, 14, 64,  0,   0,   253, 201, 0,  161, 99,  239, 0, 0};

u8 g_AreaScript14_32[AREA049_SCRIPT_14_32_BYTES] = {
    161, 2,  211, 95, 95, 13, 41, 0,   42,  5,  48, 201, 1,   161, 3,   54,  54, 52,  56,  222, 4, 4,   1,
    5,   64, 8,   64, 7,  10, 7,  14,  64,  0,  0,  253, 161, 10,  14,  64,  0,  0,   253, 201, 0, 161, 99,
    239, 10, 8,   14, 65, 0,  0,  253, 161, 10, 14, 65,  0,   0,   253, 201, 0,  161, 99,  239, 0, 0};

u8 g_AreaScript14_33[AREA049_SCRIPT_14_33_BYTES] = {13, 70, 0,   87,  5, 72, 95, 95,  95, 227, 137, 161, 2,  147,
                                                    0,  38, 159, 161, 9, 16, 24, 161, 10, 16,  72,  161, 18, 239};

u8 g_AreaScript14_34[AREA049_SCRIPT_14_34_BYTES] = {
    13,  70,  0,   86,  0,  72,  201, 1,   161, 2,   147, 0,   38,  159, 14,  97,  0,   0,   253,
    227, 138, 14,  7,   0,  0,   253, 162, 161, 4,   145, 0,   34,  159, 162, 161, 6,   148, 0,
    30,  159, 162, 161, 8,  148, 0,   30,  159, 162, 228, 64,  56,  95,  95,  95,  162, 64,  72,
    227, 143, 162, 161, 12, 145, 0,   34,  159, 74,  227, 145, 162, 201, 0,   161, 18,  239, 0};

u8 g_AreaScript14_35[AREA049_SCRIPT_14_35_BYTES] = {
    13,  68,  0,   86, 5,   40, 10,  1,  80,  14,  47,  0,   0,   154, 0,   38,  82,  14, 3,   0,   0,   154, 0,
    38,  82,  14,  39, 0,   0,  6,   1,  3,   64,  1,   64,  2,   10,  2,   228, 40,  14, 82,  0,   0,   253, 217,
    227, 147, 160, 2,  161, 3,  148, 0,  36,  159, 14,  83,  0,   0,   253, 14,  3,   0,  0,   227, 139, 162, 161,
    5,   228, 48,  56, 14,  33, 0,   0,  227, 140, 162, 161, 7,   14,  49,  0,   0,   84, 14,  5,   0,   0,   82,
    14,  41,  0,   0,  84,  14, 5,   0,  0,   82,  2,   236, 2,   227, 142, 162, 161, 11, 228, 48,  40,  14,  31,
    0,   0,   84,  14, 3,   0,  0,   82, 2,   246, 2,   227, 144, 162, 161, 13,  14,  31, 0,   0,   84,  14,  3,
    0,   0,   82,  48, 56,  14, 54,  0,  0,   253, 227, 148, 162, 161, 17,  14,  5,   0,  0,   161, 18,  239};

u8 g_AreaScript14_36[AREA049_SCRIPT_14_36_BYTES] = {
    13, 63,  5, 20,  0, 56, 58,  162, 60, 161, 3,  64,  72, 16, 24,  227, 154, 162, 161, 5,   43, 26,
    16, 161, 6, 145, 0, 34, 159, 161, 8,  16,  72, 146, 0,  34, 159, 16,  24,  161, 11,  239, 0,  0};

u8 g_AreaScript14_37[AREA049_SCRIPT_14_37_BYTES] = {
    13,  63,  5,   20,  0,   56, 235, 161, 1,   235, 58,  162, 58, 153, 0,   36,  159, 64,  72,  16,
    24,  162, 161, 6,   145, 0,  34,  159, 14,  45,  0,   0,   88, 14,  1,   0,   0,   84,  14,  37,
    0,   0,   88,  14,  1,   0,  0,   84,  227, 157, 162, 161, 8,  228, 32,  40,  146, 0,   34,  159,
    32,  24,  227, 159, 14,  29, 0,   0,   84,  14,  1,   0,   0,  82,  2,   246, 2,   227, 161, 162,
    161, 10,  14,  29,  0,   0,  84,  14,  1,   0,   0,   222, 2,  162, 161, 11,  239, 0,   0,   0};

u8 g_AreaScript14_38[AREA049_SCRIPT_14_38_BYTES] = {
    13, 63,  5,   20,  0,  56, 235, 161, 2,   235, 58,  161, 4,   14, 33, 0,   0,   84,  14, 5,   0, 0,
    82, 162, 227, 155, 14, 79, 0,   0,   253, 227, 156, 14,  5,   0,  0,  162, 161, 7,   14, 33,  0, 0,
    84, 14,  5,   0,   0,  82, 2,   246, 2,   227, 158, 162, 161, 9,  14, 33,  0,   0,   84, 14,  5, 0,
    0,  82,  2,   246, 2,  14, 77,  0,   0,   253, 227, 160, 162, 14, 5,  0,   0,   161, 11, 239, 0, 0};

u8 g_AreaScript14_39[AREA049_SCRIPT_14_39_BYTES] = {13, 73, 0,   35,  5,   72, 78,  78, 95,  95, 14, 51,
                                                    0,  0,  95,  95,  14,  43, 0,   0,  95,  95, 14, 7,
                                                    0,  0,  227, 170, 160, 1,  161, 1,  239, 0,  0,  0};

u8 g_AreaScript14_40[AREA049_SCRIPT_14_40_BYTES] = {13, 75, 0, 36, 5, 72, 78, 78, 161, 1, 239, 0};

u8 g_AreaScript14_41[AREA049_SCRIPT_14_41_BYTES] = {13, 75, 0, 34, 5, 72, 78, 78, 161, 1, 239, 0};

u8 g_AreaScript14_42[AREA049_SCRIPT_14_42_BYTES] = {161, 6, 227, 184, 227, 185, 160, 7, 161, 99, 239, 0};

u8 g_AreaScript14_43[AREA049_SCRIPT_14_43_BYTES] = {161, 6, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_44[AREA049_SCRIPT_14_44_BYTES] = {161, 6, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_45[AREA049_SCRIPT_14_45_BYTES] = {13, 0, 0, 0, 0, 24, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_46[AREA049_SCRIPT_14_46_BYTES] = {13, 0, 0, 0, 0, 24, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_47[AREA049_SCRIPT_14_47_BYTES] = {13, 0, 0, 0, 0, 24, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_48[AREA049_SCRIPT_14_48_BYTES] = {
    13,  8, 0,  55, 5, 24, 160, 0,  95, 95, 95, 95, 147, 0, 20, 159, 227, 184, 162, 161, 2,   32, 40,  48, 56,  162,
    161, 4, 14, 25, 0, 0,  95,  14, 33, 0,  0,  84, 14,  5, 0,  0,   82,  2,   246, 2,   160, 5,  161, 5,  239, 0};

u8 g_AreaScript14_49[AREA049_SCRIPT_14_49_BYTES] = {13,  8,  0,  57, 0, 24, 161, 1,  24,  14, 16,  0,   0,  253, 162,
                                                    161, 3,  14, 45, 0, 0,  84,  14, 1,   0,  0,   82,  14, 37,  0,
                                                    0,   84, 14, 1,  0, 0,  82,  2,  236, 2,  162, 161, 5,  239};

u8 g_AreaScript14_50[AREA049_SCRIPT_14_50_BYTES] = {13, 8, 0, 58, 5, 24, 161, 1, 24, 161, 5, 239};

u8 g_AreaScript14_51[AREA049_SCRIPT_14_51_BYTES] = {
    13,  26, 0,  47, 0, 72, 160, 0,  95, 95, 95, 95, 147, 0, 20, 159, 227, 184, 162, 161, 2,   32, 40,  48, 56,  162,
    161, 4,  14, 25, 0, 0,  95,  14, 33, 0,  0,  84, 14,  5, 0,  0,   82,  2,   246, 2,   160, 5,  161, 5,  239, 0};

u8 g_AreaScript14_52[AREA049_SCRIPT_14_52_BYTES] = {13,  26, 0,  48, 5, 72, 161, 1,  24,  14, 16,  0,   0,  253, 162,
                                                    161, 3,  14, 45, 0, 0,  84,  14, 1,   0,  0,   82,  14, 37,  0,
                                                    0,   84, 14, 1,  0, 0,  82,  2,  236, 2,  162, 161, 5,  239};

u8 g_AreaScript14_53[AREA049_SCRIPT_14_53_BYTES] = {13, 26, 0, 50, 5, 72, 161, 1, 24, 161, 5, 239};

u8 g_AreaScript14_54[AREA049_SCRIPT_14_54_BYTES] = {222, 14, 222, 15, 2,   252, 8,   222, 16,  147, 0,   48, 159, 162,
                                                    95,  95, 95,  95, 227, 195, 160, 7,   161, 99,  239, 0,  0,   0};

u8 g_AreaScript14_55[AREA049_SCRIPT_14_55_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_56[AREA049_SCRIPT_14_56_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_57[AREA049_SCRIPT_14_57_BYTES] = {161, 5, 239, 0};

u8 g_AreaScript14_58[AREA049_SCRIPT_14_58_BYTES] = {161, 5, 239, 0};

u8 g_AreaScript14_59[AREA049_SCRIPT_14_59_BYTES] = {161, 5, 239, 0};

u8* g_AreaScripts14[AREA049_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35,
    g_AreaScript14_36, g_AreaScript14_37, g_AreaScript14_38, g_AreaScript14_39, g_AreaScript14_40, g_AreaScript14_41,
    g_AreaScript14_42, g_AreaScript14_43, g_AreaScript14_44, g_AreaScript14_45, g_AreaScript14_46, g_AreaScript14_47,
    g_AreaScript14_48, g_AreaScript14_49, g_AreaScript14_50, g_AreaScript14_51, g_AreaScript14_52, g_AreaScript14_53,
    g_AreaScript14_54, g_AreaScript14_55, g_AreaScript14_56, g_AreaScript14_57, g_AreaScript14_58, g_AreaScript14_59};

u8 g_AreaCameraScript0[AREA049_CAMERA_SCRIPT_0_BYTES] = {161, 9,  13, 56, 0,  41, 0,   131, 95,  95,
                                                         162, 13, 44, 0,  44, 0,  131, 162, 239, 0};

u8 g_AreaCameraScript1[AREA049_CAMERA_SCRIPT_1_BYTES] = {13, 50, 0,  45, 0,  131, 162, 161,
                                                         2,  13, 51, 0,  53, 0,   131, 239};

u8 g_AreaCameraScript2[AREA049_CAMERA_SCRIPT_2_BYTES] = {232, 2,   244, 254, 0,  0,  243, 0,
                                                         28,  254, 0,   161, 17, 59, 239, 0};

u8 g_AreaCameraScript3[AREA049_CAMERA_SCRIPT_3_BYTES] = {244, 4,   16,  0,   161, 8,   95,  95, 95,  95, 160, 9,
                                                         227, 186, 227, 187, 227, 188, 160, 10, 239, 0,  0,   0};

u8* g_AreaCameraScripts[AREA049_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2,
                                                         g_AreaCameraScript3};

u8 g_AreaSetupChain0[AREA049_SETUP_CHAIN_0_BYTES] = {241, 2, 1, 208, 0, 0, 9, 253, 208, 0, 0, 1, 254, 255, 0, 0};

u8 g_AreaSetupChain1[AREA049_SETUP_CHAIN_1_BYTES] = {241, 2, 1, 208, 0,   0, 10, 253, 241, 2,   9,   208,
                                                     0,   0, 5, 253, 208, 0, 0,  11,  254, 254, 255, 0};

u8 g_AreaSetupChain2[AREA049_SETUP_CHAIN_2_BYTES] = {241, 2,   2, 241, 11, 5,   208, 0,   0, 15, 253, 208, 0,   0,
                                                     48,  208, 8, 128, 1,  254, 253, 208, 0, 0,  0,   254, 255, 0};

u8 g_AreaSetupChain3[AREA049_SETUP_CHAIN_3_BYTES] = {208, 0, 0, 17, 208, 8, 128, 2, 255, 0, 0, 0};

u8 g_AreaSetupChain4[AREA049_SETUP_CHAIN_4_BYTES] = {241, 2, 9, 208, 0, 0, 51, 253, 208, 0, 0, 64, 254, 255, 0, 0};

u8 g_AreaSetupChain5[AREA049_SETUP_CHAIN_5_BYTES] = {241, 2, 9, 208, 0, 0, 52, 253, 208, 0, 0, 65, 254, 255, 0, 0};

u8 g_AreaSetupChain6[AREA049_SETUP_CHAIN_6_BYTES] = {241, 2, 9, 208, 0, 0, 53, 253, 208, 0, 0, 66, 254, 255, 0, 0};

u8 g_AreaSetupChain7[AREA049_SETUP_CHAIN_7_BYTES] = {241, 2, 9, 208, 0, 0, 54, 253, 208, 0, 0, 67, 254, 255, 0, 0};

u8 g_AreaSetupChain8[AREA049_SETUP_CHAIN_8_BYTES] = {241, 2, 9, 208, 0, 0, 55, 253, 208, 0, 0, 68, 254, 255, 0, 0};

u8 g_AreaSetupChain9[AREA049_SETUP_CHAIN_9_BYTES] = {241, 2, 9, 208, 0, 0, 56, 253, 208, 0, 0, 69, 254, 255, 0, 0};

u8 g_AreaSetupChain10[AREA049_SETUP_CHAIN_10_BYTES] = {241, 2, 9, 208, 0, 0, 57, 253, 208, 0, 0, 70, 254, 255, 0, 0};

u8 g_AreaSetupChain11[AREA049_SETUP_CHAIN_11_BYTES] = {241, 2,   6,   208, 0,   0,   100, 253, 241, 2,  62,
                                                       208, 0,   0,   173, 253, 241, 2,   30,  208, 0,  0,
                                                       198, 253, 208, 0,   0,   203, 254, 254, 254, 255};

u8 g_AreaSetupChain12[AREA049_SETUP_CHAIN_12_BYTES] = {241, 2,   6,   208, 0,   0,   99,  253, 241, 2,  62,
                                                       208, 0,   0,   174, 253, 241, 2,   30,  208, 0,  0,
                                                       199, 253, 208, 0,   255, 255, 254, 254, 254, 255};

u8 g_AreaSetupChain13[AREA049_SETUP_CHAIN_13_BYTES] = {241, 2,   6,   208, 0,   0,   103, 253, 241, 2,  62,
                                                       208, 0,   0,   171, 253, 241, 2,   30,  208, 0,  0,
                                                       196, 253, 208, 0,   0,   196, 254, 254, 254, 255};

u8 g_AreaSetupChain14[AREA049_SETUP_CHAIN_14_BYTES] = {241, 2, 6, 208, 0, 0, 104, 253, 208, 0, 0, 175, 254, 255, 0, 0};

u8 g_AreaSetupChain15[AREA049_SETUP_CHAIN_15_BYTES] = {241, 2, 8, 208, 0, 0, 200, 253, 208, 0, 0, 192, 254, 255, 0, 0};

u8 g_AreaSetupChain16[AREA049_SETUP_CHAIN_16_BYTES] = {241, 2,   8, 241, 2,   59,  208, 0,   0, 178, 208, 8,   128, 12,
                                                       253, 208, 0, 0,   179, 254, 253, 208, 0, 0,   201, 254, 255, 0};

u8 g_AreaSetupChain17[AREA049_SETUP_CHAIN_17_BYTES] = {240, 11, 6, 208, 0, 255, 255, 208, 8, 128, 3, 254, 255, 0, 0, 0};

u8 g_AreaSetupChain18[AREA049_SETUP_CHAIN_18_BYTES] = {241, 2, 6, 208, 0, 0, 49, 253, 208, 0, 0, 183, 254, 255, 0, 0};

u8 g_AreaSetupChain19[AREA049_SETUP_CHAIN_19_BYTES] = {241, 2, 62,  208, 0,   0, 172, 253, 241, 2,   30,  208,
                                                       0,   0, 197, 253, 208, 0, 0,   202, 254, 254, 255, 0};

u8 g_AreaSetupChain20[AREA049_SETUP_CHAIN_20_BYTES] = {241, 2, 30, 208, 0, 0, 177, 253, 208, 0, 0, 205, 254, 255, 0, 0};

u8 g_AreaSetupChain21[AREA049_SETUP_CHAIN_21_BYTES] = {241, 2, 62,  208, 0,   0, 176, 253, 241, 2,   30,  208,
                                                       0,   0, 200, 253, 208, 0, 0,   204, 254, 254, 255, 0};

u8* g_AreaSetupLists[AREA049_SETUP_LISTS_COUNT] = {
    g_AreaSetupChain0,  g_AreaSetupChain1,  g_AreaSetupChain2,  g_AreaSetupChain3,  g_AreaSetupChain4,
    g_AreaSetupChain5,  g_AreaSetupChain6,  g_AreaSetupChain7,  g_AreaSetupChain8,  g_AreaSetupChain9,
    g_AreaSetupChain10, g_AreaSetupChain11, g_AreaSetupChain12, g_AreaSetupChain13, g_AreaSetupChain14,
    g_AreaSetupChain15, g_AreaSetupChain16, g_AreaSetupChain17, g_AreaSetupChain18, g_AreaSetupChain19,
    g_AreaSetupChain20, g_AreaSetupChain21};

PanelPiece g_AreaDefTarget0[AREA049_DEF_TARGET_0_COUNT] = {
    {4,
     {{-64, -48, -192}, {-64, -128, -192}, {0, -48, -208}, {0, -128, -224}},
     {-1488, 184, -3812},
     {0x94FA, 0x94EC, 0x7FF9, 0x7DEC}                                                                                                },
    {4,
     {{-64, -128, -192}, {-64, -208, -192}, {0, -128, -224}, {0, -208, -208}},
     {-1170, -64, -3925},
     {0x95E6, 0x95D9, 0x7EE6, 0x80DA}                                                                                                },
    {4,
     {{-64, -128, -192}, {-64, -48, -192}, {-80, -128, -128}, {-80, -32, -128}},
     {-3916, 185, -1188},
     {0x94EC, 0x94FA, 0xADEC, 0xADFE}                                                                                                },
    {4,
     {{-64, -128, -192}, {-80, -128, -128}, {-64, -208, -192}, {-80, -240, -128}},
     {-4001, 15, -879},
     {0x95E6, 0xAEE6, 0x95D9, 0xAED4}                                                                                                },
    {3,
     {{-80, -160, -80}, {-80, -128, -80}, {-112, -160, -80}, {-112, -128, -80}},
     {58, 68, -4095},
     {0xB8C0, 0xB8C7, 0xBFC0, 0xBFC7}                                                                                                },
    {3,
     {{-80, -128, -48}, {-112, -128, -48}, {-80, -128, -80}, {-112, -128, -80}},
     {46, ONE, 0},
     {0xB8CF, 0xBFCF, 0xB8C8, 0xBFC8}                                                                                                },
    {3,
     {{80, -160, -80}, {112, -160, -80}, {80, -128, -80}, {112, -128, -80}},
     {0, 0, -ONE},
     {0xBFC0, 0xB8C0, 0xBEC7, 0xB8C7}                                                                                                },
    {3,
     {{80, -128, -48}, {80, -128, -80}, {112, -128, -48}, {112, -128, -80}},
     {0, 4095, 104},
     {0xBFCF, 0xBFC8, 0xB8CF, 0xB8C8}                                                                                                },
    {3,
     {{-112, -160, -48}, {-80, -160, -48}, {-112, -160, -80}, {-80, -160, -80}},
     {-95, -4094, -99},
     {0xBEB8, 0xB8B8, 0xBEBF, 0xB7BF}                                                                                                },
    {3,
     {{112, -160, -48}, {112, -160, -80}, {80, -160, -48}, {80, -160, -80}},
     {0, -ONE, -46},
     {0xB8B8, 0xB8BF, 0xBFB8, 0xBFBF}                                                                                                },
    {3,
     {{80, -240, -48}, {80, -128, -48}, {80, -240, -128}, {80, -128, -128}},
     {ONE, -1, -43},
     {0xD7D7, 0xD7C3, 0xC8D7, 0xC8C3}                                                                                                },
    {3,
     {{80, -128, -48}, {80, -32, -48}, {80, -128, -128}, {80, -32, -128}},
     {ONE, -12, -51},
     {0xD7C3, 0xD7B0, 0xC8C3, 0xC8B0}                                                                                                },
    {4,
     {{80, -240, -128}, {80, -128, -128}, {64, -208, -192}, {64, -128, -192}},
     {4004, 9, -861},
     {0xADFF, 0xADEC, 0x96FA, 0x96EC}                                                                                                },
    {4,
     {{80, -32, -128}, {64, -48, -192}, {80, -128, -128}, {64, -128, -192}},
     {3940, 169, -1106},
     {0xAED4, 0x97D9, 0xAEE7, 0x97E7}                                                                                                },
    {3,
     {{0, -240, -48}, {0, -240, -128}, {-80, -240, -48}, {-80, -240, -128}},
     {-3, -ONE, 4},
     {0xC5EF, 0xB6EF, 0xC5FE, 0xB6FE}                                                                                                },
    {4,
     {{0, -240, -128}, {0, -208, -208}, {-80, -240, -128}, {-64, -208, -192}},
     {3, -3852, -1391},
     {0xAFBC, 0x8FBC, 0xAFCE, 0x96CB}                                                                                                },
    {3,
     {{0, -240, -128}, {0, -240, -48}, {80, -240, -128}, {80, -240, -48}},
     {-22, -ONE, 4},
     {0xB6EF, 0xC5EF, 0xB6E0, 0xC5E0}                                                                                                },
    {4,
     {{0, -208, -208}, {0, -240, -128}, {64, -208, -192}, {80, -240, -128}},
     {7, -3852, -1391},
     {0x8FBC, 0xAFBC, 0x96AD, 0xAFA9}                                                                                                },
    {3,
     {{-80, -32, -48}, {-80, -32, -128}, {0, -32, -48}, {0, -32, -128}},
     {-19, 4095, -73},
     {0xD788, 0xC888, 0xD797, 0xC897}                                                                                                },
    {4,
     {{-80, -32, -128}, {-64, -48, -192}, {0, -32, -128}, {0, -48, -208}},
     {-407, 3805, -1462},
     {0xAEA9, 0x95AD, 0xAEBB, 0x8EBB}                                                                                                },
    {3,
     {{0, -32, -48}, {0, -32, -128}, {80, -32, -48}, {80, -32, -128}},
     {-4, ONE, 18},
     {0xD797, 0xC897, 0xD7A7, 0xC8A7}                                                                                                },
    {4,
     {{0, -48, -208}, {64, -48, -192}, {0, -32, -128}, {80, -32, -128}},
     {402, 3791, -1498},
     {0x8EBB, 0x95CA, 0xAEBB, 0xAECE}                                                                                                },
    {3,
     {{-112, -80, -80}, {-128, -80, -80}, {-112, -96, -112}, {-128, -96, -112}},
     {97, 3587, -1976},
     {0xBA88, 0xB688, 0xBA96, 0xB696}                                                                                                },
    {3,
     {{112, -80, -80}, {112, -96, -112}, {128, -80, -80}, {128, -96, -112}},
     {-94, 3597, -1957},
     {0xB688, 0xB696, 0xBA88, 0xBA96}                                                                                                },
    {3,
     {{-128, -80, -48}, {-128, -96, -16}, {-128, -80, -80}, {-128, -96, -112}},
     {-ONE, 0, 0},
     {0xF162, 0xF867, 0xE762, 0xDE67}                                                                                                },
    {3,
     {{128, -80, -48}, {128, -80, -80}, {128, -96, -16}, {128, -96, -112}},
     {ONE, 26, 5},
     {0xF161, 0xE761, 0xF966, 0xDE66}                                                                                                },
    {3,
     {{-112, -96, -112}, {-128, -96, -112}, {-112, -128, -128}, {-128, -128, -128}},
     {-19, 2047, -3548},
     {0xBA9A, 0xB69A, 0xBAA6, 0xB6A6}                                                                                                },
    {3,
     {{112, -96, -112}, {112, -128, -128}, {128, -96, -112}, {128, -128, -128}},
     {71, 2058, -3541},
     {0xB699, 0xB6A5, 0xBA99, 0xBAA5}                                                                                                },
    {3,
     {{-128, -96, -16}, {-128, -128, 0}, {-128, -96, -112}, {-128, -128, -128}},
     {-ONE, 44, -8},
     {0xF867, 0xFE6E, 0xDE67, 0xDA6E}                                                                                                },
    {3,
     {{128, -96, -16}, {128, -96, -112}, {128, -128, 0}, {128, -128, -128}},
     {ONE, 2, 8},
     {0xF966, 0xDE66, 0xFE6E, 0xD96E}                                                                                                },
    {3,
     {{-112, -128, -128}, {-128, -128, -128}, {-112, -160, -128}, {-128, -160, -128}},
     {-94, 5, -4095},
     {0xBAA9, 0xB6A9, 0xBAB6, 0xB6B6}                                                                                                },
    {3,
     {{112, -128, -128}, {112, -160, -128}, {128, -128, -128}, {128, -160, -128}},
     {8, -3, -ONE},
     {0xB6A9, 0xB6B6, 0xBBA9, 0xBBB6}                                                                                                },
    {3,
     {{-112, -192, -16}, {-128, -192, -16}, {-112, -160, 0}, {-128, -160, 0}},
     {43, -2254, 3420},
     {0xC389, 0xBF89, 0xC395, 0xBF95}                                                                                                },
    {3,
     {{112, -192, -16}, {112, -160, 0}, {128, -192, -16}, {128, -160, 0}},
     {41, -2252, 3421},
     {0xBF89, 0xBF95, 0xC389, 0xC395}                                                                                                },
    {3,
     {{-128, -128, 0}, {-128, -160, 0}, {-128, -128, -128}, {-128, -160, -128}},
     {-ONE, -29, -6},
     {0xFE6E, 0xFD78, 0xDA6E, 0xDA78}                                                                                                },
    {3,
     {{128, -128, 0}, {128, -128, -128}, {128, -160, 0}, {128, -160, -128}},
     {ONE, 3, 8},
     {0xFE6E, 0xD96E, 0xFE79, 0xD978}                                                                                                },
    {3,
     {{-112, -160, -128}, {-128, -160, -128}, {-112, -192, -112}, {-128, -192, -112}},
     {-3, -2136, -3495},
     {0xBA9A, 0xB69A, 0xBAA6, 0xB6A6}                                                                                                },
    {3,
     {{112, -160, -128}, {112, -192, -112}, {128, -160, -128}, {128, -192, -112}},
     {63, -2172, -3472},
     {0xB799, 0xB7A5, 0xBB99, 0xBBA5}                                                                                                },
    {3,
     {{-112, -208, -80}, {-112, -192, -112}, {-128, -208, -80}, {-128, -192, -112}},
     {78, -3485, -2151},
     {0xBA95, 0xBA89, 0xB695, 0xB689}                                                                                                },
    {3,
     {{112, -208, -80}, {128, -208, -80}, {112, -192, -112}, {128, -192, -112}},
     {-44, -3505, -2120},
     {0xB695, 0xBA95, 0xB689, 0xBA89}                                                                                                },
    {3,
     {{-128, -160, -128}, {-128, -160, 0}, {-128, -192, -112}, {-128, -192, -16}},
     {-ONE, -7, -6},
     {0xDA78, 0xFD78, 0xDE7F, 0xF97F}                                                                                                },
    {3,
     {{128, -160, -128}, {128, -192, -112}, {128, -160, 0}, {128, -192, -16}},
     {ONE, -3, 3},
     {0xD978, 0xDE80, 0xFE79, 0xF980}                                                                                                },
    {3,
     {{-112, -192, -16}, {-112, -208, -48}, {-128, -192, -16}, {-128, -208, -48}},
     {19, -3403, 2279},
     {0xC2A6, 0xC29A, 0xBEA6, 0xBE9A}                                                                                                },
    {3,
     {{112, -192, -16}, {128, -192, -16}, {112, -208, -48}, {128, -208, -48}},
     {14, -3404, 2279},
     {0xBEA5, 0xC2A5, 0xBE99, 0xC299}                                                                                                },
    {3,
     {{-112, -208, -48}, {-112, -208, -80}, {-128, -208, -48}, {-128, -208, -80}},
     {-125, -4094, 28},
     {0xC2B5, 0xC2A8, 0xBEB5, 0xBEA8}                                                                                                },
    {3,
     {{-128, -192, -16}, {-128, -208, -48}, {-128, -192, -112}, {-128, -208, -80}},
     {-4095, 85, -19},
     {0xF97F, 0xF184, 0xDE7F, 0xE684}                                                                                                },
    {3,
     {{112, -208, -48}, {128, -208, -48}, {112, -208, -80}, {128, -208, -80}},
     {125, -4094, -13},
     {0xBEB6, 0xC2B6, 0xBEA9, 0xC2A9}                                                                                                },
    {3,
     {{128, -192, -16}, {128, -192, -112}, {128, -208, -48}, {128, -208, -80}},
     {ONE, -41, 3},
     {0xF980, 0xDE80, 0xF185, 0xE785}                                                                                                },
    {3,
     {{-112, -96, -16}, {-128, -96, -16}, {-112, -80, -48}, {-128, -80, -48}},
     {99, 3465, 2181},
     {0xC399, 0xBF99, 0xC3A5, 0xBFA5}                                                                                                },
    {3,
     {{112, -96, -16}, {112, -80, -48}, {128, -96, -16}, {128, -80, -48}},
     {-21, 3451, 2206},
     {0xBF99, 0xBFA5, 0xC399, 0xC3A5}                                                                                                },
    {3,
     {{-112, -80, -48}, {-128, -80, -48}, {-112, -80, -80}, {-128, -80, -80}},
     {28, ONE, 20},
     {0xC2A8, 0xBEA8, 0xC2B5, 0xBEB5}                                                                                                },
    {3,
     {{112, -80, -48}, {112, -80, -80}, {128, -80, -48}, {128, -80, -80}},
     {54, ONE, -9},
     {0xBFAA, 0xBFB7, 0xC3AA, 0xC3B7}                                                                                                },
    {3,
     {{-112, -128, 0}, {-128, -128, 0}, {-112, -96, -16}, {-128, -96, -16}},
     {-197, 2249, 3418},
     {0xC38A, 0xBF8A, 0xC395, 0xBF95}                                                                                                },
    {3,
     {{112, -128, 0}, {112, -96, -16}, {128, -128, 0}, {128, -96, -16}},
     {-75, 2373, 3338},
     {0xBF8B, 0xBF96, 0xC38A, 0xC396}                                                                                                },
    {3,
     {{48, 48, -80}, {48, 48, -96}, {48, 112, -80}, {48, 112, -96}},
     {-ONE, 0, -12},
     {0xD5EB, 0xCEEB, 0xD5DA, 0xCEDA}                                                                                                },
    {3,
     {{-48, 48, -80}, {-48, 112, -80}, {-48, 48, -96}, {-48, 112, -96}},
     {ONE, -1, -27},
     {0xD7EB, 0xD7DB, 0xD0EB, 0xD0DB}                                                                                                },
    {3, {{64, 112, -80}, {64, 112, -96}, {64, 48, -80}, {64, 48, -96}},                {ONE, 0, 1},  {0xD7DB, 0xD0DB, 0xD7EB, 0xD0EB}},
    {3,
     {{-64, 112, -80}, {-64, 48, -80}, {-64, 112, -96}, {-64, 48, -96}},
     {-ONE, 0, 45},
     {0xD5DA, 0xD6EB, 0xCEDA, 0xCEEB}                                                                                                },
    {3,
     {{48, -32, -80}, {48, -32, -96}, {48, 48, -80}, {48, 48, -96}},
     {-ONE, 4, -1},
     {0xD5FE, 0xCEFE, 0xD5EB, 0xCEEB}                                                                                                },
    {3,
     {{-48, -32, -80}, {-48, 48, -80}, {-48, -32, -96}, {-48, 48, -96}},
     {ONE, 0, -37},
     {0xD7FE, 0xD7EB, 0xD0FE, 0xD0EB}                                                                                                },
    {3,
     {{48, 112, -96}, {48, 48, -96}, {64, 112, -96}, {64, 48, -96}},
     {-53, -24, -ONE},
     {0xC8DA, 0xC8EB, 0xCDDA, 0xCDEB}                                                                                                },
    {3,
     {{-48, 112, -96}, {-64, 112, -96}, {-48, 48, -96}, {-64, 48, -96}},
     {7, 21, -ONE},
     {0xCDDA, 0xC8DA, 0xCDEB, 0xC8EB}                                                                                                },
    {3,
     {{64, 48, -80}, {64, 48, -96}, {64, -32, -80}, {64, -32, -96}},
     {4095, 0, 79},
     {0xD7EB, 0xD0EB, 0xD7FE, 0xD0FE}                                                                                                },
    {3, {{48, 48, -96}, {48, -32, -96}, {64, 48, -96}, {64, -32, -96}},                {0, 1, -ONE}, {0xC8EB, 0xC8FE, 0xCDEB, 0xCDFE}},
    {3,
     {{-64, 48, -80}, {-64, -32, -80}, {-64, 48, -96}, {-64, -32, -96}},
     {-ONE, 9, -21},
     {0xD6EB, 0xD5FE, 0xCEEB, 0xCEFE}                                                                                                },
    {3,
     {{-48, 48, -96}, {-64, 48, -96}, {-48, -32, -96}, {-64, -32, -96}},
     {32, 25, -ONE},
     {0xCDEB, 0xC8EB, 0xCDFE, 0xC8FE}                                                                                                },
    {3,
     {{48, 112, -80}, {48, 112, -96}, {64, 112, -80}, {64, 112, -96}},
     {28, 4095, -63},
     {0xBED0, 0xB8D0, 0xBED3, 0xB8D3}                                                                                                },
    {3,
     {{-48, 112, -80}, {-64, 112, -80}, {-48, 112, -96}, {-64, 112, -96}},
     {17, 4095, 87},
     {0xBED3, 0xBED0, 0xB8D3, 0xB8D0}                                                                                                },
    {4,
     {{0, -208, -208}, {64, -208, -192}, {0, -128, -224}, {64, -128, -192}},
     {1146, -128, -3930},
     {0x81F9, 0x96FA, 0x7FEC, 0x96EC}                                                                                                },
    {4,
     {{0, -128, -224}, {64, -128, -192}, {0, -48, -208}, {64, -48, -192}},
     {1362, 187, -3859},
     {0x7FE7, 0x97E7, 0x81D9, 0x97D9}                                                                                                },
    {3,
     {{-80, -128, -48}, {-80, -128, -128}, {-80, -32, -48}, {-80, -32, -128}},
     {-ONE, -39, -33},
     {0xD7C3, 0xC8C3, 0xD7B0, 0xC8B0}                                                                                                },
    {3,
     {{-80, -128, -48}, {-80, -240, -48}, {-80, -128, -128}, {-80, -240, -128}},
     {-ONE, 0, -10},
     {0xD7C3, 0xD7D7, 0xC8C3, 0xC8D7}                                                                                                },
};

AreaDefRow g_AreaDefRows[AREA049_DEF_ROWS_COUNT] = {
    {{72, 1, 0, 128}, g_AreaDefTarget0}
};

/* D_801F5C00 */
u8 g_AreaRoutePoints[AREA049_ROUTE_BYTES] ALIGNED(4) = {0, 0, 96, 0, 0, 0, 0, 0};

/* D_801F5C08 */
FlaggedTriggerBox g_AreaPlantConveyorBoxes[AREA049_CONVEYOR_BOX_COUNT] ALIGNED(4) = {
    {60, 32, 61, 50, 5, 2},
    {42, 20, 43, 30, 1, 2},
    {11, 9,  28, 10, 7, 2},
    {7,  17, 8,  25, 1, 3},
    {2,  39, 3,  54, 1, 3},
    {11, 59, 23, 60, 3, 2},
    {28, 45, 39, 46, 7, 3},
};

Callback g_AreaSteps[AREA049_STEPS_COUNT] = {Area_AnswerPickMessageFlag59,
                                             UI_MessageAnswerSetFromAnswerMessages,
                                             Area_SetSceneFlag63,
                                             Area_ClearCellCodes,
                                             Area_SetCellCodes,
                                             Area_PlantCheckSlot1Rei,
                                             Area_PlantCheckSlot2Rei,
                                             Area_AddCameraOffsetY20,
                                             Area_SubCameraOffsetY20,
                                             Area_ResetCameraOffsetY,
                                             Area_ClaimPartySlot0Type4,
                                             Area_ClaimPartySlot1Type4,
                                             Area_ClaimPartySlot2Type4,
                                             Area_ClearMomoCells,
                                             Area_SpawnSparksForMomo,
                                             Area_DoNothing,
                                             Area_SubCameraOffsetY4,
                                             Area_AddCameraOffsetY4,
                                             Area_ResetCameraAlt,
                                             Area_ClaimPartySlot2Type3,
                                             Area_ClearCellCodeBlock,
                                             Area_ConfirmInteract,
                                             Area_ConfirmInteract6};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       g_AreaRoutePoints,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[15],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       7,
                       7,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[2],
                       NULL};

/* D_801F5CD4 */
u16 g_AreaPlantChoiceMessages[AREA049_CHOICE_MSG_COUNT] = {179, 180};

/* D_801F5CD8 */
u16 g_AreaAnswerMessages[AREA049_CHOICE_MSG_COUNT] = {181, 182};

/* D_801F5CDC */
AreaSwitchTrigger g_AreaPlantSwitchTriggers[AREA049_SWITCH_COUNT] ALIGNED(4) = {
    {9,  61, 1, 2},
    {28, 58, 1, 2},
    {4,  37, 7, 2},
    {59, 52, 7, 2},
    {46, 23, 7, 2},
    {27, 35, 1, 3},
    {31, 41, 7, 3},
    {33, 11, 1, 3},
    {73, 54, 1, 3},
};
