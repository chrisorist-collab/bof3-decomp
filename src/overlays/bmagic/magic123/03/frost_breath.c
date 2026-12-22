#include "magic123_03.h"
#include "hooks/viewport.h"

static void BMagic_FrostBreathStart(void);
static void BMagic_DispatchEffectMode(void);
static void BMagic_FrostBreathMoteDrawHex(void);
static void BMagic_FrostBreathMoteDrawRing(void);
static void BMagic_FrostBreathMoteDrawBurst(void);

/* func_801EEC04 */
MATCH static void BMagic_FrostBreathTask(void) {
    PartyMember* saved_task;
    PartyMember* saved_battler;
    s32          tpage;
    u8           i;

    BMagic_DispatchTaskPair(BMagic_FrostBreathStart, Effect_MarkDamagedOnZeroTick);
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);

    BMAGIC_RUN_EFFECT_SLOTS(BMAGIC_EFFECT_SLOTS, BMagic_DispatchEffectMode);

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

/* func_801EEDAC */
MATCH static void BMagic_FrostBreathStart(void) {
    PartyMember* owner;
    u32          i;
    u8           slot;

    BMAGIC_CLEAR_EFFECTS(i);
    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    Battle_CenterCamera();
    Battle_ProjectRange();
    g_ScratchPad.cells.halves[5]   = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[6]   = SELF(PartyMember)->screen_y.value;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->pos.z       = g_BattleEffectBattler->pos.z;
    Battle_ProjectRange();
    if (g_Battle.active_battler < 3) {
        Battle_SetDragonBreathOffset();
    } else {
        switch (SELF(PartyMember)->facing) {
            case 0:
                SELF(PartyMember)->vars[0] = 0x29;
                SELF(PartyMember)->vars[1] = -0xD;
                break;
            case 1:
                SELF(PartyMember)->vars[0] = -0x29;
                SELF(PartyMember)->vars[1] = -0xD;
                break;
            case 2:
                SELF(PartyMember)->vars[0] = -0x26;
                SELF(PartyMember)->vars[1] = -0x26;
                break;
            default:
                SELF(PartyMember)->vars[0] = 0x26;
                SELF(PartyMember)->vars[1] = -0x26;
                break;
        }
    }
    SELF(PartyMember)->screen_x.value += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->screen_y.value += SELF(PartyMember)->vars[1];
    g_ScratchPad.cells.halves[3]   = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[4]   = SELF(PartyMember)->screen_y.value;
    SELF(PartyMember)->vars[2]     = ratan2(g_ScratchPad.cells.halves[5] - g_ScratchPad.cells.halves[3],
                                            g_ScratchPad.cells.halves[6] - g_ScratchPad.cells.halves[4]);
    SELF(PartyMember)->param.timer = 0;
    for (i = 0; i < BMAGIC_EFFECT_COUNT; i++) {
        slot                                   = BMagic_AllocEffect();
        owner                                  = SELF(PartyMember);
        BMAGIC_EFFECT_SLOTS[slot].header.mode  = i & 1;
        BMAGIC_EFFECT_SLOTS[slot].arg.count    = (i >> 2) * 3 + 1;
        BMAGIC_EFFECT_SLOTS[slot].target.party = owner;
        SELF(PartyMember)->param.timer++;
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x02));
    Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->header.mode++;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EF0C4 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF108 */
MATCH void BMagic_FrostBreathSlotUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicFrostBreathSlotStepHandlers, step, g_Self);
}

