/* The start menu steps: new game defaults, the first steps and the command step 6. */
#include "start_08.h"
#include "hooks/online.h"

static void Menu_StartOpenCharacterPanels(void);
static s32  Menu_StartIsTileBlocked(void);
static void Menu_StartSyncPartyChange(void);
static void Menu_StartOpenStatsPanels(void);
static void Menu_StartOpenEquipmentPanel(void);

static u8 s_gap_801D0C00[START_ALIGN_PAD_BYTES] = {
    0x12,
    0x00,
    0x00,
    0x00,
};

/* Seeds the save image from one starting point of the g_NewGamePresets table. */
/* func_801D0F2C */
MATCH void Menu_StartSeedNewGame(u8 start) {
    u8*       stage;
    u8*       src;
    u8        member;
    u16       item;
    u8        category;
    u8        id;
    u8        vital;
    s32       i;
    s32       scenario_count;
    s32       j;
    SaveData* save;
    u8*       row;

    g_SaveData.area_id      = g_NewGamePresets[start].area;
    g_SaveData.entry_x      = g_NewGamePresets[start].entry_x;
    stage                   = g_PartyStage;
    g_SaveData.entry_y      = g_NewGamePresets[start].entry_y;
    g_SaveData.entry_facing = g_NewGamePresets[start].facing;
    src                     = g_NewGamePresets[start].party;
    for (i = 0; i < 3; i++) {
        member = src[i];
        if (member != 0xFF) {
            stage[i] = member & 0x7F;
        } else {
            stage[i] = 0xFF;
        }
    }
    if (start >= 9) {
        g_SaveData.characters[g_CharSlotView[7]].character_id         = CHAR_ID_RYU_ADULT;
        g_SaveData.characters[g_CharSlotView[7]].base.surprise_chance = 0x37;
        g_SaveData.characters[g_CharSlotView[7]].base.evasion         = 8;
        g_SaveData.characters[g_CharSlotView[7]].base.accuracy        = 0x64;
        g_SaveData.characters[D_80181B18].character_id                = CHAR_ID_NINA_ADULT;
        g_SaveData.characters[D_80181B18].base.evasion                = 0xC;
    }
    EMI_PartyLoadArchives(g_ScratchPad.cells.bytes[0], g_ScratchPad.cells.bytes[1], g_ScratchPad.cells.bytes[2],
                          EMI_FAMILY_PL);
    g_PartySize = 0;
    src         = g_NewGamePresets[start].party;
    for (i = 0; i < 3; i++) {
        member = *src;
        if (member != 0xFF && (member & 0x80) == 0) {
            Party_MemberJoin(member);
        } else {
            g_SaveData.party.order[PARTY_ORDER_FIELD][i]  = 0xFF;
            g_SaveData.party.order[PARTY_ORDER_BATTLE][i] = 0xFF;
        }
        src++;
    }
    for (i = 0; i < 7; i++) {
        g_SaveData.characters[i].party_flags |= g_NewGamePresets[start].party_flags[i];
        if (g_NewGamePresets[start].exp[i] != 0) {
            g_SaveData.characters[i].exp = g_NewGamePresets[start].exp[i];
        }
        Char_ApplyLevelUps((u8)i);
    }
    Char_RebuildPartyStats();
    g_SaveData.zenny = g_NewGamePresets[start].zenny;
    for (i = 0; i < 8; i++) {
        item     = g_NewGamePresets[start].items[i];
        category = item >> 8;
        id       = item & 0xFF;
        if (id != 0xFF) {
            Item_Add(category, id, 1, 0);
        }
    }
    for (i = 0; i < 16; i++) {
        vital = g_NewGamePresets[start].vitals[i];
        if (vital != 0xFF) {
            Item_VitalAdd(vital);
        }
    }
    for (i = 0; i < 0x10; i++) {
        g_SaveData.scene_event_flags[i] = g_NewGameEventFlags[start][i];
    }
    save           = &g_SaveData;
    scenario_count = SCENARIO_COUNT;
    for (i = 0; i < scenario_count; i++) {
        row = g_SaveData.scene_flag_rows[i];
        if (i < start) {
            row[0]                           = g_NewGameScenarioFlagRows[i][0];
            g_SaveData.scene_flag_rows[i][1] = g_NewGameScenarioFlagRows[i][1];
            g_SaveData.scene_flag_rows[i][2] = g_NewGameScenarioFlagRows[i][2];
            g_SaveData.scene_flag_rows[i][3] = g_NewGameScenarioFlagRows[i][3];
            g_SaveData.scene_flag_rows[i][4] = g_NewGameScenarioFlagRows[i][4];
            g_SaveData.scene_flag_rows[i][5] = g_NewGameScenarioFlagRows[i][5];
            g_SaveData.scene_flag_rows[i][6] = g_NewGameScenarioFlagRows[i][6];
            g_SaveData.scene_flag_rows[i][7] = g_NewGameScenarioFlagRows[i][7];
        } else {
            save->scene_flag_rows[i][7] = 0;
            save->scene_flag_rows[i][6] = 0;
            save->scene_flag_rows[i][5] = 0;
            save->scene_flag_rows[i][4] = 0;
            save->scene_flag_rows[i][3] = 0;
            save->scene_flag_rows[i][2] = 0;
            save->scene_flag_rows[i][1] = 0;
            row[0]                      = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        u8* p = &g_BattleTargetRows[i].slot_00;
        for (j = 0; j < 4; j++) {
            p[j] = 0xFF;
        }
    }
    for (i = 0; i < 0xC; i++) {
        u8* p = &g_GeneCombos[i].slot_00;
        for (j = 0; j < 4; j++) {
            p[j] = 0xFF;
        }
    }
    g_SaveData.found_genes = g_NewGamePresets[start].found_genes;
    if (g_NewGamePresets[start].found_genes != 0) {
        Char_AbilityAdd(ABILITY_ACCESSION, D_80181B17, 0, 0);
    }
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        g_SaveData.battle_ability_cursors[i][0] = 0;
        g_SaveData.battle_ability_cursors[i][1] = 0;
        g_SaveData.battle_ability_cursors[i][2] = 0;
    }
    for (j = 0; j < 3; j++) {
        (&g_SaveData.battle_item_category)[j] = 0;
    }
}

