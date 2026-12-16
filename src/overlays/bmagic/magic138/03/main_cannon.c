/* magic138: one source file; the bytes show no boundary inside this image. */
#include "magic138_03.h"

typedef StepHandlers3 BMagicMainCannonStepHandlers;

static const BMagicMainCannonStepHandlers s_BMagicMainCannonShellStepHandlers;
static const BMagicMainCannonStepHandlers s_BMagicMainCannonBlastStepHandlers;

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* func_801EEC88 */
MATCH void BMagic_MainCannonStart(void) {
    PartyMember* work;
    PartyMember* saved_work;
    u16*         src;
    u16*         dest;
    u8           i;

    work                 = SELF(PartyMember);
    work->screen_x.value = 240;
    work->screen_y.value = 250;
    i                    = 0;
    dest                 = g_AreaPaletteCopy[26];
    src                  = g_AreaPaletteArena[26];
    for (; i < 16; i++) {
        dest[i] = src[i];
    }
    g_GfxPalettePending            = 1;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    saved_work                     = SELF(PartyMember);
    SELF_SET(g_BattleEffectBattler);
    Script_AnimStepLoop();
    SELF_SET(saved_work);
    saved_work->header.mode += 1;
}

/* func_801EED60 */
MATCH void BMagic_MainCannonFire(void) {
    PartyMember* saved_work;
    u8           slot;

    if ((g_FrameCount & 7) == 0) {
        slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 86);
        if (slot != 0xFF) {
            g_BattleEffects[slot].header.mode = 0;
            g_BattleEffects[slot].header.step = 0;
            g_BattleEffects[slot].screen_x    = 220;
            g_BattleEffects[slot].screen_y    = 250;
            if (SELF(PartyMember)->arg.count & 1) {
                g_BattleEffects[slot].screen_x += 20;
            }
            g_BattleEffects[slot].timer        = SELF(PartyMember)->arg.count;
            g_BattleEffects[slot].target.party = SELF(PartyMember);
            SELF(PartyMember)->arg.count += 1;
            SELF(PartyMember)->param.timer += 1;
        }
        if (SELF(PartyMember)->arg.count == 6) {
            SELF(PartyMember)->header.mode += 1;
        }
        saved_work = SELF(PartyMember);
        SELF_SET(g_BattleEffectBattler);
        Script_AnimStepLoop();
        SELF_SET(saved_work);
    }
}

/* func_801EEED8 */
MATCH void BMagic_MainCannonEnd(void) {
    PartyMember* saved_work;

    saved_work = SELF(PartyMember);
    SELF_SET(g_BattleEffectBattler);
    Script_AnimStepLoop();
    SELF_SET(saved_work);
    if (saved_work->param.timer == 0) {
        Battle_MarkDamaged(g_Battle.target_selector);
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    }
}

