/* magic225: one source file; the bytes show no boundary inside this image. */
#include "hooks/viewport.h"
#include "magic225_03.h"

static void BMagic_TemptationSlotUpdate(void);
static void BMagic_TemptationDrawFlash(void);

/* func_801EEC14 */
MATCH static void BMagic_TemptationUpdate(void) {
    BMagicTemptationModeHandlers handlers = g_BMagicTemptationModeHandlers;
    PartyMember*                 saved_task;
    PartyMember*                 saved_battler;
    u8                           i;

    SYS_DISPATCH_BYTE(handlers.modes, SELF(PartyMember)->header.mode);

    BMAGIC_RUN_EFFECT_SLOTS(g_BMagicTemptationActors, BMagic_TemptationSlotUpdate);
}

/* func_801EED28 */
MATCH void BMagic_TemptationInit(void) {
    u16*         dest;
    u16*         src;
    u16*         row_dest;
    u16*         row_src;
    u16          i;
    u32          slot;
    PartyMember* work;

    BMAGIC_CLEAR_EFFECTS(i);
    Battle_CenterCamera();
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 24;
    SELF(PartyMember)->header.mode += 1;
    slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_TEMPTATION) & BYTE_MASK;
    work = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].target.party = work;
    SELF(PartyMember)->param.timer += 1;
    i        = 0;
    row_dest = g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW];
    row_src  = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW];
    dest     = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW];
    src      = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
    for (; i < AREA_PALETTE_COLORS; i++) {
        row_dest[i] = row_src[i];
        dest[i]     = src[i];
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
}

/* func_801EEE8C */
MATCH void BMagic_TemptationSpawnActors(void) {
    u8           count;
    u8           i;
    u8           slot;
    PartyMember* work;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        i = 0;
        do {
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
            slot = BMagic_AllocEffect();
            if (slot != GAME_NONE) {
                work                                   = SELF(PartyMember);
                BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
                BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;
                BMAGIC_EFFECT_SLOTS[slot].arg.count    = ((i & BYTE_MASK) * 4) + 8;
                BMAGIC_EFFECT_SLOTS[slot].target.party = work;
                SELF(PartyMember)->param.timer += 1;
            }
            i++;
        } while (i < 16);
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEF8C */
MATCH void BMagic_TemptationSpawnTargetEffects(void) {
    s32 i;
    s32 j;
    u8  slot;
    s32 battler;

    if (SELF(PartyMember)->param.timer == 0) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            i = 0;
            do {
                if (!(Battle_SlotIsBlocked((i + BATTLE_PARTY_CHARACTERS_COUNT) & BYTE_MASK) & BYTE_MASK)) {
                    j       = 0;
                    battler = i + BATTLE_PARTY_CHARACTERS_COUNT;
                    do {
                        if (Battle_TryStatChange(g_BattleStatChangeStats[j & BYTE_MASK], battler & BYTE_MASK) &
                            BYTE_MASK) {
                            slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 2);
                            if (slot != 0xFF) {
                                g_BattleEffects[slot].target.party = SELF(PartyMember);
                                g_BattleEffects[slot].pick.vars    = j + 4;
                                g_BattleEffects[slot].arg.count    = (j & BYTE_MASK) * 5 + 1;
                                g_BattleEffects[slot].param.timer  = battler;
                                g_BattleEffects[slot].timer        = (j & BYTE_MASK) * 12;
                                SELF(PartyMember)->param.timer += 1;
                            }
                        } else {
                            slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 2);
                            if (slot != 0xFF) {
                                g_BattleEffects[slot].target.party = SELF(PartyMember);
                                g_BattleEffects[slot].pick.vars    = 8;
                                g_BattleEffects[slot].arg.count    = (j & BYTE_MASK) * 5 + 1;
                                g_BattleEffects[slot].param.timer  = battler;
                                g_BattleEffects[slot].timer        = (j & BYTE_MASK) * 12;
                                SELF(PartyMember)->param.timer += 1;
                            }
                        }
                        j++;
                    } while ((u32)(j & BYTE_MASK) < 3);
                }
                i++;
            } while ((u32)(i & BYTE_MASK) < 8);
        } else {
            i = 0;
            do {
                if (!(Battle_SlotIsBlocked(i & BYTE_MASK) & BYTE_MASK)) {
                    j = 0;
                    do {
                        if (Battle_TryStatChange(g_BattleStatChangeStats[j & BYTE_MASK], i & BYTE_MASK) & BYTE_MASK) {
                            slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 2);
                            if (slot != 0xFF) {
                                g_BattleEffects[slot].target.party = SELF(PartyMember);
                                g_BattleEffects[slot].pick.vars    = j + 4;
                                g_BattleEffects[slot].arg.count    = (j & BYTE_MASK) * 5 + 1;
                                g_BattleEffects[slot].param.timer  = i;
                                g_BattleEffects[slot].timer        = (j & BYTE_MASK) * 12;
                                SELF(PartyMember)->param.timer += 1;
                            }
                        } else {
                            slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 2);
                            if (slot != 0xFF) {
                                g_BattleEffects[slot].target.party = SELF(PartyMember);
                                g_BattleEffects[slot].pick.vars    = 8;
                                g_BattleEffects[slot].arg.count    = (j & BYTE_MASK) * 5 + 1;
                                g_BattleEffects[slot].param.timer  = i;
                                g_BattleEffects[slot].timer        = (j & BYTE_MASK) * 12;
                                SELF(PartyMember)->param.timer += 1;
                            }
                        }
                        j++;
                    } while ((u32)(j & BYTE_MASK) < 3);
                }
                i++;
            } while ((u32)(i & BYTE_MASK) < BATTLE_PARTY_CHARACTERS_COUNT);
        }
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EF2D8 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_TemptationDrawGlow(s32 x, s32 y, s32 radius, s32 color);