/* D_801448D8 spelled from g_Characters so the block base stays one symbol. */
#define START_PARTY ((SaveData*)((u8*)g_Characters - DECOMP_OFFSETOF(SaveData, characters)))
#define RECORDS     (g_Characters)

/* func_801D15C0 */
MATCH void Party_InitDefaults(void) {
    u8 index;
    u8 willpower;

    for (index = 0; index < CHAR_INDEX_WHELP; index++) {
        RECORDS[index] = g_NewGameCharacters[index];
        willpower      = (g_SaveData.characters[index].level << 4) / g_NewGameWillpowerCurves[index].level_divisor +
                         g_NewGameWillpowerCurves[index].base;
        START_PARTY->characters[index].base.willpower = willpower;
        START_PARTY->characters[index].willpower      = willpower;
        g_SaveData.characters[index].stats.willpower  = willpower;
    }
    RECORDS[D_80181B1A] = g_NewGameCharacters[CHAR_INDEX_WHELP];
}

/* func_801D1740 */
MATCH void Menu_DispatchStep(void) {
    SYS_DISPATCH_BYTE(g_MenuStartStepHandlers, g_MenuStep.step);
}

/* func_801D177C */
MATCH void Menu_StartInit(void) {
    s8         i;
    s8         j;
    Character* chr;

    g_MenuSelectRow         = 0;
    D_80148662              = 0;
    D_80148663              = 0;
    D_80148664              = 0;
    D_8014866A              = 0;
    D_80148669              = 0;
    D_80148668[0]           = 0;
    g_MenuSkillsPartyCursor = 0;
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        D_80148668[i] = 0;
    }
    for (i = 0; i < g_Game.party_size; i++) {
        Char_RebuildStats(&g_SaveData.characters[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][i]]]);
    }
    i = 0;
    while (i < (Party_CountOrder(PARTY_ORDER_FIELD) & BYTE_MASK)) {
        s_PartyCharacterIds[0][i] = g_SaveData.party.order[PARTY_ORDER_FIELD][i];
        s_PartyCharacterIds[1][i] = g_SaveData.party.order[PARTY_ORDER_BATTLE][i];
        i++;
    }
    for (; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        s_PartyCharacterIds[0][i] = 0xFF;
        s_PartyCharacterIds[1][i] = 0xFF;
    }
    g_MenuPartyChanged = 0;
    i                  = 0;
    chr                = g_SaveData.characters;
    for (; i < 8; i++) {
        if (chr->hp < (chr->stats.max_hp >> 2)) {
            chr->status |= STATUS_LOW_HP;
        } else {
            chr->status &= ~STATUS_LOW_HP;
        }
        chr++;
    }
    for (i = 0; i < 5; i++) {
        s_ChoiceMenuCursors[i] = 0;
        s_ChoiceMenuValues[i]  = 0;
    }
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        u8* row;

        j   = 0;
        row = s_SkillOrderCursors[i];
        for (; j < 4; j++) {
            row[j] = 0;
        }
    }
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        u8* row0;
        u8* row1;

        j    = 0;
        row0 = s_SkillOrderTypes[i];
        row1 = s_SkillOrderGroups[i];
        for (; j < 6; j++) {
            row0[j] = 0;
            row1[j] = 0;
        }
    }
    g_StartGeneListCursor = 0;
    g_StartGeneListFirst  = 0;
    if (g_MenuDirectFormation == 1) {
        g_MenuStep.step     = MENU_START_STEP_PARTY;
        g_MenuStep.sub_step = 5;
    } else {
        Menu_StartOpenCharacterPanels();
        g_MenuStep.sub_step = 0;
        g_MenuStep.step++;
    }
}

