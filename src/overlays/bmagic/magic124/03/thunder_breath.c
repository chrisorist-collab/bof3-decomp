/* magic124: one source file; the bytes show no boundary inside this image. */
#include "magic124_03.h"

#define BMAGIC_THUNDER_BREATH_SPARK_STEP_COUNT 3

typedef StepHandlers4 BMagicThunderBreathStepHandlers;

static const BMagicThunderBreathStepHandlers s_BMagicThunderBreathStepHandlers;
static PORT(const) Callback s_BMagicThunderBreathSparkStepHandlers[BMAGIC_THUNDER_BREATH_SPARK_STEP_COUNT];

static void BMagic_DispatchEffectMode(void);
static void BMagic_ThunderBreathDrawOrb(void);
static void BMagic_ThunderBreathBoltDraw(void);
static void BMagic_ThunderBreathSparkDrawFan(void);
static void BMagic_ThunderBreathSparkDrawRing(void);

/* func_801EEC14 */
MATCH static void BMagic_ThunderBreathTask(void) {
    BMagicThunderBreathStepHandlers handlers;
    PartyMember*                    saved_task;
    PartyMember*                    saved_battler;
    s32                             tpage;
    u8                              i;

    handlers = s_BMagicThunderBreathStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.mode);
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    BMAGIC_RUN_EFFECT_SLOTS(BMAGIC_EFFECT_SLOTS, BMagic_DispatchEffectMode);
    BMagic_ThunderBreathDrawOrb();
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

/* func_801EEDD8 */
MATCH static void BMagic_ThunderBreathStart(void) {
    PartyMember* task;
    u32          slot;
    u32          i;

    BMAGIC_CLEAR_EFFECTS(i);
    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    Battle_ProjectRange();
    Battle_SetDragonBreathOffset();
    SELF(PartyMember)->screen_x.value += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->screen_y.value += SELF(PartyMember)->vars[1];
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 8;
    SELF(PartyMember)->timer       = 16;
    SELF(PartyMember)->header.mode++;
    for (i = 0; i < 32; i++) {
        slot                                   = BMagic_AllocEffect() & BYTE_MASK;
        task                                   = SELF(PartyMember);
        BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
        BMAGIC_EFFECT_SLOTS[slot].pick.vars    = i;
        BMAGIC_EFFECT_SLOTS[slot].param.timer  = 0;
        BMAGIC_EFFECT_SLOTS[slot].arg.count    = i * 4 + 1;
        BMAGIC_EFFECT_SLOTS[slot].target.party = task;
        SELF(PartyMember)->param.timer++;
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_RequestTargetOnTimerZero.inc.c"

/* func_801EEFF0 */
MATCH static void BMagic_ThunderBreathWaitBolts(void) {
    u8 timer_next;

    if (SELF(PartyMember)->param.timer < 3U) {
        timer_next               = SELF(PartyMember)->timer - 1;
        SELF(PartyMember)->timer = timer_next;
        if (!(timer_next & BYTE_MASK)) {
            SELF(PartyMember)->header.mode += 1;
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EF0B0 */
MATCH static void BMagic_ThunderBreathDrawOrb(void) {
    POLY_G3* poly;
    s32      radius;
    u8       red;
    u8       green;
    u8       blue;
    u8       i;

    i    = 0;
    blue = red = green = SELF(PartyMember)->timer * 15;
    radius             = RANDOM_MASK(3) | 0x20;
    do {
        poly = GFX_CURSOR(POLY_G3);
        SetPolyG3(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        setXY3(poly, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value,
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), radius),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), radius),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 9), radius),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 9), radius));
        setRGB0(poly, red, green, blue);
        setRGB1(poly, 1, 1, 1);
        setRGB2(poly, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G3));
        i++;
    } while (i < 8);
}

/* func_801EF268 */
MATCH static void BMagic_DoNothing(void) {
}

