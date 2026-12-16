/* The port tabs and the party swap: open, pick a member and replace. */
#include "shop_00.h"

#include "overlays/menu/shared/SAVE_DrawPortTabs.inc.c"

static void Menu_PartySwapDrawReserveList(s32 x, s32 y);

static void Menu_PartySwapDrawRows(void);
static void Menu_PartySwapSlideRows(void);
static s32  Menu_PartySwapApply(void);
static void Menu_PartySwapClearScreen(void);

/* func_801DE188 */
MATCH void Menu_UpdatePartySwap(void) {
    SYS_DISPATCH_BYTE(g_PartySwapSubStepHandlers, g_MenuStep.sub_step);
}

/* func_801DE1C4 */
MATCH static void Menu_UpdatePartySwapOpen(void) {
    SYS_DISPATCH_BYTE(g_PartySwapOpenStepHandlers, g_MenuStep.state);
}

/* func_801DE200 */
MATCH static void Menu_PartySwapOpenInit(void) {
    /* FAKE: retail reserves 0x18 frame bytes no statement touches (only ra at 0x28 is accessed); no struct, array or argument explains them. */
    FAKE_STACK_PADS(u8, 24);
    s32 party_count;
    s32 search_limit;
    u8  count;
    s32 flag_index;
    s32 standby_index;
    s32 record_offset;
    /* FAKE: retail homes the inner search index in $v1; gcc 2.7.2 assigns the opposite pair without a pin. */
    FAKE_REG(s32, order_index, "v1");
    /* FAKE: retail homes the flag counter in $v1; the flag loop and the standby loop share that home. */
    FAKE_REG(s32, marked, "v1");
    s32 clear_index;
    /* FAKE: retail homes the standby counter in $v1; gcc 2.7.2 assigns the pair swapped. */
    FAKE_REG(s32, standby_count, "v1");
    u8* record;
    u8  standby_total;
    s32 limit;
    u8  flag_value;
    u8  standby_value;
    s32 total;

    count                   = Party_CountOrder(PARTY_ORDER_FIELD);
    search_limit            = count;
    record                  = &g_SaveData.characters[0].character_id;
    record_offset           = 0;
    g_PartySwapStandbyCount = 0;
    do {
        order_index = 0;
        if (((u8*)&g_SaveData.characters[0].party_flags)[record_offset] & 0x1) {
            limit = search_limit;
            if (search_limit != 0) {
            scan_loop:
                if (*record != g_SaveData.party.order[PARTY_ORDER_FIELD][order_index]) {
                    order_index += 1;
                    if (order_index < limit) {
                        goto scan_loop; /* retail branch */
                    }
                }
            }
            if (order_index == search_limit) {
                standby_total                             = g_PartySwapStandbyCount;
                g_PartySwapStandbyCount                   = standby_total + 1;
                g_PartyStandby[standby_total & BYTE_MASK] = *record;
            }
        }
        record += PARTY_RECORD_STRIDE;
        record_offset += PARTY_RECORD_STRIDE;
    } while ((sptr)record < (sptr)&g_SaveData.characters[CHAR_INDEX_COUNT].character_id);
    party_count = count;
    marked      = 0;
    if (party_count > 0) {
        flag_value = 1;
        flag_index = 0;
        do {
            g_PartySwapSlotFlags[flag_index].active = flag_value;
            marked += 1;
            flag_index += 1;
        } while (marked < party_count);
    }
    if (marked < 3) {
        clear_index = marked;
        do {
            g_PartySwapSlotFlags[clear_index].active = 0;
            clear_index += 1;
        } while (clear_index < 3);
    }
    standby_count = 0;
    total         = g_PartySwapStandbyCount;
    if (total > 0) {
        standby_value = 1;
        standby_index = 0;
        do {
            g_PartySwapSlotFlags[standby_index].reserve = standby_value;
            standby_index += 1;
        } while (++standby_count < g_PartySwapStandbyCount);
    }
    g_MenuStateSlot4           = 0x7F;
    g_MenuStateSlot7           = 0x7F;
    g_PartySwapLockedCharacter = 0xFF;
    g_MenuStateSlot2           = 0;
    g_MenuStateSlot3           = 0;
    g_MenuSelectValue          = 3;
    g_MenuPhaseState += 1;
    UI_ModeSet(UI_MODE_FAST_FADE_OUT);
}

/* File-local declaration. */

