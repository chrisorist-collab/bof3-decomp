/* magic006: one source file; the bytes show no boundary inside this image. */
#include "magic006_03.h"

typedef StepHandlers6 BMagicMindSwordBladeStepHandlers;

typedef StepHandlers3 BMagicMindSwordSparkStepHandlers;

typedef StepHandlers4 BMagicMindSwordFlashStepHandlers;

static const BMagicMindSwordBladeStepHandlers s_BMagicMindSwordBladeStepHandlers;
static const BMagicMindSwordSparkStepHandlers s_BMagicMindSwordSparkStepHandlers;
static const BMagicMindSwordFlashStepHandlers s_BMagicMindSwordFlashStepHandlers;

static void BMagic_MindSwordStart(void);
static void BMagic_MindSwordSparkDraw(void);
static void BMagic_MindSwordFlashDraw(void);

/* func_801EEC38 */
MATCH static void BMagic_MindSwordTask(void) {
    BMagic_DispatchTaskPair(BMagic_MindSwordStart, Effect_MarkDamagedOnZeroTick);
}

/* func_801EEC90 */
MATCH static void BMagic_MindSwordStart(void) {
    u32 slot;
    s32 i;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < 4; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 83) & BYTE_MASK;
        g_BattleEffects[slot].target.party = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].param.timer  = i;
        g_BattleEffects[slot].arg.count    = i + 1;
        SELF(PartyMember)->param.timer += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEE04 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_MindSwordBladeDraw(void);
static void BMagic_MindSwordBladeDrawLead(void);

/* func_801EEE48 */
MATCH static void BMagic_MindSwordBladeUpdate(void) {
    BMagicMindSwordBladeStepHandlers handlers;

    handlers = s_BMagicMindSwordBladeStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Battle_ProjectRange();
        if (SELF(PartyMember)->param.timer != 0) {
            BMagic_MindSwordBladeDraw();
        } else {
            BMagic_MindSwordBladeDrawLead();
        }
    }
}

