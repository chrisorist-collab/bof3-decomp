#include "commu00_00.h"

/* func_801F0BF4 */
MATCH void Fairy_SetLabelRoomType0(u8 task_index) {
    u8 variant;

    variant = RANDOM_MASK(0x7);
    if (variant >= 5) {
        variant -= 4;
    }
    g_Actors[task_index].vars[3]    = 1;
    g_Actors[task_index].message_id = variant + 0xC2;
}

/* room `subtype` (+1 of the 8-byte room rows based at g_FairyRooms). */

/* func_801F0C6C */
MATCH void Fairy_SetLabelRoomType4(u8 task_index, u8 record_type_index) {
    SELF(Actor)->vars[3] = 1;

    if ((g_SaveData.fairy_culture == 7 && VILLAGE_ROOM_SUBTYPE(record_type_index) != 0) ||
        (g_SaveData.fairy_job_progress == 0xA && VILLAGE_ROOM_SUBTYPE(record_type_index) == 0)) {
        g_Actors[task_index].message_id = 0xCC;
    } else {
        g_Actors[task_index].message_id = VILLAGE_ROOM_SUBTYPE(record_type_index) + 0xC8;
    }
}

/* Focus style byte of each 8-byte room entry. */
#define RECORD_TYPE_FIELD_2(index) (g_FairyRoomStyles[((index) & BYTE_MASK) * 8])

/* func_801F0D3C */
MATCH void Fairy_SetLabelRoomType5(u8 task_index, u8 record_type_index) {
    u32 key_term;
    u32 field_term;

    if (g_FairyRoomTypeCounts[record_type_index & BYTE_MASK] != 0) {
        SELF(Actor)->vars[3]                        = 1;
        g_Actors[task_index & BYTE_MASK].message_id = (g_FairyRoomTypeCounts[record_type_index & BYTE_MASK] + 0xD1);
    } else {
        SELF(Actor)->vars[3]                        = 5;
        g_Actors[task_index & BYTE_MASK].message_id = 0xC008;
        SELF(Actor)->args[0]                        = 0;
        key_term                                    = (VILLAGE_ROOM_SUBTYPE(record_type_index) << 1);
        field_term                                  = (RECORD_TYPE_FIELD_2(record_type_index) + 0x11);
        SELF(Actor)->args[1]                        = key_term + field_term;
    }
}

/* func_801F0E1C */
MATCH void Fairy_SetLabelRoomType6(u8 task_index, u8 record_type_index) {
    if (g_FairyRoomTypeCounts[record_type_index] == 0) {
        SELF(Actor)->vars[3]                        = 5;
        SELF(Actor)->args[0]                        = 1;
        SELF(Actor)->args[1]                        = 1;
        g_Actors[task_index & BYTE_MASK].message_id = 0xCA;
    } else {
        SELF(Actor)->vars[3]                        = 1;
        g_Actors[task_index & BYTE_MASK].message_id = (g_FairyRoomTypeCounts[record_type_index] | 0xC000);
    }
}

/* func_801F0EC8 */
MATCH void Fairy_SetLabelRoomType7(u8 task_index) {
    SELF(Actor)->vars[3]                        = 1;
    g_Actors[task_index & BYTE_MASK].message_id = 0xC003;
}

/* func_801F0F08 */
MATCH void Fairy_SetLabelRoomType8(u8 source_index, u8 task_index, u8 record_type_index) {
    u32 elapsed;
    u32 bucket;

    SELF(Actor)->vars[3] = 1;

    elapsed = g_SaveData.battle_count - g_FairyJobs[source_index].progress_anchor;
    if (elapsed < 20) {
        bucket = 0;
    } else if (elapsed < 40) {
        bucket = 1;
    } else {
        bucket = 2;
    }

    g_Actors[task_index].message_id = g_FairyFortuneMessages[bucket][g_FairyRoomTypeCounts[record_type_index]];
}

/* func_801F0FBC */
MATCH void Fairy_SetLabelRoomType9(u8 source_index, u8 task_index, u8 record_type_index) {
    if (g_FairyJobs[source_index].record_state == 0) {
        SELF(Actor)->vars[3]                        = 1;
        g_Actors[task_index & BYTE_MASK].message_id = 0x51;
    } else if (g_FairyJobs[source_index].record_state == 1) {
        SELF(Actor)->header.flags = 0;
    } else {
        SELF(Actor)->vars[3]                        = 1;
        g_Actors[task_index & BYTE_MASK].message_id = 0xC004;
    }
}

/* func_801F1064 */
MATCH void Fairy_SetLabelRoomType10(u8 task_index, u8 record_type_index) {
    if (g_FairyRoomTypeCounts[record_type_index] != 0) {
        SELF(Actor)->vars[3]                        = 1;
        g_Actors[task_index & BYTE_MASK].message_id = (g_FairyRoomTypeCounts[record_type_index] + 0xCF);
    } else {
        SELF(Actor)->vars[3]                        = 5;
        SELF(Actor)->args[0]                        = 6;
        SELF(Actor)->args[1]                        = 0;
        g_Actors[task_index & BYTE_MASK].message_id = 0xCB;
    }
}

/* func_801F1110 */
MATCH void Fairy_SetLabelRoomType11(u8 task_index, u8 record_type_index) {
    u8* counts;
    u32 variant;

    SELF(Actor)->vars[3] = 1;
    counts               = (u8*)g_FairyRoomTypeCounts;
    variant              = counts[record_type_index];

    if (variant == 0) {
        g_Actors[task_index].message_id = 0xC009;
    } else if (variant == 1) {
        if (SYS_TestFlag(g_SceneEventFlags, 0x92)) {
            g_Actors[task_index].message_id = 0xC00B;
        } else {
            g_Actors[task_index].message_id = 0xD4;
        }
    } else {
        g_Actors[task_index].message_id = 0xD5;
    }
}