/* func_801D1B24 */
MATCH void Menu_RunStartMain(void) {
    SYS_DISPATCH_BYTE(g_MenuStartMainSubStepHandlers, g_MenuStep.sub_step);
}

/* func_801D1B60 */
MATCH void Menu_StartChooseCampIcon(void) {
    void* saved_work;
    u8*   step;
    u16*  counter;
    s8*   selection;
    s32   input;
    u16   i;
    u8    type;
    u16   total;
    u8    value;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    PORT(if (HOOK_ONLINE_RT_FIELD_MENU()) return;)
    saved_work                      = SELF(void);
    g_UIPanelTasks[9].v.pick.cursor = (s8)g_MenuSelectRow;
    type                            = g_CampMenuIconTypes[(s8)g_MenuSelectRow];
    SELF_SET(g_Game.members);
    g_UIPanelTasks[10].u.addr.cells[0] = (s16)type;
    if ((g_SaveData.return_point.pending == 0 &&
         ((g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) || g_GameArea.area_id == AREA_ID_DESERT_OF_DEATH_MAP) &&
         (Game_TryWorldMapExit(type) & BYTE_MASK)) ||
        (g_SaveData.return_point.pending != 0 && (Menu_StartIsTileBlocked() & BYTE_MASK))) {
        g_UIPanelTasks[9].v.pick.disabled = 0;
    } else {
        g_UIPanelTasks[9].v.pick.disabled = 1;
    }
    SELF_SET(saved_work);
    input = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & (PADLright | PADLleft));
    if (input & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_MenuSelectValue = 0;
        g_MenuSelectRow   = g_MenuSelectRow - 1;
        if ((s8)g_MenuSelectRow < 0) {
            g_MenuSelectRow = 6;
        }
    }
    if (input & PADLright) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_MenuSelectValue = 0;
        g_MenuSelectRow   = g_MenuSelectRow + 1;
        if ((s8)g_MenuSelectRow >= 7) {
            g_MenuSelectRow = 0;
        }
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        Menu_StartSyncPartyChange();
        step     = &g_MenuPhaseSubStep;
        counter  = &g_GameEntrySubstate;
        total    = *counter + 1;
        value    = *step + 2;
        *step    = value;
        *counter = total;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        selection = (s8*)&g_MenuSelectRow;
        if (*selection == 6) {
            if (g_UIPanelTasks[9].v.pick.disabled == 0) {
                Menu_StartSyncPartyChange();
                g_MenuCampRequest = 1;
                /* FAKE: retail takes the step counter's address before the increment. */
                (*(CampMenuStepCounter*)&g_GameEntrySubstate).value++;
                g_MenuPhaseSubStep++;
                return;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        g_MenuSelectValue        = 5;
        g_UIPanelTasks[7].state  = 1;
        g_UIPanelTasks[8].state  = 1;
        g_UIPanelTasks[9].state  = 1;
        g_UIPanelTasks[10].state = 1;
        if (*selection == 0) {
            for (i = 0; i < (Party_CountOrder(PARTY_ORDER_FIELD) & BYTE_MASK); i++) {
                g_UIPanelTasks[i + 4].state = 1;
            }
        } else if ((s8)g_MenuSelectRow == 5) {
            for (i = 0; i < (Party_CountOrder(PARTY_ORDER_FIELD) & BYTE_MASK); i++) {
                g_UIPanelTasks[i + 4].state = 7;
            }
        } else {
            for (i = 0; i < (Party_CountOrder(PARTY_ORDER_FIELD) & BYTE_MASK); i++) {
                g_UIPanelTasks[i + 4].state = 2;
            }
        }
        {
            u8* last = &g_MenuPhaseSubStep;
            *last    = *last + 1;
        }
    }
}