/* func_801DE3C8 */
MATCH void Menu_StartFadeIn(void) {
    volatile u8* counter;
    u8           count;

    if (WINDOW_EFFECT_IDLE()) {
        UI_ModeSet(UI_MODE_FAST_FADE_IN);
        counter  = &g_MenuStep.state;
        count    = *counter;
        *counter = count + 1;
    }
}

/* func_801DE40C */
MATCH static void Menu_PartySwapOpenWait(void) {
    u8* counter;
    u8  count;

    Menu_PartySwapDrawRows();
    if (WINDOW_EFFECT_IDLE()) {
        counter          = &g_MenuStep.sub_step;
        count            = *counter;
        g_MenuStep.state = 0;
        *counter         = count + 2;
    }
}

/* func_801DE45C */
MATCH static void Menu_PartySwapSlideIn(void) {
    u8* timer;
    u8  count;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_PartySwapSlideRows();
    timer = &g_MenuSelectValue;
    if (TIMER_EXPIRED(*timer)) {
        count              = g_MenuPhaseSubStep;
        *timer             = 3;
        g_MenuPhaseSubStep = count + 1;
    }
}

/* func_801DE4C8 */
MATCH static void Menu_PickPartyMember(void) {
    u8  prev_index;
    u8  prev_side;
    u8* side;
    s32 buttons;
    u8  count;
    u8  result;

    Menu_PartySwapDrawRows();
    if (g_PartySwapLockedCharacter == GAME_NONE) {
        UI_TextDraw(26, 20, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(MSG_AREA175_PICK_ITEM));
    } else {
        UI_MessageSetVariable(0, 5, g_SaveData.characters[g_CharSlot[g_PartySwapLockedCharacter]].name);
        UI_TextDraw(26, 20, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(MSG_AREA175_CONFIRM_ITEM));
    }
    buttons    = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    count      = Party_CountOrder(PARTY_ORDER_FIELD);
    side       = (u8*)&g_MenuStateSlot2;
    prev_side  = *side;
    prev_index = g_MenuStateSlot3;
    if ((buttons & (PADLright | PADLleft)) && g_PartySwapStandbyCount != 0) {
        *side ^= 1;
    }
    if (g_MenuStateSlot2 == 0) {
        if (count - 1 < g_MenuStateSlot3) {
            g_MenuStateSlot3 = count - 1;
        }
    } else {
        if (g_PartySwapStandbyCount - 1 < g_MenuStateSlot3) {
            g_MenuStateSlot3 = g_PartySwapStandbyCount - 1;
        }
    }
    if (buttons & PADLup) {
        u8* index;

        index = (u8*)&g_MenuStateSlot3;
        if ((s8)(*index -= 1) < 0) {
            *index = (g_MenuStateSlot2 == 0) ? count - 1 : g_PartySwapStandbyCount - 1;
        }
    } else if (buttons & PADLdown) {
        u8* index;
        s32 value;

        index = (u8*)&g_MenuStateSlot3;
        value = (s8)(*index += 1);
        if (g_MenuStateSlot2 == 0) {
            if (count - 1 < value) {
                goto wrap_index;
            }
        } else if (g_PartySwapStandbyCount - 1 < value) {
            goto wrap_index;
        }
        /* The jump keeps the two compare arms apart; gcc merges them into one otherwise. */
        goto index_kept;
    wrap_index:
        g_MenuStateSlot3 = 0;
    index_kept:;
    }
    if (prev_side != g_MenuStateSlot2 || prev_index != g_MenuStateSlot3) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        s8* cursor;
        u8  chosen_side;
        u8  chosen_index;

        cursor = &g_MenuStateSlot4;
        if (*cursor == 0x7F) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            chosen_side      = g_MenuStateSlot2;
            chosen_index     = g_MenuStateSlot3;
            *cursor          = chosen_side;
            g_MenuStateSlot7 = chosen_index;
            return;
        }
        result                     = Menu_PartySwapApply();
        g_PartySwapLockedCharacter = result;
        SND_SEPlay(result == GAME_NONE ? EMI_SE_ID(SND_BANK_COMMON, 3) : EMI_SE_ID(SND_BANK_COMMON, 7));
        g_MenuStateSlot4 = 0x7F;
        g_MenuStateSlot7 = 0x7F;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        s8* cursor;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        cursor = &g_MenuStateSlot4;
        if (*cursor != 0x7F) {
            *cursor          = 0x7F;
            g_MenuStateSlot7 = 0x7F;
            return;
        }
        g_MenuStep.state = 0;
        g_MenuStep.sub_step += 1;
        UI_ModeSet(UI_MODE_FAST_FADE_OUT);
    }
}

