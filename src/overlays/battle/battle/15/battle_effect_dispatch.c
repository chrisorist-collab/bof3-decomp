/* The effect dispatch: the effect steps by type and the tables that route them. */
#include "battle_15.h"

/* Run the handler the spad step byte selects out of the caller's table. */
static inline void Battle_DispatchEffect(BattleEffectStepHandlers* table) {
    BattleEffectStepHandlers handlers;
    PartyMember*             work;

    handlers  = *table;
    work      = SELF(PartyMember);
    g_Scripts = BATTLE_SCRIPT_TABLE;
    ((Callback*)&handlers)[work->header.mode]();
    g_Scripts = AREA_SCRIPT_TABLE;
}

static void Battle_GeneIconStart(void);
static void Battle_GeneIconRun(void);
static void Battle_GeneIconPlace(void);
static void Battle_GeneIconFindSlot(void);
static void Battle_EndEffect(void);
static void Battle_AccessionIconStart(void);
static void Battle_AccessionIconRun(void);
static void Battle_AccessionIconIdle(void);
static void Battle_AccessionIconFocus(void);
static void Battle_EndEffect_800AD9AC(void);
static void Battle_GeneListIconStart(void);
static void Battle_GeneListIconRun(void);
static void Battle_EndEffect_800ADCA4(void);

/* D_80096994 */
BattleEffectStepHandlers g_BattleGeneIconStepHandlers = {Battle_GeneIconStart, Battle_GeneIconRun, Battle_EndEffect};
/* D_800969A0 */
BattleEffectStepHandlers g_BattleAccessionIconStepHandlers   = {Battle_AccessionIconStart, Battle_AccessionIconRun,
                                                                Battle_EndEffect_800AD9AC};
/* D_800969AC */
BattleEffectStepHandlers g_BattleGeneListIconStepHandlers    = {Battle_GeneListIconStart, Battle_GeneListIconRun,
                                                                Battle_EndEffect_800ADCA4};
/* D_800969B8 */
BattleEffectStepHandlers g_BattleCommandGridIconStepHandlers = {
    Battle_CommandGridIconStart, Battle_CommandGridIconUpdate, Battle_EndEffect_800ADF9C};
/* D_800969C4 */
BattleSelectionEffectModeHandlers g_BattleSelectionEffectModeHandlers[BATTLE_SELECTION_EFFECT_GROUP_COUNT] = {
    {{Battle_StatPopupStart, Battle_StatPopupRise, Battle_StatPopupBounce, Battle_StatPopupHold}},
    {{Battle_SlotStatPopupStart, Battle_StatPopupRise, Battle_StatPopupBounce, Battle_StatPopupHold}},
};
/* D_800969E4 */
BattleChoicePanelModeHandlers g_BattleChoicePanelModeHandlers = {Battle_RunAPPanelStep, Battle_RunChoiceBoxesStep,
                                                                 Battle_RunGeneListStep, Battle_RunCommandListStep,
                                                                 Battle_RunCommandGridStep};
/* D_800969F8 */
BattleChoicePanelStepHandlers g_BattleAPPanelStepHandlers     = {Battle_APPanelOpen, Battle_APPanelSlideIn,
                                                                 Battle_APPanelSlideOut};
/* D_80096A04 */
volatile u8                   g_BattleFormatAPCost[4]         = "%2d";
/* D_80096A08 */
BattleChoicePanelStepHandlers g_BattleChoiceBoxesStepHandlers = {Battle_ChoiceBoxesOpen, Battle_ChoiceBoxesSlideIn,
                                                                 Battle_ChoiceBoxesSlideOut};
/* D_80096A14 */
BattleGeneListStepHandlers    g_BattleGeneListStepHandlers    = {Battle_GeneListOpen, Battle_GeneListSlideIn,
                                                                 Battle_GeneListSlideOut, Battle_GeneListSlideLeft,
                                                                 Battle_GeneListSlideRight};