/* func_801F1204 */
MATCH void Fairy_SetLabelRoomType12(u8 task_index, u8 record_type_index) {
    SELF(Actor)->vars[3]            = 1;
    g_Actors[task_index].message_id = (g_FairyRoomTypeCounts[record_type_index] + 0xC005);
}

/* func_801F1254 */
MATCH void Fairy_SetLabelRoomType13(u8 task_index) {
    SELF(Actor)->vars[3]                        = 1;
    g_Actors[task_index & BYTE_MASK].message_id = 0xC00A;
}

/* func_801F1294 */
MATCH static s32 Fairy_StartCommu01Scene(u8* active_ui) {
    FAIRY_VILLAGE_ACTIVE_UI = active_ui;
    g_SceneEventState.mode  = 14;
    Game_SetScriptActive();
    return 0;
}

/* FAKE: the outer index is spelled `<< 3`; `* 8` lets combine fold the -1 into
 * the table base (g_FairyRoomLevels-8) and loses the retail addiu/sll pair. */
/* func_801F12C8 */
MATCH static s32 Fairy_StockShopFromJob(volatile Actor* slot) {
    g_GameShopStock[slot->args[1]].item_count = g_FairyRoomLevels[(g_FairyJobs[slot->vars[2]].type - 1) << 3];
    return 0;
}

/* func_801F1318 */
MATCH static s32 Fairy_ShowPlayRecordMessage(void) {
    char*       dest;
    const char* fmt;

    dest = (char*)g_TextVariables;
    fmt  = g_FairyRecordFormat;
    TEXT_Format(dest, fmt, g_PlayClock.hours);
    TEXT_Format(dest + 0x20, fmt, g_PlayClock.minutes);
    TEXT_Format(dest + 0x40, fmt, g_SaveData.battle_count);
    TEXT_Format(dest + 0x60, fmt, g_SaveData.total_zenny_earned);
    MESSAGE_START_WAIT(MSG_AREA175_PLAY_RECORD_INTRO);
    return 0;
}

/* func_801F13B8 */
MATCH static s32 Fairy_ShowDrawerRecordMessage(void) {
    char*       dest;
    const char* fmt;

    dest = (char*)g_TextVariables;
    fmt  = g_FairyRecordFormat;
    TEXT_Format(dest, fmt, g_SaveData.chests_opened);
    TEXT_Format(dest + 0x20, fmt, g_SaveData.search_spots_found);
    TEXT_Format(dest + 0x40, fmt, g_SaveData.fishing_sessions);
    MESSAGE_START_WAIT(MSG_AREA175_PLAY_RECORD_DRAWERS);
    return 0;
}

/* func_801F1444 */
MATCH static s32 Fairy_StartGiftScene(u8* active_ui) {
    FAIRY_VILLAGE_ACTIVE_UI     = active_ui;
    g_SceneEventState.mode      = 21;
    g_SceneEventState.selection = active_ui[5];
    Game_SetScriptActive();
    return 0;
}

/* func_801F1484 */
MATCH static s32 Fairy_StartExploreRewardScene(u8* active_ui) {
    FAIRY_VILLAGE_ACTIVE_UI     = active_ui;
    g_SceneEventState.mode      = 22;
    g_SceneEventState.selection = active_ui[5];
    Game_SetScriptActive();
    return 0;
}

/* func_801F14C4 */
MATCH static s32 Fairy_StartCommu02Scene(u8* active_ui) {
    FAIRY_VILLAGE_ACTIVE_UI = active_ui;
    g_SceneEventState.mode  = 23;
    Game_SetScriptActive();
    return 0;
}

/* func_801F14F8 */
MATCH static s32 Fairy_StartCommu02SceneSetPayout(u8* active_ui) {
    FAIRY_VILLAGE_ACTIVE_UI = active_ui;
    g_SceneEventState.mode  = 0x17;
    Game_SetScriptActive();
    g_CasinoPayoutSet = 1;
    return 0;
}

/* func_801F1538 */
MATCH static s32 Fairy_StartNicknameScene(u8* active_ui) {
    g_SceneEventState.mode      = 23;
    FAIRY_VILLAGE_ACTIVE_UI     = active_ui;
    g_SceneEventState.selection = 3;
    Game_SetScriptActive();
    return 0;
}

/* func_801F1578 */
MATCH static s32 Fairy_StartCommu03Scene(u8* active_ui) {
    FAIRY_VILLAGE_ACTIVE_UI     = active_ui;
    g_SceneEventState.mode      = 24;
    g_SceneEventState.selection = active_ui[5];
    Game_SetScriptActive();
    return 0;
}

/* func_801F15B8 */
MATCH static s32 Fairy_StartFarewellStream(u8* active_ui) {
    FAIRY_VILLAGE_ACTIVE_UI     = active_ui;
    g_SceneEventState.mode      = 60;
    g_SceneEventState.selection = active_ui[5];
    Game_SetScriptActive();
    return 0;
}

/* func_801F15F8 */
MATCH static s32 Fairy_StartCommu04Scene(u8* active_ui) {
    FAIRY_VILLAGE_ACTIVE_UI     = active_ui;
    g_SceneEventState.mode      = 25;
    g_SceneEventState.selection = active_ui[5];
    Game_SetScriptActive();
    return 0;
}