/* func_801D1F38 */
MATCH void Menu_StartEnterCommand(void) {
    u8* timer;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    timer = &g_MenuSelectValue;
    if (TIMER_EXPIRED(*timer)) {
        *timer              = 5;
        g_MenuStep.sub_step = 0;
        g_MenuStep.state    = 0;
        g_MenuConfigStep    = 0;
        g_MenuStep.step     = g_MenuSelectRow + 2;
    }
}

/* func_801D1FB4 */
MATCH void Menu_StartDrawClutStrip(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
}

/* func_801D1FDC */
MATCH static void Menu_StartOpenCharacterPanels(void) {
    s32            i;
    u8             count;
    u32            index;
    MenuPanelTask* panel;

    UI_PanelResetTasks();
    i = 0;
    for (;;) {
        count = Party_CountOrder(PARTY_ORDER_FIELD);
        index = i & BYTE_MASK;
        if (index >= count) {
            break;
        }
        panel = &g_UIPanelTasks[4 + index];

        panel->v.member.order = i;
        i += 1;
        panel->panel           = 6;
        panel->active          = 1;
        panel->mode            = MENU_START_MODE_CHARACTER;
        panel->state           = 0;
        panel->pos.vx          = 98;
        panel->pos.vy          = index * 0x36 + 0x3E;
        panel->v.member.row    = 0;
        panel->v.member.shaded = 0;
    }
    panel         = &g_UIPanelTasks[7];
    panel->panel  = 6;
    panel->mode   = MENU_START_MODE_ZENNY;
    panel->state  = 0;
    panel->active = 1;
    panel++;
    g_UIPanelTasks[7].pos.vx = 200;
    g_UIPanelTasks[7].pos.vy = 16;
    panel->panel             = 6;
    panel->mode              = MENU_START_MODE_PLAY_TIME;
    panel->state             = 0;
    panel->active            = 1;
    panel++;
    panel->mode            = MENU_START_MODE_CAMP_ICONS;
    g_StartPlayTimePanelX  = 0x10;
    g_StartPlayTimePanelY  = 0x10;
    panel->panel           = 6;
    panel->state           = 0;
    panel->active          = 1;
    panel->pos.vx          = 104;
    panel->pos.vy          = 42;
    g_StartTitlePanelMode  = 4;
    panel->v.pick.cursor   = 0;
    panel->v.pick.prev     = 0;
    panel->v.pick.disabled = 0;
    panel->u.addr.cells[0] = 0;
    g_StartTitlePanelId    = 6;
    g_StartTitlePanelState = 0;
    panel++;
    panel->active          = 1;
    panel->pos.vx          = 115;
    panel->pos.vy          = 16;
    panel->u.addr.cells[0] = 0;
}