/* func_801DE850 */
MATCH static void Menu_UpdatePartySwapReplace(void) {
    SYS_DISPATCH_BYTE(g_PartySwapReplaceStepHandlers, g_MenuStep.state);
}

/* func_801DE88C */
MATCH static void Menu_PartySwapReplaceOpen(void) {
    u8 count;

    if (WINDOW_EFFECT_IDLE()) {
        Menu_PartySwapClearScreen();
        count             = g_MenuPhaseState;
        g_MenuSelectValue = 2;
        g_MenuPhaseState  = count + 1;
    } else {
        Menu_PartySwapDrawRows();
    }
}

/* func_801DE8E8 */
MATCH static void Menu_PartySwapReplaceWait(void) {
    /* Pointer form: retail keeps one base register across the count load and the store, which a symbol access would re-materialize. */
    volatile u8* timer = &g_MenuSelectValue;
    u8           count;

    Menu_PartySwapClearScreen();
    count  = *timer - 1;
    *timer = count;
    if (count == 0) {
        g_MenuPhaseState += 1;
    }
}

/* Refreshes the status-panel rows and the field-camera scroll. */
/* func_801DE944 */
MATCH static void Menu_PartySwapReplaceChoose(void) {
    u8*  party;
    u8*  actor;
    u8   mode;
    s32  i;
    u8*  step;
    s32  row;
    s32* scroll;
    s32  scroll_x;
    s32  scroll_y;
    s32  count;
    /* FAKE: the member reads need no spill slots; retail reserves 8 bytes. */
    FAKE_STACK_PADS(u8, 8);

    Menu_PartySwapClearScreen();
    party = g_SaveData.party.order[0];
    actor = &g_Game.members[0].chr.character_id;
    mode  = actor[0];
    EMI_PartyLoadArchives(party[0], g_SaveData.party.order[PARTY_ORDER_FIELD][1],
                          g_SaveData.party.order[PARTY_ORDER_FIELD][2], EMI_FAMILY_PL);
    if (g_SaveData.return_point.pending == 0 ||
        (SYS_TestFlag(g_SaveData.scene_event_flags, 119) != 0 && g_GameArea.area_id != AREA_ID_ADULT_CAMP) ||
        g_GameArea.area_id == AREA_ID_BOAT_AFTER_BLACK_SHIP) {
        g_PartySize = Party_CountOrder(PARTY_ORDER_FIELD);
        Party_BattlersBuild(PARTY_ORDER_FIELD);
        i = 0;
        if (i < g_Game.party_size) {
            row = 0;
            do {
                SELF_SET(((u8*)g_Game.members + row));
                Party_MemberLoadSprite(((PartyMember*)((u8*)&g_Game.members[0] + row))->chr.character_id, (u8)i);
                Script_Select(SELF(Actor)->direction);
                if (g_SaveData.return_point.pending != 0) {
                    ACTOR_SET_MODE(0);
                    SELF(Actor)->header.step = 0;
                    SELF(Actor)->vars[0]     = 0;
                    SELF(Actor)->vars[1]     = 0;
                }
                row += sizeof(PartyMember);
                i++;
            } while (i < g_PartySize);
        }
        if (mode != CHAR_ID_GARR && g_Game.members[0].chr.character_id == CHAR_ID_GARR) {
            g_Game.members[0].pos.x.fixed += g_ShopFacingSteps[g_Game.members[0].facing].vx << 15;
            g_Game.members[0].pos.y.fixed += g_ShopFacingSteps[g_Game.members[0].facing].vy << 15;
        }
        if (!(g_ScenarioState.flags_01 & SCENARIO_STATE_SCRIPT_ACTIVE)) {
            g_AreaScrollTargetX = g_Game.members[0].pos.x.fixed;
            g_AreaScrollTargetY = g_Game.members[0].pos.y.fixed;
            Area_InitMapRenderer();
        }
    } else {
        SELF_SET((actor - DECOMP_OFFSETOF(PartyMember, chr.character_id)));
        g_Game.party_size        = 1;
        g_Game.members[0].slot   = 0;
        *(Character*)(actor - 5) = g_SaveData.characters[0];
        SELF(Actor)->scale_flag  = 0;
        Party_MemberLoadSprite(g_Game.members[0].chr.character_id, 0);
        Script_Select(SELF(Actor)->direction);
        ACTOR_SET_MODE(0);
        SELF(Actor)->header.step = 0;
        SELF(Actor)->vars[0]     = 0;
        SELF(Actor)->vars[1]     = 0;
    }
    if (g_GameArea.area_id == AREA_ID_BOAT_AFTER_BLACK_SHIP) {
        i = 0;
        if (i < g_PartySize) {
            count = g_PartySize;
            for (; i < count; i++) {
                g_Game.members[i].pos.x.fixed = g_ShopBoatPartyPositions[i].vx;
                g_Game.members[i].pos.y.fixed = g_ShopBoatPartyPositions[i].vy;
                g_Game.members[i].pos.z.fixed = g_ShopBoatPartyPositions[i].vz;
            }
        }
        if (!(g_ScenarioState.flags_01 & SCENARIO_STATE_SCRIPT_ACTIVE)) {
            g_AreaScrollTargetX = g_Game.members[0].pos.x.fixed;
            g_AreaScrollTargetY = g_Game.members[0].pos.y.fixed;
            Area_InitMapRenderer();
        }
    }
    if (g_GameArea.area_id == AREA_ID_BEYD_TRAINING) {
        if ((i = 0) < g_Game.party_size) {
            scroll_x = TO_COORD(25);
            scroll_y = TO_COORD(60);
            scroll   = &g_PartyLeaderX;
            do {
                g_Game.members[i].pos.x.fixed = scroll_x;
                g_Game.members[i].pos.y.fixed = scroll_y;
                g_Game.members[i].pos.z.fixed = TO_COORD(Area_HeightSample(scroll[0], scroll[1]));
                i++;
            } while (i < g_Game.party_size);
        }
        g_AreaScrollTargetX = g_Game.members[0].pos.x.fixed;
        g_AreaScrollTargetY = g_Game.members[0].pos.y.fixed;
        Area_InitMapRenderer();
    }
    UI_ModeSet(UI_MODE_FAST_FADE_IN);
    step = &g_MenuStep.state;
    (*step)++;
}

