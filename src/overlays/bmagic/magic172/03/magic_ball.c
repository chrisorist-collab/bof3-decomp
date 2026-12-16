/* magic172: one source file; the bytes show no boundary inside this image. */
#include "magic172_03.h"

#define BMAGIC_MAGIC_BALL_CORE_STEP_COUNT  5
#define BMAGIC_MAGIC_BALL_TRAIL_STEP_COUNT 3

static PORT(const) Callback s_BMagicMagicBallCoreStepHandlers[BMAGIC_MAGIC_BALL_CORE_STEP_COUNT];
static PORT(const) Callback s_BMagicMagicBallTrailStepHandlers[BMAGIC_MAGIC_BALL_TRAIL_STEP_COUNT];

static void BMagic_MagicBallInit(void);
static void BMagic_MagicBallDrawBoltWide(s32 angle, s32 spread);
static void BMagic_MagicBallDrawBoltNarrow(s32 angle, s32 spread);
static void BMagic_MagicBallDrawDisc(void);
static void BMagic_MagicBallDrawRing(void);
static void BMagic_MagicBallDrawWaveInner(void);
static void BMagic_MagicBallDrawWaveOuter(void);
static void BMagic_MagicBallDrawTrail(void);

/* func_801EEC04 */
MATCH static void BMagic_MagicBallUpdate(void) {
    Callback handlers[BMAGIC_TASK_PAIR_COUNT] = {BMagic_MagicBallInit, Effect_MarkDamagedOnZeroTick};

    SYS_DISPATCH_TASK(handlers, mode, g_Self);
}

/* func_801EEC5C */
MATCH static void BMagic_MagicBallInit(void) {
    PartyMember* work;
    PartyMember* target;
    u8           slot;
    u32          first_slot;
    u32          i;

    SELF(PartyMember)->facing      = g_BattleEffectBattler->facing;
    SELF(PartyMember)->pos.x       = g_BattleEffectBattler->pos.x;
    SELF(PartyMember)->pos.y       = g_BattleEffectBattler->pos.y;
    SELF(PartyMember)->pos.z       = g_BattleEffectBattler->pos.z;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    first_slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_MAGIC_BALL) & BYTE_MASK;
    work       = SELF(PartyMember);
    g_BattleEffects[first_slot].header.mode  = 0;
    g_BattleEffects[first_slot].target.party = work;
    SELF(PartyMember)->param.timer += 1;
    i = 0;
    do {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_MAGIC_BALL);
        target                             = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].pick.variant = first_slot;
        g_BattleEffects[slot].arg.count    = i + 1;
        g_BattleEffects[slot].param.timer  = i;
        g_BattleEffects[slot].target.party = target;
        SELF(PartyMember)->param.timer += 1;
        i++;
    } while (i < 8);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEE38 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEE7C */
