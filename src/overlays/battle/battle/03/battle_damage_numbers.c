/* The damage numbers and their rolling digits. */
#include "battle_03.h"
#include "hooks/online.h"

static void Battle_DrawRollingDigits(u8 palette);

/* func_801E5CA4 */
MATCH void Battle_UpdateDamageNumber(void) {
    StepHandlers5 handlers;
    BattleEffect* slot;
    BattleEffect* work;

    handlers = g_BattleDamageNumberStepHandlers;
    handlers.steps[g_BattleActiveEffect->header.mode]();
    if (ACTOR_IN_USE(*SELF(PartyMember))) {
        switch (g_BattleActiveEffect->detail.label) {
            case 0:
                slot = g_BattleActiveEffect;
                if (slot->header.mode < 3U) {
                    Battle_DrawRollingDigits(slot->palette);
                } else {
                    Battle_DrawNumber((COORD_INT(slot->pos.x) - 0xC), COORD_INT(slot->pos.y), slot->palette,
                                      slot->target_index.capture_count);
                }
                break;
            case 1:
                work = g_BattleActiveEffect;
                Battle_DrawDamageLabel(COORD_INT(work->pos.x), COORD_INT(work->pos.y), work->palette, 2);
                break;
            case 2:
                work = g_BattleActiveEffect;
                Battle_DrawDamageLabel(COORD_INT(work->pos.x), COORD_INT(work->pos.y), work->palette, 1);
                break;
            case 3:
                work = g_BattleActiveEffect;
                Battle_DrawDamageLabel(COORD_INT(work->pos.x), COORD_INT(work->pos.y), work->palette, 0);
                break;
            case 4:
                break;
        }
    }
}

/* func_801E5E2C */
MATCH void Battle_StartDamageNumber(void) {
    BattleEffect* slot;
    BattleEffect* work;
    BattleEffect* check;
    BattleEffect* current;
    PartyMember*  source;
    s16           type;
    s32           divisor;
    u8            digits;
    u8            offset;
    u8            member;
    /* FAKE: retail holds the x offset byte in v1 and the screen x in v0; unpinned they swap. */
    FAKE_REG(s8, x_offset, "v1");
    s16  y;
    s16* dest_y;

    slot   = g_BattleActiveEffect;
    source = slot->target.party;
    if (source->slot < BATTLE_PARTY_CHARACTERS_COUNT) {
        x_offset               = g_BattlePanelOffsets[SEAM_EXPR(source->script_section.value, HOOK_ONLINE_BATTLE_USED_GUEST() ? source->chr.character_id : source->script_section.value)][source->facing].x;
        COORD_INT(slot->pos.x) = source->screen_x.value + (s8)x_offset;
        source                 = slot->target.party;
        offset                 = g_BattlePanelOffsets[SEAM_EXPR(source->script_section.value, HOOK_ONLINE_BATTLE_USED_GUEST() ? source->chr.character_id : source->script_section.value)][source->facing].y;
    } else {
        type                   = source->slot - BATTLE_PARTY_CHARACTERS_COUNT;
        x_offset               = g_BattleEnemyBattlers[type].panel_offset_x;
        COORD_INT(slot->pos.x) = source->screen_x.value + (s8)x_offset;
        source                 = slot->target.party;
        type                   = source->slot - BATTLE_PARTY_CHARACTERS_COUNT;
        offset                 = g_BattleEnemyBattlers[type].panel_offset_y;
    }
    y = source->screen_y.value;
    /* FAKE: keeps the screen y read ahead of the offset sign extension, as retail. */
    FAKE_ORDER_FENCE();
    dest_y  = &COORD_INT(slot->pos.y);
    *dest_y = y + (s8)offset;
    /* The running slot can change hands, so re-read it before each phase. */
    check   = g_BattleActiveEffect;
    if (check->param.vars == 1) {
        COORD_INT(check->pos.y) -= 9;
    }
    divisor = 0x64;
    /* Drop a decimal place per pass until the value still fits the divisor. */
    current = g_BattleActiveEffect;
    for (digits = 2; digits != 0; digits--) {
        if ((current->target_index.target_index / (divisor & BYTE_MASK)) > 0) {
            break;
        }
        divisor = (divisor & BYTE_MASK) / 10u;
    }
    member = current->target.party->slot;
    if (member < BATTLE_PARTY_CHARACTERS_COUNT) {
        g_Game.members[member].u.turn.damage_flags.value |= BATTLER_DAMAGE_NUMBER;
    } else {
        ENEMY_COMBATANT(member).turn.damage_flags.value |= BATTLER_DAMAGE_NUMBER;
    }
    /* The slot pointer is live, so each write reads the running slot again. */
    g_BattleActiveEffect->timer     = digits;
    g_BattleActiveEffect->arg.count = 8;
    work                            = g_BattleActiveEffect;
    work->depth                     = 0;
    work->header.mode += 1;
}

