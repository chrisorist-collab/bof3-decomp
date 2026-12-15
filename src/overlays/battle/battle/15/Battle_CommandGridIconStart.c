/* Dropping the volatile cell changes the code: retail reloads it. */
#define FAKE_DECL_SELF_VOLATILE
#include "battle_15.h"

/* func_800ADD44 */
MATCH void Battle_CommandGridIconStart(void) {
    volatile PartyMember* work;
    /* FAKE: retail holds the armed work pointer in a0. */
    FAKE_REG(PartyMember*, next, "a0");
    PartyMember* slotp;
    u8*          base;
    s16*         pair;
    u8*          row;
    u8           slot;

    SELF(PartyMember)->draw_layer     = 1;
    SELF(PartyMember)->sheet_page     = 0x1E;
    SELF(PartyMember)->sheet_row      = 0;
    SELF(PartyMember)->active_flags   = 0x80;
    SELF(PartyMember)->clut_select    = 0x1B;
    SELF(PartyMember)->palette_8bit   = 1;
    work                              = SELF(volatile PartyMember);
    work->rotation                    = 0;
    next                              = SELF(PartyMember);
    work->script_section.signed_value = 2;
    next->mirror                      = 0;
    work                              = SELF(volatile PartyMember);
    work->script_record               = 0xFF;
    slotp                             = SELF(PartyMember);
    work->pos.z.fixed                 = 0;
    pair                              = &g_UIPanelTasks[19].u.battle.row_base;
    base                              = (u8*)D_80145518;
    row                               = base + ((*pair + slotp->arg.count) * 4);
    slot                              = row[slotp->timer];
    if (slot != GAME_NONE) {
        Script_Select(slot);
    }
    g_UIPanelTasks[19].u.addr.cells[7] = *pair;
    work                               = SELF(volatile PartyMember);
    work->header.mode                  = work->header.mode + 1;
}
