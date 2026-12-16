/* The gene menu: its archives, picker, gene grid, fusion and combo lists and the gene counts. */
#include "battle_15.h"

static void Battle_SetGeneCount(void);
static bool Battle_CanPayLeftGeneRow(void);
static bool Battle_CanPayRightGeneRow(void);
static u8   Battle_PickGeneFormRow(void);
static void Battle_ApplyFormStats(u8 slot);
static void Battle_RebuildFormAffinities(u8 value);
static u8   Battle_PickFusionFormation(void);
static bool Battle_CheckGeneSlotFree(u8 selection_id, u8 column_index);
static u8   Battle_PickFormation(void);
static s32  Battle_AppendComboIds(u8 combination, u8 count);
static u8   Battle_HasGene(u8 selection_id);

/* func_800A4688 */
MATCH void Battle_UpdateGeneStep(void) {
    g_BattleGeneStepHandlers[g_Battle.ui_step]();
}

/* func_800A46C4 */
MATCH static void Battle_UpdateGeneLoad(void) {
    g_BattleGeneLoadModeHandlers[g_Battle.ui_mode]();
}

/* func_800A4700 */
MATCH static void Battle_LoadDraArchive(void) {
    if (g_BattleChoicePhase == 0) {
        EMI_ArchiveLoad(EMI_SLOT_BATL_DRA);
        g_Battle.ui_mode += 1;
    }
}

/* func_800A4744 */
MATCH static void Battle_EndDraLoad(void) {
    if (EMI_IsReady() != 0) {
        GFX_PaletteCopy(26);
        GFX_PaletteCopy(27);
        g_BattleUIState = 0;
        g_GfxPalettePending++;
        /* Plain view: a volatile access pins the increment and blocks the
         * epilogue hoist the original image performs. */
        g_Battle.ui_step += 1;
    }
}

/* FAKE: a second symbol forces the separate %hi/%lo load retail has. */

/* Opens the gene menu and unpacks the found-genes mask into the 3x6 picker flags. */
/* func_800A47AC */
MATCH static void Battle_OpenMenu(void) {
    u8            row;
    u8            col;
    s32           menu_id;
    volatile u32* mask;
    u8(*flags)[6];
    u32 shifted_mask;

    UI_PanelOpenTask(0x15, 5);
    menu_id                               = 0x11;
    g_UIPanelTasks[21].pos.vx             = 0x142;
    g_UIPanelTasks[21].mode               = 0;
    g_UIPanelTasks[21].state              = 0;
    g_UIPanelTasks[21].pos.vy             = 0x3F;
    g_UIPanelTasks[21].v.selection.cursor = 0;
    UI_PanelOpenTask(menu_id, 5);
    g_UIPanelTasks[17].mode  = 1;
    g_UIPanelTasks[17].state = 0;
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    row   = 0;
    flags = g_BattleGeneGrid;
    mask  = &g_SaveData.found_genes;
    for (; row < 3U; row++) {
        for (col = 0; col < 6U; col++) {
            shifted_mask    = (*mask) >> (row * 6 + col);
            flags[row][col] = shifted_mask & 0x1;
        }
    }
    g_InputRepeatButtons        = 0;
    g_Battle.selection          = 1;
    g_Battle.cursor.panel_entry = 0;
    D_801462E7                  = 0;
    D_801463B2                  = 0;
    D_801463B4                  = 0;
    g_Battle.gene_count         = 0;
    *D_801463B8                 = 0;
    Battle_SetGeneCount();
    g_Battle.ui_mode  = 0;
    g_BattleUIStep_nv = g_BattleUIStep_nv + 1;
}

/* func_800A4900 */
MATCH static void Battle_UpdateGeneChoice(void) {
    g_BattleGeneChoiceModeHandlers[g_Battle.ui_mode]();
}

/* func_800A493C */
MATCH static void Battle_GeneChoicePick(void) {
    u8*  state     = &g_Battle.selection;
    u16* pad_state = &g_PadStates[0].pressed;
    s32  trigger;
    u16  held;

    g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].text = UI_MessageGetText(*state + 0x42);
    trigger = INPUT_REPEATED(*pad_state, (PADLright | PADLdown | PADLleft));
    held    = *pad_state;
    if (held & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_Battle.ui_mode += 2;
        return;
    }
    if (held & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        g_Battle.ui_mode += 1;
        return;
    }
    if (trigger & PADLright) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        *state += 1;
    }
    if (trigger & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        *state -= 1;
    }
    if (trigger & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        *state = 1;
        g_Battle.ui_mode += 1;
        return;
    }
    if ((s8)*state < 0) {
        *state = 2;
    }
    if (*state >= 3) {
        *state = 0;
    }
}

/* @initializes several global state variables.
 */
/* func_800A4AD0 */
MATCH static void Battle_GeneChoiceEnter(void) {
    u8 selection = g_BattleSelection;

    g_Battle.ui_mode            = 0;
    g_Battle.cursor.panel_entry = 0;
    g_Battle.ui_step            = selection + 3;
    g_Battle.selection          = selection | BATTLE_SELECTION_ACTIVE;
}

/* Sets g_UIPanelTasks[21].state to 2 and increments g_Battle.ui_mode. */
/* func_800A4B08 */
MATCH static void Battle_GeneChoiceClose(void) {
    u8* counter;
    u8  mode;

    counter                  = &g_Battle.ui_mode;
    mode                     = *counter;
    g_UIPanelTasks[21].state = 2;
    *counter                 = mode + 1;
}

/* func_800A4B2C */
MATCH static void Battle_LoadRe2Archive(void) {
    u8* lock;

    lock = &g_UIPanelTasks[21].active;
    if ((*lock & 0x1) == 0) {
        Battle_OpenChoicePanel();
        g_UIPanelTasks[17].active = 0;
        *lock                     = 0;
        Battle_ShowMessage(g_BattleMessageSlot);
        /* FAKE: statement boundary keeps the retail register order and schedule. */
        do {
            g_BattleMessageState = 1;
        } while (0);
        EMI_ArchiveLoad(EMI_SLOT_BATL_RE2);
        g_Battle.ui_mode += 1;
    }
}

/* func_800A4BB4 */
MATCH static void Battle_EndRe2Load(void) {
    if (EMI_IsReady() != 0) {
        GFX_PaletteCopy(27);
        g_GfxPalettePending     = 1;
        g_Battle.phase.sub_step = 1;
        g_Battle.ui_step        = 1;
        g_Battle.ui_mode        = 0;
    }
}

/* func_800A4C08 */
MATCH static void Battle_UpdateGeneLeftList(void) {
    g_BattleGeneLeftListModeHandlers[g_Battle.ui_mode]();
}

/* Sets g_UIPanelTasks[21].state to 2, clears g_UIPanelTasks[21].v.selection.cursor and increments g_Battle.ui_mode. */
/* func_800A4C44 */
MATCH static void Battle_GeneLeftListBegin(void) {
    u8* counter = &g_Battle.ui_mode;
    u8  count   = *counter;

    g_UIPanelTasks[21].state              = 2;
    g_UIPanelTasks[21].v.selection.cursor = 0;
    *counter                              = (count + 1);
}

/* func_800A4C70 */
MATCH static void Battle_GeneLeftListOpen(void) {
    u8*          flag;
    /* The state byte is accessed through a volatile view: retail orders the
     * counter load before this RMW and this store before the counter store. */
    volatile u8* state;
    u8           count;

    flag = &g_UIPanelTasks[21].active;
    if ((*flag & 0x1) == 0) {
        *flag = 0;
        UI_PanelOpenTask(0x12, 5);
        g_UIPanelTasks[18].mode                                        = 2;
        g_UIPanelTasks[18].pos.vx                                      = -0xA5;
        g_BattlePanelMode                                              = 0;
        g_UIPanelTasks[18].pos.vy                                      = 0x3F;
        g_BattleTargetCursorCol                                        = 0;
        D_801485CA                                                     = 0;
        g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].text = UI_MessageGetText(0x59);
        count                                                          = g_BattleUIState + 1;
        state                                                          = &g_Battle.selection;
        *state |= 0x80;
        g_BattleUIState = count;
    }
}

/* Battle gene list cursor bounds: three visible rows per page, ten pages on the right list. */
#define CURSOR_INDEX_MAX 2
#define CURSOR_PAGE_MAX  9
#define CURSOR_PAGE_STEP 3
#define CURSOR_TOTAL_MAX 10

/* Steps a 3-row-per-page gene-list cursor (col_lval/row_lval) on D-pad/L1/R1 and plays the move cue if it moved. */
#define BATTLE_STEP_GENE_PAGE_CURSOR(col_lval, row_lval, col_var, row_var, sum_var, input, page_max, check_sum_expr) \
    (col_var) = (col_lval);                                                                                          \
    (row_var) = (row_lval);                                                                                          \
    (sum_var) = (col_var) + (row_var);                                                                               \
    if ((input) & PADLup) {                                                                                          \
        if ((col_var) + (row_var) > 0) {                                                                             \
            if ((col_var) == 0) {                                                                                    \
                (row_lval) = (row_var) - 1;                                                                          \
            }                                                                                                        \
            if ((col_var) > 0) {                                                                                     \
                (col_lval) = (col_var) - 1;                                                                          \
            }                                                                                                        \
        }                                                                                                            \
    } else if ((input) & PADL1) {                                                                                    \
        if ((row_var) >= CURSOR_PAGE_STEP) {                                                                         \
            (row_lval) = (row_var) - CURSOR_PAGE_STEP;                                                               \
        } else if ((row_var) == 0) {                                                                                 \
            (col_lval) = 0;                                                                                          \
        } else {                                                                                                     \
            (row_lval) = 0;                                                                                          \
        }                                                                                                            \
    } else if ((input) & PADLdown) {                                                                                 \
        if ((col_var) + (row_var) < (page_max) + 2) {                                                                \
            if ((col_var) == CURSOR_INDEX_MAX) {                                                                     \
                (row_lval) = (row_var) + 1;                                                                          \
            }                                                                                                        \
            if ((col_var) < CURSOR_INDEX_MAX) {                                                                      \
                (col_lval) = (col_var) + 1;                                                                          \
            }                                                                                                        \
        }                                                                                                            \
    } else if ((input) & PADR1) {                                                                                    \
        if ((row_var) == (page_max)) {                                                                               \
            (col_lval) = CURSOR_INDEX_MAX;                                                                           \
        } else if ((row_var) + (col_var) + CURSOR_PAGE_STEP < (page_max) + 1) {                                      \
            (row_lval) = (row_var) + CURSOR_PAGE_STEP;                                                               \
        } else {                                                                                                     \
            (row_lval) = (page_max);                                                                                 \
        }                                                                                                            \
    }                                                                                                                \
    if ((check_sum_expr) != (sum_var)) {                                                                             \
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));                                                                   \
    }