/* func_801D2190 */
MATCH static s32 Menu_StartIsTileBlocked(void) {
    u8 value;
    u8 code;

    value = Area_CellGetCode(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
    code  = value & 0xF0;
    /* Code 0xA0 and code 0xAF are walkable. */
    if ((u8)(code + 0x60) >= 2U && code != 0xAF && code != 0x91) {
        return 1;
    }
    return 0;
}

/* func_801D21F4 */
MATCH static void Menu_StartSyncPartyChange(void) {
    u8 saved[PARTY_SLOT_COUNT][PARTY_SLOT_COUNT];
    u8 i;
    u8 j;
    u8 count;
    u8 unmatched;

    count = 0;
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (s_PartyCharacterIds[0][i] != CHAR_ID_BLANK) {
            j = 0;
            do {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][j] != CHAR_ID_BLANK &&
                    s_PartyCharacterIds[0][i] == g_SaveData.party.order[PARTY_ORDER_FIELD][j]) {
                    unmatched = 0;
                    goto add; /* a match skips the not-found flag */
                }
                j++;
                unmatched = 1;
            } while (j < PARTY_SLOT_COUNT);
        add:
            count += unmatched;
        }
    }
    if (count != 0)
        g_MenuPartyChanged = 1;
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        for (j = 0; j < 3; j++)
            saved[i][j] = g_SaveData.battle_ability_cursors[i][j];
    }
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (g_SaveData.party.order[PARTY_ORDER_BATTLE][i] != CHAR_ID_BLANK) {
            j = 0;
            do {
                if (s_PartyCharacterIds[1][j] != CHAR_ID_BLANK &&
                    g_SaveData.party.order[PARTY_ORDER_BATTLE][i] == s_PartyCharacterIds[1][j]) {
                    g_SaveData.battle_ability_cursors[i][0] = saved[j][0];
                    g_SaveData.battle_ability_cursors[i][1] = saved[j][1];
                    g_SaveData.battle_ability_cursors[i][2] = saved[j][2];
                    unmatched                               = 0;
                    goto rewritten; /* a match skips the not-found flag */
                }
                j++;
                unmatched = 1;
            } while (j < PARTY_SLOT_COUNT);
        rewritten:
            if (unmatched != 0) {
                g_SaveData.battle_ability_cursors[i][0] = 0;
                g_SaveData.battle_ability_cursors[i][1] = 0;
                g_SaveData.battle_ability_cursors[i][2] = 0;
            }
        }
    }
}

/* func_801D2410 */
MATCH void Menu_RunStats(void) {
    SYS_DISPATCH_BYTE(g_MenuStatsSubStepHandlers, g_MenuStep.sub_step);
}

/* func_801D244C */
MATCH void Menu_StatsOpen(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_StartOpenStatsPanels();
    g_PartyCursor     = 0;
    g_MenuSelectValue = 8;
    g_MenuPhaseSubStep += 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
}

/* func_801D24AC */
MATCH void Menu_StatsOpenWait(void) {
    u8 count;

    UI_MessageSetVariable(
        0, 5, g_SaveData.characters[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_PartyCursor]]].name);
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = 0x12;
    Menu_DrawClutStrip(g_SaveData.window_clut);
    count             = g_MenuSelectValue;
    g_MenuSelectValue = count + 0xFF;
    if (count == 0) {
        g_MenuPhaseSubStep += 1;
    }
}