/* func_801F1638 */
MATCH static void Fairy_ResumeActiveActor(void) {
    Actor* record = (Actor*)FAIRY_VILLAGE_ACTIVE_UI;

    SELF_SET(record);
    record->direction = record->target_direction;
    Script_DispatchSelector(SELF(Actor)->direction);
}

/* Shared code, placed here for link order. */
#include "shared/Scene_ClearEventState.inc.c"

/* func_801F16BC */
MATCH void Fairy_RunCommu01Scene(void) {
    SYS_DISPATCH_BYTE(g_FairyCommu01StepHandlers, g_SceneEventState.step);
}

/* FAKE: holds the state cell address in a local pointer so it stays in a
 * callee-saved register across the request call, as the original does. */
/* func_801F16F8 */
MATCH void Fairy_AskHelpTopic(void) {
    u8* state;
    s8* variant;

    state = &g_GameRequest;
    if (*state != GAME_REQUEST_MESSAGE) {
        if (g_UIMessageState.request == 0xF9) {
            variant = &g_SceneEventState.step;
            *variant += 1;
        } else {
            UI_MessageStartArea(MSG_AREA175_ASK_HELP_TOPIC);
            *state = GAME_REQUEST_MESSAGE;
        }
    }
}

/* func_801F1770 */
MATCH void Fairy_LoadCommu01(void) {
    s8* state;

    EMI_ArchiveLoad(EMI_SLOT_COMMU01);
    state = &g_SceneEventState.step;
    *state += 1;
}

/* Cleared here: D_801F2944/D_801F2945 also serve Fairy_RunFarewellStream's selection
 * latch, while the four bytes g_CommuStep..D_801F294F have no reader. */

/* func_801F17A4 */
MATCH void Fairy_EndEventLoad(void) {
    if (EMI_IsReady()) {
        GFX_PaletteReset();
        g_GfxPalettePending    = 1;
        g_CommuStep            = 0;
        g_CommuSubStep         = 0;
        g_CommuSubSubStep      = 0;
        g_CommuExitFlag        = 0;
        g_CommuChoicePrimary   = 0;
        g_CommuChoiceSecondary = 0;
        FAIRY_EVENT_STEP       = FAIRY_EVENT_STEP + 1;
    }
}

/* func_801F1824 */
MATCH void Fairy_ReloadPartySprites(void) {
    u8 variant;

    g_EmiStreamFlags = 0x20;
    EMI_ArchiveLoadFamily(g_EmiLoadedCharacterIndex & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PL);
    variant          = g_SceneEventState.step;
    variant          = variant + 1;
    g_SceneEventStep = variant;
}

/* func_801F1874 */
MATCH void Fairy_EndCommu01(void) {
    if (EMI_IsReady()) {
        Scene_ClearEventState();
        Fairy_ResumeActiveActor();
        Fairy_SumClearBuildPower();
        Fairy_ProgressType5Rooms();
    }
}

/* func_801F18BC */
MATCH void Fairy_RunGiftScene(void) {
    SYS_DISPATCH_BYTE(g_FairyGiftStepHandlers, g_SceneEventState.step);
}

/* 4-byte gift-shop row: the battle count, the item index and the item type;
 * the handlers take the type first. */

/* func_801F18F8 */
MATCH void Fairy_GrantGift(void) {
    FairyGift buf[FAIRY_GIFT_COUNT];
    u8*       src;
    s32       i;
    s32       j;
    u32       elapsed;

    memcpy(buf, g_FairyGifts, sizeof(buf));
    elapsed = g_SaveData.battle_count - g_FairyJobs[g_SceneEventState.selection].progress_anchor;
    for (i = 0; i < 20; i++) {
        if (elapsed < buf[i].num_battles) {
            break;
        }
    }
    i -= 1;
    if (i < 0) {
        UI_MessageStartArea(MSG_AREA175_GIFT_NOTHING);
    } else {
        src = Item_GetRecord(buf[i].item_type, buf[i].item_index);
        for (j = 0; j < 12; j++) {
            g_TextVariables[0][j] = src[j];
        }
        g_TextVariables[0][12] = 0;
        UI_MessageStartArea(MSG_AREA175_GIFT_RECEIVED);
        if (!(Item_Add(buf[i].item_type, buf[i].item_index, 1, 0) & BYTE_MASK)) {
            FAIRY_EVENT_STEP = FAIRY_EVENT_STEP + 1;
        } else {
            g_FairyJobs[g_SceneEventState.selection].progress_anchor = g_SaveData.battle_count;
        }
    }
    g_GameRequest    = GAME_REQUEST_MESSAGE;
    FAIRY_EVENT_STEP = FAIRY_EVENT_STEP + 1;
}

/* func_801F1AFC */
MATCH void Fairy_EndGiftScene(void) {
    if (g_GameRequest == GAME_REQUEST_IDLE) {
        Scene_ClearEventState();
        Fairy_ResumeActiveActor();
    }
}

/* FAKE: holds the state cell address in a local pointer so it stays in a
 * callee-saved register across the request call, as the original does. */
/* func_801F1B30 */
MATCH void Fairy_WarnGiftItemsFull(void) {
    u8* state;

    state = &g_GameRequest;
    if (*state == GAME_REQUEST_IDLE) {
        UI_MessageStartArea(MSG_AREA175_GIFT_ITEMS_FULL);
        *state           = GAME_REQUEST_MESSAGE;
        FAIRY_EVENT_STEP = FAIRY_EVENT_STEP - 1;
    }
}