/* func_800A4D3C */
MATCH static void Battle_GeneLeftListPick(void) {
    /* FAKE: retail keeps the cursor pair base in a2 for every access; cse folds the +2 word into
     * g_BattleTargetCursorCol+2. */
    FAKE_REG(u16*, cursor_words, "a2");
    u16* padp;
    u8*  state;
    u16  pad;
    s32  input;
    s16  cursor_col;
    s16  cursor_row;
    u16  cursor_total;

    if (g_UIPanelTasks[18].pos.vx != 0x5B) {
        return;
    }
    padp  = &g_PadStates[0].pressed;
    input = INPUT_REPEATED(*padp, (PADLup | PADLdown | PADL1 | PADR1));
    pad   = *padp;
    if (pad & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        state = &g_Battle.ui_mode;
        *state += 1;
        return;
    }
    if (pad & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        if (Battle_CanPayLeftGeneRow() & BYTE_MASK) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            g_Battle.ui_mode = 5;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    }
    if (g_PadStates[0].pressed & PADRleft) {
        if (g_BattleTargetRows[g_BattleTargetCursorCol + D_801485CA].gate_03 != GAME_NONE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            g_Battle.ui_step = 6;
            g_Battle.ui_mode = 0;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    }
    cursor_words = (u16*)&g_UIPanelTasks[18].u.battle;
    /* FAKE: hides the constant base from cse so the row word stays 2(a2). */
    FAKE_OPAQUE(cursor_words);
    BATTLE_STEP_GENE_PAGE_CURSOR(cursor_words[0], cursor_words[1], cursor_col, cursor_row, cursor_total, input, 3,
                                 LOH(g_BattleTargetCursorCol) + D_801485CA);
}

/* Four-byte battle slot entries: the gate byte at +0x03 skips the entry, the three
 * slot bytes at +0x00..+0x02 index the g_GeneAPCosts value table. */

/* func_800A4FD8 */
MATCH static bool Battle_CanPayLeftGeneRow(void) {
    s32 entry_index;
    u32 sum;
    u8  slot_01;
    u8  slot_02;

    entry_index = g_BattleTargetCursorCol + D_801485CA;
    if (g_BattleTargetRows[entry_index].gate_03 == GAME_NONE) {
        return 0;
    }
    sum     = g_GeneAPCosts[g_BattleTargetRows[entry_index].slot_00];
    slot_01 = g_BattleTargetRows[entry_index].slot_01;
    if (slot_01 != GAME_NONE) {
        sum += g_GeneAPCosts[slot_01];
    }
    slot_02 = g_BattleTargetRows[entry_index].slot_02;
    if (slot_02 != GAME_NONE) {
        sum += g_GeneAPCosts[slot_02];
    }
    return g_Game.members[g_BattleMessageSlot->slot].chr.ap >= (sum & BYTE_MASK);
}

/* func_800A50B8 */
MATCH static void Battle_GeneLeftListOpenConfirm(void) {
    u8* counter;
    u8  count;

    UI_PanelOpenTask(0x15, 5);
    g_UIPanelTasks[21].pos.vx = 0x142;
    g_UIPanelTasks[21].mode   = 0;
    g_UIPanelTasks[21].state  = 0;
    g_UIPanelTasks[21].pos.vy = 0x3F;
    counter                   = &g_Battle.ui_mode;
    count                     = *counter;
    g_BattlePanelMode         = 2;
    *counter                  = (count + 1);
}

/* func_800A5120 */
MATCH static void Battle_GeneLeftListReturn(void) {
    u8* state;

    if (!(g_UIPanelTasks[18].active & 0x1)) {
        state            = &g_Battle.selection;
        g_Battle.ui_step = 2;
        g_Battle.ui_mode = 0;
        *state &= 0x7F;
    }
}

/* func_800A5164 */
MATCH static void Battle_GeneLeftListApply(void) {
    s32  i;
    s32  entry_index;
    u8   value;
    u8*  entry;
    u8*  counter;
    s16* cursor;

    g_Battle.gene_count = 0;
    i                   = 0;
    cursor              = &g_BattleTargetCursorCol;
    do {
        entry_index = cursor[0] + cursor[1];
        entry       = (u8*)&g_BattleTargetRows[entry_index];
        value       = entry[i & BYTE_MASK];
        if (value != GAME_NONE) {
            g_Battle.genes[i & BYTE_MASK] = value;
            g_Battle.gene_count           = g_Battle.gene_count + 1;
        }
        i = i + 1;
    } while ((i & BYTE_MASK) < 3U);

    Battle_SetGeneCount();
    g_BattlePanelMode = 2;
    /* A plain read moves the panel mode store, replacing li v0,2 at +0xA0 with nop. */
    g_BattleMessageSlot->u.turn.action_flags.volatile_value |= BATTLER_ACTION_ABILITY_ALT_POSE;
    counter  = &g_Battle.ui_mode;
    *counter = *counter + 1;
}

/* func_800A5244 */
MATCH static void Battle_GeneLeftListQuit(void) {
    volatile u8* latch;

    latch = &g_UIPanelTasks[18].active;
    if (!(*latch & 0x1)) {
        Battle_OpenChoicePanel();
        g_UIPanelTasks[17].active        = 0;
        *latch                           = 0;
        g_BattleChoicePanel.items.active = 0;
        g_UIPanelTasks[19].active        = 0;
        EMI_ArchiveLoad(EMI_SLOT_BATL_RE2);
        g_Battle.ui_step = 4;
        g_Battle.ui_mode = 3;
    }
}

/* func_800A52C4 */
MATCH static void Battle_UpdateGeneGrid(void) {
    g_BattleGeneGridModeHandlers[g_Battle.ui_mode]();
}

/* Sets g_UIPanelTasks[17].state to 2, g_BattleMessageState to 1 and increments g_Battle.ui_mode. */
/* func_800A5300 */
MATCH static void Battle_GeneGridBegin(void) {
    u8* counter;
    u8  mode;

    counter                  = &g_Battle.ui_mode;
    g_UIPanelTasks[17].state = 2;
    mode                     = *counter;
    g_BattleMessageState     = 1;
    *counter                 = mode + 1;
}

/* The Accession gene grid and the most genes one transformation combines. */
#define GENE_GRID_ROWS         3
#define GENE_GRID_COLUMNS      6
#define GENE_PICK_MAX          3

/* Text ids: gene names, gene help lines, the confirm row's help lines and the blank text. */
#define GENE_NAME_TEXT         0x4172
#define GENE_HELP_TEXT         0x45
#define GENE_HELP_CONFIRM_TEXT 0x57
#define GENE_HELP_PICK_TEXT    0x58
#define BLANK_TEXT             0x4000

/* The Accession gene picker: moves the cursor over the gene grid, adds or removes up to GENE_PICK_MAX genes and
 * confirms when the party member has the AP. */
/* func_800A5330 */
MATCH static void Battle_GeneGridPick(void) {
    u8  row;
    u8  col;
    u8  gene_row;
    u8* cell;
    u8* grid;
    u8  gene;
    s32 text_id;
    s32 buttons;

    row = g_Battle.cursor.gene.row;
    if (row != GAME_NONE) {
        col = g_Battle.cursor.gene.column;
        if (g_BattleGeneGrid[row][col] != 0) {
            Battle_SetSlotEvent(0, 1, 1, 0, GAME_NONE,
                                UI_MessageGetText((u16)(col + (row * GENE_GRID_COLUMNS + GENE_NAME_TEXT))));
        } else {
            Battle_SetSlotEvent(0, 1, 1, 0, GAME_NONE, UI_MessageGetText(BLANK_TEXT));
        }
    } else {
        Battle_SetSlotEvent(0, 1, 1, 0, GAME_NONE, UI_MessageGetText(BLANK_TEXT));
    }

    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        if (g_Battle.gene_count != 0) {
            g_Battle.gene_count--;
            gene                                                                 = g_Battle.genes[g_Battle.gene_count];
            g_BattleGeneGrid[gene / GENE_GRID_COLUMNS][gene % GENE_GRID_COLUMNS] = 1;
            Battle_SetGeneCount();
        } else {
            g_UIPanelTasks[17].state = 1;
            g_BattleMessageState     = 2;
            g_Battle.ui_step         = 2;
            g_Battle.ui_mode         = 0;
            g_Battle.selection &= 0x7F;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        return;
    }

    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        if (g_Battle.cursor.gene.row != GAME_NONE) {
            grid = g_BattleGeneGrid[0];
            cell = grid + g_Battle.cursor.gene.row * GENE_GRID_COLUMNS + g_Battle.cursor.gene.column;
            if (*cell == 0) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                return;
            }
            if (g_Battle.gene_count < GENE_PICK_MAX) {
                *cell = 0;
                g_Battle.genes[g_Battle.gene_count] =
                    g_Battle.cursor.gene.row * GENE_GRID_COLUMNS + g_Battle.cursor.gene.column;
                g_Battle.gene_count++;
                Battle_SetGeneCount();
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                if (g_Battle.gene_count == GENE_PICK_MAX) {
                    g_Battle.cursor.gene.row = GAME_NONE;
                }
            } else {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            }
        } else if (g_Battle.gene_count != 0 && g_BattleMessageSlot->chr.ap >= D_801463B8[0]) {
            g_Battle.ui_mode += 1;
            return;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        }
    }

    if ((s8)g_Battle.cursor.gene.row == -1) {
        if (g_Battle.gene_count != 0) {
            text_id = GENE_HELP_CONFIRM_TEXT;
        } else {
            text_id = GENE_HELP_PICK_TEXT;
        }
    } else {
        gene_row = g_Battle.cursor.gene.row;
        col      = g_Battle.cursor.gene.column;
        if (g_BattleGeneGrid[gene_row][col] != 0) {
            text_id = gene_row * GENE_GRID_COLUMNS + GENE_HELP_TEXT;
            text_id += (s16)col;
        } else {
            text_id = BLANK_TEXT;
        }
    }
    g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].text = UI_MessageGetText(text_id);

    buttons = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    if ((buttons & PADLup) && (s8)g_Battle.cursor.gene.row >= 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_Battle.cursor.gene.row--;
    }
    if ((buttons & PADLdown) && (s8)g_Battle.cursor.gene.row < GENE_GRID_ROWS - 1) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_Battle.cursor.gene.row++;
    }
    if ((s8)g_Battle.cursor.gene.row != -1) {
        if ((buttons & PADLright) && g_Battle.cursor.gene.column < GENE_GRID_COLUMNS - 1) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_Battle.cursor.gene.column++;
        }
        if ((buttons & PADLleft) && g_Battle.cursor.gene.column != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_Battle.cursor.gene.column--;
        }
    }
}

