#ifndef OVERLAY_BMAGIC_MAGIC113_03_H
#define OVERLAY_BMAGIC_MAGIC113_03_H

/* The bmagic/magic113/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 4

#include "overlays/bmagic/bmagic.h"

/* The orbit radius the effect keeps in the scratchpad word; BMagic_NotingDrawRing scales its sin and cos by it. */
#define s_BMagicNotingRadius g_ScratchPad.cells.words[0]
/* The three corners BMagic_NotingDrawShadow projects for each ring triangle. */

/* The stage byte (0x0B of the effect battler, which is the task) the effects use to cue one another. */
typedef enum BMagicNotingStage {
    BMAGIC_NOTING_STAGE_RINGS    = 3,
    BMAGIC_NOTING_STAGE_STAR     = 4,
    BMAGIC_NOTING_STAGE_WALL     = 5,
    BMAGIC_NOTING_STAGE_ACTORS   = 6,
    BMAGIC_NOTING_STAGE_RELEASED = 0x80,
    BMAGIC_NOTING_STAGE_RELEASE  = 0x84
} BMagicNotingStage;

/* The effects the task starts: header.mode picks the routine g_BMagicEffectModeHandlers runs. */
typedef enum BMagicNotingEffectMode {
    BMAGIC_NOTING_EFFECT_RING  = 0,
    BMAGIC_NOTING_EFFECT_STAR  = 1,
    BMAGIC_NOTING_EFFECT_WALL  = 2,
    BMAGIC_NOTING_EFFECT_ACTOR = 3
} BMagicNotingEffectMode;

/* Count the timer (byte 0x0A) up; at 12 lower the effect battler's stage and reset the effect. */
static inline void Effect_CountUpTimer(void) {
    PartyMember* work;
    u8           next;

    work        = SELF(PartyMember);
    next        = work->timer + 1;
    work->timer = next;
    if (next == 0xC) {
        g_BattleEffectBattler->param.timer--;
        Effect_Reset();
    }
}

/* Starts an effect of id 3 on the task, copies the task's position into it and advances the mode; MODE is the new effect's mode. */
#define BMAGIC_NOTING_SPAWN_EFFECT(MODE)                                                              \
    slot                                   = Battle_AllocEffect(1, BMAGIC_EFFECT_NOTING) & BYTE_MASK; \
    work                                   = SELF(PartyMember);                                       \
    g_BattleEffects[slot].header.mode      = (MODE);                                                  \
    g_BattleEffects[slot].target.party     = work;                                                    \
    facing                                 = g_BattleEffectBattler->facing;                           \
    g_BattleEffects[slot].arg.count        = 0;                                                       \
    g_BattleEffects[slot].timer            = 0;                                                       \
    g_BattleEffects[slot].facing           = (facing + 2) & 3;                                        \
    g_BattleEffects[slot].pos.x            = SELF(PartyMember)->pos.x;                                \
    g_BattleEffects[slot].pos.y            = SELF(PartyMember)->pos.y;                                \
    COORD_INT(g_BattleEffects[slot].pos.z) = COORD_INT(SELF(PartyMember)->pos.z);                     \
    SELF(PartyMember)->header.mode += 1

/* D_801F0BAC */
/* D_801F0BB8: the corner angles of the star, in steps of 273 (a fifteenth of a turn). */

/* Advance the effect's step when the effect battler's stage (byte 0x0B) is `param_value`. */
#define BMAGIC_NOTING_ADVANCE_AT_STAGE(param_value) \
    active = g_BattleEffectBattler;                 \
    if (active->param.timer == (param_value)) {     \
        work              = SELF(PartyMember);      \
        work->header.step = work->header.step + 1;  \
    }

void Effect_WaitThenDamage(void);
void Effect_CountDownTimerStep(void);

#endif