/* func_801E6088 */
MATCH void Battle_HoldDamageNumber(void) {
    if (g_BattleActiveEffect->arg.count-- == 0) {
        g_BattleActiveEffect->header.mode++;
        g_BattleActiveEffect->arg.count = 4;
    }
}

/* func_801E60DC */
MATCH void Battle_RiseDamageNumber(void) {
    BattleEffect* slot;
    BattleEffect* work;
    u8            count;

    slot = work = g_BattleActiveEffect;
    slot->pos.y.fixed += TO_COORD(4);
    count           = slot->arg.count;
    slot->arg.count = count + 0xFF;
    if (count == 0) {
        g_BattleActiveEffect->header.mode += 1;
        slot          = g_BattleActiveEffect;
        slot->vars[0] = 0x8000;
        slot->vars[1] = 0xFFFA0000;
        slot->vars[4] = COORD_INT(slot->pos.y);
        slot->vars[3] = COORD_INT(slot->pos.x);
    }
}

/* func_801E6154 */
MATCH void Battle_BounceDamageNumber(void) {
    BattleEffect* work;
    BattleEffect* saved_value;

    work = g_BattleActiveEffect;
    if ((COORD_INT(work->pos.y) >= work->vars[4]) && (work->vars[3] != COORD_INT(work->pos.x))) {
        work->arg.count = 10;
        g_BattleActiveEffect->header.mode++;
    } else {
        work = saved_value = g_BattleActiveEffect;
        work->pos.x.fixed += work->vars[0];
        saved_value->pos.y.fixed += saved_value->vars[1];
        saved_value->vars[1] += 0x14000;
    }
}

/* counts the queued slot's step byte down and, on expiry, clears the
 * 0x80 bit of the flag record selected by the slot owner's index before running
 * the queued step.
 */
/* func_801E61F0 */
MATCH void Battle_EndDamageNumber(void) {
    BattleEffect* work;
    u8            count;
    u8            index;

    work            = g_BattleActiveEffect;
    count           = work->arg.count;
    work->arg.count = count + 0xFF;
    if (count == 0) {
        index = g_BattleActiveEffect->target.party->slot;
        if (index < 3) {
            g_Game.members[index].u.turn.damage_flags.value &= ~BATTLER_DAMAGE_NUMBER;
        } else {
            ENEMY_COMBATANT(index).turn.damage_flags.value &= ~BATTLER_DAMAGE_NUMBER;
        }
        Effect_Reset();
    }
}

/* This module draws digit glyphs at signed y coordinates. */

#define BATTLE_DIGIT_ROLL_PAD_00_BYTES 0x0A
#define BATTLE_DIGIT_ROLL_PAD_0B_BYTES 0x27
#define BATTLE_DIGIT_ROLL_PAD_34_BYTES 2
#define BATTLE_DIGIT_ROLL_PAD_38_BYTES 2

/* Queued-slot fields driving the rolling digit display. */
typedef struct {
    u8  pad_00[BATTLE_DIGIT_ROLL_PAD_00_BYTES];
    s8  last_digit;
    u8  pad_0b[BATTLE_DIGIT_ROLL_PAD_0B_BYTES];
    s16 digit;
    u8  pad_34[BATTLE_DIGIT_ROLL_PAD_34_BYTES];
    u16 x;
    u8  pad_38[BATTLE_DIGIT_ROLL_PAD_38_BYTES];
    s16 y;
} BattleDigitRoll;

/* func_801E62BC */
MATCH static void Battle_DrawRollingDigits(u8 palette) {
    BattleDigitRoll* view;
    BattleDigitRoll* loop_view;
    s16              counter;
    s16              current_digit;
    s8               digit_index;

    view        = (BattleDigitRoll*)g_BattleActiveEffect;
    counter     = (view->digit + 1);
    view->digit = counter % 10;

    if ((digit_index = view->last_digit) >= 0) {
        do {
            loop_view     = (BattleDigitRoll*)g_BattleActiveEffect;
            current_digit = loop_view->digit;
            Battle_DrawNumber((loop_view->x - digit_index * 8 - 12), loop_view->y, palette,
                              ((current_digit + digit_index) % 10));
        } while (--digit_index >= 0);
    }
}

/* Overlay head .data, 0x801D0CB8..0x801D0F0C: the drop chances and the
 * queued-slot dispatch tables (mode, type and sub-type handlers). */

/* In-overlay dispatch targets (split assembly units). */

/* D_801D0CB8 */
DropChances g_BattleDropChances = {
    0x00, 0x00, 0x01, 0x03, 0x07, 0x1F, 0x7F, 0xFF,
};

/* 0x801D0CC0: the queued slot's mode (+0x06, stored by Battle_AllocEffect)
 * selects one of these four effect handlers; Battle_UpdateEffects copies the
 * table and dispatches for every active slot. */
/* D_801D0CC0 */
ModeHandlers4 g_BattleEffectModeHandlers = {
    Battle_RunBattlerEffect,
    Battle_RunMagicEffect,
    Battle_RunActionEffect,
    Battle_RunBossEffect,
};