/* func_801F1B8C */
MATCH void Fairy_RunExploreReward(void) {
    SYS_DISPATCH_BYTE(g_FairyExploreRewardStepHandlers, g_SceneEventState.step);
}

/* 4-byte weighted-roll entry: a value followed by three weight bytes. */

/* func_801F1BC8 */
MATCH void Fairy_RollExploreReward(void) {
    FairyRewardRoll buf[FAIRY_EXPLORE_TRIP_COUNT];
    u8*             edp;
    u8*             edp_tail;
    u8*             src;
    u32             roll;
    u8              state;
    s32             i;
    s32             offset;
    u8              high;
    u8              low;

    memcpy(buf, g_FairyExploreRewardRolls, sizeof(buf));
    edp   = &g_SceneEventState.selection;
    state = g_FairyJobs[*edp].record_state;
    if (state == 3) {
        UI_MessageStartArea(MSG_AREA175_EXPLORE_FOUND_NOTHING);
        g_FairyJobs[*edp].progress_anchor = g_SaveData.battle_count;
        /* FAKE: retail keeps this arm's anchor stamp in place; the barrier
        * stops the cross-jump that merges it into the state-2 tail. */
        FAKE_BARRIER();
        g_FairyJobs[*edp].record_state                = 0;
        ((Actor*)FAIRY_VILLAGE_ACTIVE_UI)->message_id = 0x51;
    } else if (state == 2) {
        roll = RANDOM_MASK(0x7F);
        if (roll >= 101) {
            roll = 0x64;
        }
        offset = g_FairyJobs[*edp].type - 1;
        if ((u8)roll < buf[g_FairyRoomSubtypes[offset * 8]].value) {
            roll = 0;
        } else {
            roll -= buf[g_FairyRoomSubtypes[offset * 8]].value;
        }
        offset = g_FairyJobs[g_SceneEventState.selection].type - 1;
        for (i = 1; i < 3; i++) {
            if (buf[g_FairyRoomSubtypes[offset * 8]].weights[i - 1] >= (u8)roll) {
                break;
            }
            roll -= buf[g_FairyRoomSubtypes[offset * 8]].weights[i - 1];
        }
        i      = (i - 1) * 16;
        offset = i + RANDOM_MASK(0xF);
        high   = g_FairyExploreRewards[offset].item_type;
        low    = g_FairyExploreRewards[offset].item_index;
        if (!(Item_Add(high, low, 1, 0) & BYTE_MASK)) {
            UI_MessageStartArea(MSG_AREA175_EXPLORE_ITEMS_FULL);
        } else {
            /* The item pair was rejected: skip the refresh tail. */
            src = Item_GetRecord(high, low);
            for (i = 0; i < 12; i++) {
                g_TextVariables[0][i] = src[i];
            }
            g_TextVariables[0][12] = 0;
            UI_MessageStartArea(MSG_AREA175_EXPLORE_FOUND_ITEM);
            edp_tail                                                   = &g_SceneEventState.selection;
            g_FairyJobs[*edp_tail].progress_anchor                     = g_SaveData.battle_count;
            /* FAKE: retail reloads the index through the materialized pointer. */
            g_FairyJobs[*FAKE_VOLATILE_PTR(u8, edp_tail)].record_state = 0;
            ((Actor*)FAIRY_VILLAGE_ACTIVE_UI)->message_id              = 0x51;
        }
    } else {
    }
    /* No live state: leave the record untouched. */
    g_GameRequest    = GAME_REQUEST_MESSAGE;
    FAIRY_EVENT_STEP = FAIRY_EVENT_STEP + 1;
}

/* func_801F1E74 */
MATCH void Fairy_RunCommu02Scene(void) {
    SYS_DISPATCH_BYTE(g_FairyCommu02StepHandlers, g_SceneEventState.step);
}

/* func_801F1EB0 */
MATCH void Fairy_LoadCommu02(void) {
    g_AreaWalkFlags |= AREA_WALK_BUSY_ALL;
    if (g_SceneEventState.selection == 3) {
        EMI_ArchiveLoad(EMI_SLOT_COMMU02B);
    } else {
        EMI_ArchiveLoad(EMI_SLOT_COMMU02);
    }
    FAIRY_EVENT_STEP = FAIRY_EVENT_STEP + 1;
}

/* func_801F1F10 */
MATCH void Fairy_UpdateCommu02Events(void) {
    SYS_DISPATCH_BYTE(g_FairyCommu02Events, g_SceneEventState.selection);
}

/* func_801F1F4C */
MATCH void Fairy_EndCommu02Load(void) {
    if (EMI_IsReady() != 0) {
        g_AreaWalkFlags &= ~AREA_WALK_BUSY_ALL;
        Scene_ClearEventState();
        Fairy_ResumeActiveActor();
    }
}

/* func_801F1F9C */
MATCH void Fairy_RunCommu03Scene(void) {
    SYS_DISPATCH_BYTE(g_FairyCommu03StepHandlers, g_SceneEventState.step);
}

/* func_801F1FD8 */
MATCH void Fairy_LoadCommu03(void) {
    g_AreaWalkFlags |= AREA_WALK_BUSY_ALL;
    EMI_ArchiveLoad(EMI_SLOT_COMMU03);
    FAIRY_EVENT_STEP = FAIRY_EVENT_STEP + 1;
}