/* func_801EEF28 */
MATCH static void BMagic_MindSwordBladeAppear(void) {
    PartyMember* battler;
    u8           value;

    value                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = value;
    if (!(value & BYTE_MASK)) {
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + TO_COORD(128);
        Battle_ProjectRange();
        battler                    = g_Battle.selected_actor;
        SELF(PartyMember)->vars[0] = ratan2(battler->pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                            battler->pos.y.fixed - SELF(PartyMember)->pos.y.fixed);
        SELF(PartyMember)->vars[1] = 0;
        SELF(PartyMember)->vars[2] = (ratan2((s16)battler->screen_x.value - (s16)SELF(PartyMember)->screen_x.value,
                                             (s16)battler->screen_y.value - (s16)SELF(PartyMember)->screen_y.value) -
                                      ANGLE_45) &
                                     ANGLE_MASK;
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
        SELF(PartyMember)->arg.count = 0x20;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF04C */
MATCH static void BMagic_MindSwordBladeSpin(void) {
    PartyMember* member = SELF(PartyMember);
    u8           timer;

    member->vars[2] += 0x80;

    timer             = member->arg.count - 1;
    member->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->arg.count = SELF(PartyMember)->param.timer + 0xC;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF0B8 */
MATCH static void BMagic_MindSwordCharge(void) {
    PartyMember* work;

    work            = SELF(PartyMember);
    work->arg.count = work->arg.count - 1;
    if (work->arg.count == 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EF118 */
MATCH static void BMagic_MindSwordBladeFly(void) {
    PartyMember* actor;
    VECTOR       pos;
    s32          diff;
    u8           ticker;

    actor = g_BattleSelectedActor;
    setVector(&pos, (actor->pos.x.fixed >> 9) - AREA_CELL_ORIGIN, (actor->pos.y.fixed >> 9) - AREA_CELL_ORIGIN,
              (actor->pos.z.fixed + 0x800000) >> 17);
    Battle_StepRangeToward(pos, 0x60);
    SELF(PartyMember)->vars[1] = SELF(PartyMember)->vars[0];
    SELF(PartyMember)->vars[0] = ratan2(actor->pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                        actor->pos.y.fixed - SELF(PartyMember)->pos.y.fixed);
    if (Battle_IsInRange((BattleRange*)actor, 0x20000) != 0) {
        ticker = SELF(PartyMember)->param.timer;
    } else {
        diff = (SELF(PartyMember)->vars[1] & ANGLE_MASK) - (SELF(PartyMember)->vars[0] & ANGLE_MASK);
        SELF(PartyMember)->vars[1] = diff;
        if (diff < 0) {
            SELF(PartyMember)->vars[1] = ~diff + 1;
        }
        if ((u32)(SELF(PartyMember)->vars[1] - 0x601) >= 0x3FF) {
            return;
        }
        ticker = SELF(PartyMember)->param.timer;
    }
    if (ticker == 0) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
    }
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF298 */
MATCH static void BMagic_MindSwordBladeBurst(void) {
    u8 slot;
    u8 i;

    if (SELF(PartyMember)->param.timer == 0) {
        i = 0;
        do {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 83);
            g_BattleEffects[slot].target.party = g_BattleEffectBattler;
            g_BattleEffects[slot].header.mode  = 1;
            g_BattleEffects[slot].param.timer  = i;
            i++;
            g_BattleEffects[slot].arg.count = RANDOM_MASK(0xF) + 1;
            g_BattleEffectBattler->param.timer += 1;
        } while (i < 8);
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 83);
        g_BattleEffects[slot].target.party = g_BattleEffectBattler;
        g_BattleEffects[slot].header.mode  = 2;
        g_BattleEffectBattler->param.timer += 1;
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x02));
        SELF(PartyMember)->arg.count = 0x10;
        SELF(PartyMember)->header.step += 1;
    } else {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

/* func_801EF478 */
MATCH static void BMagic_MindSwordBladeDrawLead(void) {
    POLY_G4* prim;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    g_ScratchPad.cells.halves[2] = 8;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->screen_y.value;
    for (i = 2; i < 8; i += 2) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPad.cells.halves[3] = g_BMagicMindSwordWidths[i / 2];
        g_ScratchPad.cells.halves[4] = (((i + 1) << 9) + SELF(PartyMember)->vars[2]) & ANGLE_MASK;
        setXY0(
            prim,
            g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]),
            g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]));
        g_ScratchPad.cells.halves[4] = ((i << 9) + SELF(PartyMember)->vars[2]) & ANGLE_MASK;
        prim->x1 =
            g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]);
        prim->y1 =
            g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]);
        g_ScratchPad.cells.halves[4] = (((i + 2) << 9) + SELF(PartyMember)->vars[2]) & ANGLE_MASK;
        prim->x2 =
            g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]);
        prim->y2 =
            g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]);
        prim->x3 = g_ScratchPad.cells.halves[0];
        prim->y3 = g_ScratchPad.cells.halves[1];
        setRGB0(prim, 16, 64, 16);
        setRGB1(prim, 16, 64, 16);
        setRGB2(prim, 16, 64, 16);
        setRGB3(prim, 64, 64, 64);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    g_ScratchPad.cells.halves[3] = 64;
    g_ScratchPad.cells.halves[4] = (SELF(PartyMember)->vars[2] + ANGLE_45) & ANGLE_MASK;
    setXY0(prim,
           g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]),
           g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]));
    g_ScratchPad.cells.halves[3] = 56;
    g_ScratchPad.cells.halves[4] = (SELF(PartyMember)->vars[2] + 0x230) & ANGLE_MASK;
    prim->x1 =
        g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]);
    prim->y1 =
        g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]);
    prim->x2                     = g_ScratchPad.cells.halves[0];
    prim->y2                     = g_ScratchPad.cells.halves[1];
    g_ScratchPad.cells.halves[4] = 0x400;
    g_ScratchPad.cells.halves[4] = (SELF(PartyMember)->vars[2] + g_ScratchPad.cells.halves[4]) & ANGLE_MASK;
    prim->x3 =
        g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]);
    prim->y3 =
        g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]);
    setRGB0(prim, 32, 32, 224);
    setRGB1(prim, 32, 32, 224);
    setRGB2(prim, 224, 224, 224);
    setRGB3(prim, 32, 32, 224);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    g_ScratchPad.cells.halves[3] = 64;
    g_ScratchPad.cells.halves[4] = (SELF(PartyMember)->vars[2] + ANGLE_45) & ANGLE_MASK;
    setXY0(prim,
           g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]),
           g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]));
    g_ScratchPad.cells.halves[3] = 56;
    g_ScratchPad.cells.halves[4] = (SELF(PartyMember)->vars[2] + 0x1D0) & ANGLE_MASK;
    prim->x1 =
        g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]);
    prim->y1 =
        g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]);
    prim->x2                     = g_ScratchPad.cells.halves[0];
    prim->y2                     = g_ScratchPad.cells.halves[1];
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->vars[2] & ANGLE_MASK;
    prim->x3 =
        g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]);
    prim->y3 =
        g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]);
    setRGB0(prim, 32, 32, 224);
    setRGB1(prim, 32, 32, 224);
    setRGB2(prim, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    setRGB3(prim, 32, 32, 224);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
}