/* func_801EF270 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF2B4 */
MATCH static void BMagic_ThunderBreathBoltTask(void) {
    u8           slot;
    PartyMember* battler;

    SYS_DISPATCH_TASK(g_BMagicEffectModeHandlers + 2, step, g_Self);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        SELF(PartyMember)->param.timer++;
        BMagic_ThunderBreathBoltDraw();
        if ((SELF(PartyMember)->param.timer & 3) == 0) {
            if (SELF(PartyMember)->header.step == 1) {
                if (SELF(PartyMember)->timer != 0) {
                    slot = BMagic_AllocEffect();
                    if (slot != 0xFF) {
                        battler                                = g_BattleEffectBattler;
                        BMAGIC_EFFECT_SLOTS[slot].header.mode  = 1;
                        BMAGIC_EFFECT_SLOTS[slot].target.party = battler;
                        BMAGIC_EFFECT_SLOTS[slot].screen_x     = g_ScratchPad.cells.halves[4];
                        BMAGIC_EFFECT_SLOTS[slot].screen_y     = g_ScratchPad.cells.halves[5];
                        g_BattleEffectBattler->param.timer++;
                    }
                }
            }
        }
    }
}

/* func_801EF3FC */
MATCH static void BMagic_ThunderBreathBoltAim(void) {
    PartyMember* battler;

    if (--SELF(PartyMember)->arg.count == 0) {
        Battle_CenterCamera();
        Battle_ProjectRange();
        battler                      = g_BattleEffectBattler;
        g_ScratchPad.cells.halves[6] = SELF(PartyMember)->screen_x.value;
        g_ScratchPad.cells.halves[7] = SELF(PartyMember)->screen_y.value;
        g_ScratchPad.cells.halves[4] = SELF(PartyMember)->screen_x.value = battler->screen_x.value;
        g_ScratchPad.cells.halves[5] = SELF(PartyMember)->screen_y.value = battler->screen_y.value;
        SELF(PartyMember)->vars[2] = ratan2(g_ScratchPad.cells.halves[6] - g_ScratchPad.cells.halves[4],
                                            g_ScratchPad.cells.halves[7] - g_ScratchPad.cells.halves[5]);
        if (SELF(PartyMember)->pick.vars & 1) {
            SELF(PartyMember)->vars[2] += RANDOM_MASK(7) << 6;
        } else {
            SELF(PartyMember)->vars[2] -= RANDOM_MASK(7) << 6;
        }
        SELF(PartyMember)->vars[0]     = 0;
        SELF(PartyMember)->param.timer = RANDOM_MASK(0x3F);
        SELF(PartyMember)->arg.count   = 0x10;
        SELF(PartyMember)->timer       = 0;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF588 */
MATCH static void BMagic_ThunderBreathBoltGrow(void) {
    u8 timer;

    BMAGIC_STEP_TIMER(timer, 4, 16);
}

/* func_801EF5D8 */
MATCH static void BMagic_ThunderBreathBoltHold(void) {
    SELF(PartyMember)->timer = 16 + FIXED_MUL(rsin((SELF(PartyMember)->param.timer & 0x3F) << 6), 4);
    SELF(PartyMember)->vars[0]++;
    if (SELF(PartyMember)->vars[0] == 0x10) {
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF654 */
MATCH static void BMagic_ThunderBreathBoltEnd(void) {
    u8 timer;

    SELF(PartyMember)->timer     = FIXED_MUL(rsin((SELF(PartyMember)->param.timer & 0x3F) << 6), 4) + 16;
    timer                        = SELF(PartyMember)->arg.count - 2;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer -= 1;
        Actor_Clear();
    }
}

#define RIBBON_PREV_WIDTH g_ScratchPad.cells.halves[0]
#define RIBBON_WIDTH      g_ScratchPad.cells.halves[1]
#define RIBBON_NEXT_ANGLE g_ScratchPad.cells.halves[2]
#define RIBBON_PREV_ANGLE g_ScratchPad.cells.halves[3]
#define RIBBON_NEXT_X     g_ScratchPad.cells.halves[4]
#define RIBBON_NEXT_Y     g_ScratchPad.cells.halves[5]
#define RIBBON_PREV_X     g_ScratchPad.cells.halves[6]
#define RIBBON_PREV_Y     g_ScratchPad.cells.halves[7]

/* func_801EF6E8 */
MATCH static void BMagic_ThunderBreathBoltDraw(void) {
    POLY_G4* prim;
    s16      sway;
    u8       grey;
    u8       red;
    u8       green;
    u8       i;
    s16      angle;

    RIBBON_WIDTH              = RANDOM_MASK(1) + 3;
    red                       = SELF(PartyMember)->arg.count * 8;
    green                     = SELF(PartyMember)->arg.count * 4;
    grey                      = SELF(PartyMember)->arg.count * 15;
    g_ScratchPadVectors[0].vx = RIBBON_PREV_X = SELF(PartyMember)->screen_x.value;
    g_ScratchPadVectors[0].vy = RIBBON_PREV_Y = SELF(PartyMember)->screen_y.value;
    angle                                     = SELF(PartyMember)->vars[2] - ANGLE_90;
    sway                                      = FIXED_MUL(rsin((SELF(PartyMember)->param.timer & 0x1F) << 7), 4);
    RIBBON_NEXT_X                             = g_ScratchPadVectors[0].vx + FIXED_MUL(rsin(angle), sway);
    RIBBON_NEXT_Y                             = g_ScratchPadVectors[0].vy + FIXED_MUL(rcos(angle), sway);
    RIBBON_NEXT_ANGLE = ratan2(RIBBON_PREV_X - RIBBON_NEXT_X, RIBBON_PREV_Y - RIBBON_NEXT_Y) - ANGLE_90;
    for (i = 1; i < SELF(PartyMember)->timer + 1; i++) {
        RIBBON_PREV_WIDTH = RIBBON_WIDTH;
        if ((i & 7) == 0) {
            RIBBON_WIDTH = RANDOM_MASK(3) + 2;
        }
        RIBBON_PREV_X = RIBBON_NEXT_X;
        RIBBON_PREV_Y = RIBBON_NEXT_Y;
        g_ScratchPadVectors[0].vx += FIXED_MUL(rsin(SELF(PartyMember)->vars[2]), 16);
        g_ScratchPadVectors[0].vy += FIXED_MUL(rcos(SELF(PartyMember)->vars[2]), 16);
        sway          = FIXED_MUL(rsin(((SELF(PartyMember)->param.timer + i) & 0x1F) << 7),
                                  FIXED_MUL(rsin(i * (ANGLE_180 / SELF(PartyMember)->timer)), RANDOM_MASK(0xF) + 0x18));
        RIBBON_NEXT_X = g_ScratchPadVectors[0].vx + FIXED_MUL(rsin(angle), sway);
        RIBBON_NEXT_Y = g_ScratchPadVectors[0].vy + FIXED_MUL(rcos(angle), sway);
        RIBBON_PREV_ANGLE = RIBBON_NEXT_ANGLE + ANGLE_90;
        RIBBON_NEXT_ANGLE = ratan2(RIBBON_PREV_X - RIBBON_NEXT_X, RIBBON_PREV_Y - RIBBON_NEXT_Y);
        prim              = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RIBBON_PREV_ANGLE += ANGLE_90;
        RIBBON_NEXT_ANGLE += ANGLE_90;
        prim->x1 = RIBBON_PREV_X + FIXED_MUL(rsin(RIBBON_PREV_ANGLE), RIBBON_PREV_WIDTH);
        prim->y1 = RIBBON_PREV_Y + FIXED_MUL(rcos(RIBBON_PREV_ANGLE), RIBBON_PREV_WIDTH);
        prim->x3 = RIBBON_NEXT_X + FIXED_MUL(rsin(RIBBON_NEXT_ANGLE), RIBBON_WIDTH);
        prim->y3 = RIBBON_NEXT_Y + FIXED_MUL(rcos(RIBBON_NEXT_ANGLE), RIBBON_WIDTH);
        setXY0(prim, RIBBON_PREV_X, RIBBON_PREV_Y);
        prim->x2 = RIBBON_NEXT_X;
        prim->y2 = RIBBON_NEXT_Y;
        setRGB0(prim, grey, grey, grey);
        setRGB2(prim, grey, grey, grey);
        setRGB1(prim, red, green, grey);
        setRGB3(prim, red, green, grey);
        if (SELF(PartyMember)->timer == i) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        }
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));

        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        prim->x1 = RIBBON_PREV_X + FIXED_MUL(rsin(RIBBON_PREV_ANGLE), RIBBON_PREV_WIDTH + 8);
        prim->y1 = RIBBON_PREV_Y + FIXED_MUL(rcos(RIBBON_PREV_ANGLE), RIBBON_PREV_WIDTH + 8);
        prim->x3 = RIBBON_NEXT_X + FIXED_MUL(rsin(RIBBON_NEXT_ANGLE), RIBBON_WIDTH + 8);
        prim->y3 = RIBBON_NEXT_Y + FIXED_MUL(rcos(RIBBON_NEXT_ANGLE), RIBBON_WIDTH + 8);
        setXY0(prim, RIBBON_PREV_X + FIXED_MUL(rsin(RIBBON_PREV_ANGLE), RIBBON_PREV_WIDTH),
               RIBBON_PREV_Y + FIXED_MUL(rcos(RIBBON_PREV_ANGLE), RIBBON_PREV_WIDTH));
        prim->x2 = RIBBON_NEXT_X + FIXED_MUL(rsin(RIBBON_NEXT_ANGLE), RIBBON_WIDTH);
        prim->y2 = RIBBON_NEXT_Y + FIXED_MUL(rcos(RIBBON_NEXT_ANGLE), RIBBON_WIDTH);
        setRGB0(prim, red, green, grey);
        setRGB2(prim, red, green, grey);
        setRGB1(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        if (SELF(PartyMember)->timer == i) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        }
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));

        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RIBBON_PREV_ANGLE -= ANGLE_180;
        RIBBON_NEXT_ANGLE -= ANGLE_180;
        setXY0(prim, RIBBON_PREV_X + FIXED_MUL(rsin(RIBBON_PREV_ANGLE), RIBBON_PREV_WIDTH),
               RIBBON_PREV_Y + FIXED_MUL(rcos(RIBBON_PREV_ANGLE), RIBBON_PREV_WIDTH));
        prim->x2 = RIBBON_NEXT_X + FIXED_MUL(rsin(RIBBON_NEXT_ANGLE), RIBBON_WIDTH);
        prim->y2 = RIBBON_NEXT_Y + FIXED_MUL(rcos(RIBBON_NEXT_ANGLE), RIBBON_WIDTH);
        prim->x1 = RIBBON_PREV_X;
        prim->y1 = RIBBON_PREV_Y;
        prim->x3 = RIBBON_NEXT_X;
        prim->y3 = RIBBON_NEXT_Y;
        setRGB1(prim, grey, grey, grey);
        setRGB3(prim, grey, grey, grey);
        setRGB0(prim, red, green, grey);
        setRGB2(prim, red, green, grey);
        if (SELF(PartyMember)->timer == i) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        }
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));

        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, RIBBON_PREV_X + FIXED_MUL(rsin(RIBBON_PREV_ANGLE), RIBBON_PREV_WIDTH + 8),
               RIBBON_PREV_Y + FIXED_MUL(rcos(RIBBON_PREV_ANGLE), RIBBON_PREV_WIDTH + 8));
        prim->x2 = RIBBON_NEXT_X + FIXED_MUL(rsin(RIBBON_NEXT_ANGLE), RIBBON_WIDTH + 8);
        prim->y2 = RIBBON_NEXT_Y + FIXED_MUL(rcos(RIBBON_NEXT_ANGLE), RIBBON_WIDTH + 8);
        prim->x1 = RIBBON_PREV_X + FIXED_MUL(rsin(RIBBON_PREV_ANGLE), RIBBON_PREV_WIDTH);
        prim->y1 = RIBBON_PREV_Y + FIXED_MUL(rcos(RIBBON_PREV_ANGLE), RIBBON_PREV_WIDTH);
        prim->x3 = RIBBON_NEXT_X + FIXED_MUL(rsin(RIBBON_NEXT_ANGLE), RIBBON_WIDTH);
        prim->y3 = RIBBON_NEXT_Y + FIXED_MUL(rcos(RIBBON_NEXT_ANGLE), RIBBON_WIDTH);
        setRGB1(prim, red, green, grey);
        setRGB3(prim, red, green, grey);
        setRGB0(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        if (SELF(PartyMember)->timer == i) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        }
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    }
}