/* 0x801D0CD0: mode 0 handler (Battle_RunBattlerEffect) dispatches the queued
 * slot's effect_type (+0x05) here; 19 handlers, indices 0..0x12. */
/* D_801D0CD0 */
BattleBattlerEffectStepHandlers g_BattleBattlerEffectStepHandlers = {
    Battle_EffectIdle,         Battle_UpdateDamageNumber, Battle_UpdateScreenFlash,
    Battle_UpdatePoseActor,    Battle_UpdateScreenFade,   Battle_DispatchScreenEffectMode,
    Battle_UpdateAilmentActor, Battle_UpdateBattlerGhost, func_800C2FF4,
    Battle_RunGeneIcon,        Battle_RunAccessionIcon,   Battle_DispatchAilmentMode,
    Battle_UpdateFormChange,   Battle_RunGeneListIcon,    Battle_RunCommandGridIcon,
    Battle_UpdateJumpAttack,   Battle_UpdateOverlayActor, Battle_UpdateFormRestore,
    Battle_UpdateAfterimage,
};

/* 0x801D0D1C: mode 1 handler (Battle_RunMagicEffect) dispatches the queued
 * slot's effect_type (+0x05) here; 110 handlers; BMagicEffectType names the used indices. */
/* D_801D0D1C */
BattleMagicEffectStepHandlers g_BattleMagicEffectStepHandlers = {
    Battle_EffectIdle,      func_801EF2CC,           Battle_UpdateSlotStatPopup,
    func_801EF75C,          func_801EEF08,           func_801EF56C,
    func_801EEE00,          func_801EF774,           func_801EF210,
    func_801EEFDC,          func_801EEE58,           func_801EF09C,
    func_801EF16C,          func_801EEEE4,           func_801EEF84,
    func_801EF010,          func_801EF3F8,           func_801EEEBC,
    func_801EFF44,          func_801EF2D0,           func_801EEF84,
    func_801EEE4C,          func_801EEF74,           func_801F0018,
    func_801EEDF0,          func_801EEDA0,           func_801EED7C,
    func_801EF310,          func_801EF73C,           func_801EF278,
    func_801EEE70,          func_801F0250,           func_801EF4E0,
    func_801EF014,          func_801EF108,           func_801EF9E4,
    func_801EEF9C,          func_801EEFF4,           func_801EEFB0,
    func_801EF0A8,          func_801EF000,           func_801EEFD0,
    func_801EF0DC,          func_801EED98,           func_801EF158,
    func_801EEEC8,          func_801EF398,           func_801EEF6C,
    func_801EF054,          func_801EEEA4,           func_801EEF70,
    func_801EEF78,          func_801EEF74,           func_801EED70,
    func_801EEE9C,          func_801EEFF8,           func_801EEE5C,
    func_801EEE90,          func_801EF78C,           func_801EEF64,
    func_801EEF48,          func_801EF190,           func_801EEDA4,
    func_801EEF30,          func_801EF1E0,           func_801EF02C,
    func_801EF014,          Battle_UpdateEffectMode, func_801EF9F0,
    func_801EF20C,          func_801EF8CC,           func_801EF2D8,
    Battle_UpdateStatPopup, func_801EEFD8,           func_801EF4C4,
    func_801EEFD4,          func_801EEEA0,           func_801EF080,
    func_801EEED0,          func_801EFAB8,           func_801EEE94,
    func_801EEE38,          func_801EF0C0,           func_801EEE04,
    func_801EEF3C,          func_801EF1B0,           func_801EEF60,
    func_801EEFF8,          func_801EEDE4,           func_801EF0D0,
    func_801EEE68,          func_801EF268,           func_801EEEC0,
    func_800C1D30,          func_801EF064,           func_801EF004,
    func_801EEEE0,          func_801EEF78,           func_801EF330,
    func_801EF00C,          func_801EF114,           func_801EF2D8,
    func_801EEED4,          func_801EEE18,           func_801EEF30,
    func_801EF668,          func_801EEF80,           func_801EEFC0,
    func_801EEE2C,          func_801EF04C,
};

/* 0x801D0ED4: mode 3 handler (Battle_RunBossEffect) dispatches the queued
 * slot's effect_type (+0x05) here; eight handlers. */
/* D_801D0ED4 */
StepHandlers8 g_BattleBossEffectStepHandlers = {
    Battle_EffectIdle, func_801EEE64, func_800C1BEC, func_800C1EA0,
    func_800C1D54,     func_800C26D4, func_800C1E2C, func_800C1AA8,
};

/* 0x801D0EF4 */
/* D_801D0EF4 */
StepHandlers5 g_BattleDamageNumberStepHandlers = {
    Battle_StartDamageNumber,  Battle_HoldDamageNumber, Battle_RiseDamageNumber,
    Battle_BounceDamageNumber, Battle_EndDamageNumber,
};

#define BATTLE_DROP_CHANCES_GAP_BYTES 4

static u8 s_gap_801D0F08[BATTLE_DROP_CHANCES_GAP_BYTES] = {
    0x00,
    0x00,
    0x00,
    0x00,
};