/* func_800A581C */
MATCH static void Battle_StartAbilityPose(void) {
    u8* counter;

    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
    g_UIPanelTasks[21].state = 2;
    g_BattleMessageSlot->u.turn.action_flags.value |= BATTLER_ACTION_ABILITY_ALT_POSE;
    counter  = &g_Battle.ui_mode;
    *counter = *counter + 1;
}

/* func_800A5874 */
MATCH static void Battle_GeneGridQuit(void) {
    u8*          latch;
    volatile u8* counter;

    latch = &g_UIPanelTasks[21].active;
    if ((*latch & 0x1) == 0) {
        Battle_OpenChoicePanel();
        g_UIPanelTasks[17].active        = 0;
        *latch                           = 0;
        g_BattleChoicePanel.items.active = 0;
        g_UIPanelTasks[19].active        = 0;
        EMI_ArchiveLoad(EMI_SLOT_BATL_RE2);
        counter  = &g_Battle.ui_mode;
        *counter = *counter + 1;
    }
}

/* func_800A58F4 */
MATCH static void Battle_GeneGridEnd(void) {
    if (EMI_IsReady() != 0) {
        GFX_PaletteCopy(27);
        g_GfxPalettePending                                                   = 1;
        g_Battle.selection_latch                                              = 0;
        g_BattleActorTurn->command.type                                       = BATTLE_COMMAND_ABILITY;
        g_BattleMessageSlot->header.mode                                      = 2;
        g_Battle.command_count                                                = g_Battle.command_count + 1;
        g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].record_type = 1;
        g_Battle.phase.step                                                   = 1;
        g_Battle.phase.sub_step                                               = 0;
        g_Battle.ui_step                                                      = 0;
        g_Battle.ui_mode                                                      = 0;
    }
}

/* func_800A59AC */
MATCH static void Battle_UpdateGeneRightList(void) {
    g_BattleGeneRightListModeHandlers[g_Battle.ui_mode]();
}

/* Sets g_UIPanelTasks[21].state to 2, g_UIPanelTasks[21].v.selection.cursor to 1 and increments g_Battle.ui_mode. */
/* func_800A59E8 */
MATCH static void Battle_GeneRightListBegin(void) {
    u8* counter = &g_Battle.ui_mode;
    u8  value;

    g_UIPanelTasks[21].state              = 2;
    value                                 = *counter;
    g_UIPanelTasks[21].v.selection.cursor = 1;
    *counter                              = value + 1;
}

/* func_800A5A18 */
MATCH static void Battle_GeneRightListOpen(void) {
    u8*          flag;
    /* The state byte is accessed through a volatile view: retail orders the
     * counter load before this RMW and this store before the counter store. */
    volatile u8* state;
    u8           count;

    flag = &g_UIPanelTasks[21].active;
    if ((*flag & 0x1) == 0) {
        *flag = 0;
        UI_PanelOpenTask(0x13, 5);
        g_UIPanelTasks[19].mode                                        = 3;
        g_UIPanelTasks[19].pos.vx                                      = 0x15B;
        g_UIPanelTasks[19].state                                       = 0;
        g_UIPanelTasks[19].pos.vy                                      = 0x3F;
        g_UIPanelTasks[19].u.battle.cursor                             = 0;
        g_UIPanelTasks[19].u.battle.row_base                           = 0;
        g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].text = UI_MessageGetText(0x63);
        count                                                          = g_BattleUIState + 1;
        state                                                          = &g_Battle.selection;
        *state |= 0x80;
        g_BattleUIState = count;
    }
}

/* func_800A5AE4 */
MATCH static void Battle_GeneRightListPick(void) {
    s16 cursor_index;
    s16 cursor_page;
    u16 cursor_sum;
    /* FAKE: cursor base pinned to a2 so the page word loads as 2(a2); pure C folds it into the constant address
     * D_801485EE (72.73%). */
    FAKE_REG(MenuPanelBattle*, cursor, "a2");
    u16* pad_state;
    u16  pad_bits;
    s32  input;
    u8*  cue_counter;

    if (LOH(g_UIPanelTasks[19].pos.vx) != 0x5B) {
        return;
    }

    pad_state = &g_PadStates[0].pressed;
    input     = INPUT_REPEATED(*pad_state, (PADLup | PADLdown | PADL1 | PADR1));
    pad_bits  = *pad_state;

    if (pad_bits & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        cue_counter  = &g_Battle.ui_mode;
        *cue_counter = *cue_counter + 1;
        return;
    }
    if (pad_bits & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        if (Battle_CanPayRightGeneRow() & BYTE_MASK) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            g_Battle.ui_mode = 5;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    }

    cursor = &g_UIPanelTasks[19].u.battle;
    /* FAKE: hides the constant base from cse; with the pin it keeps 2(a2) (pure-C best 72.73%). */
    FAKE_OPAQUE(cursor);
    BATTLE_STEP_GENE_PAGE_CURSOR(cursor->cursor, cursor->row_base, cursor_index, cursor_page, cursor_sum, input,
                                 CURSOR_PAGE_MAX, LOH(D_801485EC) + D_801485EE);
}

/* Four-byte battle slot entries: the gate byte at +0x03 skips the entry, the three
 * slot bytes at +0x00..+0x02 index the g_GeneAPCosts value table. */

/* func_800A5D00 */
MATCH static bool Battle_CanPayRightGeneRow(void) {
    s32 entry_index;
    u32 sum;
    u8  slot_01;
    u8  slot_02;

    /* battle_15.h types the pair as volatile u16; the signed non-volatile view is
     * required (a volatile 16-bit load is not emitted as lh). */
    entry_index = LOH(g_UIPanelTasks[19].u.battle.cursor) + LOH(g_UIPanelTasks[19].u.battle.row_base);
    if (D_80145518[entry_index].gate_03 == GAME_NONE) {
        return 0;
    }
    sum     = g_GeneAPCosts[D_80145518[entry_index].slot_00];
    slot_01 = D_80145518[entry_index].slot_01;
    if (slot_01 != GAME_NONE) {
        sum += g_GeneAPCosts[slot_01];
    }
    slot_02 = D_80145518[entry_index].slot_02;
    if (slot_02 != GAME_NONE) {
        sum += g_GeneAPCosts[slot_02];
    }
    return g_Game.members[g_BattleMessageSlot->slot].chr.ap >= (sum & BYTE_MASK);
}

/* func_800A5DE0 */
MATCH static void Battle_GeneRightListOpenConfirm(void) {
    u8* counter;
    u8  count;

    UI_PanelOpenTask(0x15, 5);
    g_UIPanelTasks[21].pos.vx             = -190;
    g_UIPanelTasks[21].pos.vy             = 0x3F;
    g_UIPanelTasks[21].mode               = 0;
    g_UIPanelTasks[21].state              = 0;
    g_UIPanelTasks[21].v.selection.cursor = 1;
    counter                               = &g_Battle.ui_mode;
    count                                 = *counter;
    g_UIPanelTasks[19].state              = 2;
    *counter                              = (count + 1);
}

/* func_800A5E54 */
MATCH static void Battle_GeneRightListReturn(void) {
    u8* state;

    if (!(g_UIPanelTasks[19].active & 0x1)) {
        state            = &g_Battle.selection;
        g_Battle.ui_step = 2;
        g_Battle.ui_mode = 0;
        *state &= 0x7F;
    }
}

/* func_800A5E98 */
MATCH static void Battle_GeneRightListApply(void) {
    s32 i;
    s32 entry_index;
    u8  value;
    u8* entry;
    u8* counter;

    g_Battle.gene_count = 0;
    i                   = 0;
    do {
        entry_index = LOH(g_UIPanelTasks[19].u.battle.cursor) + g_UIPanelTasks[19].u.battle.row_base;
        entry       = (u8*)&D_80145518[entry_index];
        value       = entry[i & BYTE_MASK];
        if (value != GAME_NONE) {
            g_Battle.genes[i & BYTE_MASK] = value;
            g_Battle.gene_count           = g_Battle.gene_count + 1;
        }
        i = i + 1;
    } while ((i & BYTE_MASK) < 3U);

    Battle_SetGeneCount();
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
    g_UIPanelTasks[19].state = 2;
    g_BattleMessageSlot->u.turn.action_flags.value |= BATTLER_ACTION_ABILITY_ALT_POSE;
    counter  = &g_Battle.ui_mode;
    *counter = *counter + 1;
}

/* func_800A5F80 */
MATCH static void Battle_GeneRightListQuit(void) {
    if (!(g_UIPanelTasks[18].active & 0x1)) {
        Battle_OpenChoicePanel();
        g_UIPanelTasks[17].active        = 0;
        g_UIPanelTasks[19].active        = 0;
        g_BattleChoicePanel.items.active = 0;
        g_UIPanelTasks[19].active        = 0;
        EMI_ArchiveLoad(EMI_SLOT_BATL_RE2);
        g_Battle.ui_step = 4;
        g_Battle.ui_mode = 3;
    }
}

/* func_800A5FF0 */
MATCH static void Battle_UpdateGeneStep6(void) {
    g_BattleGeneStep6ModeHandlers[g_Battle.ui_mode]();
}

/* func_800A602C */
MATCH static void Battle_GeneEditOpen(void) {
    u8* counter;
    u8  count;

    g_BattlePanelMode = 3;
    UI_PanelOpenTask(0x13, 5);
    g_UIPanelTasks[19].mode              = 4;
    g_UIPanelTasks[19].state             = 0;
    g_UIPanelTasks[19].pos.vx            = 0x15B;
    counter                              = &g_Battle.ui_mode;
    count                                = *counter;
    g_UIPanelTasks[19].pos.vy            = 0x3F;
    g_UIPanelTasks[19].u.battle.cursor   = 0;
    g_UIPanelTasks[19].u.battle.row_base = 0;
    *counter                             = (count + 1);
}

/* @increments the global counter at g_Battle.ui_mode if g_UIPanelTasks[19].pos.vx equals 0xA3.
 */
/* func_800A60A8 */
MATCH static void Battle_GeneEditWaitSlide(void) {
    s16*         state;
    volatile u8* counter;

    state = (s16*)&g_UIPanelTasks[19].pos.vx;
    if (*state == 0xA3) {
        counter  = &g_Battle.ui_mode;
        *counter = *counter + 1;
    }
}