/* func_801F020C */
MATCH static void BMagic_ThunderBreathSparkUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicThunderBreathSparkStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        BMagic_ThunderBreathSparkDrawFan();
        BMagic_ThunderBreathSparkDrawRing();
    }
}

/* func_801F028C */
MATCH static void BMagic_ThunderBreathSparkStart(void) {
    SELF(PartyMember)->tint.rgb.r = 8;
    SELF(PartyMember)->tint.rgb.g = 6;
    SELF(PartyMember)->tint.rgb.b = 15;
    SELF(PartyMember)->arg.count  = 0;
    SELF(PartyMember)->timer      = 2;
    SELF(PartyMember)->header.step++;
}

/* func_801F02FC */
MATCH static void BMagic_ThunderBreathSparkGrow(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    work->timer += 2;
    work = SELF(PartyMember);
    work->arg.count += 4;
    if (work->arg.count == 16) {
        work = SELF(PartyMember);
        work->header.step++;
    }
}

/* func_801F0368 */
MATCH static void BMagic_ThunderBreathSparkFade(void) {
    PartyMember* work;
    u8           count;

    work = SELF(PartyMember);
    work->timer++;
    work            = SELF(PartyMember);
    count           = work->arg.count - 4;
    work->arg.count = count;
    if (count == 0) {
        g_BattleEffectBattler->param.timer--;
        Actor_Clear();
    }
}