/* func_801D2564 */
MATCH void Menu_StatsChooseMember(void) {
    s32  selection_index;
    u8*  panel_data;
    s8*  selection;
    s32  input;
    u8   count;
    u8   old_selection;
    s8   new_selection;
    u16* pad_state;
    u16  pad_buttons;

    panel_data = &g_SaveData.window_clut;
    Menu_DrawClutStrip(*panel_data);
    panel_data += 0x15;
    selection                 = &g_PartyCursor;
    selection_index           = *selection;
    g_UIPanelTasks[19].active = 1;
    g_UIPanelTasks[19].pos.vx = g_UIPanelTasks[selection_index + 4].pos.vx;
    g_UIPanelTasks[19].pos.vy = g_UIPanelTasks[selection_index + 4].pos.vy;
    UI_MessageSetVariable(0U, 5U,
                          g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][selection_index]] * PARTY_RECORD_STRIDE +
                              panel_data);
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = 0x12;
    input         = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    count         = Party_CountOrder(PARTY_ORDER_FIELD);
    old_selection = *selection;
    if ((input & PADLup) != 0) {
        new_selection = old_selection - 1;
        *selection    = new_selection;
        if (new_selection < 0) {
            *selection = count - 1;
        }
    } else if ((input & PADLdown) != 0) {
        new_selection = old_selection + 1;
        *selection    = new_selection;
        if (new_selection >= count) {
            *selection = 0;
        }
    }
    if (old_selection != g_PartyCursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    pad_state   = &g_PadStates[0].pressed;
    pad_buttons = *pad_state;
    if (pad_buttons & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        Menu_StartOpenEquipmentPanel();
        g_UIPanelTasks[19].active = 0;
        g_MenuSelectValue         = 8;
        g_MenuPhaseSubStep += 1;
        /* FAKE: keep pad reload after state updates. */
        FAKE_ORDER_FENCE();
        pad_buttons = *pad_state;
    }
    if (pad_buttons & g_InputMasks[MENU_INPUT_CANCEL]) {
        s32 i;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        i = 0;
        while (i < Party_CountOrder(PARTY_ORDER_FIELD)) {
            g_UIPanelTasks[i + 12].state = 1;
            i++;
        }
        g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].state = 1;
        g_UIPanelTasks[19].active                          = 0;
        g_MenuSelectValue                                  = 8;
        g_MenuPhaseSubStep += 2;
    }
}

/* func_801D27CC */
MATCH void Menu_StatsShowMember(void) {
    u8* records;
    u8* panel_data;
    panel_data = &g_SaveData.window_clut;
    Menu_DrawClutStrip(*panel_data);
    records = panel_data + 0x15;
    UI_MessageSetVariable(
        0, 5, g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_PartyCursor]] * PARTY_RECORD_STRIDE + records);
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = 0x12;
    if (g_MenuSelectValue == 0) {
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            Menu_StartCardsHighlight();
            g_MenuSelectValue = 8;
            g_MenuPhaseSubStep -= 2;
        }
    } else {
        g_MenuSelectValue -= 1;
    }
}

/* func_801D28C8 */
MATCH void Menu_StatsClose(void) {
    u8* counter;
    u8  count;
    s32 i;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    counter = &g_MenuSelectValue;
    count   = *counter;
    count--;
    *counter = count;
    if (count == 0) {
        Menu_StatsClosePanels();
        i = 0;
        while (i < Party_CountOrder(PARTY_ORDER_FIELD)) {
            g_UIPanelTasks[i + 4].state = 4;
            i++;
        }
        Menu_StartReturnToMain(0);
    }
}