MATCH static void BMagic_MagicBallCoreUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicMagicBallCoreStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        switch (SELF(PartyMember)->header.step) {
            /* FAKE: retail compare tree needs a third case below 2 on the default body; the bytes do not say which step. */
            case 1:
            default:
                Battle_ProjectRange();
                BMagic_MagicBallDrawBoltWide(RANDOM_MASK(0x1FF), 3);
                BMagic_MagicBallDrawBoltNarrow(RANDOM_MASK(0x1FF) + 0x333, 3);
                BMagic_MagicBallDrawBoltWide(RANDOM_MASK(0x1FF) + 0x666, 3);
                BMagic_MagicBallDrawBoltNarrow(RANDOM_MASK(0x1FF) + 0x999, 3);
                BMagic_MagicBallDrawBoltWide(RANDOM_MASK(0x1FF) + 0xCCC, 3);
                BMagic_MagicBallDrawDisc();
                BMagic_MagicBallDrawRing();
                break;
            case 2:
                Battle_ProjectRange();
                BMagic_MagicBallDrawBoltWide(RANDOM_MASK(0x1FF), 7);
                BMagic_MagicBallDrawBoltNarrow(RANDOM_MASK(0x1FF) + 0x333, 7);
                BMagic_MagicBallDrawBoltWide(RANDOM_MASK(0x1FF) + 0x666, 7);
                BMagic_MagicBallDrawBoltNarrow(RANDOM_MASK(0x1FF) + 0x999, 7);
                BMagic_MagicBallDrawBoltWide(RANDOM_MASK(0x1FF) + 0xCCC, 7);
                BMagic_MagicBallDrawBoltWide(RANDOM_MASK(0x1FF) + 0x400, 15);
                BMagic_MagicBallDrawBoltWide(RANDOM_MASK(0x1FF) + 0x800, 15);
                BMagic_MagicBallDrawBoltWide(RANDOM_MASK(0x1FF) + 0xC14, 15);
                BMagic_MagicBallDrawDisc();
                BMagic_MagicBallDrawRing();
                BMagic_MagicBallDrawWaveInner();
                BMagic_MagicBallDrawWaveOuter();
                break;
            case 3:
                Battle_ProjectRange();
                BMagic_MagicBallDrawWaveInner();
                BMagic_MagicBallDrawWaveOuter();
                break;
            case 4:
                Battle_ProjectRange();
                BMagic_MagicBallDrawBoltWide(RANDOM_MASK(0x1FF), 3);
                BMagic_MagicBallDrawBoltNarrow(RANDOM_MASK(0x1FF) + 0x333, 3);
                BMagic_MagicBallDrawBoltWide(RANDOM_MASK(0x1FF) + 0x666, 3);
                BMagic_MagicBallDrawBoltNarrow(RANDOM_MASK(0x1FF) + 0x999, 3);
                BMagic_MagicBallDrawBoltWide(RANDOM_MASK(0x1FF) + 0xCCC, 3);
                BMagic_MagicBallDrawBoltWide(RANDOM_MASK(0x1FF) + 0x400, 7);
                BMagic_MagicBallDrawBoltWide(RANDOM_MASK(0x1FF) + 0x800, 7);
                BMagic_MagicBallDrawBoltWide(RANDOM_MASK(0x1FF) + 0xC14, 7);
                break;
        }
    }
}