/* func_801F03E0 */
MATCH static void BMagic_ThunderBreathSparkDrawFan(void) {
    POLY_G3* poly;
    s32      radius;
    u8       red;
    u8       green;
    u8       blue;
    u8       centre;
    u8       i;

    red    = SELF(PartyMember)->arg.count * (s8)SELF(PartyMember)->tint.rgb.r;
    green  = SELF(PartyMember)->arg.count * (s8)SELF(PartyMember)->tint.rgb.g;
    i      = 0;
    centre = SELF(PartyMember)->arg.count * 15;
    radius = SELF(PartyMember)->timer * 2;
    blue   = SELF(PartyMember)->arg.count * (s8)SELF(PartyMember)->tint.rgb.b;
    do {
        poly = GFX_CURSOR(POLY_G3);
        SetPolyG3(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        setXY3(poly, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value,
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), radius),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), radius),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 9), radius),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 9), radius));
        setRGB0(poly, centre, centre, centre);
        setRGB1(poly, red, green, blue);
        setRGB2(poly, red, green, blue);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G3));
        i++;
    } while (i < 8);
}

/* func_801F05B4 */
MATCH static void BMagic_ThunderBreathSparkDrawRing(void) {
    POLY_G4* poly;
    s32      outer;
    s32      inner;
    u8       red;
    u8       green;
    u8       blue;
    u8       i;

    red   = SELF(PartyMember)->arg.count * (s8)SELF(PartyMember)->tint.rgb.r;
    green = SELF(PartyMember)->arg.count * (s8)SELF(PartyMember)->tint.rgb.g;
    i     = 0;
    outer = SELF(PartyMember)->timer * 3;
    inner = SELF(PartyMember)->timer * 2;
    blue  = SELF(PartyMember)->arg.count * (s8)SELF(PartyMember)->tint.rgb.b;
    do {
        poly = GFX_CURSOR(POLY_G4);
        SetPolyG4(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        setXY4(poly, SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), outer),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), outer),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 9), outer),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 9), outer),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), inner),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), inner),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 9), inner),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 9), inner));
        setRGB0(poly, 1, 1, 1);
        setRGB1(poly, 1, 1, 1);
        setRGB2(poly, red, green, blue);
        setRGB3(poly, red, green, blue);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
        i++;
    } while (i < 8);
}

/* func_801F0828 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F088C */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"

/* D_801EEC04 */
static const BMagicThunderBreathStepHandlers s_BMagicThunderBreathStepHandlers = {
    {BMagic_ThunderBreathStart, Effect_RequestTargetOnTimerZero, BMagic_ThunderBreathWaitBolts,
     Effect_MarkDamagedOnZeroTick}
};

/* D_801F08DC */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {
    BMagic_ThunderBreathBoltTask, BMagic_ThunderBreathSparkUpdate, BMagic_ThunderBreathBoltAim,
    BMagic_ThunderBreathBoltGrow, BMagic_ThunderBreathBoltHold,    BMagic_ThunderBreathBoltEnd};
/* D_801F08F4 */
static PORT(const) Callback s_BMagicThunderBreathSparkStepHandlers[BMAGIC_THUNDER_BREATH_SPARK_STEP_COUNT] = {
    BMagic_ThunderBreathSparkStart, BMagic_ThunderBreathSparkGrow, BMagic_ThunderBreathSparkFade};

/* D_801F0900 */
BattleEffect g_BMagicThunderBreathEffects[BMAGIC_THUNDER_BREATH_EFFECT_COUNT] = {0};
