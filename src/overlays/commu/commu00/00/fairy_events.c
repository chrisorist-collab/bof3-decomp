#include "commu00_00.h"
#include "hooks/mods.h"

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
    FairyGift buf[20];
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
        if (!(Item_Add(buf[i].item_type, buf[i].item_index,
                       HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_FAIRY, buf[i].item_type, buf[i].item_index), 0) &
              BYTE_MASK)) {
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
    FairyRewardRoll buf[3];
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
        offset = (i + RANDOM_MASK(0xF)) * 2;
        /* FAKE: retail indexes g_FairyExploreRewardTypes (g_FairyExploreRewards + 1) directly. */
        high   = (FAKE(g_FairyExploreRewardTypes) PORT(g_FairyExploreRewards + 1))[offset];
        low    = g_FairyExploreRewards[offset];
        if (!(Item_Add(high, low, HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_FAIRY, high, low), 0) & BYTE_MASK)) {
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
                     HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, g_FairyCopyOutcomes[entry_index].count.byte, SOURCE_FAIRY,
                                g_FairyJobs[*edp].copy_slot_state & COPY_CATEGORY_MASK, g_FairyJobs[*edp].record_state),
                     0) &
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