/* func_801DEE20 */
MATCH static void Menu_PartySwapReplaceEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuSelectValue   = 0;
        g_MenuStep.step     = 1;
        g_MenuStep.sub_step = 0;
        g_MenuStep.state    = 0;
        D_8014865F          = 1;
    }
}

/* func_801DEE64 */
MATCH static void Menu_PartySwapSlideRows(void) {
    u8  count;
    u8  slot;
    u8  id;
    s32 row_y;
    u8* counter;
    u8* counter_end;

    count = Party_CountOrder(PARTY_ORDER_FIELD);
    for (slot = 0; slot < count; slot++) {
        counter = &g_MenuSelectValue;
        row_y   = slot * 0x36;
        id      = g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][slot]];
        Menu_DrawCharacterWindow((0x11 - (*counter * 40)) & HALF_MASK, (row_y + 0x3E) & 0xFFFE, id,
                                 g_SaveData.characters[id].party_flags & 0x2, 0);
        TEXT_Format(g_UITextFormatBuffer, g_PartySlotNumberFormat, slot + 1);
        row_y += 0x43;
        UI_TextDrawGlyphString(26 - (*counter * 40), row_y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    }
    /* FAKE: second pointer local for the post-loop use, pure-C best 85.85%. */
    counter_end = &g_MenuSelectValue;
    Menu_PartySwapDrawReserveList(((*counter_end * 45) + 0x96) & HALF_MASK, 0x3B);
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x12 - (*counter_end * 8)) & 0xFFFE, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT,
                       g_SaveData.window_style);
}