/* D_80096A28 */
char                          g_BattleFormatCount[4]          = "%d";
/* D_80096A2C */
char                          g_BattleFormatAP[8]             = "AP%2d";
/* D_80096A34 */
BattleChoicePanelStepHandlers g_BattleCommandListStepHandlers = {Battle_CommandListOpen, Battle_CommandListSlideIn,
                                                                 Battle_CommandListSlideOut};
/* D_80096A40 */
BattleChoicePanelStepHandlers g_BattleCommandGridStepHandlers = {Battle_CommandGridOpen, Battle_CommandGridSlideIn,
                                                                 Battle_CommandGridSlideOut};
/* D_80096A4C */
char                          g_MenuInventoryCountFormat[8]   = "%3d/%3d";
/* D_80096A54 */
char                          g_BattleFormatValue[8]          = "%3d";

/* func_800AD26C */
MATCH void Battle_RunGeneIcon(void) {
    Battle_DispatchEffect(&g_BattleGeneIconStepHandlers);
}

/* func_800AD2EC */
MATCH static void Battle_GeneIconStart(void) {
    PartyMember* record;
    PartyMember* ptr;
    u32          first;
    u32          second;
    u8           remainder;
    u16          label;
    u8           count;

    SELF(Actor)->draw_layer   = 1;
    SELF(Actor)->sheet_page   = 0x1E;
    SELF(Actor)->sheet_row    = 0;
    SELF(Actor)->active_flags = 0x80;
    SELF(Actor)->clut_select  = 0x1B;
    SELF(Actor)->palette_8bit = 1;
    {
        PartyMember* record;
        Actor*       other;

        record                              = SELF(PartyMember);
        record->rotation                    = 0;
        other                               = SELF(Actor);
        record->script_section.signed_value = 2;
        other->mirror                       = 0;
    }
    record                      = SELF(PartyMember);
    first                       = *(volatile u8*)&record->param.vars;
    remainder                   = (u8)first % 6;
    *(s32*)&record->pos.z.fixed = 0;
    second                      = record->param.vars;
    record->screen_x.value      = g_UIPanelTasks[21].pos.vx + (remainder * 0x1E + 0x13);
    count                       = record->header.mode;
    label                       = g_UIPanelTasks[21].pos.vy;
    record->header.mode         = count + 1;
    ptr                         = SELF(PartyMember);
    record->screen_y.value      = (second / 3 * 0x10 & 0x1FE0) + (0x30 + label);
    Script_Select(ptr->script_record);
    Area_AddActor();
}

/* func_800AD434 */
MATCH static void Battle_GeneIconRun(void) {
    PartyMember* work;
    Callback     funcs[2] = {Battle_GeneIconPlace, Battle_GeneIconFindSlot};
    u8           two;

    work = SELF(PartyMember);
    funcs[work->header.step]();
    two = 2u;
    if (!(g_UIPanelTasks[21].active & 0x1)) {
        SELF(PartyMember)->header.mode = two;
        SELF(PartyMember)->header.step = 0;
        return;
    }
    Script_AnimStepLoop();
    Area_AddActor();
}

/* func_800AD4D4 */
MATCH static void Battle_GeneIconPlace(void) {
    volatile PartyMember* work;
    PartyMember*          ptr;
    u32                   first;
    u32                   second;
    u8                    remainder;
    u8                    index;

    work                 = SELF(PartyMember);
    first                = work->param.timer;
    second               = work->param.timer;
    remainder            = (u8)first % 6;
    work->screen_x.value = g_UIPanelTasks[21].pos.vx + (remainder * 0x1E + 0x13);
    work->screen_y.value = (second / 3 * 0x10 & 0x1FE0) + (0x30 + g_UIPanelTasks[21].pos.vy);
    index                = 0;
    if (g_Battle.gene_count != 0) {
        do {
            ptr = SELF(PartyMember);
            if (g_Battle.genes[index] == ptr->param.timer) {
                ptr->header.step += 1;
            }
            index++;
        } while (index < g_Battle.gene_count);
    }
}