/* func_801EFB6C */
MATCH static void BMagic_MindSwordBladeDraw(void) {
    POLY_G4* prim;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    g_ScratchPad.cells.halves[2] = 8;
    prim                         = GFX_CURSOR(POLY_G4);
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->screen_y.value;
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    g_ScratchPad.cells.halves[3] = 64;
    g_ScratchPad.cells.halves[4] = (SELF(PartyMember)->vars[2] + ANGLE_45) & ANGLE_MASK;
    setXY0(prim,
           g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]),
           g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]));
    g_ScratchPad.cells.halves[3] = 56;
    g_ScratchPad.cells.halves[4] = (SELF(PartyMember)->vars[2] + 0x230) & ANGLE_MASK;
    prim->x1 =
        g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]);
    prim->y1 =
        g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]);
    prim->x2                     = g_ScratchPad.cells.halves[0];
    prim->y2                     = g_ScratchPad.cells.halves[1];
    g_ScratchPad.cells.halves[4] = 0x400;
    g_ScratchPad.cells.halves[4] = (SELF(PartyMember)->vars[2] + g_ScratchPad.cells.halves[4]) & ANGLE_MASK;
    prim->x3 =
        g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]);
    prim->y3 =
        g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]);
    setRGB0(prim, 16, 16, 96);
    setRGB1(prim, 16, 16, 96);
    setRGB2(prim, 16, 16, 48);
    setRGB3(prim, 16, 16, 48);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    g_ScratchPad.cells.halves[3] = 64;
    g_ScratchPad.cells.halves[4] = (SELF(PartyMember)->vars[2] + ANGLE_45) & ANGLE_MASK;
    setXY0(prim,
           g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]),
           g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]));
    g_ScratchPad.cells.halves[3] = 56;
    g_ScratchPad.cells.halves[4] = (SELF(PartyMember)->vars[2] + 0x1D0) & ANGLE_MASK;
    prim->x1 =
        g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]);
    prim->y1 =
        g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]);
    prim->x2                     = g_ScratchPad.cells.halves[0];
    prim->y2                     = g_ScratchPad.cells.halves[1];
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->vars[2] & ANGLE_MASK;
    prim->x3 =
        g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]);
    prim->y3 =
        g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]);
    setRGB0(prim, 16, 16, 96);
    setRGB1(prim, 16, 16, 96);
    setRGB2(prim, 16, 16, 48);
    setRGB3(prim, 16, 16, 48);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
}

/* func_801F0064 */
MATCH static void BMagic_MindSwordSparkUpdate(void) {
    BMagicMindSwordSparkStepHandlers handlers;

    handlers = s_BMagicMindSwordSparkStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Battle_ProjectRange();
        BMagic_MindSwordSparkDraw();
    }
}