/* func_801DF00C */
MATCH static void Menu_PartySwapDrawReserveList(s32 x, s32 y) {
    Character* record;
    Character* party;
    s32        base_x;
    s16        base_y;
    u8         row;
    u8         shaded;
    s32        label_x;
    u32        label_clut;
    u32        clut;
    u32        index;

    Menu_DrawWindowFrame(x, y, 0x12, 0x15);
    base_x = x + 7;
    /* FAKE: the fence keeps the base x ahead of the row count load; pure C leaves 3 rows. */
    FAKE_ORDER_FENCE();
    base_y = y + 6;
    shaded = 0;
    for (row = 0; row < g_PartySwapStandbyCount; row++) {
        clut = 0;
        /* FAKE: hides the reset so the first shade test loads its own zero; pure C leaves 216 rows. */
        FAKE_OPAQUE(clut);
        party  = g_SaveData.characters;
        record = &party[g_CharSlot[g_PartyStandby[row]]];
        UI_WindowDraw(base_x, base_y, MENU_CHARACTER_WINDOW_WIDTH, MENU_CHARACTER_WINDOW_HEIGHT,
                      UI_WINDOW_OPEN_TOP_LEFT, g_SaveData.window_style);
        Menu_DrawCharacterPortrait(x + 0x5D, base_y, record->character_id, shaded ? 1 : (record->status >> 6) & 2);
        index = clut & BYTE_MASK;
        UI_TextDraw(base_x + 20, base_y + 1, index, CHARACTER_NAME_LENGTH, record->name);
        Menu_DrawIcon(base_x + 2, base_y + 0x15, 3, g_MenuPartySwapIconClut[0]);
        TEXT_Format(g_UITextFormatBuffer, g_MenuLevelFormat, record->level);
        UI_TextDrawGlyphString(x + 31, base_y + 21, index, g_UITextFormatBuffer);
        if ((LOWU(record->status) & (STATUS_CONFUSED | STATUS_POISONED)) == (STATUS_CONFUSED | STATUS_POISONED)) {
            if (g_FrameCount & 0x20) {
                label_clut = 1;
                UI_TextDrawString(label_x = base_x + 48, base_y + 21, label_clut = index != 0 ? index : label_clut,
                                  MENU_LABEL_LENGTH, g_ShopStatusLabelPoison);
            } else {
                label_clut = 1;
                UI_TextDrawString(label_x = base_x + 48, base_y + 21, label_clut = index != 0 ? index : label_clut,
                                  MENU_LABEL_LENGTH, g_ShopStatusLabelConfusion);
            }
        } else if (record->status & STATUS_POISONED) {
            label_clut = 1;
            UI_TextDrawString(label_x = base_x + 48, base_y + 21, label_clut = index != 0 ? index : label_clut,
                              MENU_LABEL_LENGTH, g_ShopStatusLabelPoison);
        } else if (record->status & STATUS_CONFUSED) {
            label_clut = 1;
            UI_TextDrawString(label_x = base_x + 48, base_y + 21, label_clut = index != 0 ? index : label_clut,
                              MENU_LABEL_LENGTH, g_ShopStatusLabelConfusion);
        }
        Menu_DrawIcon(base_x + 2, base_y + 0x1D, 0, 0);
        if (!shaded) {
            if (record->status & STATUS_LOW_HP)
                clut = 4;
            if (record->hp < 2)
                clut = 2;
        } else {
            clut = 7;
        }
        TEXT_Format(g_UITextFormatBuffer, g_PartySwapCurrentValueFormat, record->hp);
        UI_TextDrawGlyphString(x + 31, base_y + 29, clut, g_UITextFormatBuffer);
        if (!shaded) {
            clut = (record->fatigue != 0) * 4;
        } else {
            /* FAKE: keeps the shaded colour out of the branch delay slot; pure C leaves 84 rows. */
            FAKE_BARRIER();
            clut = 7;
        }
        TEXT_Format(g_UITextFormatBuffer, g_PartySwapMaxValueFormat, record->stats.max_hp);
        UI_TextDrawGlyphString(x + 31, base_y + 29, clut, g_UITextFormatBuffer);
        Menu_DrawIcon(base_x + 2, base_y + 0x25, 1, 0);
        if (!shaded) {
            clut = 0;
            /* FAKE: hides the reset so the quarter test stays a branch; pure C leaves 55 rows. */
            FAKE_OPAQUE(clut);
            if ((record->stats.max_ap >> 2) >= record->ap)
                clut = 4;
            if (record->ap == 0)
                clut = 2;
        } else {
            /* FAKE: keeps the shaded colour out of the branch delay slot; pure C leaves 14 rows. */
            FAKE_BARRIER();
            clut = 7;
        }
        TEXT_Format(g_UITextFormatBuffer, g_PartySwapCurrentValueFormat, record->ap);
        UI_TextDrawGlyphString(x + 31, base_y + 37, clut, g_UITextFormatBuffer);
        TEXT_Format(g_UITextFormatBuffer, g_PartySwapMaxValueFormat, record->stats.max_ap);
        UI_TextDrawGlyphString(x + 31, base_y + 37, UI_TEXT_NORMAL, g_UITextFormatBuffer);
        base_y += 0x34;
    }
}

/* func_801DF464 */
MATCH static void Shop_SwapPartyBytes(u8* first, u8* second) {
    Menu_SwapEntries(first, second);
}