/* func_800AD5C8 */
MATCH static void Battle_GeneIconFindSlot(void) {
    PartyMember*  work;
    u8            count;
    u8            i;
    volatile u16* base;

    i = 0;
    if (g_Battle.gene_count != 0) {
        work  = SELF(PartyMember);
        count = work->param.timer;
        base  = (u16*)(&g_UIPanelTasks[21].pos.vx);
        do {
            if (g_Battle.genes[i] == count) {
                work->screen_x.value = base[0] + (i * 0x18 + 0x41);
                work->screen_y.value = base[1] + 0x12;
                return;
            }
            i++;
        } while (i < g_Battle.gene_count);
    }
    SELF(PartyMember)->header.step--;
}

/* func_800AD67C */
MATCH static void Battle_EndEffect(void) {
    Effect_Reset();
}

/* func_800AD69C */
MATCH void Battle_RunAccessionIcon(void) {
    Battle_DispatchEffect(&g_BattleAccessionIconStepHandlers);
}

/* func_800AD71C */
MATCH static void Battle_AccessionIconStart(void) {
    volatile PartyMember* record;
    s16                   label;
    u8                    count;

    SELF(Actor)->draw_layer         = 1;
    SELF(PartyMember)->sheet_page   = 0x1E;
    SELF(PartyMember)->sheet_row    = 0;
    SELF(PartyMember)->active_flags = 0x80;
    SELF(PartyMember)->clut_select  = 0x1B;
    SELF(Actor)->palette_8bit       = 1;
    {
        PartyMember* record;
        PartyMember* other;

        record                              = SELF(PartyMember);
        record->rotation                    = 0;
        other                               = SELF(PartyMember);
        record->script_section.signed_value = 2;
        other->mirror                       = 0;
    }
    record                 = SELF(PartyMember);
    record->pos.z.fixed    = 0;
    record->screen_x.value = g_UIPanelTasks[21].pos.vx + 0x14;
    count                  = record->header.mode;
    label                  = g_UIPanelTasks[21].pos.vy;
    record->header.mode    = count + 1;
    record->screen_y.value = label + 0x12;
    Script_Select(0x13);
    Area_AddActor();
}

/* func_800AD808 */
MATCH static void Battle_AccessionIconRun(void) {
    PartyMember* work;
    Callback     funcs[2] = {Battle_AccessionIconIdle, Battle_AccessionIconFocus};

    work = SELF(PartyMember);
    funcs[work->header.step]();
    work = SELF(PartyMember);
    if (!(work->header.flags & 0x1)) {
        return;
    }
    if (!(g_UIPanelTasks[21].active & 0x1)) {
        work->header.mode              = 2;
        SELF(PartyMember)->header.step = 0;
        return;
    }
    work->screen_x.value = g_UIPanelTasks[21].pos.vx + 0x14;
    work->screen_y.value = g_UIPanelTasks[21].pos.vy + 0x12;
    Area_AddActor();
}

/* func_800AD8D8 */
MATCH static void Battle_AccessionIconIdle(void) {
    PartyMember* work;
    u8           flag;

    Script_Select(0x12);
    /* Plain byte view: this site reads the cell exactly once, so the volatile
     * qualification battle_15.h carries is not needed and would block folding. */
    flag = g_Battle.cursor.panel_entry;
    if (flag == GAME_NONE) {
        Script_Select(0x13);
        work = SELF(PartyMember);
        work->header.step++;
    }
}

/* func_800AD930 */
MATCH static void Battle_AccessionIconFocus(void) {
    PartyMember* work;
    u8           flag;

    flag = g_Battle.cursor.panel_entry;
    if (flag != GAME_NONE) {
        work = SELF(PartyMember);
        work->header.step--;
    }
    if (!(g_UIPanelTasks[21].active & 0x1)) {
        SELF(PartyMember)->header.mode++;
        SELF(PartyMember)->header.step = 0;
    }
}