/* func_801EF14C */
MATCH void BMagic_FrostBreathMoteLaunch(void) {
    u8 timer;

    timer                       = SELF(PartyMember)->arg.vars - 1;
    SELF(PartyMember)->arg.vars = timer;
    if (!(timer & BYTE_MASK)) {
        SELF(PartyMember)->screen_x.value = g_BattleEffectBattler->screen_x.value;
        SELF(PartyMember)->screen_y.value = g_BattleEffectBattler->screen_y.value;
        if RANDOM_MASK (1) {
            SELF(PartyMember)->vars[2] = g_BattleEffectBattler->vars[2] + RANDOM_MASK(BYTE_MASK);
        } else {
            SELF(PartyMember)->vars[2] = g_BattleEffectBattler->vars[2] - RANDOM_MASK(BYTE_MASK);
        }
        SELF(PartyMember)->sub.vars    = RANDOM_MASK(7);
        SELF(PartyMember)->vars[0]     = RANDOM_MASK(7) + 8;
        SELF(PartyMember)->param.timer = rand();
        SELF(PartyMember)->arg.vars    = RANDOM_MASK(0xF) + 8;
        SELF(PartyMember)->timer       = 2;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF28C */
MATCH void BMagic_FrostBreathMoteFly(void) {
    s16* angle;

    SELF(PartyMember)->param.timer++;
    angle  = &g_ScratchPad.cells.halves[2];
    *angle = SELF(PartyMember)->vars[2] + FIXED_MUL(rsin((SELF(PartyMember)->param.timer & 0x3F) << 6), 128);
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[0];
    SELF(PartyMember)->screen_x.value += FIXED_MUL(rsin(*angle), g_ScratchPad.cells.halves[0]);
    SELF(PartyMember)->screen_y.value += FIXED_MUL(rcos(*angle), g_ScratchPad.cells.halves[0]);
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->screen_y.value;
    if (SELF(PartyMember)->timer < SELF(PartyMember)->sub.vars + 6) {
        SELF(PartyMember)->timer += 2;
    }
    if (--SELF(PartyMember)->arg.count == 0) {
        if (g_FrameCount & 1) {
            if (SELF(PartyMember)->header.mode & 1) {
                SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
            } else {
                SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x01));
            }
        }
        SELF(PartyMember)->param.timer = 0;
        SELF(PartyMember)->header.step++;
    }
    if (SELF(PartyMember)->screen_x.signed_value < HOOK_VIEWPORT_RIGHT() &&
        SELF(PartyMember)->screen_y.signed_value < SCREEN_HEIGHT &&
        SELF(PartyMember)->screen_x.signed_value > HOOK_VIEWPORT_LEFT() &&
        SELF(PartyMember)->screen_y.signed_value > 0) {
        BMagic_FrostBreathMoteDrawHex();
        BMagic_FrostBreathMoteDrawRing();
    }
}

/* func_801EF4AC */
MATCH void BMagic_FrostBreathMoteFade(void) {
    u8 timer;

    SELF(PartyMember)->param.timer += 1;
    SELF(PartyMember)->arg.count += 1;
    timer                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer;
    if (!(timer & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer -= 1;
        Actor_Clear();
        return;
    }
    BMagic_FrostBreathMoteDrawBurst();
}

/* func_801EF550 */
MATCH void Effect_ClearEffect(void) {
    g_BattleEffectBattler->param.timer--;
    Actor_Clear();
}

/* func_801EF584 */
MATCH static void BMagic_FrostBreathMoteDrawHex(void) {
    POLY_G3* prim;
    s32      i;
    u8       phase;

    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->timer;
    for (i = 0; i < 6; i++) {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4]);
        phase                        = (g_BMagicFrostBreathHexPhases[i] + SELF(PartyMember)->arg.count) & 0x3F;
        g_ScratchPad.cells.halves[2] = phase << 6;
        prim->x1 = g_ScratchPad.cells.halves[3] + FIXED_MUL(rsin(phase << 6), g_ScratchPad.cells.halves[0]);
        prim->y1 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        phase                        = (g_BMagicFrostBreathHexPhases[i + 1] + SELF(PartyMember)->arg.count) & 0x3F;
        g_ScratchPad.cells.halves[2] = phase << 6;
        prim->x2 = g_ScratchPad.cells.halves[3] + FIXED_MUL(rsin(phase << 6), g_ScratchPad.cells.halves[0]);
        prim->y2 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        setRGB0(prim, 1, 1, 0xC0);
        setRGB1(prim, 0xE0, 0xE0, 0xE0);
        setRGB2(prim, 0xE0, 0xE0, 0xE0);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G3));
    }
}