/* func_801DF478 */
MATCH static s32 Menu_PartySwapApply(void) {
    u8  field_id;
    u8  standby_id;
    u8  slot;
    s32 record_offset;

    if (g_MenuStateSlot2 == g_MenuStateSlot4) {
        if (g_MenuStateSlot2 == 0) {
            Shop_SwapPartyBytes(&g_SaveData.party.order[PARTY_ORDER_FIELD][g_MenuStateSlot3],
                                &g_SaveData.party.order[PARTY_ORDER_FIELD][(s8)g_MenuStateSlot7]);
        } else {
            Shop_SwapPartyBytes(&g_PartyStandby[g_MenuStateSlot3], &g_PartyStandby[(s8)g_MenuStateSlot7]);
        }
        return 0xFF;
    }
    if (g_MenuStateSlot2 == 0) {
        field_id   = g_SaveData.party.order[PARTY_ORDER_FIELD][g_MenuStateSlot3];
        standby_id = g_PartyStandby[(s8)g_MenuStateSlot7];
    } else {
        field_id   = g_SaveData.party.order[PARTY_ORDER_FIELD][(s8)g_MenuStateSlot7];
        standby_id = g_PartyStandby[g_MenuStateSlot3];
    }
    record_offset = g_CharSlot[field_id] * PARTY_RECORD_STRIDE;
    if (((u8*)&g_SaveData.characters[0].party_flags)[record_offset] & 0x2) {
        return field_id;
    }
    record_offset = g_CharSlot[standby_id] * PARTY_RECORD_STRIDE;
    if (((u8*)&g_SaveData.characters[0].party_flags)[record_offset] & 0x2) {
        return standby_id;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
    for (slot = 0; slot < (Party_CountOrder(PARTY_ORDER_FIELD) & BYTE_MASK); slot++) {
        if (g_SaveData.party.order[PARTY_ORDER_FIELD][slot] == field_id) {
            g_SaveData.party.order[PARTY_ORDER_FIELD][slot] = standby_id;
        }
        if (g_SaveData.party.order[PARTY_ORDER_BATTLE][slot] == field_id) {
            g_SaveData.party.order[PARTY_ORDER_BATTLE][slot] = standby_id;
        }
    }
    for (slot = 0; slot < g_PartySwapStandbyCount; slot++) {
        if (g_PartyStandby[slot] == standby_id) {
            g_PartyStandby[slot] = field_id;
        }
    }
    return 0xFF;
}

/* func_801DF6A8 */
MATCH static void Menu_PartySwapDrawRows(void) {
    PartySwapCell* cell;
    u8             count;
    u8             record;
    u8             slot;
    u16            x;
    u16            y;

    slot = 0;
    Menu_DrawClutStrip(g_SaveData.window_clut);
    count = Party_CountOrder(PARTY_ORDER_FIELD);
    MENU_DRAW_HEADER();
    if (count != 0) {
        do {
            record = g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][slot]];
            Menu_DrawCharacterWindow(0x11, (slot * 0x36 + 0x3E) & 0xFFFE, record,
                                     (g_SaveData.characters[record].party_flags >> 1) & 1, 0);
            TEXT_Format(g_UITextFormatBuffer, g_PartySlotNumberFormat, slot + 1);
            UI_TextDrawGlyphString(26, (s16)(slot * 54 + 67),
                                   -((g_SaveData.characters[record].party_flags & 2) != 0) & 7, g_UITextFormatBuffer);
            slot += 1;
        } while (slot < count);
    }
    Menu_PartySwapDrawReserveList(0x96, 0x3B);
    if (g_MenuStateSlot4 != 0x7F) {
        cell = &g_PartySwapCells[(s8)g_MenuStateSlot7][g_MenuStateSlot4];
        if (cell->compact != 0) {
            x = 0x7E;
            y = 0x30;
        } else {
            x = 0x80;
            y = 0x34;
        }
        Menu_DrawCursorFrame(cell->x, cell->y, x, y, 0, 6);
    }
    cell = &g_PartySwapCells[g_MenuStateSlot3][g_MenuStateSlot2];
    if (cell->compact != 0) {
        x = 0x7E;
        y = 0x30;
    } else {
        x = 0x80;
        y = 0x34;
    }
    Menu_DrawCursorFrame(cell->x, cell->y, x, y, 1, 6);
}

/* func_801DF90C */
MATCH static void Menu_PartySwapClearScreen(void) {
    Menu_ClearScreenTile();
}