/* func_800AD9AC */
MATCH static void Battle_EndEffect_800AD9AC(void) {
    Effect_Reset();
}

/* func_800AD9CC */
MATCH void Battle_RunGeneListIcon(void) {
    Battle_DispatchEffect(&g_BattleGeneListIconStepHandlers);
}

/* func_800ADA4C */
MATCH static void Battle_GeneListIconStart(void) {
    PartyMember* work;
    /* FAKE: retail holds the armed work pointer in a0. */
    FAKE_REG(PartyMember*, next, "a0");
    /* FAKE: retail holds the queued work pointer in a1 for the slot lookup. */
    FAKE_REG(PartyMember*, slotp, "a1");
    u8*  base;
    s16* pair;
    u8*  row;
    u8   slot;

    SELF(Actor)->draw_layer           = 1;
    SELF(PartyMember)->sheet_page     = 0x1E;
    SELF(PartyMember)->sheet_row      = 0;
    SELF(PartyMember)->active_flags   = 0x80;
    SELF(PartyMember)->clut_select    = 0x1B;
    SELF(Actor)->palette_8bit         = 1;
    work                              = SELF(PartyMember);
    work->rotation                    = 0;
    next                              = SELF(PartyMember);
    work->script_section.signed_value = 2;
    next->mirror                      = 0;
    work                              = SELF(PartyMember);
    work->script_record               = 0xFF;
    slotp                             = SELF(PartyMember);
    work->pos.z.fixed                 = 0;
    pair                              = &g_UIPanelTasks[18].u.addr.cells[1];
    base                              = (u8*)g_BattleTargetRows;
    row                               = base + ((*pair + slotp->arg.count) * 4);
    slot                              = row[slotp->timer];
    if (slot != GAME_NONE) {
        Script_Select(slot);
    }
    g_UIPanelTasks[18].u.addr.cells[7] = *pair;
    work                               = SELF(PartyMember);
    work->header.mode                  = work->header.mode + 1;
}

/* func_800ADB74 */
MATCH static void Battle_GeneListIconRun(void) {
    PartyMember* work;
    BattleSlot*  entries;
    BattleSlot*  entry;
    s32          slot;

    if ((g_UIPanelTasks[18].active & 0x1) == 0) {
        SELF(PartyMember)->header.mode = 2;
        SELF(PartyMember)->header.step = 0;
        return;
    }
    if ((s16)g_UIPanelTasks[18].u.addr.cells[7] != g_UIPanelTasks[18].u.battle.row_base) {
        SELF(PartyMember)->header.mode = 0;
        return;
    }
    work                 = SELF(PartyMember);
    work->screen_x.value = g_UIPanelTasks[18].pos.vx + (work->timer * 0x16 + 0x44);
    work->screen_y.value = g_UIPanelTasks[18].pos.vy + (work->arg.count * 0x20 + 0x22);
    entries              = g_BattleTargetRows;
    entry                = &entries[g_UIPanelTasks[18].u.battle.row_base + work->arg.count];
    slot                 = (&entry->slot_00)[work->timer];
    if (slot != GAME_NONE) {
        Script_Request(slot);
        /* FAKE: opaque slot so CSE cannot fold the second test. */
        FAKE_OPAQUE(slot);
    }
    if (slot != GAME_NONE) {
        Script_AnimStepLoop();
        Area_AddActor();
    }
}

/* func_800ADCA4 */
MATCH static void Battle_EndEffect_800ADCA4(void) {
    Effect_Reset();
}

/* func_800ADCC4 */
MATCH void Battle_RunCommandGridIcon(void) {
    Battle_DispatchEffect(&g_BattleCommandGridIconStepHandlers);
}
