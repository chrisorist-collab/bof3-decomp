#include "magic169_03.h"

static void BMagic_BenedictionDrawHalo(void);
static void BMagic_BenedictionMemberUpdate(void);
static void BMagic_DrawRingQuads(void);
static void BMagic_DrawRingTriangles(void);

/* func_801EEC38 */
MATCH static void BMagic_BenedictionTask(void) {
    BMagicBenedictionStepHandlers handlers;
    PartyMember*                  saved_task;
    PartyMember*                  saved_battler;
    u8                            i;

    handlers = g_BMagicBenedictionStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.mode);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.mode != 0) {
        Battle_ProjectRange();
        BMagic_BenedictionDrawHalo();
    }
    BMAGIC_RUN_EFFECT_SLOTS(BMAGIC_EFFECT_SLOTS, BMagic_BenedictionMemberUpdate);
}

/* func_801EED8C */
MATCH void BMagic_BenedictionStart(void) {
    u16* src;
    u16* dest;
    u16  i;

    BMAGIC_CLEAR_EFFECTS(i);
    Battle_CenterCamera();
    SELF(PartyMember)->pos.z.fixed += TO_COORD(192);
    BMAGIC_BRIGHTEN_PALETTE_ROW(dest, src, i);
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][0];
    g_GfxPalettePending                             = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EEEB0 */
MATCH void BMagic_BenedictionSpawn(void) {
    u8           i;
    u8           row = 0;
    u32          slot;
    PartyMember* work;

    if (++SELF(PartyMember)->arg.count == 16) {
        if (g_Battle.target_selector & BATTLE_TARGET_PARTY_SIDE) {
            i = 0;
            if (g_Battle.party_count != 0) {
                do {
                    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 8) & BYTE_MASK;
                    work                               = SELF(PartyMember);
                    g_BattleEffects[slot].header.mode  = 0;
                    g_BattleEffects[slot].pick.battler = i;
                    g_BattleEffects[slot].arg.count    = row * 0x28 + 1;
                    g_BattleEffects[slot].target.party = work;
                    SELF(PartyMember)->param.timer += 1;
                    row++, i++;
                } while (i < g_Battle.party_count);
            }
        }
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEFE0 */
MATCH void BMagic_BenedictionWait(void) {
    u8 timer;

    if (SELF(PartyMember)->param.timer == 0) {
        timer                        = SELF(PartyMember)->arg.count - 1;
        SELF(PartyMember)->arg.count = timer;
        if (!(timer & BYTE_MASK)) {
            SELF(PartyMember)->header.mode += 1;
        }
    }
}

/* Shared code, placed here for link order. */
#include "shared/Effect_StartPlaying.inc.c"

/* func_801EF070 */
MATCH static void BMagic_BenedictionDrawHalo(void) {
    POLY_FT4* prim;
    s16*      shade;
    s32       tpage;
    s16       x;
    s16       y;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 1, sizeof(DR_MODE));
    shade  = &g_ScratchPad.cells.halves[3];
    prim   = GFX_CURSOR(POLY_FT4);
    *shade = SELF(PartyMember)->arg.count * 8;
    x      = SELF(PartyMember)->screen_x.value;
    y      = SELF(PartyMember)->screen_y.value;
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, x - 0x38, y - 0x60, x + 0x38, y - 0x60, x - 0x38, y, x + 0x38, y);
    prim->tpage = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 832, 256);
    prim->clut  = GetClut(0, 506);
    setUVWH(prim, 8, 8, 112, 96);
    setRGB0(prim, *shade, *shade, *shade);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 1, sizeof(POLY_FT4));
}

/* func_801EF210 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF254 */
MATCH void BMagic_BenedictionRunStep(void) {
    BMagicBenedictionSequenceStepHandlers handlers;

    BMAGIC_DISPATCH_STEP_HANDLERS(g_BMagicBenedictionRunStepHandlers, header.step);
}

/* func_801EF2CC */
MATCH void BMagic_BenedictionChildStart(void) {
    u8           count;
    u8           i;
    u8           slot;
    PartyMember* actor;
    PartyMember* work;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        actor                     = &g_Game.members[SELF(PartyMember)->pick.battler];
        SELF(PartyMember)->facing = actor->facing;
        WorldPos_Copy(&SELF(PartyMember)->pos, &actor->pos);
        SELF(PartyMember)->param.timer = 0;
        SELF(PartyMember)->arg.count   = 8;
        SELF(PartyMember)->timer       = 0;
        SELF(PartyMember)->header.step += 1;
        i = 0;
        do {
            slot = BMagic_AllocEffect();
            if (slot != GAME_NONE) {
                work                                   = SELF(PartyMember);
                BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
                BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;
                BMAGIC_EFFECT_SLOTS[slot].arg.count    = ((i & BYTE_MASK) >> 2) + 0x10;
                BMAGIC_EFFECT_SLOTS[slot].target.party = work;
                SELF(PartyMember)->param.timer += 1;
            }
            i++;
        } while (i < 24);
    }
}