/* Cells of 6 bytes, two cells per 0xC row: Menu_PartySwapDrawRows reads [row][side]. */
/* D_801E5BC8 */
PartySwapCell g_PartySwapCells[PARTY_SLOT_COUNT][SHOP_PARTY_SWAP_SIDE_COUNT] = {
    {{0x0011, 0x003E, 0, 0}, {0x009D, 0x0041, 1, 0}},
    {{0x0011, 0x0074, 0, 0}, {0x009D, 0x0075, 1, 0}},
    {{0x0011, 0x00AA, 0, 0}, {0x009D, 0x00A9, 1, 0}},
};

/* D_801E5BEC */
PORT(const)
Callback g_PartySwapSubStepHandlers[PARTY_SWAP_STEP_COUNT] = {Menu_UpdatePartySwapOpen, Menu_PartySwapSlideIn,
                                                              Menu_PickPartyMember, Menu_UpdatePartySwapReplace};

/* D_801E5BFC */
PORT(const)
Callback g_PartySwapOpenStepHandlers[PARTY_SWAP_SUB0_COUNT] = {Menu_PartySwapOpenInit, Menu_StartFadeIn,
                                                               Menu_PartySwapOpenWait};

/* D_801E5C08 */
PORT(const)
Callback g_PartySwapReplaceStepHandlers[PARTY_SWAP_SUB3_COUNT] = {
    Menu_PartySwapReplaceOpen, Menu_PartySwapReplaceWait, Menu_PartySwapReplaceChoose, Menu_PartySwapReplaceEnd};

/* Where the party stands on the boat after the Black Ship, one position per party slot; read by Menu_PartySwapReplaceChoose. */
/* D_801E5C18 */
BoatPartyPos g_ShopBoatPartyPositions[PARTY_SLOT_COUNT] = {
    {0x00328000, 0x002C0000, 0x01800000, 0},
    {0x00348000, 0x002B0000, 0x01800000, 0},
    {0x00348000, 0x002D0000, 0x01800000, 0},
};

/* The step each facing walks, by Facing; read by Menu_PartySwapReplaceChoose. */
/* D_801E5C48 */
Pos2 g_ShopFacingSteps[FACING_COUNT] = {
    {1,  1 },
    {0,  1 },
    {-1, 1 },
    {-1, 0 },
    {-1, -1},
    {0,  -1},
    {1,  -1},
    {1,  0 },
};

/* D_801E5C68 */
u8 g_ShopStatusLabelPoison[MENU_MEDIUM_LABEL_SIZE] = {0xFF, 0xFF, 0xA0, 0x62, 0x00, 0x00, 0x00, 0x00};

/* D_801E5C70 */
u8 g_ShopStatusLabelConfusion[MENU_MEDIUM_LABEL_SIZE] = {0x64, 0x88, 0x81, 0x88, 0x00, 0x30, 0x31, 0x0B};