/* func_800A60DC */
MATCH static void Battle_GeneEditPickRow(void) {
    /* FAKE: retail keeps the cursor pair base in a2 for all nine accesses; 76.28% in pure C (cse folds the +2 word
     * into D_801485EC+2). */
    FAKE_REG(u16*, cursor_words, "a2");
    u16* pad_state;
    s32  input;
    u16  pad;
    s16  cursor_col;
    s16  cursor_row;
    u16  cursor_total;
    u8   state;
    u8*  resource;
    resource                                                       = UI_MessageGetText(0x61);
    pad_state                                                      = &g_PadStates[0].pressed;
    g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].text = resource;
    input = INPUT_REPEATED(*pad_state, (PADLup | PADLdown | PADL1 | PADR1));
    pad   = *pad_state;

    if (pad & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_Battle.ui_mode = 5;
        return;
    }
    if (pad & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        if (D_80145518[LOH(D_801485EC) + D_801485EE].gate_03 == GAME_NONE) {
            state = 4;
        } else {
            D_801463B4 = 0;
            state      = 3;
        }
        g_Battle.ui_mode = state;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
    }

    cursor_words = (u16*)&g_UIPanelTasks[19].u.battle;
    /* FAKE: hides the constant base from cse so the row word stays 2(a2), pure-C best 76.28%. */
    FAKE_OPAQUE(cursor_words);
    BATTLE_STEP_GENE_PAGE_CURSOR(cursor_words[0], cursor_words[1], cursor_col, cursor_row, cursor_total, input,
                                 CURSOR_PAGE_MAX, LOH(D_801485EC) + D_801485EE);
}