/* func_801EF444 */
MATCH void BMagic_BenedictionMemberFadeStart(void) {
    PartyMember* battler;
    u8           timer;
    PartyMember* work;

    work            = SELF(PartyMember);
    timer           = work->arg.count - 1;
    work->arg.count = timer;
    battler         = &g_Game.members[work->pick.battler];
    if (!(timer & BYTE_MASK)) {
        GFX_PaletteFreeFadeTarget(battler);
        SELF(PartyMember)->timer     = GFX_PaletteAllocFade(battler, 0, 0, 0, 1);
        SELF(PartyMember)->arg.count = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF4FC */
MATCH void BMagic_BenedictionMemberFadeUp(void) {
    s32 cue;

    g_PaletteFades[SELF(PartyMember)->timer].offset.r++;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g++;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b++;
    if (--SELF(PartyMember)->arg.count == 0) {
        cue = EMI_SE_ID(SND_BANK_COMMON, 0x02);
        if (SELF(PartyMember)->pick.battler & 0x1) {
            cue = EMI_SE_ID(SND_BANK_COMMON, 0x01);
        }
        SND_SEQueueSelection(cue);
        SELF(PartyMember)->header.step++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_NextStepUnderTickLimit.inc.c"

/* Darkens the palette fade row the effect timer indexes and, when its wait runs out, frees the battler byte 0x04 names and tells the battle UI. */
/* func_801EF688 */
MATCH void BMagic_BenedictionChildFade(void) {
    u8           count;
    u8           unk04;
    PartyMember* battler;

    unk04 = SELF(PartyMember)->pick.battler;
    g_PaletteFades[SELF(PartyMember)->timer].offset.r--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b--;
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    battler                      = &g_Game.members[unk04];
    if (!(count & BYTE_MASK)) {
        GFX_PaletteFreeFadeTarget(battler);
        Battle_FadePoisonedBattler(SELF(PartyMember)->pick.battler);
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF7D0 */
MATCH void BMagic_BenedictionMemberEnd(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        if (Battle_SlotIsBlocked(SELF(PartyMember)->pick.battler) & BYTE_MASK) {
            Battle_MarkDamaged(SELF(PartyMember)->pick.battler);
        }
        Effect_Reset();
    }
}

/* func_801EF860 */
MATCH static void BMagic_BenedictionMemberUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicBenedictionMemberModeHandlers, mode, g_Self);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_DrawRings.inc.c"

/* func_801EFA18 */
MATCH void BMagic_BenedictionMoteLaunch(void) {
    s32  phase;
    s32  speed;
    s16* angle_cell;
    u8   count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        SELF(PartyMember)->vars[0] = 8;
        angle_cell                 = &g_ScratchPad.cells.halves[2];
        phase                      = SELF(PartyMember)->param.timer & 0xF;
        *angle_cell                = phase << 8;
        SELF(PartyMember)->pos.x.fixed =
            g_BattleEffectBattler->pos.x.fixed + rsin(*angle_cell) * SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed =
            g_BattleEffectBattler->pos.y.fixed + rcos(*angle_cell) * SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + 0x800000;
        speed                          = ((RANDOM_MASK(3)) << 20) + 0x200000;
        SELF(PartyMember)->vars[2]     = speed;
        SELF(PartyMember)->vars[5]     = speed / 16;
        SELF(PartyMember)->tint.rgb.r  = (RANDOM_MASK(7)) + 6;
        SELF(PartyMember)->tint.rgb.g  = (RANDOM_MASK(7)) + 6;
        SELF(PartyMember)->tint.rgb.b  = (RANDOM_MASK(7)) + 6;
        SELF(PartyMember)->arg.count   = 0;
        SELF(PartyMember)->timer       = 16;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EFBC4 */
/* func_801EFCF4 */
#include "overlays/bmagic/shared/BMagic_RingSpread.inc.c"

/* func_801EFCF4 */

/* func_801F0368 */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F03CC */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"