/* D_801E5C78 */
SpriteRunPart g_ShopLine1Run[MENU_INVENTORY_TAB_SPRITE_COUNT] = {
    {0, 0, 11            },
    {1, 0, 20            },
    {2, 0, 12            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801E5C84 */
SpriteRunPart g_ShopLine2Run[MENU_INVENTORY_TAB_SPRITE_COUNT] = {
    {15, 0, 9             },
    {17, 0, 10            },
    {18, 0, 21            },
    {0,  0, SPRITE_RUN_END},
};

/* D_801E5C90 */
SpriteRunPart g_ShopLine1FlagRun[MENU_INVENTORY_TAB_SPRITE_COUNT] = {
    {0, 0, 11            },
    {1, 0, 45            },
    {2, 0, 12            },
    {0, 0, SPRITE_RUN_END},
};
/* D_801E5C9C */
SpriteRunPart g_ShopLine2FlagRun[MENU_INVENTORY_TAB_SPRITE_COUNT] = {
    {15, 0, 9             },
    {17, 0, 10            },
    {18, 0, 46            },
    {0,  0, SPRITE_RUN_END},
};

/* D_801E5CA8 */
SpriteRunPart g_ShopLine3Run[MENU_INVENTORY_TAB_SPRITE_COUNT] = {
    {15, 0, 9             },
    {17, 0, 10            },
    {18, 0, 31            },
    {0,  0, SPRITE_RUN_END},
};

/* D_801E5CB4 */
SpriteRunPart g_ShopLine3FlagRun[MENU_INVENTORY_TAB_SPRITE_COUNT] = {
    {15, 0, 9             },
    {17, 0, 10            },
    {18, 0, 47            },
    {0,  0, SPRITE_RUN_END},
};

/* D_801E5CC0 */
SpriteRunPart g_ShopSkillInkCaptionLeft[SHOP_SKILL_INK_CAPTION_SIDE_PARTS] = {
    {0, 0, 40            },
    {0, 1, 43            },
    {0, 2, 45            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801E5CCC */
SpriteRunPart g_ShopSkillInkCaptionMiddle[SHOP_SKILL_INK_CAPTION_MID_PARTS] = {
    {1, 0, 41            },
    {1, 2, 46            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801E5CD8 */
SpriteRunPart g_ShopSkillInkCaptionRight[SHOP_SKILL_INK_CAPTION_SIDE_PARTS] = {
    {10, 0, 42            },
    {10, 1, 44            },
    {10, 2, 47            },
    {0,  0, SPRITE_RUN_END},
};
static u8 s_gap_801E5CE4[SHOP_SKILL_INK_GAP_BYTES] = {0x12, 0x11, 0x07, 0x00};

/* D_801E5CE8 */
PORT(const)
Callback g_SkillInkSubStepHandlers[SKILL_INK_STEP_COUNT] = {Menu_SkillInkOpen, Menu_SkillInkChooseCommand,
                                                            Menu_UpdateSkillInkSub2, Menu_UpdateSkillInkSub3,
                                                            Menu_SkillInkWaitClose};

/* D_801E5CFC */
PORT(const)
Callback g_SkillInkSub2StepHandlers[SKILL_INK_SUB2_COUNT] = {Menu_SkillInkSub2Step0, Menu_SkillInkSub2Step1,
                                                             Menu_SkillInkSub2Step2, Menu_SkillInkSub2Step3,
                                                             Menu_SkillInkSub2Step4};

/* D_801E5D10 */
PORT(const)
Callback g_SkillInkSub3StepHandlers[SKILL_INK_SUB3_COUNT] = {Menu_SkillInkSub3Step0, Menu_SkillInkSub3Step1,
                                                             Menu_SkillInkSub3Step2};

/* D_801E5D1C */
u8 g_SkillInkNoteTitle[MENU_MEDIUM_LABEL_SIZE] = "NOTE";
/* D_801E5D24 */
u8 g_SkillInkListTitle[MENU_MEDIUM_LABEL_SIZE] = "SKILL";

/* D_801E5D2C */
PORT(const)
Callback g_AbilityStockCommands[SHOP_ABILITY_STOCK_CMD_COUNT] = {
    Menu_PackAbilityStock, Menu_SortAbilityStockByCostDescending, Menu_SortAbilityStockByCostAscending};

/* D_801E5D38 */
u8 g_SkillInkCountLabel[SHOP_SKILL_INK_COUNT_LABEL_SIZE] = "Ink";

/* D_801E5D3C */
PORT(const)
Callback g_ShopStep9SubStepHandlers[SHOP_STEP9_COUNT] = {Shop_UpdateStep9Sub0, Shop_UpdateStep9Sub1,
                                                         Shop_UpdateStep9Sub2};

/* D_801E5D48 */
PORT(const) Callback g_ShopStep9Sub0StepHandlers[SHOP_STEP9_SUB0_COUNT] = {Shop_Step9Sub0Step0, Shop_Step9Sub0Step1};

/* D_801E5D50 */
PORT(const)
Callback g_ShopStep9Sub1StepHandlers[SHOP_STEP9_SUB1_COUNT] = {Shop_Step9Sub1Step0, Shop_Step9Sub1Step1,
                                                               Shop_Step9Sub1Step2};

/* D_801E5D5C */
PORT(const)
Callback g_ShopStep9Sub2StepHandlers[SHOP_STEP9_SUB2_COUNT] = {Shop_Step9Sub2Step0, Shop_Step9Sub2Step1,
                                                               Shop_Step9Sub2Step2};

/* clang-format off */
/* D_801E5D68 */
PORT(const) Callback g_ShopPanelModeHandlers[SHOP_MODE_COUNT] = {
    Menu_MessagePanel,
    Menu_ZennyPanel,
    Menu_CommandsPanel,
    UI_CursorDrawPanel,
    Menu_CursorFramePanel,
    Menu_EquipStatPanel,
    Menu_EquipmentPanel,
    Menu_ItemsPanel,
    Shop_PanelMode8,
    Menu_InventoryPanel,
    Shop_PanelMode10,
    Shop_AbilityStockPanel,
    Shop_SkillListPanel,
    Menu_CharacterPanel,
    Shop_PanelMode14,
    Shop_PanelMode15,
    Shop_CuePanel,
    Shop_PanelMode17,
    Shop_SkillInkCountPanel,
};