/* func_801F2020 */
MATCH void Fairy_RunCommu04Scene(void) {
    SYS_DISPATCH_BYTE(g_FairyCommu04StepHandlers, g_SceneEventState.step);
}

/* func_801F205C */
MATCH void Fairy_GrantCopyResult(void) {
    enum {
        COPY_CATEGORY_MASK = 0xF
    };

    u32 record_byte;
    u8  entry_index;
    u8  variant;
    u16 message_id;
    u8* src;
    u8* edp;
    s32 i;
    u8  index;

    record_byte = g_FairyJobs[g_SceneEventState.selection].copy_slot_state;
    entry_index = record_byte >> 4;
    variant     = entry_index;
    if (g_FairyCopyOutcomes[variant].count.half == 0) {
        message_id = g_FairyCopyOutcomes[variant].message_id;
        if (variant == 0) {
            FAIRY_EVENT_STEP = 2;
        } else {
            index            = g_SceneEventState.step;
            index            = index + 1;
            g_SceneEventStep = index;
        }
    } else {
        /* FAKE: for-loop init + indexed copy, the shape the matched twin
         * Fairy_GrantGift in this unit uses: cc1 emits the `i = 0` before the
         * call-result copy (retail `move v1,zero` at 0xb0, `move a0,v0` at
         * 0xb4). */
        src = Item_GetRecord(record_byte & COPY_CATEGORY_MASK, g_FairyJobs[g_SceneEventState.selection].record_state);
        for (i = 0; i < 12; i++) {
            g_TextVariables[0][i] = src[i];
        }
        g_TextVariables[0][12] = 0;
        edp                    = &g_SceneEventState.selection;
        if (Item_Add(g_FairyJobs[*edp].copy_slot_state & COPY_CATEGORY_MASK, g_FairyJobs[*edp].record_state,
                     g_FairyCopyOutcomes[entry_index].count.byte, 0) &
            BYTE_MASK) {
            g_FairyJobs[*edp].record_state    = 0;
            g_FairyJobs[*edp].copy_slot_state = 0;
            message_id                        = g_FairyCopyOutcomes[entry_index].message_id;
        } else {
            message_id = g_FairyCopyOutcomes[entry_index].full_message_id;
        }
        FAIRY_EVENT_STEP = FAIRY_EVENT_STEP + 1;
    }
    MESSAGE_START_WAIT((s16)message_id);
}

/* func_801F222C */
MATCH void Fairy_LoadCommu04(void) {
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        g_AreaWalkFlags |= AREA_WALK_BUSY_ALL;
        EMI_ArchiveLoad(EMI_SLOT_COMMU04);
        FAIRY_EVENT_STEP = FAIRY_EVENT_STEP + 1;
    }
}

/* func_801F228C */
MATCH void Fairy_RunCommu05Scene(void) {
    SYS_DISPATCH_BYTE(g_FairyCommu05StepHandlers, g_SceneEventState.step);
}

/* func_801F22C8 */
MATCH void Fairy_LoadCommu05(void) {
    if (g_FairyDeathCount == 0 && g_FairyVillagePendingQueueCount == 0 && g_FairyVillageUpdateCount == 0) {
        g_SceneEventState.mode = SCENE_EVENT_MESSAGE;
    } else {
        g_AreaWalkFlags |= AREA_WALK_BUSY_ALL;
        EMI_ArchiveLoad(EMI_SLOT_COMMU05);
        FAIRY_EVENT_STEP = FAIRY_EVENT_STEP + 1;
    }
}

/* func_801F235C */
MATCH void Fairy_EndCommu05Load(void) {
    if (EMI_IsReady()) {
        g_AreaWalkFlags &= ~AREA_WALK_BUSY_ALL;
        Scene_ClearEventState();
    }
}

/* Exe loader entry point (func_801636A0): resets the request block for `arg0`. */