/* func_801EEF60 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEFA4 */
MATCH static void BMagic_MainCannonShellUpdate(void) {
    BMagicMainCannonStepHandlers handlers;

    handlers  = s_BMagicMainCannonShellStepHandlers;
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_TASK(handlers.steps, step, g_Self);
    if (SELF(PartyMember)->header.flags & 0x1) {
        Area_AddActor();
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EF04C */
MATCH static void BMagic_MainCannonShellAim(void) {
    s32 left;

    if (g_Battle.active_battler < 3) {
        if (g_BattleEffectBattler->arg.count & 1) {
            left = SELF(PartyMember)->screen_x.signed_value - 40;
            SELF(PartyMember)->vars[0] =
                ((g_Game.members[g_Battle.active_battler].screen_x.signed_value - left) << 4) / 8;
            SELF(PartyMember)->vars[1] = ((g_Game.members[g_Battle.active_battler].screen_y.signed_value -
                                           SELF(PartyMember)->screen_y.signed_value)
                                          << 4) /
                                         8;
        } else {
            left = SELF(PartyMember)->screen_x.signed_value - 20;
            SELF(PartyMember)->vars[0] =
                ((g_Game.members[g_Battle.active_battler].screen_x.signed_value - left) << 4) / 8;
            SELF(PartyMember)->vars[1] = ((g_Game.members[g_Battle.active_battler].screen_y.signed_value -
                                           SELF(PartyMember)->screen_y.signed_value)
                                          << 4) /
                                         8;
        }
    } else {
        if (g_BattleEffectBattler->arg.count & 1) {
            left = SELF(PartyMember)->screen_x.signed_value - 40;
            SELF(PartyMember)->vars[0] =
                ((g_BattleEnemyBattlers[g_Battle.active_battler - 3].screen_x - left) << 4) / 8;
            SELF(PartyMember)->vars[1] = ((g_BattleEnemyBattlers[g_Battle.active_battler - 3].screen_y -
                                           SELF(PartyMember)->screen_y.signed_value)
                                          << 4) /
                                         8;
        } else {
            left = SELF(PartyMember)->screen_x.signed_value - 20;
            SELF(PartyMember)->vars[0] =
                ((g_BattleEnemyBattlers[g_Battle.active_battler - 3].screen_x - left) << 4) / 8;
            SELF(PartyMember)->vars[1] = ((g_BattleEnemyBattlers[g_Battle.active_battler - 3].screen_y -
                                           SELF(PartyMember)->screen_y.signed_value)
                                          << 4) /
                                         8;
        }
    }
    SELF(PartyMember)->vars[3]              = SELF(PartyMember)->screen_x.signed_value << 4;
    SELF(PartyMember)->vars[4]              = SELF(PartyMember)->screen_y.signed_value << 4;
    SELF(PartyMember)->sheet_page           = 30;
    SELF(PartyMember)->sheet_row            = 0;
    SELF(PartyMember)->scale_flag           = 1;
    SELF(PartyMember)->clut_select          = 0xA0;
    SELF(PartyMember)->palette_8bit         = 0;
    SELF(PartyMember)->active_flags         = 0x84;
    SELF(PartyMember)->tint.rgb.r           = 0;
    SELF(PartyMember)->tint.rgb.g           = 0;
    SELF(PartyMember)->tint.rgb.b           = 0;
    SELF(PartyMember)->tint.rgb.flags       = 0;
    SELF(PartyMember)->mirror               = 0;
    SELF(PartyMember)->draw_layer           = 3;
    SELF(PartyMember)->script_section.value = 0;
    SELF(PartyMember)->rotation             = 0;
    Script_Select((g_Battle.target_selector - 3) & 1);
    SELF(PartyMember)->arg.count = 3;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF3A0 */
MATCH static void BMagic_MainCannonShellFly(void) {
    u8 slot;

    SELF(PartyMember)->screen_x.value = SELF(PartyMember)->vars[3] >> 4;
    SELF(PartyMember)->screen_y.value = SELF(PartyMember)->vars[4] >> 4;
    SELF(PartyMember)->vars[3] += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->vars[4] += SELF(PartyMember)->vars[1];
    if (g_Battle.active_battler < 3) {
        if (SELF(PartyMember)->screen_y.signed_value <
            g_Game.members[g_Battle.active_battler].screen_y.signed_value - 20) {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 86);
            g_BattleEffects[slot].header.mode  = 1;
            g_BattleEffects[slot].header.step  = 0;
            g_BattleEffects[slot].screen_x     = SELF(PartyMember)->screen_x.value;
            g_BattleEffects[slot].screen_y     = SELF(PartyMember)->screen_y.value;
            g_BattleEffects[slot].timer        = SELF(PartyMember)->timer;
            g_BattleEffects[slot].target.party = g_BattleEffectBattler;
            SELF(PartyMember)->header.step += 1;
        }
    } else {
        if (SELF(PartyMember)->screen_y.signed_value <
            g_BattleEnemyBattlers[g_Battle.active_battler - 3].screen_y - 40) {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 86);
            g_BattleEffects[slot].header.mode  = 1;
            g_BattleEffects[slot].header.step  = 0;
            g_BattleEffects[slot].screen_x     = SELF(PartyMember)->screen_x.value;
            g_BattleEffects[slot].screen_y     = SELF(PartyMember)->screen_y.value;
            g_BattleEffects[slot].timer        = SELF(PartyMember)->timer;
            g_BattleEffects[slot].target.party = g_BattleEffectBattler;
            SELF(PartyMember)->header.step += 1;
        }
    }
    Script_AnimStepLoop();
}

/* func_801EF50C */
MATCH static void Effect_End(void) {
    Effect_Reset();
}

/* func_801EF52C */
MATCH static void BMagic_MainCannonBlastUpdate(void) {
    BMagicMainCannonStepHandlers handlers;

    handlers  = s_BMagicMainCannonBlastStepHandlers;
    g_Scripts = BATTLE_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        Area_AddGridActor();
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EF5D0 */
MATCH static void BMagic_MainCannonBlastStart(void) {
    PartyMember* work;
    SELF(PartyMember)->draw_layer   = 0;
    SELF(PartyMember)->sheet_page   = 0x1D;
    SELF(PartyMember)->sheet_row    = 0;
    SELF(PartyMember)->active_flags = 0x84;
    SELF(PartyMember)->clut_select  = 0xB4;
    SELF(PartyMember)->palette_8bit = 0;
    work                            = SELF(PartyMember);
    work->rotation                  = 0;
    work->script_section.value      = 0;
    SELF(PartyMember)->mirror       = 0;
    Script_Select(5);
    SND_SEPlay((SELF(PartyMember)->timer & 0x1) | 0x100);
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF6A4 */
MATCH static void BMagic_MainCannonBlastPlay(void) {
    if (Script_AnimStepLoop() != 0u) {
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    } else {
        Area_AddActor();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickDownAndClear.inc.c"

/* D_801EEC10 */
static const BMagicMainCannonStepHandlers s_BMagicMainCannonShellStepHandlers = {
    {BMagic_MainCannonShellAim, BMagic_MainCannonShellFly, Effect_End}
};
/* D_801EEC1C */
static const BMagicMainCannonStepHandlers s_BMagicMainCannonBlastStepHandlers = {
    {BMagic_MainCannonBlastStart, BMagic_MainCannonBlastPlay, Effect_TickDownAndClear}
};

/* D_801EF72C */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_MainCannonShellUpdate,
                                                                 BMagic_MainCannonBlastUpdate};
