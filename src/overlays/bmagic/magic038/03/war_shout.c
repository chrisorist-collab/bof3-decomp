/* magic038: one source file; the bytes show no boundary inside this image. */
#include "magic038_03.h"

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

static void BMagic_WarShoutStart(void);
static void BMagic_WarShoutRally(void);

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x152, {{BMagic_WarShoutStart, BMagic_WarShoutRally, Effect_StartOnZeroTick}}};

/* func_801EEC70 */
MATCH static void BMagic_WarShoutStart(void) {
    u16          i;
    u8           slot;
    PartyMember* task;
    PartyMember* work;
    u16*         dest;
    u16*         src;
    u16*         row_dest;
    u16*         row_src;

    Battle_CenterCamera();
    task              = SELF(PartyMember);
    task->param.timer = 0;
    task->pos.z.fixed += TO_COORD(0x200);
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < 16; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 89);
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].param.timer  = i;
        g_BattleEffects[slot].arg.count    = i * 8 + 1;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.timer += 1;
    }
    /* Copies the first two CLUTs of arena palette row 26 into the work copy as they are, then row 2 with STP set. */
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < 16; i++) {
        dest[i]      = src[i];
        dest[i + 16] = src[i + 16];
    }
    i        = 0;
    row_dest = g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW];
    row_src  = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW];
    for (; i < 16; i++) {
        row_dest[i] = row_src[i] | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW][0];
    g_GfxPalettePending                           = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EEE14 */
MATCH static void BMagic_WarShoutRally(void) {
    u8           i;
    u8           slot;
    PartyMember* work;

    if (SELF(PartyMember)->param.timer == 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            for (i = 0; i < 8; i++) {
                if (!Battle_SlotIsBlocked((u8)(i + BATTLE_PARTY_CHARACTERS_COUNT))) {
                    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 89);
                    work                               = SELF(PartyMember);
                    g_BattleEffects[slot].header.mode  = 1;
                    g_BattleEffects[slot].sub.vars     = i;
                    g_BattleEffects[slot].pick.vars    = 2;
                    g_BattleEffects[slot].target.party = work;
                    g_BattleEffects[slot].pos.x        = g_BattleEnemyBattlers[i].pos.x;
                    g_BattleEffects[slot].pos.y        = g_BattleEnemyBattlers[i].pos.y;
                    g_BattleEffects[slot].pos.z        = g_BattleEnemyBattlers[i].pos.z;
                    SELF(PartyMember)->param.timer += 1;
                }
            }
        } else {
            for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
                if (!Battle_SlotIsBlocked(i)) {
                    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 89);
                    work                               = SELF(PartyMember);
                    g_BattleEffects[slot].header.mode  = 1;
                    g_BattleEffects[slot].pick.vars    = 2;
                    g_BattleEffects[slot].sub.vars     = i;
                    g_BattleEffects[slot].target.party = work;
                    g_BattleEffects[slot].pos.x        = g_Game.members[i].pos.x;
                    g_BattleEffects[slot].pos.y        = g_Game.members[i].pos.y;
                    g_BattleEffects[slot].pos.z        = g_Game.members[i].pos.z;
                    SELF(PartyMember)->param.timer += 1;
                }
            }
        }
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EF0D0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF114 */
MATCH void BMagic_WarShoutMoteUpdate(void) {
    BMAGIC_DISPATCH_SCRIPT_GRID(g_BMagicWarShoutMoteStepHandlers);
}