/* func_801D29A4 */
MATCH static void Menu_StartOpenStatsPanels(void) {
    s32            i;
    u8             count;
    u32            index;
    MenuPanelTask* panel;

    i = 0;
    for (;;) {
        count = Party_CountOrder(PARTY_ORDER_FIELD);
        index = i & BYTE_MASK;
        if (index >= count) {
            break;
        }
        panel                 = &g_UIPanelTasks[12 + index];
        panel->panel          = 6;
        panel->mode           = MENU_START_MODE_STATS;
        panel->state          = 2;
        panel->active         = 1;
        panel->pos.vx         = SCREEN_WIDTH;
        panel->pos.vy         = g_UIPanelTasks[index + 4].pos.vy;
        panel->v.member.order = i;
        i += 1;
    }
    panel = &g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION];
    Menu_StartInitDescriptionPanel(panel);
    panel->pos.vx                                       = 20;
    g_UIPanelTasks[11].pos.vy                           = -0x14;
    panel->u.addr.cells[0]                              = 0;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].panel = 6;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].mode  = MENU_START_MODE_CURSOR_FRAME;
    panel += 8;
    panel->active        = 0;
    panel->v.frame.size  = 0;
    panel->v.frame.color = 1;
}

/* func_801D2AC8 */
MATCH static void Menu_StartOpenEquipmentPanel(void) {
    u8             i;
    MenuPanelTask* panel;

    for (i = 0; i < (Party_CountOrder(PARTY_ORDER_FIELD)); i++) {
        if (i == g_PartyCursor) {
            g_UIPanelTasks[i + 4].state                     = 5;
            g_UIPanelTasks[i + MENU_PANEL_CARD_FIRST].state = 3;
        } else {
            g_UIPanelTasks[i + 4].state                     = 7;
            g_UIPanelTasks[i + MENU_PANEL_CARD_FIRST].state = 5;
        }
    }
    panel                    = &g_StartPanels[4];
    g_UIPanelTasks[15].panel = 6;
    g_UIPanelTasks[15].mode  = MENU_START_MODE_EQUIPMENT;
    g_UIPanelTasks[15].state = 2;
    panel->active            = 1;
    panel++;
    g_UIPanelTasks[15].pos.vx         = SCREEN_WIDTH;
    g_UIPanelTasks[15].pos.vy         = 116;
    g_UIPanelTasks[16].mode           = 7;
    g_UIPanelTasks[16].panel          = 6;
    g_BattleChoicePhase               = 2;
    g_UIPanelTasks[15].v.member.order = g_PartyCursor;
    panel->active                     = 1;
    /* D_80148574 stays an address symbol: a g_UIPanelTasks[16] view changes the code. */
    g_StartAbilityPanelX              = -100;
    g_UIPanelTasks[16].pos.vy         = 120;
    g_UIPanelTasks[17].mode           = 8;
    g_UIPanelTasks[16].v.member.order = g_PartyCursor;
    g_UIPanelTasks[17].panel          = 6;
    g_StartNextExpPanelState          = 2;
    panel++;
    panel->active                     = 1;
    g_BattleListPanelX                = -100;
    g_UIPanelTasks[17].pos.vy         = 168;
    g_UIPanelTasks[17].v.member.order = g_PartyCursor;
}

/* func_801D2C7C */
MATCH void Menu_StartCardsHighlight(void) {
    u8 i;

    i = 0;
    while (i < (Party_CountOrder(PARTY_ORDER_FIELD))) {
        if (i == g_PartyCursor) {
            g_UIPanelTasks[i + 4].state                     = 6;
            g_UIPanelTasks[i + MENU_PANEL_CARD_FIRST].state = 4;
        } else {
            g_UIPanelTasks[i + 4].state                     = 8;
            g_UIPanelTasks[i + MENU_PANEL_CARD_FIRST].state = 6;
        }
        i++;
    }
    g_UIPanelTasks[15].state = 1;
    g_BattleChoicePhase      = 1;
    g_UIPanelTasks[17].state = 1;
}