/* func_801EF31C */
MATCH void BMagic_TemptationFlashUpdate(void) {
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(g_BMagicTemptationFlashStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        BMagic_TemptationDrawFlash();
        BMagic_TemptationDrawGlow(0x30, 0x10, 0x52, 0);
        BMagic_TemptationDrawGlow(0x12C, 0, 0x80, 1);
        BMagic_TemptationDrawGlow(0x40, 0xF0, 0x6C, 2);
        BMagic_TemptationDrawGlow(0x140, 0xF0, 0x5C, 3);
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EF404 */
MATCH void BMagic_TemptationFlashStart(void) {
    s32 i;

    BMAGIC_MARK_SELECTED_SIDE(2);
    if (g_Battle.encounter == BATTLE_ENC_MYRIA) {
        SELF(PartyMember)->draw_layer = 7;
    } else {
        SELF(PartyMember)->draw_layer = 3;
    }
    SELF(PartyMember)->param.timer = 1;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF578 */
MATCH void BMagic_TemptationFlashRise(void) {
    u8 timer_next;

    timer_next               = SELF(PartyMember)->timer + 2;
    SELF(PartyMember)->timer = timer_next;
    if ((timer_next & BYTE_MASK) == 0x10) {
        SELF(PartyMember)->param.timer = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpAndStep.inc.c"

/* func_801EF628 */
MATCH void BMagic_TemptationFlashWait(void) {
    if (g_BattleEffectBattler->param.timer < 2U) {
        SELF(PartyMember)->param.timer = 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF67C */
MATCH void BMagic_TemptationFlashEnd(void) {
    s32 i;

    if (SELF(PartyMember)->arg.count != 0) {
        SELF(PartyMember)->arg.count -= 2;
    }
    if (--SELF(PartyMember)->timer == 0) {
        BMAGIC_MARK_SELECTED_SIDE(4);
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* func_801EF7D4 */
MATCH static void BMagic_TemptationDrawGlow(s32 x, s32 y, s32 radius, s32 color) {
    POLY_G3* prim;
    POLY_G4* quad;
    s32      tpage;
    s32      i;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE((u8)SELF(PartyMember)->draw_layer, tpage);
    SPAD_WORDS[0] = (s16)radius;
    SPAD_WORDS[1] = (s16)radius + (s16)radius / 2;
    SPAD_WORDS[3] = SELF(PartyMember)->arg.count * 4;
    SPAD_WORDS[4] = g_BMagicTemptationGlowColors[color & BYTE_MASK].r * SELF(PartyMember)->arg.count;
    SPAD_WORDS[5] = g_BMagicTemptationGlowColors[color & BYTE_MASK].g * SELF(PartyMember)->arg.count;
    SPAD_WORDS[6] = g_BMagicTemptationGlowColors[color & BYTE_MASK].b * SELF(PartyMember)->arg.count;
    for (i = 0; (u32)(i & BYTE_MASK) < 32; i++) {
        prim = GFX_BeginPolyG3(1);
        setXY3(prim, x, y, x + FIXED_MUL(rsin((i & BYTE_MASK) << 7), SPAD_WORDS[0]),
               y + FIXED_MUL(rcos((i & BYTE_MASK) << 7), SPAD_WORDS[0]),
               x + FIXED_MUL(rsin(((i & BYTE_MASK) + 1) << 7), SPAD_WORDS[0]),
               y + FIXED_MUL(rcos(((i & BYTE_MASK) + 1) << 7), SPAD_WORDS[0]));
        setRGB0(prim, SPAD_WORDS[4], SPAD_WORDS[5], SPAD_WORDS[6]);
        setRGB1(prim, SPAD_WORDS[4], SPAD_WORDS[5], SPAD_WORDS[6]);
        setRGB2(prim, SPAD_WORDS[4], SPAD_WORDS[5], SPAD_WORDS[6]);
        GFX_AddPrim((u8)SELF(PartyMember)->draw_layer, sizeof(POLY_G3));
    }
    for (i = 0; (u32)(i & BYTE_MASK) < 32; i++) {
        quad = GFX_BeginPolyG4(1);
        setXY4(quad, x + FIXED_MUL(rsin((i & BYTE_MASK) << 7), SPAD_WORDS[1]),
               y + FIXED_MUL(rcos((i & BYTE_MASK) << 7), SPAD_WORDS[1]),
               x + FIXED_MUL(rsin(((i & BYTE_MASK) + 1) << 7), SPAD_WORDS[1]),
               y + FIXED_MUL(rcos(((i & BYTE_MASK) + 1) << 7), SPAD_WORDS[1]),
               x + FIXED_MUL(rsin((i & BYTE_MASK) << 7), SPAD_WORDS[0]),
               y + FIXED_MUL(rcos((i & BYTE_MASK) << 7), SPAD_WORDS[0]),
               x + FIXED_MUL(rsin(((i & BYTE_MASK) + 1) << 7), SPAD_WORDS[0]),
               y + FIXED_MUL(rcos(((i & BYTE_MASK) + 1) << 7), SPAD_WORDS[0]));
        setRGB0(quad, 1, 1, 1);
        setRGB1(quad, 1, 1, 1);
        setRGB2(quad, SPAD_WORDS[4], SPAD_WORDS[5], SPAD_WORDS[6]);
        setRGB3(quad, SPAD_WORDS[4], SPAD_WORDS[5], SPAD_WORDS[6]);
        GFX_AddPrim((u8)SELF(PartyMember)->draw_layer, sizeof(POLY_G4));
    }
}

/* func_801EFCA0 */
MATCH static void BMagic_TemptationDrawFlash(void) {
    POLY_F4*      prim;
    s32           tpage;
    volatile s32* shade;

    tpage = getTPage(TPAGE_DEPTH_4BIT, SELF(PartyMember)->param.timer, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE((u8)SELF(PartyMember)->draw_layer, tpage);
    prim = GFX_CURSOR(POLY_F4);
    SetPolyF4(prim);
    SetSemiTrans(prim, SELF(PartyMember)->param.timer);
    shade  = &g_ScratchPad.cells.words[3];
    *shade = SELF(PartyMember)->timer * 15 + 15;
    setXYWH(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_WIDTH() - 1, 239);
    setRGB0(prim, *shade, *shade, *shade);
    GFX_AddPrim((u8)SELF(PartyMember)->draw_layer, sizeof(POLY_F4));
}

/* func_801EFE0C */
MATCH static void BMagic_TemptationSlotUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicTemptationActorStepHandlers, mode, g_Self);
}

/* func_801EFE50 */
MATCH void BMagic_TemptationActorUpdate(void) {
    BMAGIC_DISPATCH_SCRIPT_GRID(g_BMagicTemptationActorStepHandlers + 1);
}

/* func_801EFEE8 */
MATCH void BMagic_TemptationActorPlace(void) {
    PartyMember* caster;
    PartyMember* member;
    PartyMember* battler;
    PartyMember* task;
    u8           timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        caster                     = g_BattleActiveActor;
        SELF(PartyMember)->facing  = caster->facing;
        SELF(PartyMember)->vars[0] = 0x10000;
        SELF(PartyMember)->vars[1] = 0;
        Effect_RotatePosition(SELF(PartyMember));
        member              = SELF(PartyMember);
        battler             = g_BattleEffectBattler;
        member->pos.x.fixed = caster->pos.x.fixed + member->vars[0];
        member->pos.y.fixed = caster->pos.y.fixed + member->vars[1];
        member->pos.z.fixed = caster->pos.z.fixed + TO_COORD(256);
        SELF(PartyMember)->vars[2] =
            ratan2(battler->pos.x.fixed - member->pos.x.fixed, battler->pos.y.fixed - member->pos.y.fixed);
        if (SELF(PartyMember)->param.timer & 1) {
            SELF(PartyMember)->vars[2] += RANDOM_MASK(0xFF);
        } else {
            SELF(PartyMember)->vars[2] -= RANDOM_MASK(0xFF);
        }
        SELF(PartyMember)->sheet_page           = 0x1D;
        SELF(PartyMember)->sheet_row            = 0x80;
        SELF(PartyMember)->scale.x              = 0x10000;
        SELF(PartyMember)->scale.y              = 0x10000;
        SELF(PartyMember)->scale_flag           = 2;
        SELF(PartyMember)->clut_select          = 2;
        SELF(PartyMember)->palette_8bit         = 1;
        SELF(PartyMember)->active_flags         = 0;
        SELF(PartyMember)->tint.rgb.flags       = 0;
        SELF(PartyMember)->tint.rgb.r           = 0;
        SELF(PartyMember)->tint.rgb.g           = 0;
        SELF(PartyMember)->tint.rgb.b           = 0;
        SELF(PartyMember)->mirror               = SELF(PartyMember)->facing & 1;
        SELF(PartyMember)->draw_layer           = 2;
        SELF(PartyMember)->script_section.value = 0;
        SELF(PartyMember)->rotation             = 1;
        Script_Select(0);
        task            = SELF(PartyMember);
        task->arg.count = 16;
        task->vars[0]   = 12;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0140 */
MATCH void BMagic_TemptationActorFly(void) {
    s32 value;

    Script_AnimStepLoop();
    SELF(PartyMember)->scale.x += 0x800;
    SELF(PartyMember)->scale.y += 0x800;
    SELF(PartyMember)->pos.x.fixed += rsin(SELF(PartyMember)->vars[2]) * SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed += rcos(SELF(PartyMember)->vars[2]) * SELF(PartyMember)->vars[0];
    if (g_FrameCount & 0x1) {
        value = SELF(PartyMember)->vars[0];
        if (value == 4) {
            SELF(PartyMember)->header.step += 1;
            return;
        }
        SELF(PartyMember)->vars[0] = value - 1;
    }
}

/* func_801F021C */
MATCH void BMagic_TemptationActorEnd(void) {
    Script_AnimStepLoop();
    SELF(PartyMember)->scale.x += 0x800;
    SELF(PartyMember)->scale.y += 0x800;
    SELF(PartyMember)->pos.x.fixed += rsin(SELF(PartyMember)->vars[2]) << 2;
    SELF(PartyMember)->pos.y.fixed += rcos(SELF(PartyMember)->vars[2]) << 2;
    if (--SELF(PartyMember)->arg.count == 0) {
        g_BattleEffectBattler->param.timer--;
        Actor_Clear();
    }
}

/* func_801F02D4 */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F0338 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"