/* func_801F0100 */
MATCH static void BMagic_MindSwordSparkStart(void) {
    PartyMember* actor;
    PartyMember* work;
    s16*         angle_cell;
    u8           count;
    u8           phase;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        phase                                   = SELF(PartyMember)->param.timer;
        angle_cell                              = &g_ScratchPad.cells.halves[4];
        *angle_cell                             = phase << 9;
        actor                                   = g_Battle.selected_actor;
        SELF(PartyMember)->pos.x.fixed          = actor->pos.x.fixed + FIXED_MUL(rcos((s16)(phase << 9)), 0xC000);
        (work = SELF(PartyMember))->pos.y.fixed = actor->pos.y.fixed + FIXED_MUL(rsin(*angle_cell), 0xC000);
        work->pos.z.fixed                       = actor->pos.z.fixed;
        work->arg.count                         = 0;
        SELF(PartyMember)->timer                = 4;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801F020C */
MATCH static void BMagic_MindSwordSparkGrow(void) {
    u8 counter;

    if (g_FrameCount & 0x1) {
        SELF(PartyMember)->timer += 1;
    }
    counter                      = SELF(PartyMember)->arg.count + 0x10;
    SELF(PartyMember)->arg.count = counter;
    if ((counter & BYTE_MASK) == 0x80) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0290 */
MATCH static void Effect_CountDownTimer(void) {
    BMagic_CountDownEffectTimer(8);
}

/* func_801F0308 */
MATCH static void BMagic_MindSwordSparkDraw(void) {
    POLY_G4* prim;
    s32      tpage;

    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->timer;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->screen_y.value;
    tpage                        = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, g_ScratchPad.cells.halves[0] - g_ScratchPad.cells.halves[3],
           g_ScratchPad.cells.halves[1] - g_ScratchPad.cells.halves[2],
           g_ScratchPad.cells.halves[0] + g_ScratchPad.cells.halves[3],
           g_ScratchPad.cells.halves[1] - g_ScratchPad.cells.halves[2],
           g_ScratchPad.cells.halves[0] - g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[1],
           g_ScratchPad.cells.halves[0] + g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[1]);
    setRGB0(prim, 1, 1, 1);
    setRGB1(prim, 1, 1, 1);
    setRGB2(prim, 0x80, 0x20, 1);
    setRGB3(prim, 0x80, 0x20, 1);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(POLY_G4));
}

/* func_801F04F4 */
MATCH static void BMagic_MindSwordFlashUpdate(void) {
    BMagicMindSwordFlashStepHandlers handlers;

    handlers = s_BMagicMindSwordFlashStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    BMAGIC_DRAW_IF_RUNNING(BMagic_MindSwordFlashDraw);
}

/* func_801F05A4 */
MATCH static void BMagic_MindSwordFlashPlace(void) {
    PartyMember* src;

    src                            = g_Battle.selected_actor;
    SELF(PartyMember)->pos.x.fixed = src->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = src->pos.y.fixed;
    SELF(PartyMember)->pos.z       = src->pos.z;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
}

/* func_801F05F4 */
MATCH static void BMagic_MindSwordFlashGrow(void) {
    u8 timer;

    BMAGIC_STEP_TIMER(arg.count, 4, 16);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_NextStepOnLastTick.inc.c"

/* func_801F0684 */
MATCH static void BMagic_MindSwordFlashHold(void) {
    PartyMember* work;

    BMAGIC_TICK_ON_TIMER_ZERO(EFFECT_TIMER_TICK);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801F0790 */
MATCH static void BMagic_MindSwordFlashDraw(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = 0x100;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->arg.count << 3;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->arg.count << 1;
    g_ScratchPad.cells.halves[7] = 1;
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]), 0);
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;

    for (i = 1; i <= 16; i++) {
        prim = GFX_BeginPolyG3(1);
        GFX_STEP_TRIANGLE_FAN(i << 8, g_ScratchPad.cells.halves[0]);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* D_801EEC04 */
static const BMagicMindSwordBladeStepHandlers s_BMagicMindSwordBladeStepHandlers = {
    {BMagic_MindSwordBladeAppear, BMagic_MindSwordBladeSpin, BMagic_MindSwordCharge, BMagic_MindSwordBladeFly,
     BMagic_MindSwordBladeBurst, Effect_TickOnTimerZero}
};
/* D_801EEC1C */
static const BMagicMindSwordSparkStepHandlers s_BMagicMindSwordSparkStepHandlers = {
    {BMagic_MindSwordSparkStart, BMagic_MindSwordSparkGrow, Effect_CountDownTimer}
};
/* D_801EEC28 */
static const BMagicMindSwordFlashStepHandlers s_BMagicMindSwordFlashStepHandlers = {
    {BMagic_MindSwordFlashPlace, BMagic_MindSwordFlashGrow, Effect_NextStepOnLastTick, BMagic_MindSwordFlashHold}
};

/* D_801F0A24 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {
    BMagic_MindSwordBladeUpdate, BMagic_MindSwordSparkUpdate, BMagic_MindSwordFlashUpdate};

/* D_801F0A30 */
s16 g_BMagicMindSwordWidths[BMAGIC_MIND_SWORD_WIDTH_COUNT] = {0, 16, 24, 16};