/* func_801EF158 */
MATCH static void BMagic_MagicBallCorePlace(void) {
    PartyMember* actor;
    PartyMember* member;
    s32          angle;

    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + 0x800000;
    actor                          = g_Battle.selected_actor;
    angle                          = ratan2(actor->pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                            actor->pos.y.fixed - SELF(PartyMember)->pos.y.fixed);
    member                         = SELF(PartyMember);
    member->param.timer            = 0;
    member->vars[0]                = angle;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF210 */
MATCH static void BMagic_MagicBallCoreFly(void) {
    VECTOR       pos;
    PartyMember* actor;
    s32          diff;
    u8           count;

    count = SELF(PartyMember)->arg.count;
    if (count < 16) {
        SELF(PartyMember)->arg.count = count + 4;
    }
    actor = g_Battle.selected_actor;
    setVector(&pos, (actor->pos.x.fixed >> 9) - AREA_CELL_ORIGIN, (actor->pos.y.fixed >> 9) - AREA_CELL_ORIGIN,
              (actor->pos.z.fixed + TO_COORD(256)) >> 17);
    Battle_StepRangeToward(pos, 0x40);
    SELF(PartyMember)->vars[1] = SELF(PartyMember)->vars[0];
    SELF(PartyMember)->vars[0] = ratan2(actor->pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                        actor->pos.y.fixed - SELF(PartyMember)->pos.y.fixed);
    if (Battle_IsInRange((BattleRange*)actor, 0x8000) == 0) {
        diff = (SELF(PartyMember)->vars[1] & ANGLE_MASK) - (SELF(PartyMember)->vars[0] & ANGLE_MASK);
        SELF(PartyMember)->vars[1] = diff;
        if (diff < 0) {
            SELF(PartyMember)->vars[1] = ~diff + 1;
        }
        if ((u32)(SELF(PartyMember)->vars[1] - 0x601) >= 0x3FF) {
            return;
        }
    }
    Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
    SELF(PartyMember)->arg.count = 16;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF3A4 */
MATCH static void BMagic_MagicBallCoreBurst(void) {
    u8 counter;
    u8 timer;

    SELF(PartyMember)->param.timer += 2;
    timer = SELF(PartyMember)->timer;
    if (timer < 16U) {
        SELF(PartyMember)->timer = timer + 2;
    }
    counter                      = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = counter;
    if (!(counter & BYTE_MASK)) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF430 */
MATCH static void BMagic_MagicBallCoreFade(void) {
    u8 timer_next;

    SELF(PartyMember)->param.timer += 4;
    timer_next               = SELF(PartyMember)->timer - 2;
    SELF(PartyMember)->timer = timer_next;
    if (!(timer_next & BYTE_MASK)) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 2));
        SELF(PartyMember)->arg.count = 0x10;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

/* func_801EF518 */
MATCH static void BMagic_MagicBallTrailUpdate(void) {
    s_BMagicMagicBallTrailStepHandlers[SELF(PartyMember)->header.step]();
    if (SELF(PartyMember)->header.flags & SELF(PartyMember)->header.step) {
        Battle_ProjectRange();
        BMagic_MagicBallDrawTrail();
    }
}

/* func_801EF590 */
MATCH static void BMagic_MagicBallTrailPlace(void) {
    PartyMember* actor;
    PartyMember* member;
    s32          angle;

    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + 0x800000;
        actor                          = g_Battle.selected_actor;
        angle                          = ratan2(actor->pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                                actor->pos.y.fixed - SELF(PartyMember)->pos.y.fixed);
        member                         = SELF(PartyMember);
        member->arg.count              = 0;
        member->vars[0]                = angle;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF650 */
MATCH static void BMagic_MagicBallTrailFly(void) {
    PartyMember* actor;
    VECTOR       pos;

    if (SELF(PartyMember)->arg.count < 0x10) {
        SELF(PartyMember)->arg.count += 4;
    }
    actor = g_Battle.selected_actor;
    setVector(&pos, (actor->pos.x.fixed >> 9) - AREA_CELL_ORIGIN, (actor->pos.y.fixed >> 9) - AREA_CELL_ORIGIN,
              (actor->pos.z.fixed + TO_COORD(256)) >> 17);
    Battle_StepRangeToward(pos, 0x40);
    SELF(PartyMember)->vars[1] = SELF(PartyMember)->vars[0];
    SELF(PartyMember)->vars[0] = ratan2(actor->pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                        actor->pos.y.fixed - SELF(PartyMember)->pos.y.fixed);
    if (g_BattleEffects[SELF(PartyMember)->pick.variant].header.step == 2) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickOnTimerNegative.inc.c"

/* func_801EF7CC */
MATCH static void BMagic_MagicBallDrawDisc(void) {
    POLY_G3* prim;
    u16      x;
    u16      y;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    g_ScratchPad.cells.halves[2] = 0;
    g_ScratchPad.cells.halves[0] = 16;
    x                            = SELF(PartyMember)->screen_x.value;
    y                            = SELF(PartyMember)->screen_y.value;
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count * 12;
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->arg.count * 2;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->arg.count * 2;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->arg.count * 14;
    for (i = 0; i < 16; i++) {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY2(prim, x, y, x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
               y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
        g_ScratchPad.cells.halves[2] = (i + 1) << 8;
        prim->x2                     = x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y2                     = y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G3));
    }
}

/* func_801EFA2C */
MATCH static void BMagic_MagicBallDrawRing(void) {
    POLY_G4* prim;
    u16      x;
    u16      y;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    g_ScratchPad.cells.halves[2] = 0;
    g_ScratchPad.cells.halves[0] = 16;
    g_ScratchPad.cells.halves[1] = 24;
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->arg.count * 14;
    x                            = SELF(PartyMember)->screen_x.value;
    y                            = SELF(PartyMember)->screen_y.value;
    for (i = 0; i < 16; i++) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
               y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
        prim->x2                     = x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        prim->y2                     = y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        g_ScratchPad.cells.halves[2] = (i + 1) << 8;
        prim->x1                     = x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y1                     = y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->x3                     = x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        prim->y3                     = y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    }
}

/* func_801EFD04 */
MATCH static void BMagic_MagicBallDrawWaveInner(void) {
    POLY_G4* prim;
    u16      x;
    u16      y;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    g_ScratchPad.cells.halves[2] = 0;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->param.timer;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->param.timer * 2;
    g_ScratchPad.cells.halves[4] = 1;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->timer * 6;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->timer * 8;
    x                            = SELF(PartyMember)->screen_x.value;
    y                            = SELF(PartyMember)->screen_y.value;
    for (i = 0; i < 16; i++) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
               y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
        prim->x2                     = x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        prim->y2                     = y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        g_ScratchPad.cells.halves[2] = (i + 1) << 8;
        prim->x1                     = x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y1                     = y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->x3                     = x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        prim->y3                     = y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB3(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    }
}

/* func_801EFFE8 */
MATCH static void BMagic_MagicBallDrawWaveOuter(void) {
    POLY_G4* prim;
    u16      x;
    u16      y;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    g_ScratchPad.cells.halves[2] = 0;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->param.timer * 2;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->param.timer * 4;
    g_ScratchPad.cells.halves[4] = 1;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->timer * 5;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->timer * 8;
    x                            = SELF(PartyMember)->screen_x.value;
    y                            = SELF(PartyMember)->screen_y.value;
    for (i = 0; i < 16; i++) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
               y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
        prim->x2                     = x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        prim->y2                     = y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        g_ScratchPad.cells.halves[2] = (i + 1) << 8;
        prim->x1                     = x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y1                     = y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->x3                     = x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        prim->y3                     = y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    }
}

/* func_801F02C8 */
MATCH static void BMagic_MagicBallDrawBoltWide(s32 angle, s32 spread) {
    LINE_G2* prim;
    u16      x;
    u16      y;
    s32      i;
    s32      sine;
    s32      tpage;

    MAGIC172_DRAW_JAGGED_LINE(angle, spread, 0x7F, 12, 16);
}

/* func_801F05E8 */
MATCH static void BMagic_MagicBallDrawBoltNarrow(s32 angle, s32 spread) {
    LINE_G2* prim;
    u16      x;
    u16      y;
    s32      i;
    s32      sine;
    s32      tpage;

    MAGIC172_DRAW_JAGGED_LINE(angle, spread, 0x3F, 8, 12);
}

/* func_801F0908 */
MATCH static void BMagic_MagicBallDrawTrail(void) {
    POLY_G3* prim;
    u16      x;
    u16      y;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    g_ScratchPad.cells.halves[2] = 0;
    g_ScratchPad.cells.halves[0] = 24;
    x                            = SELF(PartyMember)->screen_x.value;
    y                            = SELF(PartyMember)->screen_y.value;
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count * SELF(PartyMember)->param.timer;
    g_ScratchPad.cells.halves[4] =
        SELF(PartyMember)->arg.count * g_BMagicMagicBallTrailTints[SELF(PartyMember)->param.timer].r;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[6] =
        SELF(PartyMember)->arg.count * g_BMagicMagicBallTrailTints[SELF(PartyMember)->param.timer].b;
    for (i = 0; i < 16; i++) {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY2(prim, x, y, x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
               y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
        g_ScratchPad.cells.halves[2] = (i + 1) << 8;
        prim->x2                     = x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y2                     = y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G3));
    }
}

/* D_801F0B74 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_MagicBallCoreUpdate,
                                                                 BMagic_MagicBallTrailUpdate};

/* D_801F0B7C */
static PORT(const) Callback s_BMagicMagicBallCoreStepHandlers[BMAGIC_MAGIC_BALL_CORE_STEP_COUNT] = {
    BMagic_MagicBallCorePlace, BMagic_MagicBallCoreFly, BMagic_MagicBallCoreBurst, BMagic_MagicBallCoreFade,
    Effect_TickOnTimerZero};
/* D_801F0B90 */
static PORT(const) Callback s_BMagicMagicBallTrailStepHandlers[BMAGIC_MAGIC_BALL_TRAIL_STEP_COUNT] = {
    BMagic_MagicBallTrailPlace, BMagic_MagicBallTrailFly, Effect_TickOnTimerNegative};

/* D_801F0B9C */
BMagicTint g_BMagicMagicBallTrailTints[BMAGIC_MAGIC_BALL_TRAIL_TINT_COUNT] = {
    {5, 8},
    {5, 7},
    {4, 6},
    {4, 5},
    {3, 4},
    {3, 3},
    {2, 2},
    {1, 1}
};