/* func_800A632C */
MATCH static void Battle_GeneEditConfirmPrompt(void) {
    s32           decoded;
    u16           pad;
    u8*           value;
    volatile u16* pad_state;
    u8*           page_counter;
    u16*          effect_flag;

    value                                                          = UI_MessageGetText(0x62);
    g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].text = value;
    pad_state                                                      = &g_PadStates[0].pressed;
    decoded                                                        = INPUT_REPEATED(*pad_state, (PADLright | PADLleft));
    pad                                                            = *pad_state;
    if ((pad & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        page_counter = &g_Battle.ui_mode;
        *page_counter -= 1;
        return;
    }
    if ((pad & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0) {
        if (D_801463B4 == 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            g_BattleUIState += 1;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            g_BattleUIState -= 1;
        }
        return;
    }
    if (decoded & (PADLright | PADLleft)) {
        effect_flag = &D_801463B4;
        *effect_flag ^= 1;
    }
    /* Truncating x moves the jump target at +0x80 by four bytes. */
    FAKE_NO_PROTO(UI_CursorDraw)((D_801463B4 * 34) + 213, 24, 0);
}

/* Four-byte battle slot rows: the gate byte at +0x03 skips the row, the three
 * slot bytes at +0x00..+0x02 index the g_GeneAPCosts value table. */

/* func_800A6488 */
MATCH static void Battle_GeneEditCopyRow(void) {
    u8* counter = &g_Battle.ui_mode;

    D_80145518[LOH(D_801485EC) + D_801485EE].slot_00 = g_BattleTargetRows[g_BattleTargetCursorCol + D_801485CA].slot_00;
    D_80145518[LOH(D_801485EC) + D_801485EE].slot_01 = g_BattleTargetRows[g_BattleTargetCursorCol + D_801485CA].slot_01;
    D_80145518[LOH(D_801485EC) + D_801485EE].slot_02 = g_BattleTargetRows[g_BattleTargetCursorCol + D_801485CA].slot_02;
    D_80145518[LOH(D_801485EC) + D_801485EE].gate_03 = g_BattleTargetRows[g_BattleTargetCursorCol + D_801485CA].gate_03;
    *counter                                         = *counter + 1;
}

/* func_800A65BC */
MATCH static void Battle_GeneEditLeftListPick(void) {
    /* FAKE: retail keeps the cursor pair base in a2 for every access; cse folds the +2 word into
     * g_BattleTargetCursorCol+2. */
    FAKE_REG(u16*, cursor_words, "a2");
    s16  cursor_col;
    s16  cursor_row;
    u16  cursor_total;
    s32  input;
    u16  pad;
    u16* pad_state;
    u8*  state;

    g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].text = UI_MessageGetText(0x60);
    pad_state                                                      = &g_PadStates[0].pressed;
    input = INPUT_REPEATED(*pad_state, (PADLup | PADLdown | PADL1 | PADR1));
    pad   = *pad_state;
    if (pad & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        state = &g_Battle.ui_mode;
        *state += 1;
        return;
    }
    if (pad & (g_InputMasks[BATTLE_INPUT_CONFIRM] | PADRup)) {
        if (g_BattleTargetRows[g_BattleTargetCursorCol + D_801485CA].gate_03 == GAME_NONE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            g_Battle.ui_mode = 2;
            return;
        }
    }
    if (g_PadStates[0].pressed & PADRup) {
        if (g_BattleTargetRows[g_BattleTargetCursorCol + D_801485CA].gate_03 != GAME_NONE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            g_Battle.ui_mode = 2;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    }
    cursor_words = (u16*)&g_UIPanelTasks[18].u.battle;
    /* FAKE: hides the constant base from cse so the row word stays 2(a2). */
    FAKE_OPAQUE(cursor_words);
    BATTLE_STEP_GENE_PAGE_CURSOR(cursor_words[0], cursor_words[1], cursor_col, cursor_row, cursor_total, input, 3,
                                 LOH(g_BattleTargetCursorCol) + D_801485CA);
}

/* Sets g_BattlePanelMode to 4, g_UIPanelTasks[19].state to 2, g_Battle.ui_step to 3 and g_Battle.ui_mode to 2. */
/* func_800A6870 */
MATCH static void Battle_GeneEditClose(void) {
    g_BattlePanelMode        = 4;
    g_UIPanelTasks[19].state = 2;
    g_Battle.ui_step         = 3;
    g_Battle.ui_mode         = 2;
}

/* func_800A68A4 */
MATCH void Battle_EnterDragonForm(void) {
    volatile u8* battler;
    u8           i;
    u8           slot;
    u8           index;
    u32          flags;

    i = 0;
    {
        /* The loop's pointer must die before the first call, or the address is
         * held in s1 from entry. */
        volatile u8* loop_battler = &g_Battle.active_battler;
        for (; i < 8; i++) {
            g_Game.members[*loop_battler].status.stat_multipliers[i] = 0;
        }
    }
    battler = &g_Battle.active_battler;
    g_Game.members[*battler].u.turn.damage_flags.volatile_value &= ~(BATTLER_DAMAGE_REPRISAL | BATTLER_DAMAGE_IMMUNE);
    g_Game.members[*battler].u.turn.action_flags.volatile_value &=
        ~(BATTLER_ACTION_ALWAYS_HITS | BATTLER_ACTION_DAMAGE_HALVED | BATTLER_ACTION_HOLY_RESIST_ZERO |
          BATTLER_ACTION_SELECTION_BONUS | BATTLER_ACTION_FIRE_RESIST_ZERO | BATTLER_ACTION_CHARGING |
          BATTLER_ACTION_SELECTED);
    Battle_RescaleStats(*battler);
    index                                                    = *battler;
    flags                                                    = g_Game.members[index].u.turn.action_flags.volatile_value;
    g_BattleDragonId                                         = 0;
    g_BattleSelectedDragonPalette                            = 0;
    g_Game.members[index].u.turn.action_flags.volatile_value = flags | BATTLER_ACTION_DRAGON_FORM;
    slot                                                     = Battle_PickGeneFormRow();
    if (slot != GAME_NONE) {
        Battle_ApplyFormStats(slot);
        g_BattleDragonId = slot + 4;
        if ((u8)(slot + 4) == DRAGON_FORM_BERSERK_KAISER) {
            g_Game.members[*battler].u.turn.action_flags.value |= BATTLER_ACTION_DRAGON_FORM_BERSERK;
        }
        if (g_BattleDragonId == DRAGON_FORM_FAILURE_KAISER) {
            g_Game.members[*battler].u.turn.action_flags.value |= BATTLER_ACTION_DRAGON_FORM_CONTROLLED;
        }
        if (g_BattleDragonId == DRAGON_FORM_TRUE_KAISER) {
            g_Game.members[*battler].u.turn.action_flags.value |= BATTLER_ACTION_DRAGON_FORM_CONTROLLED;
        }
    } else {
        Battle_RebuildFormAffinities(0xFF);
    }
    i = 5;
    for (; i != 0; i--) {
        g_BattleTargetRows[i].slot_00 = g_BattleTargetRows[i - 1].slot_00;
        g_BattleTargetRows[i].slot_01 = g_BattleTargetRows[i - 1].slot_01;
        g_BattleTargetRows[i].slot_02 = g_BattleTargetRows[i - 1].slot_02;
        g_BattleTargetRows[i].gate_03 = g_BattleTargetRows[i - 1].gate_03;
    }
    for (i = 0; i < g_Battle.gene_count; i++) {
        (&g_BattleTargetRows[0].slot_00)[i] = g_Battle.genes[i];
    }
    for (; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        (&g_BattleTargetRows[0].slot_00)[i] = 0xFF;
    }
    g_BattleTargetRows[0].gate_03 = (g_BattleSelectedDragonPalette << 5) + (g_BattleDragonId & 0x1F);
    g_Battle.dragon_form          = g_BattleDragonId;
    g_Battle.dragon_palette       = g_BattleSelectedDragonPalette;
    Battle_RescaleStats(g_Battle.active_battler);
}

/* picks the dragon form row whose three gene slots are all free:
 * Battle_CheckGeneSlotFree reports a slot as free while its gene is the 0xFF wildcard or
 * already one of the party's, and the first row that passes every slot copies
 * g_DragonFormPalettes's companion gene into BATTLE_DRAGON_COMPANION and returns the row.
 * Row 6 asks Battle_PickFusionFormation for the battle formation first and returns its
 * pick when it has one; 0xFF means no row qualified.
 */
/* func_800A6C2C */
MATCH static u8 Battle_PickGeneFormRow(void) {
    u8 row;
    u8 slot;
    u8 pick;

    for (row = 0; row < DRAGON_FORM_RECIPE_COUNT; row++) {
        if (row == 6) {
            pick = Battle_PickFusionFormation() & BYTE_MASK;
            if (pick != 0) {
                return pick;
            }
            row++;
        }
        for (slot = 0; slot < DRAGON_GENE_SLOTS; slot++) {
            if ((Battle_CheckGeneSlotFree(row, slot) & BYTE_MASK) == 0) {
                break;
            }
        }
        if (slot == DRAGON_GENE_SLOTS) {
            g_BattleSelectedDragonPalette = g_DragonFormPalettes[row];
            return row;
        }
    }
    return DRAGON_GENE_WILDCARD;
}

/* func_800A6CF8 */
MATCH static bool Battle_CheckGeneSlotFree(u8 selection_id, u8 column_index) {
    u8 value;
    u8 count;
    u8 index;

    value = g_DragonFormRecipes[selection_id][column_index];
    if (value == DRAGON_GENE_WILDCARD) {
        return 1;
    }
    count = g_Battle.gene_count;
    index = 0;
    if (count != 0) {
        do {
            if (g_Battle.genes[index] == value) {
                return 1;
            }
            index++;
        } while (index < count);
    }
    return 0;
}

/* func_800A6D84 */
MATCH static u8 Battle_PickFusionFormation(void) {
    u8 index;

    for (index = 0; index < g_Battle.gene_count; index++) {
        if ((g_Battle.genes[index] == GENE_FUSION) && (g_Battle.living_party_count == 3)) {
            return Battle_PickFormation();
        }
    }
    return 0;
}

static s8   Battle_GetAffinityBonus(s8 index);
static void Battle_ApplyDragonResistances(s8 affinity_0, s8 affinity_1, s8 affinity_2, s8 affinity_3, s8 affinity_4);
static void Battle_BuildGeneActionList(void);

/* Rebuilds the dragon-form affinities from the queued genes and rescales the active member's stats. */
/* func_800A6E14 */
MATCH static void Battle_RebuildFormAffinities(u8 value) {
    Character* chr;
    Character* character;
    s16        percent;
    s16        stat;
    u8         i;
    u8         j;

    for (i = 0; i < g_Battle.party_count; i++) {
        s_BattleBattlerTemplates[i] = g_Game.members[i];
    }

    chr       = &g_Game.members[g_Battle.active_battler].chr;
    character = &g_SaveData.characters[g_Game.members[g_Battle.active_battler].character_index];

    for (i = 0; i < 14; i++) {
        g_BattleGeneAffinity[i] = 0;
    }
    for (i = 0; i < g_Battle.gene_count; i++) {
        if (g_Battle.genes[i] == 10 || g_Battle.genes[i] == 11 || g_Battle.genes[i] == 12) {
            continue;
        }
        for (j = 0; j < 14; j++) {
            g_BattleGeneAffinity[j] += g_GeneAffinityRows[g_Battle.genes[i]][j];
        }
    }
    for (i = 0; i < g_Battle.gene_count; i++) {
        if (g_Battle.genes[i] == 11) {
            for (j = 0; j < 10; j++) {
                g_BattleGeneAffinity[j] *= -1;
            }
        }
    }
    for (i = 0; i < g_Battle.gene_count; i++) {
        if (g_Battle.genes[i] == 10) {
            for (j = 0; j < 14; j++) {
                g_BattleGeneAffinity[j] *= 2;
            }
        }
    }
    for (i = 0; i < g_Battle.gene_count; i++) {
        if (g_Battle.genes[i] == 12) {
            for (j = 0; j < 14; j++) {
                if (g_BattleGeneAffinity[j] == 0) {
                    if (RANDOM_MOD(10) == 0) {
                        if RANDOM_MASK (1) {
                            g_BattleGeneAffinity[j]++;
                        } else {
                            g_BattleGeneAffinity[j]--;
                        }
                    }
                } else if RANDOM_MASK (1) {
                    if RANDOM_MASK (1) {
                        g_BattleGeneAffinity[j]++;
                    } else {
                        g_BattleGeneAffinity[j]--;
                    }
                }
            }
        }
    }

    g_BattleDragonId = 0;
    if (g_BattleGeneAffinity[GENE_AFFINITY_BEHEMOTH] > 0) {
        g_BattleDragonId = 3;
    } else if (g_BattleGeneAffinity[GENE_AFFINITY_WARRIOR] > 0) {
        g_BattleDragonId = 2;
    } else if (g_BattleGeneAffinity[GENE_AFFINITY_DRAGON] >= 2) {
        g_BattleDragonId = 1;
    }

    percent =
        g_DragonBaseMultipliers[g_BattleDragonId][0] + Battle_GetAffinityBonus(g_BattleGeneAffinity[GENE_AFFINITY_HP]);
    if (percent > 0) {
        g_BattleStatDisplayTemplate.max_hp = Battle_ScaleByPercent(character->base.max_hp, percent * 10);
    } else {
        g_BattleStatDisplayTemplate.max_hp = 1;
    }
    stat = g_BattleStatDisplayTemplate.max_hp - ((g_BattleStatDisplayTemplate.max_hp * character->fatigue + 5) / 10);
    chr->base.max_hp  = stat;
    chr->stats.max_hp = stat;
    chr->hp           = stat;

    g_BattleStatDisplayTemplate.power = chr->base.power;
    percent                           = g_DragonBaseMultipliers[g_BattleDragonId][1] +
                                        Battle_GetAffinityBonus(g_BattleGeneAffinity[GENE_AFFINITY_POWER]);
    if (percent > 0) {
        stat = Battle_ScaleStat(chr->base.power, percent * 10);
    } else {
        stat = 0;
    }
    g_BattleStatDisplayTemplate.power = stat - g_BattleStatDisplayTemplate.power;
    chr->base.power                   = stat;
    chr->stats.power                  = stat;

    g_BattleStatDisplayTemplate.defense = chr->base.defense;
    percent                             = g_DragonBaseMultipliers[g_BattleDragonId][2] +
                                          Battle_GetAffinityBonus(g_BattleGeneAffinity[GENE_AFFINITY_DEFENSE]);
    if (percent > 0) {
        stat = Battle_ScaleStat(chr->base.defense, percent * 10);
    } else {
        stat = 0;
    }
    g_BattleStatDisplayTemplate.defense = stat - g_BattleStatDisplayTemplate.defense;
    chr->base.defense                   = stat;
    chr->stats.defense                  = stat;

    g_BattleStatDisplayTemplate.agility = chr->base.agility;
    percent                             = g_DragonBaseMultipliers[g_BattleDragonId][3] +
                                          Battle_GetAffinityBonus(g_BattleGeneAffinity[GENE_AFFINITY_SPEED]);
    if (percent > 0) {
        stat = Battle_ScaleStat(chr->base.agility, percent * 10);
    } else {
        stat = 0;
    }
    g_BattleStatDisplayTemplate.agility = stat - g_BattleStatDisplayTemplate.agility;
    chr->base.agility                   = stat;
    chr->stats.agility                  = stat;

    g_BattleStatDisplayTemplate.intelligence = chr->base.intelligence;
    percent = g_DragonBaseMultipliers[g_BattleDragonId][4] +
              Battle_GetAffinityBonus(g_BattleGeneAffinity[GENE_AFFINITY_INTELLIGENCE]);
    if (percent > 0) {
        stat = Battle_ScaleStat(chr->base.intelligence, percent * 10);
    } else {
        stat = 0;
    }
    g_BattleStatDisplayTemplate.intelligence = stat - g_BattleStatDisplayTemplate.intelligence;
    chr->base.intelligence                   = stat;
    chr->stats.intelligence                  = stat;

    j                             = 0;
    g_BattleSelectedDragonPalette = 0;
    for (i = 0; i < GENE_AFFINITY_ELEMENT_COUNT; i++) {
        if (g_BattleGeneAffinity[i] > 0) {
            g_BattleSelectedDragonPalette = i + 1;
            j++;
        }
    }
    if (j >= 2) {
        g_BattleSelectedDragonPalette = 6;
    }
    Battle_ApplyDragonResistances(g_BattleGeneAffinity[GENE_AFFINITY_FLAME], g_BattleGeneAffinity[GENE_AFFINITY_FROST],
                                  g_BattleGeneAffinity[GENE_AFFINITY_THUNDER],
                                  g_BattleGeneAffinity[GENE_AFFINITY_SHADOW],
                                  g_BattleGeneAffinity[GENE_AFFINITY_RADIANCE]);
    Battle_BuildGeneActionList();
}

/* func_800A7648 */
MATCH static s8 Battle_GetAffinityBonus(s8 index) {
    index += GENE_AFFINITY_BONUS_OFFSET;
    CLAMP_MIN(index, 0);
    if (index >= GENE_AFFINITY_LEVEL_COUNT) {
        index = GENE_AFFINITY_LEVEL_COUNT - 1;
    }
    return g_GeneAffinityStatBonuses[index];
}

/* Gene-step bonus tables (five-byte rows): the sibling of the affinity-level
 * table in battle/genes.h, indexed by `clamp(step + 2, 0, 4)`. */

/* func_800A7694 */
MATCH static void Battle_ApplyDragonResistances(s8 affinity_0, s8 affinity_1, s8 affinity_2, s8 affinity_3,
                                                s8 affinity_4) {
    u8* rec;

    rec = (u8*)&g_Game.members[0].chr + g_Battle.active_battler * sizeof(PartyMember);

    {
        s8 index = affinity_0 + 2;
        u8 value;

        /* FAKE: plain `if`, not CLAMP_MIN: the macro's do/while(0) loop note bars
         * the scheduler hoist this slot's clamp needs. */
        if (index < 0) {
            index = 0;
        }
        if (index >= 5) {
            index = 4;
        }
        value                                      = s_BattleAffinityLevelBonus[0][index];
        rec[0x4B]                                  = value;
        rec[0x2B]                                  = value;
        g_BattleStatDisplayTemplate.resistances[0] = value;
    }

    {
        s8 index = affinity_1 + 2;
        u8 value;

        if (index < 0) {
            index = 0;
        }
        if (index >= 5) {
            index = 4;
        }
        value                                      = s_BattleAffinityLevelBonus[0][index];
        rec[0x4C]                                  = value;
        rec[0x2C]                                  = value;
        g_BattleStatDisplayTemplate.resistances[1] = value;
    }

    {
        s8 index = affinity_2 + 2;
        u8 value;

        if (index < 0) {
            index = 0;
        }
        if (index >= 5) {
            index = 4;
        }
        value                                      = s_BattleAffinityLevelBonus[0][index];
        rec[0x4D]                                  = value;
        rec[0x2D]                                  = value;
        g_BattleStatDisplayTemplate.resistances[2] = value;
    }

    {
        u8 value = 2;

        rec[0x4E]                                  = value;
        rec[0x2E]                                  = value;
        g_BattleStatDisplayTemplate.resistances[3] = value;
        rec[0x4F]                                  = value;
        rec[0x2F]                                  = value;
        g_BattleStatDisplayTemplate.resistances[4] = value;
    }

    {
        s8 index = affinity_4 + 2;
        u8 value;

        if (index < 0) {
            index = 0;
        }
        if (index >= 5) {
            index = 4;
        }
        value                                      = s_BattleAffinityLevelBonus[2][index];
        rec[0x50]                                  = value;
        rec[0x30]                                  = value;
        g_BattleStatDisplayTemplate.resistances[5] = value;
    }

    {
        u8 value = 2;

        rec[0x51]                                  = value;
        rec[0x31]                                  = value;
        g_BattleStatDisplayTemplate.resistances[6] = value;
    }

    {
        s8 index = affinity_3 + 2;
        u8 value;
        u8 next;

        if (index < 0) {
            index = 0;
        }
        if (index >= 5) {
            index = 4;
        }
        value                                      = s_BattleAffinityLevelBonus[1][index];
        rec[0x52]                                  = value;
        rec[0x32]                                  = value;
        g_BattleStatDisplayTemplate.resistances[7] = value;

        next                                       = s_BattleAffinityLevelBonus[1][index];
        rec[0x53]                                  = next;
        rec[0x33]                                  = next;
        g_BattleStatDisplayTemplate.resistances[8] = next;
    }
}

/* Builds the active battler's queued action list: copies up to three gene bytes, appends the combo ids
 * enabled by the gene flags, then terminates with 0xD9 and clears the rest. */
/* func_800A78B8 */
MATCH static void Battle_BuildGeneActionList(void) {
    Character* dest;
    u8         count;
    u8         i;
    u8         value;

    dest  = &g_Game.members[g_Battle.active_battler].chr;
    count = 0;
    for (i = 0; i < DRAGON_GENE_SLOTS; i++) {
        value = g_DragonBaseAbilities[g_BattleDragonId][i];
        if (value == 0) {
            break;
        }
        dest->abilities.attack[count] = value;
        count++;
    }
    if (g_BattleGeneAffinity[GENE_AFFINITY_FLAME] > 0) {
        count = Battle_AppendComboIds(0, count);
        if (g_BattleGeneAffinity[GENE_AFFINITY_INTELLIGENCE] > 0) {
            count = Battle_AppendComboIds(5, count);
        }
        if (g_BattleGeneAffinity[GENE_AFFINITY_SHADOW] > 0) {
            count = Battle_AppendComboIds(0xE, count);
        }
    }
    if (g_BattleGeneAffinity[GENE_AFFINITY_FROST] > 0) {
        count = Battle_AppendComboIds(1, count);
        if (g_BattleGeneAffinity[GENE_AFFINITY_INTELLIGENCE] > 0) {
            count = Battle_AppendComboIds(6, count);
        }
    }
    if (g_BattleGeneAffinity[GENE_AFFINITY_THUNDER] > 0) {
        count = Battle_AppendComboIds(2, count);
        if (g_BattleGeneAffinity[GENE_AFFINITY_INTELLIGENCE] > 0) {
            count = Battle_AppendComboIds(7, count);
        }
    }
    if (g_BattleGeneAffinity[GENE_AFFINITY_SHADOW] > 0) {
        count = Battle_AppendComboIds(3, count);
        if (g_BattleGeneAffinity[GENE_AFFINITY_INTELLIGENCE] > 0) {
            count = Battle_AppendComboIds(8, count);
        }
    }
    if (g_BattleGeneAffinity[GENE_AFFINITY_RADIANCE] > 0) {
        count = Battle_AppendComboIds(4, count);
        if (g_BattleGeneAffinity[GENE_AFFINITY_INTELLIGENCE] > 0) {
            count = Battle_AppendComboIds(9, count);
        }
    }
    if (g_BattleGeneAffinity[GENE_AFFINITY_COUNTER] > 0) {
        count = Battle_AppendComboIds(0xC, count);
    }
    if (g_BattleGeneAffinity[GENE_AFFINITY_WARRIOR] > 0) {
        count = Battle_AppendComboIds(0xB, count);
    }
    if (g_BattleGeneAffinity[GENE_AFFINITY_INTELLIGENCE] > 0) {
        count = Battle_AppendComboIds(0xD, count);
    }
    dest->abilities.attack[count] = ABILITY_RESTORE_FORM;
    for (count++; count < CHARACTER_ABILITY_COUNT; count++) {
        dest->abilities.attack[count] = 0;
    }
}

/* func_800A7B40 */
MATCH static s32 Battle_AppendComboIds(u8 combination, u8 count) {
    Character* character;
    u8         limit;
    u8         i;

    character = &g_Game.members[g_Battle.active_battler].chr;
    limit     = count;
    for (i = 0; i < DRAGON_GENE_SLOTS; i++) {
        u8 j;

        if (g_DragonComboAbilities[combination][i] == 0) {
            return limit;
        }
        for (j = 0; j < limit; j++) {
            if (character->abilities.attack[j] == g_DragonComboAbilities[combination][i]) {
                /* id already listed */
                goto next;
            }
        }
        if (limit == CHARACTER_ABILITY_COUNT - 1) {
            return limit;
        }
        character->abilities.attack[limit] = g_DragonComboAbilities[combination][i];
        limit++;
    next:;
    }
    return limit;
}

/* Rebuilds the stat display template from a dragon-form row and applies it to the active member's live record. */
/* func_800A7C14 */
MATCH static void Battle_ApplyFormStats(u8 slot) {
    Character* battler;
    Character* character;
    u8         ability;
    u8         ability_id;
    u8         index;
    s16        max_hp;

    for (index = 0; index < g_Battle.party_count; index++) {
        s_BattleBattlerTemplates[index] = g_Game.members[index];
    }

    battler   = &g_Game.members[g_Battle.active_battler].chr;
    character = &g_SaveData.characters[g_Game.members[g_Battle.active_battler].character_index];

    g_BattleStatDisplayTemplate.max_hp =
        Battle_ScaleByPercent(character->base.max_hp, g_DragonFormStats[slot].multipliers[0] * 10);
    max_hp = g_BattleStatDisplayTemplate.max_hp - ((g_BattleStatDisplayTemplate.max_hp * character->fatigue + 5) / 10);
    battler->base.max_hp  = max_hp;
    battler->stats.max_hp = max_hp;
    battler->hp           = max_hp;

    g_BattleStatDisplayTemplate.power = battler->base.power;
    battler->stats.power              = battler->base.power =
        Battle_ScaleStat(battler->base.power, g_DragonFormStats[slot].multipliers[1] * 10);
    g_BattleStatDisplayTemplate.power = battler->stats.power - g_BattleStatDisplayTemplate.power;

    g_BattleStatDisplayTemplate.defense = battler->base.defense;
    battler->stats.defense              = battler->base.defense =
        Battle_ScaleStat(battler->base.defense, g_DragonFormStats[slot].multipliers[2] * 10);
    g_BattleStatDisplayTemplate.defense = battler->stats.defense - g_BattleStatDisplayTemplate.defense;

    g_BattleStatDisplayTemplate.agility = battler->base.agility;
    battler->stats.agility              = battler->base.agility =
        Battle_ScaleStat(battler->base.agility, g_DragonFormStats[slot].multipliers[3] * 10);
    g_BattleStatDisplayTemplate.agility = battler->stats.agility - g_BattleStatDisplayTemplate.agility;

    g_BattleStatDisplayTemplate.intelligence = battler->base.intelligence;
    battler->stats.intelligence              = battler->base.intelligence =
        Battle_ScaleStat(battler->base.intelligence, g_DragonFormStats[slot].multipliers[4] * 10);
    g_BattleStatDisplayTemplate.intelligence = battler->stats.intelligence - g_BattleStatDisplayTemplate.intelligence;

    g_BattleStatDisplayTemplate.resistances[0] = battler->stats.resistances[0] = battler->base.resistances[0] =
        g_DragonFormStats[slot].resistances[0];
    g_BattleStatDisplayTemplate.resistances[1] = battler->stats.resistances[1] = battler->base.resistances[1] =
        g_DragonFormStats[slot].resistances[1];
    g_BattleStatDisplayTemplate.resistances[2] = battler->stats.resistances[2] = battler->base.resistances[2] =
        g_DragonFormStats[slot].resistances[2];
    g_BattleStatDisplayTemplate.resistances[3] = battler->stats.resistances[3] = battler->base.resistances[3] =
        g_DragonFormStats[slot].resistances[3];
    g_BattleStatDisplayTemplate.resistances[4] = battler->stats.resistances[4] = battler->base.resistances[4] =
        g_DragonFormStats[slot].resistances[4];
    g_BattleStatDisplayTemplate.resistances[5] = battler->stats.resistances[5] = battler->base.resistances[5] =
        g_DragonFormStats[slot].resistances[5];
    g_BattleStatDisplayTemplate.resistances[6] = battler->stats.resistances[6] = battler->base.resistances[6] =
        g_DragonFormStats[slot].resistances[6];
    g_BattleStatDisplayTemplate.resistances[7] = battler->stats.resistances[7] = battler->base.resistances[7] =
        g_DragonFormStats[slot].resistances[7];
    g_BattleStatDisplayTemplate.resistances[8] = battler->stats.resistances[8] = battler->base.resistances[8] =
        g_DragonFormStats[slot].resistances[8];

    for (index = 0, ability = 0; index < DRAGON_FORM_ABILITY_SLOTS; index++, ability++) {
        if (ability == CHARACTER_ABILITY_COUNT - 1) {
            break;
        }
        ability_id = g_BattleFormAbilityIds[slot][index];
        if (ability_id == 0) {
            break;
        }
        battler->abilities.attack[ability] = ability_id;
    }
    battler->abilities.attack[ability] = ABILITY_RESTORE_FORM;
    for (ability++; ability < CHARACTER_ABILITY_COUNT; ability++) {
        battler->abilities.attack[ability] = 0;
    }
}

/* picks the battle formation: collects the flag byte of each live,
 * non-active party slot, then accepts one of the six directional pairs,
 * retrying once with the pair swapped.
 */
/* func_800A805C */
MATCH static u8 Battle_PickFormation(void) {
    u8 slots[PARTY_SLOT_COUNT];
    u8 count; /* collected flag count; the swap below reuses its storage */
    u8 slot;
    u8 tries;

    count = 0;
    slot  = 0;
    do {
        if (LOBU(g_Battle.active_battler) != slot) {
            if (Battle_SlotIsBlocked(slot) == 0) {
                slots[count] = g_Game.members[slot].chr.character_id;
                count++;
            }
        }
        slot++;
    } while (slot < PARTY_SLOT_COUNT);

    tries = 0;
    for (;;) {
        switch (slots[0]) {
            case 1:
            case 8:
                if (slots[1] == 2 || slots[1] == 6) {
                    if (Battle_HasGene(7) != 0) {
                        g_BattleSelectedDragonPalette = 1;
                        return 0xC;
                    }
                    return 0xB;
                }
                break;
            case 2:
                if ((u8)(slots[1] - 4) < 2) {
                    return 0;
                }
                break;
            case 4:
                if (slots[1] == 5 || slots[1] == 8 || slots[1] == 1) {
                    if (Battle_HasGene(5) != 0) {
                        g_BattleSelectedDragonPalette = 1;
                        return 0x12;
                    }
                    return 0x11;
                }
                break;
            case 5:
                if (slots[1] == 8 || slots[1] == 1 || slots[1] == 6) {
                    if (Battle_HasGene(0xD) != 0) {
                        g_BattleSelectedDragonPalette = 1;
                        return 0x14;
                    }
                    return 0x13;
                }
                break;
            case 6:
                if (slots[1] == 2 || slots[1] == 4) {
                    if (Battle_HasGene(3) != 0) {
                        g_BattleSelectedDragonPalette = 1;
                        return 0xE;
                    }
                    return 0xD;
                }
                break;
        }
        /* Rotate the two collected flag bytes; the counter's storage carries
         * the saved first byte, as the original keeps it in that register. */
        count    = slots[0];
        slots[0] = slots[1];
        slots[1] = count;
        tries++;
        if (tries >= 2) {
            return 0xFF;
        }
    }
}

/* func_800A82A0 */
MATCH static u8 Battle_HasGene(u8 selection_id) {
    u8 count;
    u8 index;

    count = g_Battle.gene_count;
    index = 0;
    if (count != 0) {
        do {
            if (g_Battle.genes[index] == selection_id) {
                return true;
            }
            index++;
        } while (index < count);
    }
    return false;
}

/* func_800A82F8 */
MATCH static void Battle_SetGeneCount(void) {
    s32 index;

    index         = 0;
    D_801463B8[0] = 0;
    if (g_Battle.gene_count != 0) {
        do {
            D_801463B8[0] = (D_801463B8[0] + g_GeneAPCosts[g_Battle.genes[index & BYTE_MASK]]);
            index++;
        } while ((u32)(index & BYTE_MASK) < g_Battle.gene_count);
    }
}

/* D_800B499C */
u16* g_BattleDragonArchives[DRAGON_ARCHIVE_FORM_COUNT][DRAGON_ARCHIVE_FACING_COUNT] = {
    {g_BattleDragonArchiveRowsA[0], g_BattleDragonArchiveRowsA[1]},
    {g_BattleDragonArchiveRowsA[2], g_BattleDragonArchiveRowsA[2]},
    {g_BattleDragonArchiveRowsC[0], g_BattleDragonArchiveRowsC[0]},
    {g_BattleDragonArchiveSoloB,    g_BattleDragonArchiveSoloB   },
    {g_BattleDragonArchiveRowsC[2], g_BattleDragonArchiveRowsC[3]},
    {g_BattleDragonArchiveRowsA[2], g_BattleDragonArchiveRowsA[2]},
    {g_BattleDragonArchiveRowsA[0], g_BattleDragonArchiveRowsA[1]},
    {g_BattleDragonArchiveRowsC[2], g_BattleDragonArchiveRowsC[3]},
    {g_BattleDragonArchiveRowsC[2], g_BattleDragonArchiveRowsC[3]},
    {g_BattleDragonArchiveRowsA[0], g_BattleDragonArchiveRowsA[1]},
    {NULL,                          NULL                         },
    {g_BattleDragonArchiveSoloA,    g_BattleDragonArchiveSoloA   },
    {g_BattleDragonArchiveRowsC[0], g_BattleDragonArchiveRowsC[0]},
    {g_BattleDragonArchiveSoloB,    g_BattleDragonArchiveSoloB   },
    {g_BattleDragonArchiveRowsA[3], g_BattleDragonArchiveRowsA[3]},
    {g_BattleDragonArchiveRowsA[5], g_BattleDragonArchiveRowsA[5]},
    {g_BattleDragonArchiveRowsA[5], g_BattleDragonArchiveRowsA[5]},
    {g_BattleDragonArchiveRowB,     g_BattleDragonArchiveRowB    },
    {g_BattleDragonArchiveRowB,     g_BattleDragonArchiveRowB    },
    {NULL,                          NULL                         },
    {NULL,                          NULL                         },
    {g_BattleDragonArchiveRowsA[4], g_BattleDragonArchiveRowsA[4]},
    {g_BattleDragonArchiveRowsA[4], g_BattleDragonArchiveRowsA[4]},
    {g_BattleDragonArchiveRowsC[1], g_BattleDragonArchiveRowsC[1]},
    {g_BattleDragonArchiveRowsC[1], g_BattleDragonArchiveRowsC[1]},
    {g_BattleDragonArchiveRowsC[4], g_BattleDragonArchiveRowsC[5]},
};
/* D_800B4A6C */
u16 g_BattleDragonArchiveRowsA[DRAGON_ARCHIVE_GROUP_COUNT][DRAGON_ARCHIVE_SLOT_COUNT] = {
    {0x0232, 0x0232, 0x0232, 0x0232, 0x0232, 0x0232, 0x0232, 0x0233, 0x0233, 0x0233,
     0x0234, 0x0234, 0x0000, 0x0235, 0x0235, 0x0236, 0x0235, 0x0236, 0x0236, 0x0000},
    {0x0237, 0x0237, 0x0237, 0x0237, 0x0237, 0x0237, 0x0237, 0x0238, 0x0238, 0x0238,
     0x0239, 0x0239, 0x0000, 0x023A, 0x023A, 0x023B, 0x023A, 0x023B, 0x023B, 0x0000},
    {0x020D, 0x020D, 0x020D, 0x020D, 0x020D, 0x020D, 0x020D, 0x020E, 0x020E, 0x020E,
     0x020F, 0x020F, 0x0000, 0x0210, 0x0210, 0x0211, 0x0210, 0x0211, 0x0211, 0x0000},
    {0x0212, 0x0212, 0x0212, 0x0212, 0x0212, 0x0212, 0x0212, 0x0213, 0x0213, 0x0213,
     0x0214, 0x0214, 0x0000, 0x0215, 0x0215, 0x0216, 0x0215, 0x0216, 0x0216, 0x0000},
    {0x0217, 0x0217, 0x0217, 0x0217, 0x0217, 0x0217, 0x0217, 0x0218, 0x0218, 0x0218,
     0x0219, 0x0219, 0x0000, 0x021A, 0x021A, 0x021B, 0x021A, 0x021B, 0x021B, 0x0000},
    {0x021C, 0x021C, 0x021C, 0x021C, 0x021C, 0x021C, 0x021C, 0x021D, 0x021D, 0x021D,
     0x021E, 0x021E, 0x0000, 0x021F, 0x021F, 0x0220, 0x021F, 0x0220, 0x0220, 0x0000},
};
/* D_800B4B5C */
u16 g_BattleDragonArchiveSoloA[DRAGON_ARCHIVE_SOLO_COUNT] = {0x0221, 0x0000};
/* D_800B4B60 */
u16 g_BattleDragonArchiveRowB[DRAGON_ARCHIVE_SLOT_COUNT]  = {0x0222, 0x0222, 0x0222, 0x0222, 0x0222, 0x0222, 0x0222,
                                                             0x0223, 0x0223, 0x0223, 0x0224, 0x0224, 0x0000, 0x0225,
                                                             0x0225, 0x0226, 0x0225, 0x0226, 0x0226, 0x0000};
/* D_800B4B88 */
u16 g_BattleDragonArchiveSoloB[DRAGON_ARCHIVE_SOLO_COUNT] = {0x0227, 0x0000};
/* D_800B4B8C */
u16 g_BattleDragonArchiveRowsC[DRAGON_ARCHIVE_GROUP_COUNT][DRAGON_ARCHIVE_SLOT_COUNT] = {
    {0x0228, 0x0228, 0x0228, 0x0228, 0x0228, 0x0228, 0x0228, 0x0229, 0x0229, 0x0229,
     0x022A, 0x022A, 0x0000, 0x022B, 0x022B, 0x022C, 0x022B, 0x022C, 0x022C, 0x0000},
    {0x022D, 0x022D, 0x022D, 0x022D, 0x022D, 0x022D, 0x022D, 0x022E, 0x022E, 0x022E,
     0x022F, 0x022F, 0x0000, 0x0230, 0x0230, 0x0231, 0x0230, 0x0231, 0x0231, 0x0000},
    {0x0248, 0x0248, 0x0248, 0x0248, 0x0248, 0x0249, 0x0248, 0x0248, 0x0248, 0x0248,
     0x0249, 0x0249, 0x0000, 0x024A, 0x024A, 0x024B, 0x024A, 0x024B, 0x024B, 0x0000},
    {0x0250, 0x0250, 0x0250, 0x0250, 0x0250, 0x0251, 0x0250, 0x0250, 0x0250, 0x0250,
     0x0251, 0x0251, 0x0000, 0x0252, 0x0252, 0x0253, 0x0252, 0x0253, 0x0253, 0x0000},
    {0x0209, 0x0209, 0x0209, 0x0209, 0x0209, 0x020A, 0x0209, 0x0244, 0x0244, 0x0244,
     0x0245, 0x0245, 0x0000, 0x0246, 0x0246, 0x0247, 0x0246, 0x0247, 0x0247, 0x0000},
    {0x020B, 0x020B, 0x020B, 0x020B, 0x020B, 0x020C, 0x020B, 0x024C, 0x024C, 0x024C,
     0x024D, 0x024D, 0x0000, 0x024E, 0x024E, 0x024F, 0x024E, 0x024F, 0x024F, 0x0000},
};
/* D_800B4C7C */
u8 g_GeneAPCosts[GENE_ID_COUNT + 2]                  = {0x05, 0x05, 0x05, 0x05, 0x05, 0x08, 0x08, 0x08, 0x10, 0x08,
                                                        0x08, 0x03, 0x03, 0x08, 0x08, 0x01, 0x10, 0x28, 0x00, 0x00};
/* D_800B4C90 */
u8 g_DragonFormMessageIds[DRAGON_FORM_MESSAGE_COUNT] = {0x67, 0x6D, 0x6E, 0x6F, 0x64, 0x65, 0x66, 0x64, 0x64, 0x67,
                                                        0x6C, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6C, 0x6C, 0x6C, 0x6C,
                                                        0x6C, 0x6C, 0x6C, 0x6C, 0x6C, 0x00, 0x00, 0x00};
/* D_800B4CAC */
Callback g_BattleGeneStepHandlers[BATTLE_GENE_STEP_COUNT] = {Battle_UpdateGeneLoad,   Battle_OpenMenu,
                                                             Battle_UpdateGeneChoice, Battle_UpdateGeneLeftList,
                                                             Battle_UpdateGeneGrid,   Battle_UpdateGeneRightList,
                                                             Battle_UpdateGeneStep6};
/* D_800B4CC8 */
Callback g_BattleGeneLoadModeHandlers[BATTLE_GENE_LOAD_MODE_COUNT]     = {Battle_LoadDraArchive, Battle_EndDraLoad};
/* D_800B4CD0 */
Callback g_BattleGeneChoiceModeHandlers[BATTLE_GENE_CHOICE_MODE_COUNT] = {
    Battle_GeneChoicePick, Battle_GeneChoiceEnter, Battle_GeneChoiceClose, Battle_LoadRe2Archive, Battle_EndRe2Load};
/* D_800B4CE4 */
Callback g_BattleGeneLeftListModeHandlers[BATTLE_GENE_LEFT_LIST_MODE_COUNT] = {
    Battle_GeneLeftListBegin,  Battle_GeneLeftListOpen,  Battle_GeneLeftListPick, Battle_GeneLeftListOpenConfirm,
    Battle_GeneLeftListReturn, Battle_GeneLeftListApply, Battle_GeneLeftListQuit};
/* D_800B4D00 */
Callback g_BattleGeneGridModeHandlers[BATTLE_GENE_GRID_MODE_COUNT] = {
    Battle_GeneGridBegin, Battle_GeneGridPick, Battle_StartAbilityPose, Battle_GeneGridQuit, Battle_GeneGridEnd};
/* D_800B4D14 */
Callback g_BattleGeneRightListModeHandlers[BATTLE_GENE_RIGHT_LIST_MODE_COUNT] = {
    Battle_GeneRightListBegin,  Battle_GeneRightListOpen,  Battle_GeneRightListPick, Battle_GeneRightListOpenConfirm,
    Battle_GeneRightListReturn, Battle_GeneRightListApply, Battle_GeneRightListQuit};
/* D_800B4D30 */
Callback g_BattleGeneStep6ModeHandlers[BATTLE_GENE_EDIT_MODE_COUNT] = {
    Battle_GeneEditOpen,    Battle_GeneEditWaitSlide,    Battle_GeneEditPickRow, Battle_GeneEditConfirmPrompt,
    Battle_GeneEditCopyRow, Battle_GeneEditLeftListPick, Battle_GeneEditClose};
/* D_800B4D4C */
u8 g_DragonFormPalettes[DRAGON_FORM_RECIPE_COUNT] = {
    0x00, 0x07, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x07, 0x00,
};
/* D_800B4D58 */
u8 g_DragonFormRecipes[DRAGON_FORM_RECIPE_COUNT][DRAGON_GENE_SLOTS] = {
    {GENE_INFINITY, GENE_TRANCE,          GENE_RADIANCE       },
    {GENE_FLAME,    GENE_FROST,           GENE_THUNDER        },
    {GENE_MIRACLE,  GENE_REVERSE,         GENE_THORN          },
    {GENE_INFINITY, GENE_FAILURE,         DRAGON_GENE_WILDCARD},
    {GENE_INFINITY, DRAGON_GENE_WILDCARD, DRAGON_GENE_WILDCARD},
    {GENE_FAILURE,  DRAGON_GENE_WILDCARD, DRAGON_GENE_WILDCARD},
    {GENE_FUSION,   DRAGON_GENE_WILDCARD, DRAGON_GENE_WILDCARD},
    {GENE_SHADOW,   GENE_TRANCE,          DRAGON_GENE_WILDCARD},
    {GENE_FORCE,    GENE_TRANCE,          DRAGON_GENE_WILDCARD},
    {GENE_MIRACLE,  GENE_UNKNOWN,         DRAGON_GENE_WILDCARD},
    {GENE_MUTANT,   GENE_UNKNOWN,         DRAGON_GENE_WILDCARD},
};

/* D_800B4D7C */
u8 g_GeneAffinityRows[GENE_ID_COUNT][GENE_AFFINITY_COUNT] = {
    {0x01, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
    {0xFF, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x01, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0xFF, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x01, 0x00, 0x01, 0x00, 0x01, 0x01, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0xFF, 0x00, 0x01, 0x00, 0x01, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x01},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02},
    {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}
};
/* D_800B4E78 */
u8 g_DragonBaseMultipliers[DRAGON_BASE_FORM_COUNT][DRAGON_STAT_MULTIPLIER_COUNT] = {
    {0x0C, 0x0D, 0x0C, 0x0C, 0x0A},
    {0x12, 0x0F, 0x0F, 0x0C, 0x0A},
    {0x0F, 0x14, 0x0C, 0x0F, 0x0A},
    {0x1E, 0x14, 0x14, 0x08, 0x0A},
};
/* D_800B4E8C */
s8        g_GeneAffinityStatBonuses[GENE_AFFINITY_LEVEL_COUNT]                             = {-5, -2, 0, 3, 6};
static u8 s_gap_800B4E91                                                                   = 0x00;
static u8 s_gap_800B4E92                                                                   = 0x00;
static u8 s_gap_800B4E93                                                                   = 0x00;
/* D_800B4E94 */
u8        s_BattleAffinityLevelBonus[GENE_AFFINITY_GROUP_COUNT][GENE_AFFINITY_LEVEL_COUNT] = {
    {0x00, 0x01, 0x02, 0x06, 0x07},
    {0x02, 0x02, 0x02, 0x05, 0x06},
    {0x04, 0x04, 0x05, 0x06, 0x07},
};
/* D_800B4EA4 */
u8 g_DragonBaseAbilities[DRAGON_BASE_FORM_COUNT][DRAGON_GENE_SLOTS] = {
    {0x78, 0x08, 0x00},
    {0x79, 0x0D, 0x00},
    {0x02, 0x13, 0x00},
    {0xE2, 0x0C, 0x0F},
};
/* D_800B4EB0 */
u8 g_DragonComboAbilities[DRAGON_COMBO_ABILITY_COUNT][DRAGON_GENE_SLOTS] = {
    {0x7A, 0x85, 0x00},
    {0x7B, 0x86, 0x00},
    {0x7C, 0x87, 0x00},
    {0x7E, 0x09, 0x00},
    {0x7D, 0x88, 0x00},
    {0x5D, 0x00, 0x00},
    {0x60, 0x00, 0x00},
    {0x63, 0x00, 0x00},
    {0x6A, 0x00, 0x00},
    {0x4D, 0x00, 0x00},
    {0x00, 0x00, 0x00},
    {0x27, 0x00, 0x00},
    {0x1A, 0x00, 0x00},
    {0x73, 0x48, 0x49},
    {0x37, 0x00, 0x00},
};
/* D_800B4EE0 */
DragonFormStats g_DragonFormStats[DRAGON_FORM_STATS_COUNT] = {
    {{30, 25, 25, 15, 15}, {5, 5, 5, 5, 5, 5, 6, 6, 6}},
    {{22, 18, 18, 12, 10}, {6, 6, 6, 2, 2, 5, 2, 2, 2}},
    {{1, 25, 30, 20, 10},  {6, 6, 6, 6, 6, 3, 6, 6, 6}},
    {{12, 13, 12, 12, 10}, {2, 2, 2, 2, 2, 5, 2, 2, 2}},
    {{30, 25, 25, 15, 15}, {5, 5, 5, 5, 5, 5, 6, 6, 6}},
    {{10, 10, 10, 10, 10}, {2, 2, 2, 2, 2, 5, 2, 2, 2}},
    {{1, 1, 1, 1, 1},      {1, 1, 1, 1, 1, 1, 1, 1, 1}},
    {{25, 18, 18, 10, 15}, {2, 2, 2, 6, 2, 3, 6, 6, 6}},
    {{18, 30, 12, 15, 10}, {2, 2, 2, 2, 2, 5, 2, 2, 2}},
    {{100, 20, 0, 5, 10},  {2, 2, 2, 2, 2, 5, 2, 2, 2}},
    {{10, 1, 1, 30, 30},   {2, 2, 2, 2, 2, 5, 2, 2, 2}},
    {{12, 12, 10, 15, 25}, {2, 2, 2, 2, 6, 5, 2, 2, 2}},
    {{12, 12, 10, 15, 30}, {2, 2, 2, 2, 6, 5, 2, 2, 2}},
    {{25, 15, 15, 8, 10},  {2, 2, 2, 2, 2, 5, 2, 2, 2}},
    {{25, 15, 15, 8, 10},  {2, 2, 2, 2, 2, 5, 2, 2, 2}},
    {{20, 18, 18, 8, 10},  {6, 1, 2, 2, 2, 5, 2, 2, 2}},
    {{25, 20, 20, 8, 10},  {7, 2, 2, 2, 2, 5, 2, 2, 2}},
    {{15, 15, 12, 20, 10}, {2, 2, 2, 2, 2, 5, 2, 2, 2}},
    {{15, 15, 12, 20, 10}, {2, 2, 2, 2, 2, 5, 2, 2, 2}},
    {{15, 15, 12, 10, 25}, {2, 2, 2, 2, 2, 5, 2, 2, 2}},
    {{15, 15, 12, 10, 30}, {2, 2, 2, 2, 2, 5, 2, 2, 2}},
};
static u8 s_gap_800B5006                                                             = 0x00;
static u8 s_gap_800B5007                                                             = 0x00;
/* D_800B5008 */
u8        g_BattleFormAbilityIds[DRAGON_FORM_STATS_COUNT][DRAGON_FORM_ABILITY_SLOTS] = {
    {0x83, 0x15, 0x36, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x7A, 0x7B, 0x7C, 0x79, 0x0D, 0x00, 0x00, 0x00},
    {0x78, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x83, 0x15, 0x36, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x83, 0x36, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x78, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x84, 0x7E, 0x33, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x02, 0x13, 0x05, 0x04, 0x31, 0x1D, 0x9C, 0xDA},
    {0x12, 0xE3, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x79, 0x0D, 0xDB, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x65, 0x62, 0x5D, 0x60, 0xE1, 0x00, 0x00, 0x00},
    {0x65, 0x62, 0x5D, 0x60, 0x68, 0x63, 0xE1, 0x00},
    {0x30, 0x33, 0x79, 0xDC, 0x00, 0x00, 0x00, 0x00},
    {0x30, 0x33, 0x79, 0xDD, 0x00, 0x00, 0x00, 0x00},
    {0x7A, 0x85, 0x5D, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x7A, 0x85, 0x5D, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0xAB, 0x79, 0xDF, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0xAB, 0x79, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x54, 0x52, 0x55, 0x48, 0x73, 0xDE, 0x00, 0x00},
    {0x54, 0x52, 0x55, 0x48, 0x73, 0x49, 0x6E, 0xDE}
};