/* func_801EF1AC */
MATCH void BMagic_WarShoutMoteAppear(void) {
    u8           timer;
    s8           tint;
    PartyMember* work;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->vars[0]  = 0;
        SELF(PartyMember)->vars[2]  = 0;
        g_ScratchPad.cells.words[0] = (SELF(PartyMember)->vars[0] & 0x7F) << 5;
        SELF(PartyMember)->pos.x.fixed =
            g_BattleEffectBattler->pos.x.fixed + FIXED_MUL(rsin(g_ScratchPad.cells.words[0]), 0x40000);
        SELF(PartyMember)->pos.y.fixed =
            g_BattleEffectBattler->pos.y.fixed + FIXED_MUL(rcos(g_ScratchPad.cells.words[0]), 0x40000);
        g_ScratchPad.cells.words[0] = (SELF(PartyMember)->vars[2] & 0x3F) << 6;
        SELF(PartyMember)->pos.z.fixed =
            g_BattleEffectBattler->pos.z.fixed + FIXED_MUL(rsin(g_ScratchPad.cells.words[0]), 0x800000);
        SELF(PartyMember)->sheet_page   = 29;
        SELF(PartyMember)->sheet_row    = 0;
        SELF(PartyMember)->clut_select  = 32;
        SELF(PartyMember)->palette_8bit = 0;
        SELF(PartyMember)->active_flags = 0;
        SELF(PartyMember)->header.flags |= 0x20;
        SELF(PartyMember)->tint.rgb.flags = 1;
        tint                              = -0x80;
        SELF(PartyMember)->tint.rgb.r     = tint;
        SELF(PartyMember)->tint.rgb.g     = tint;
        SELF(PartyMember)->tint.rgb.b     = tint;
        SELF(PartyMember)->mirror         = 0;
        SELF(PartyMember)->draw_layer     = 4;
        work                              = SELF(PartyMember);
        work->rotation                    = 0;
        work->script_section.value        = 0;
        Script_Select(g_BMagicWarShoutMoteScripts[SELF(PartyMember)->param.timer]);
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF3BC */
MATCH void BMagic_WarShoutMoteRise(void) {
    PartyMember* member;

    Script_AnimStepLoop();
    SELF(PartyMember)->tint.rgb.r += 4;
    SELF(PartyMember)->tint.rgb.g += 4;
    SELF(PartyMember)->tint.rgb.b += 4;
    member                      = SELF(PartyMember);
    g_ScratchPad.cells.words[0] = (++member->vars[0] & 0x7F) << 5;
    SELF(PartyMember)->pos.x.fixed =
        g_BattleEffectBattler->pos.x.fixed + FIXED_MUL(rsin(g_ScratchPad.cells.words[0]), 0x20000);
    SELF(PartyMember)->pos.y.fixed =
        g_BattleEffectBattler->pos.y.fixed + FIXED_MUL(rcos(g_ScratchPad.cells.words[0]), 0x20000);
    member                      = SELF(PartyMember);
    g_ScratchPad.cells.words[0] = (++member->vars[2] & 0x3F) << 6;
    g_ScratchPad.cells.words[1] = 0x800;
    SELF(PartyMember)->pos.z.fixed =
        g_BattleEffectBattler->pos.z.fixed + rsin(g_ScratchPad.cells.words[0]) * g_ScratchPad.cells.words[1];
    if ((s8)SELF(PartyMember)->tint.rgb.r == -0x40) {
        SELF(PartyMember)->header.flags &= 0xDF;
        SELF(PartyMember)->tint.rgb.flags = 0;
        SELF(PartyMember)->tint.rgb.r     = 0;
        SELF(PartyMember)->tint.rgb.g     = 0;
        SELF(PartyMember)->tint.rgb.b     = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Circles the effect round the battler on its two counters, bobbing it by a radius of 0x800, and at the 256th step darkens it and advances the step. */
/* func_801EF590 */
MATCH void BMagic_WarShoutMoteCircle(void) {
    PartyMember* member;
    s8           tint;

    Script_AnimStepLoop();
    member                      = SELF(PartyMember);
    g_ScratchPad.cells.words[0] = (++member->vars[0] & 0x7F) << 5;
    SELF(PartyMember)->pos.x.fixed =
        g_BattleEffectBattler->pos.x.fixed + FIXED_MUL(rsin(g_ScratchPad.cells.words[0]), 0x20000);
    SELF(PartyMember)->pos.y.fixed =
        g_BattleEffectBattler->pos.y.fixed + FIXED_MUL(rcos(g_ScratchPad.cells.words[0]), 0x20000);
    member                      = SELF(PartyMember);
    g_ScratchPad.cells.words[0] = (++member->vars[2] & 0x3F) << 6;
    g_ScratchPad.cells.words[1] = 0x800;
    SELF(PartyMember)->pos.z.fixed =
        g_BattleEffectBattler->pos.z.fixed + rsin(g_ScratchPad.cells.words[0]) * g_ScratchPad.cells.words[1];
    if (SELF(PartyMember)->vars[0] == 0x100) {
        SELF(PartyMember)->header.flags |= 0x20;
        SELF(PartyMember)->tint.rgb.flags = 1;
        tint                              = -0x40;
        SELF(PartyMember)->tint.rgb.r     = tint;
        SELF(PartyMember)->tint.rgb.g     = tint;
        SELF(PartyMember)->tint.rgb.b     = tint;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF710 */
MATCH void BMagic_WarShoutMoteFade(void) {
    PartyMember* member;
    s8           tint = -0x80;

    SELF(PartyMember)->tint.rgb.r -= 4;
    SELF(PartyMember)->tint.rgb.g -= 4;
    SELF(PartyMember)->tint.rgb.b -= 4;
    Script_AnimStepLoop();
    member                      = SELF(PartyMember);
    g_ScratchPad.cells.words[0] = (++member->vars[0] & 0x7F) << 5;
    SELF(PartyMember)->pos.x.fixed =
        g_BattleEffectBattler->pos.x.fixed + FIXED_MUL(rsin(g_ScratchPad.cells.words[0]), 0x20000);
    SELF(PartyMember)->pos.y.fixed =
        g_BattleEffectBattler->pos.y.fixed + FIXED_MUL(rcos(g_ScratchPad.cells.words[0]), 0x20000);
    member                      = SELF(PartyMember);
    g_ScratchPad.cells.words[0] = (++member->vars[2] & 0x3F) << 6;
    g_ScratchPad.cells.words[1] = 0x800;
    SELF(PartyMember)->pos.z.fixed =
        g_BattleEffectBattler->pos.z.fixed + rsin(g_ScratchPad.cells.words[0]) * g_ScratchPad.cells.words[1];
    SELF(PartyMember)->tint.rgb.r = tint;
    SELF(PartyMember)->header.step += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickDownAndClear.inc.c"

/* func_801EF8B8 */
MATCH void BMagic_WarShoutSlotUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicWarShoutSlotStepHandlers, step, g_Self);
}

#include "overlays/bmagic/shared/Effect_QueueEntry.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnZeroTick.inc.c"
