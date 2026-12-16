/* The damage numbers and their rolling digits. */
#include "battle_03.h"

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
        x_offset               = g_BattlePanelOffsets[source->script_section.value][source->facing].x;
        COORD_INT(slot->pos.x) = source->screen_x.value + (s8)x_offset;
        source                 = slot->target.party;
        offset                 = g_BattlePanelOffsets[source->script_section.value][source->facing].y;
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