/* Draws the six-quad ring arc around the effect position, blue at the inner rim and fading outward. */
/* func_801EF750 */
MATCH static void BMagic_FrostBreathMoteDrawRing(void) {
    POLY_G4* prim;
    s32      i;
    u16      phase;

    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->timer;
    g_ScratchPad.cells.halves[7] = (SELF(PartyMember)->timer << 1) + RANDOM_MASK(7);
    for (i = 0; i < 6; i++) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        phase                        = (g_BMagicFrostBreathHexPhases[i] + SELF(PartyMember)->arg.count) & 0x3F;
        g_ScratchPad.cells.halves[2] = phase << 6;
        setXY0(prim, g_ScratchPad.cells.halves[3] + FIXED_MUL(rsin(phase << 6), g_ScratchPad.cells.halves[7]),
               g_ScratchPad.cells.halves[4] +
                   FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[7]));
        prim->x2 =
            g_ScratchPad.cells.halves[3] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y2 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        phase                        = (g_BMagicFrostBreathHexPhases[i + 1] + SELF(PartyMember)->arg.count) & 0x3F;
        g_ScratchPad.cells.halves[2] = phase << 6;
        prim->x1 = g_ScratchPad.cells.halves[3] + FIXED_MUL(rsin(phase << 6), g_ScratchPad.cells.halves[7]);
        prim->y1 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[7]);
        prim->x3 =
            g_ScratchPad.cells.halves[3] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y3 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 0x20, 0x20, 0xC0);
        setRGB3(prim, 0x20, 0x20, 0xC0);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    }
}

/* Draws the eight-spark fan around the task screen position, turned by the step timer. */
/* func_801EF9E0 */
MATCH static void BMagic_FrostBreathMoteDrawBurst(void) {
    POLY_G3* prim;
    s16*     params;
    s32      angle;
    s32      i;
    s32      phase;
    s32      k;
    u8       shade;

    i                            = 0;
    g_ScratchPad.cells.halves[0] = (SELF(PartyMember)->param.timer << 1) + 4;
    g_ScratchPad.cells.halves[7] = SELF(PartyMember)->timer;
    params                       = g_ScratchPad.cells.halves;
    shade                        = 0x20;
draw:
    phase     = i << 9;
    params[0] = (SELF(PartyMember)->param.timer << 1) + 4 + RANDOM_MASK(3);
    params[3] = SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(phase), params[0]);
    params[4] = SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(phase), params[0]);

    prim = GFX_CURSOR(POLY_G3);
    SetPolyG3(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);

    k         = i * 2;
    angle     = (k + SELF(PartyMember)->arg.count) & 0xF;
    params[2] = angle << 8;
    setXY0(prim, params[3] + FIXED_MUL(rsin(params[2]), params[7]), params[4] + FIXED_MUL(rcos(params[2]), params[7]));

    angle     = (k + 5 + SELF(PartyMember)->arg.count) & 0xF;
    params[2] = angle << 8;
    prim->x1  = params[3] + FIXED_MUL(rsin(params[2]), params[7]);
    prim->y1  = params[4] + FIXED_MUL(rcos(params[2]), params[7]);

    k         = (k + 10 + SELF(PartyMember)->arg.count) & 0xF;
    params[2] = k << 8;
    prim->x2  = params[3] + FIXED_MUL(rsin(params[2]), params[7]);
    prim->y2  = params[4] + FIXED_MUL(rcos(params[2]), params[7]);

    setRGB0(prim, shade, shade, 0xC0);
    setRGB1(prim, 0xC0, 0xC0, 0xC0);
    setRGB2(prim, shade, shade, 0xC0);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G3));
    i++;
    if (i < 8) {
        goto draw;
    }
}

/* func_801EFCA0 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801EFD04 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"

/* D_801EFD54 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_FrostBreathSlotUpdate,
                                                                 BMagic_FrostBreathSlotUpdate};

/* D_801EFD5C */
Callback g_BMagicFrostBreathSlotStepHandlers[BMAGIC_FROST_BREATH_SLOT_STEP_COUNT] ALIGNED(4) = {
    (Callback)BMagic_FrostBreathMoteLaunch, (Callback)BMagic_FrostBreathMoteFly, (Callback)BMagic_FrostBreathMoteFade,
    (Callback)Effect_ClearEffect};
/* D_801EFD6C */
u8           g_BMagicFrostBreathHexPhases[BMAGIC_FROST_BREATH_HEX_PHASE_COUNT] ALIGNED(4) = {0x07, 0x10, 0x19, 0x27,
                                                                                             0x30, 0x39, 0x07, 0x73};
/* D_801EFD74 */
BattleEffect g_BMagicFrostBreathEffects[BMAGIC_FROST_BREATH_EFFECT_COUNT] ALIGNED(4)      = {{0}};