/* FAKE: the original reads the variant byte through its address, kept in one register. */
/* func_801F23A4 */
MATCH static void Fairy_RunFarewellStream(void) {
    s8* variant;

    variant = &g_SceneEventState.step;
    switch (*variant) {
        case 0:
            g_CommuChoiceSecondary = g_SndBGMId;
            SND_SeqStop(g_SelectionSepSlots[g_CommuChoiceSecondary * BGM_TRACK_SIZE],
                        g_SelectionSequences[g_CommuChoiceSecondary * BGM_TRACK_SIZE]);
            SND_XAStartStream(g_CommuChoicePrimary == 0 ? 8 : 10, 1);
            FAIRY_EVENT_STEP += 1;
            break;
        case 1:
            if ((SND_XAIsIdle() & BYTE_MASK) != 0) {
                MESSAGE_START_WAIT(MSG_AREA175_SEE_YOU_LATER_END);
                *variant += 1;
            }
            break;
        case 2:
            if (g_GameRequest != *variant) {
                SND_BGMPlay(g_CommuChoiceSecondary, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_AreaWalkFlags &= ~AREA_WALK_BUSY_ALL;
                Scene_ClearEventState();
                Fairy_ResumeActiveActor();
            }
            break;
    }
}

/* Copy-shop classes are {max price, battles that reach it, multiplier}. Task rows are {x seed, y seed, mode byte}:
 * the mode byte selects mode 0/state 1 (set) or mode 6/state 0 (clear). Variant rows hold three
 * {x seed, y seed, resource id} cells. */
/* clang-format off */
/* D_801F24FC */
FairyVillage g_FairyVillage = {
    {391, 392, 732, 733, 734, 735},
    {0x04, 0x05, 0x05, 0x04, 0x05, 0x05, 0x04, 0x05, 0x05, 0x05, 0x00, 0x00},
    {15, 18, 21, 24, 27, 30, 40},
    0x00,
    {0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 0, 0, 0},
    {
        {100, 10, 60},
        {300, 12, 50},
        {500, 14, 40},
        {1000, 16, 35},
        {3000, 18, 30},
        {10000, 20, 25},
        {30000, 22, 20},
        {0xFFFF, 24, 10},
    },
    {8, 13, 17, 21, 25, 29, 33, 39},
};

/* D_801F2568 */
u8 g_FairyJobSpawnSpots[FAIRY_VILLAGE_TASK_ROW_COUNT][FAIRY_VILLAGE_TASK_ROW_FIELD_COUNT] = {
    {52, 14, 1}, {41, 31, 1}, {32, 11, 0}, {24, 13, 0}, {29, 7, 1},
    {28, 13, 0}, {26, 16, 1}, {28, 4, 1},  {46, 20, 1}, {35, 31, 1},
    {25, 7, 1},  {32, 7, 1},  {49, 15, 1}, {42, 22, 1}, {25, 32, 1},
    {46, 12, 1}, {55, 15, 1}, {45, 14, 1}, {26, 4, 1},  {42, 28, 1},
};

/* D_801F25A4 */
u8 g_FairyWorkerSpawnSpots[FAIRY_VILLAGE_VARIANT_ROW_COUNT][FAIRY_VILLAGE_VARIANT_ROW_FIELD_COUNT][FAIRY_VILLAGE_VARIANT_VARIANT_COUNT] = {
    {{45, 92, 5}, {48, 91, 5}, {42, 91, 5}},
    {{20, 71, 3}, {19, 69, 3}, {19, 74, 3}},
    {{20, 93, 3}, {19, 95, 3}, {19, 90, 3}},
    {{4, 75, 3},  {3, 73, 3},  {3, 77, 3}},
    {{4, 89, 3},  {3, 86, 3},  {3, 91, 3}},
    {{62, 76, 3}, {61, 74, 3}, {61, 79, 3}},
    {{65, 67, 3}, {64, 65, 3}, {64, 69, 3}},
    {{65, 87, 3}, {64, 84, 3}, {64, 89, 3}},
};

/* D_801F25EC */
PORT(const) Callback g_FairyCommu01StepHandlers[FAIRY_COMMU01_STEP_COUNT] = {
    Fairy_AskHelpTopic, Fairy_LoadCommu01, Fairy_EndEventLoad, Fairy_Commu01Update, Fairy_ReloadPartySprites, Fairy_EndCommu01,
};

/* D_801F2604 */
PORT(const) Callback g_FairyGiftStepHandlers[FAIRY_GIFT_STEP_COUNT] = {
    Fairy_GrantGift, Fairy_EndGiftScene, Fairy_WarnGiftItemsFull,
};

/* D_801F2610 */
PORT(const) Callback g_FairyExploreRewardStepHandlers[FAIRY_EXPLORE_REWARD_STEP_COUNT] = {
    Fairy_RollExploreReward, Fairy_EndGiftScene,
};

/* D_801F2618 */
FairyExploreReward g_FairyExploreRewards[FAIRY_EXPLORE_COUNT] = {
    {ITEM_CLAY_VASE, ITEM_CATEGORY_ITEM},
    {ITEM_CLAY_VASE, ITEM_CATEGORY_ITEM},
    {ITEM_MARBLES, ITEM_CATEGORY_ITEM},
    {ITEM_MARBLES, ITEM_CATEGORY_ITEM},
    {ITEM_MOLDY_VASE, ITEM_CATEGORY_ITEM},
    {ITEM_DIRTY_RAGS, ITEM_CATEGORY_ITEM},
    {ITEM_TEA_CUP, ITEM_CATEGORY_ITEM},
    {ITEM_BEADS, ITEM_CATEGORY_ITEM},
    {ITEM_LIFE_SHARD, ITEM_CATEGORY_ITEM},
    {ITEM_MAGIC_SHARD, ITEM_CATEGORY_ITEM},
    {ITEM_MOXA, ITEM_CATEGORY_ITEM},
    {ITEM_WISDOM_SEED, ITEM_CATEGORY_ITEM},
    {ARMOR_FLAME_SHIELD, ITEM_CATEGORY_ARMOR},
    {ARMOR_BREASTPLATE, ITEM_CATEGORY_ARMOR},
    {ARMOR_MITHRIL_HELM, ITEM_CATEGORY_ARMOR},
    {WEAPON_HIDDEN_DAGGER, ITEM_CATEGORY_WEAPON},
    {ITEM_DIRTY_RAGS, ITEM_CATEGORY_ITEM},
    {ITEM_TEA_CUP, ITEM_CATEGORY_ITEM},
    {ITEM_BEADS, ITEM_CATEGORY_ITEM},
    {ITEM_RARE_BOOK, ITEM_CATEGORY_ITEM},
    {ITEM_OLD_PAINTING, ITEM_CATEGORY_ITEM},
    {ITEM_MYRIA_ICON, ITEM_CATEGORY_ITEM},
    {ITEM_LADON_ICON, ITEM_CATEGORY_ITEM},
    {ITEM_POWER_FOOD, ITEM_CATEGORY_ITEM},
    {ITEM_PROTEIN, ITEM_CATEGORY_ITEM},
    {ITEM_SWALLOW_EYE, ITEM_CATEGORY_ITEM},
    {ITEM_FISH_HEAD, ITEM_CATEGORY_ITEM},
    {WEAPON_AP_SHELLS, ITEM_CATEGORY_WEAPON},
    {ACCESSORY_HAWKS_RING, ITEM_CATEGORY_ACCESSORY},
    {ACCESSORY_ARTEMIS_CAP, ITEM_CATEGORY_ACCESSORY},
    {ARMOR_MAGMA_ARMOR, ITEM_CATEGORY_ARMOR},
    {ARMOR_ICE_SHIELD, ITEM_CATEGORY_ARMOR},
    {ITEM_OLD_PAINTING, ITEM_CATEGORY_ITEM},
    {ITEM_MYRIA_ICON, ITEM_CATEGORY_ITEM},
    {ITEM_LADON_ICON, ITEM_CATEGORY_ITEM},
    {ITEM_LITHOGRAPH, ITEM_CATEGORY_ITEM},
    {ITEM_DRAGON_TEAR, ITEM_CATEGORY_ITEM},
    {ITEM_MOON_TEARS, ITEM_CATEGORY_ITEM},
    {ACCESSORY_IVORY_CHARM, ITEM_CATEGORY_ACCESSORY},
    {ACCESSORY_SPIRIT_RING, ITEM_CATEGORY_ACCESSORY},
    {ITEM_WISDOM_FRUIT, ITEM_CATEGORY_ITEM},
    {ARMOR_FORCE_ARMOR, ITEM_CATEGORY_ARMOR},
    {ARMOR_LACQUER_HELM, ITEM_CATEGORY_ARMOR},
    {ARMOR_MIND_SHIELD, ITEM_CATEGORY_ARMOR},
    {WEAPON_DEMONSBANE, ITEM_CATEGORY_WEAPON},
    {WEAPON_GHOSTBUSTER, ITEM_CATEGORY_WEAPON},
    {ITEM_BEADS, ITEM_CATEGORY_ITEM},
    {ITEM_RARE_BOOK, ITEM_CATEGORY_ITEM},
};

/* D_801F2678 */
PORT(const) Callback g_FairyCommu02StepHandlers[FAIRY_COMMU02_STEP_COUNT] = {
    Fairy_LoadCommu02, Fairy_EndEventLoad, Fairy_UpdateCommu02Events, Fairy_ReloadPartySprites, Fairy_EndCommu02Load,
};

/* D_801F268C */
PORT(const) Callback g_FairyCommu02Events[FAIRY_COMMU02_ENTRY_COUNT] = {
    FairyCasino_UpdateHighLow, FairyCasino_UpdateNumbers, Fairy_UpdateWordPhraseEvent, Fairy_UpdateNickname,
};

/* D_801F269C */
PORT(const) Callback g_FairyCommu03StepHandlers[FAIRY_COMMU03_STEP_COUNT] = {
    Fairy_LoadCommu03, Fairy_EndEventLoad, Fairy_RunMusicRoom, Fairy_ReloadPartySprites, Fairy_EndCommu02Load,
};

/* D_801F26B0 */
PORT(const) Callback g_FairyCommu04StepHandlers[FAIRY_COMMU04_STEP_COUNT] = {
    Fairy_GrantCopyResult, Fairy_EndGiftScene, Fairy_LoadCommu04, Fairy_EndEventLoad, Fairy_UpdateCopyShop, Fairy_ReloadPartySprites, Fairy_EndCommu02Load,
};

/* D_801F26CC */
FairyCopyOutcome g_FairyCopyOutcomes[FAIRY_COPY_OUTCOME_COUNT] = {
    {0x005E, 0xFFFF, {0x0000}},
    {0x0064, 0xFFFF, {0x0000}},
    {0x0065, 0x0066, {0x0002}},
    {0x0067, 0x00D6, {0x0001}},
    {0x0068, 0x00D7, {0x0001}},
};

/* D_801F26EC */
PORT(const) Callback g_FairyCommu05StepHandlers[FAIRY_COMMU05_STEP_COUNT] = {
    Fairy_LoadCommu05, Fairy_EndEventLoad, Fairy_UpdateVillageReport, Fairy_ReloadPartySprites, Fairy_EndCommu05Load,
};

/* D_801F2700 */
u8 g_Fairies[FAIRY_ROSTER_COUNT][FAIRY_ROSTER_ENTRY_BYTES] = {
    {'P', 'a', 'l', 'c', 'e', 3, 2, 2, 3},
    {'S', 'e', 'r', 'o', 'w', 0, 1, 2, 5},
    {'C', 'a', 'n', 'd', 'y', 4, 4, 1, 1},
    {'J', 'i', 'l', 'l', 0xFF, 2, 2, 5, 0},
    {'C', 'h', 'a', 'o', 0xFF, 4, 2, 1, 3},
    {'P', 'a', 'o', 0xFF, 0xFF, 5, 4, 0, 0},
    {'J', 'a', 'l', 'u', 'c', 2, 3, 4, 3},
    {'D', 'o', 'l', 'i', 'a', 1, 0, 3, 0},
    {'V', 'e', 'r', 'n', 'e', 2, 2, 2, 2},
    {'P', 'o', 'o', 'c', 'h', 0, 5, 2, 4},
    {'Q', 'u', 'i', 'n', 0xFF, 4, 5, 4, 5},
    {'C', 'o', 'o', 0xFF, 0xFF, 3, 3, 4, 3},
    {'A', 'l', 't', 'o', 0xFF, 3, 2, 0, 0},
    {'S', 'o', 'a', 'p', 0xFF, 1, 0, 1, 1},
    {'T', 'e', 'n', 'o', 'r', 2, 5, 2, 2},
    {'B', 'a', 's', 's', 0xFF, 2, 2, 4, 4},
    {'P', 'a', 's', 't', 'a', 4, 5, 4, 0},
    {'C', 'h', 'i', 'p', 0xFF, 0, 5, 2, 4},
    {'P', 'a', 'n', 0xFF, 0xFF, 0, 2, 0, 4},
    {'K', 'a', 'l', 'e', 'n', 3, 1, 3, 4},
    {'D', 'e', 'l', 't', 'a', 2, 4, 1, 1},
    {'P', 'o', 'p', 'o', 0xFF, 3, 3, 3, 3},
    {'G', 'r', 'e', 'e', 'n', 1, 0, 0, 5},
    {'P', 'i', 'n', 'k', 'y', 5, 1, 2, 2},
    {'S', 'i', 'l', 'v', 'y', 2, 3, 4, 2},
    {'S', 'p', 'i', 'c', 'e', 0, 4, 0, 0},
    {'M', 'a', 'r', 'i', 'n', 3, 3, 2, 2},
    {'A', 'l', 'p', 'h', 'a', 5, 3, 5, 5},
    {'W', 'i', 'n', 'k', 0xFF, 2, 4, 2, 2},
    {'C', 'o', 'm', 'e', 't', 5, 5, 0, 0},
    {'L', 'i', 'l', 'y', 0xFF, 2, 4, 5, 0},
    {'L', 'e', 'm', 'o', 'n', 1, 3, 0, 4},
    {'M', 'o', 'o', 'n', 0xFF, 5, 4, 0, 4},
    {'C', 'h', 'i', 'r', 'p', 3, 1, 3, 2},
    {'A', 'p', 'p', 'l', 'e', 0, 0, 5, 3},
    {'T', 'u', 'l', 'i', 'p', 5, 2, 3, 3},
    {'R', 'o', 's', 'e', 0xFF, 2, 5, 1, 1},
    {'M', 'i', 'n', 't', 0xFF, 1, 2, 4, 2},
    {'O', 'l', 'i', 'v', 'e', 5, 0, 0, 2},
    {'P', 'e', 'a', 'r', 0xFF, 3, 3, 3, 3},
    {'S', 'l', 'o', 't', 'h', 1, 0, 4, 5},
    {'G', 'r', 'a', 'p', 'e', 2, 3, 4, 5},
    {'M', 'e', 'l', 'o', 'n', 5, 4, 3, 2},
    {'S', 'p', 'i', 't', 'z', 3, 0, 3, 0},
    {'B', 'e', 'r', 'r', 'y', 1, 1, 2, 2},
    {'W', 'o', 'l', 'k', 'e', 3, 2, 4, 2},
    {'F', 'r', 'a', 'u', 0xFF, 0, 0, 3, 0},
    {'V', 'o', 'g', 'e', 'l', 2, 5, 5, 1},
    {'S', 'o', 'n', 'i', 'a', 3, 1, 2, 4},
    {'W', 'a', 'l', 'd', 0xFF, 2, 3, 2, 0},
    {'R', 'e', 'b', 'e', 0xFF, 4, 2, 0, 3},
    {'Y', 'i', 'p', 0xFF, 0xFF, 5, 2, 2, 5},
    {'S', 'c', 'a', 't', 0xFF, 2, 2, 3, 2},
    {'P', 'f', 'a', 'u', 0xFF, 5, 3, 5, 5},
    {'D', 'r', '>', 'K', 0xFF, 1, 0, 0, 2},
    {'A', 'p', 'f', 'e', 'l', 5, 3, 1, 4},
    {'M', 'r', '>', 'Q', 0xFF, 2, 4, 2, 4},
    {'E', 'i', 'n', 0xFF, 0xFF, 0, 5, 0, 5},
    {'Z', 'w', 'e', 'i', 0xFF, 3, 3, 0, 5},
    {'D', 'r', 'e', 'i', 0xFF, 2, 4, 5, 0},
};

/* D_801F291C */
u8 g_FairyAreaRoomLimits[FAIRY_AREA_LIMIT_COUNT] = {0x01, 0x01, 0x02, 0x03, 0x03, 0x04, 0x05, 0x05, 0x06, 0x07, 0x08, 0x00};

/* D_801F2928 */
volatile u8 g_FairyRoomTypeCounts[FAIRY_VILLAGE_VARIANT_COUNTER_COUNT] = {0, 0, 0, 0, 0, 0, 0, 0};

/* D_801F2930 */
u16 g_FairyFortuneMessages[FAIRY_VILLAGE_LABEL_ROW_COUNT][FAIRY_VILLAGE_LABEL_FIELD_COUNT] = {
    {0x0000, 0x0000, 0x0000},
    {0x0000, 0x0000, 0x0000},
    {0x0000, 0x0000, 0x0000},
};

/* D_801F2944 */
u8  g_CommuChoicePrimary ALIGNED(4) = 0;
/* D_801F2945 */
u8  g_CommuChoiceSecondary          = 0;
/* D_801F2948 */
u8* g_FairyActiveActor              = NULL;
/* D_801F294C */
u8  g_CommuStep                     = 0;
/* D_801F294D */
u8  g_CommuSubStep                  = 0;
/* D_801F294E */
u8  g_CommuSubSubStep               = 0;
/* D_801F294F */
u8  g_CommuExitFlag                 = 0;
/* clang-format on */
