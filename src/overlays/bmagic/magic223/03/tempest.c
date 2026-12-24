#include "magic223_03.h"
#include "hooks/viewport.h"

#include "overlays/bmagic/shared/Effect_RunSlots.inc.c"

/* Starts the effect at the caster: clears the slots, spawns the driver and 48 particles and builds the two effect palette rows. */
/* func_801EED18 */
MATCH void BMagic_TempestStart(void) {
    PartyMember* target;
    u32          i;
    u32          slot;
    u16*         palette;
    u16*         arena;

    i = 0;
    do {
        BMAGIC_EFFECT_SLOTS[i].header.flags = 0;
        BMAGIC_EFFECT_SLOTS[i].header.mode  = 0;
        BMAGIC_EFFECT_SLOTS[i].header.step  = 0;
        i++;
    } while (i < BMAGIC_EFFECT_COUNT);

    SELF(PartyMember)->facing      = g_BattleEffectBattler->facing;
    SELF(PartyMember)->pos.x       = g_BattleEffectBattler->pos.x;
    SELF(PartyMember)->pos.y       = g_BattleEffectBattler->pos.y;
    SELF(PartyMember)->pos.z       = g_BattleEffectBattler->pos.z;
    SELF(PartyMember)->arg.count   = 8;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode++;

    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 99) & BYTE_MASK;
    target                             = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].target.party = target;
    SELF(PartyMember)->param.timer++;

    for (i = 0; i < 0x30; i++) {
        slot = BMagic_AllocEffect() & BYTE_MASK;
        if (slot != BYTE_MASK) {
            PartyMember* target;

            target                                 = SELF(PartyMember);
            BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
            BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;
            BMAGIC_EFFECT_SLOTS[slot].target.party = target;
            BMAGIC_EFFECT_SLOTS[slot].arg.count    = ((i >> 3) << 4) + RANDOM_MASK(0xF) + 1;
            SELF(PartyMember)->param.timer++;
        }
    }

    i       = 1;
    palette = BATTLE_EFFECT_PALETTE_COLORS;
    arena   = BATTLE_PALETTE_SOURCE_COLORS;
    for (; i < 0x10; i++) {
        palette[0]  = arena[0] | 0x8000;
        palette[16] = arena[16] | 0x8000;
        palette++;
        arena++;
    }
    BATTLE_EFFECT_PALETTE_COLORS[-1] = 0;
    BATTLE_EFFECT_PALETTE_COLORS[15] = 0;
    g_GfxPalettePending              = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_RequestTargetOnTimerZero.inc.c"

/* When the effect ticker is zero, marks the hit applied and the effect playing, tells the battle UI and runs the effect player's follow-up. */
/* func_801EEFB4 */
MATCH void BMagic_TempestEnd(void) {
    u16* flags;

    if (SELF(PartyMember)->param.timer == 0) {
        BATTLE_RAISE_STATE(BATTLE_STATE_DAMAGE_APPLIED | BATTLE_STATE_EFFECT_PLAYING);
        Battle_MarkDamaged(g_Battle.target_selector);
        Effect_Reset();
    }
}

/* func_801EF00C */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_TempestFlashDraw(void);
static void BMagic_TempestGustDraw(void);

/* func_801EF050 */
MATCH static void BMagic_TempestFlashUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicEffectModeHandlers + 1, step, g_Self);
    if (SELF(PartyMember)->header.flags != 0) {
        BMagic_TempestFlashDraw();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_ArmCounterNextStep.inc.c"

#include "overlays/bmagic/shared/Effect_CountUpAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_StepWhileTickUnderTwo.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

/* func_801EF1E8 */
MATCH static void BMagic_TempestFlashDraw(void) {
    POLY_G4* prim;
    s32*     dark;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    if (g_BattleEffectBattler->facing & 1) {
        setXYWH(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_WIDTH() - 1, 239);
    } else {
        setXY4(prim, HOOK_VIEWPORT_RIGHT() - 1, 0, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT() - 1, 0xEF,
               HOOK_VIEWPORT_LEFT(), 0xEF);
    }
    dark                        = &g_ScratchPad.cells.words[2];
    *dark                       = SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.words[3] = SELF(PartyMember)->arg.count * 8;
    setRGB0(prim, prim->r3 = g_ScratchPad.cells.words[3], prim->g3 = g_ScratchPad.cells.words[3],
            prim->b3 = g_ScratchPad.cells.words[3]);
    setRGB1(prim, prim->r2 = *dark, prim->g2 = *dark, prim->b2 = *dark);
    GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G4));
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
}

/* func_801EF3C0 */
MATCH void BMagic_TempestGustUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicTempestGustModeHandlers, mode, g_Self);
}

/* func_801EF404 */
MATCH void BMagic_TempestGustStep(void){
    BMAGIC_DISPATCH_AND_CALL_RUNNING(g_BMagicTempestGustStepHandlers, BMagic_TempestGustDraw)}

/* func_801EF47C */
MATCH void BMagic_TempestGustLaunch(void) {
    s32* angle_cell;
    s32  phase;

    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
        COORD3_COPY(SELF(PartyMember)->pos, g_BattleEffectBattler->pos);
        Battle_ProjectRange();
        angle_cell  = &g_ScratchPad.cells.words[1];
        phase       = (SELF(PartyMember)->param.timer & 7) << 8;
        *angle_cell = phase;
        phase += ANGLE_90;
        *angle_cell = phase + g_BMagicTempestFacingAngles[SELF(PartyMember)->facing];
        SELF(PartyMember)->screen_x.value += FIXED_MUL(rsin(*angle_cell), 72);
        SELF(PartyMember)->screen_y.value += FIXED_MUL(rcos(*angle_cell), 72);
        SELF(PartyMember)->vars[2] = g_BMagicTempestFacingAngles[SELF(PartyMember)->facing];
        if (g_Battle.action_id == ABILITY_TEMPEST) {
            SELF(PartyMember)->param.timer = 0;
        } else {
            SELF(PartyMember)->param.timer = 16;
        }
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->timer     = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF628 */
MATCH void BMagic_TempestGustDrift(void) {
    s32 offset;
    u8  timer;

    SELF(PartyMember)->screen_x.value += FIXED_MUL(rsin(SELF(PartyMember)->vars[2]), 8);
    offset = FIXED_MUL(rcos(SELF(PartyMember)->vars[2]), 8);
    SELF(PartyMember)->screen_y.value += offset;
    SELF(PartyMember)->arg.count += 1;
    timer                    = SELF(PartyMember)->timer + 4;
    SELF(PartyMember)->timer = timer;
    if ((timer & BYTE_MASK) == 16) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF6E0 */
MATCH void BMagic_TempestGustSweep(void) {
    s32 cosine;

    SELF(PartyMember)->screen_x.value += FIXED_MUL(rsin(SELF(PartyMember)->vars[2]), 0x18);
    cosine = rcos(SELF(PartyMember)->vars[2]);
    SELF(PartyMember)->screen_y.value += FIXED_MUL(cosine, 0x18);
    SELF(PartyMember)->arg.count += 1;
    if (SELF(PartyMember)->arg.count == 0x14) {
        g_BattleEffectBattler->param.timer -= 1;
        Actor_Clear();
    }
}

/* func_801EF7A8 */
MATCH static void BMagic_TempestGustDraw(void) {
    POLY_FT4* prim;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    g_ScratchPad.cells.words[0] = 0x4A;
    prim                        = GFX_CURSOR(POLY_FT4);
    g_ScratchPad.cells.words[2] = SELF(PartyMember)->timer * 8;
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    g_ScratchPad.cells.words[1] = SELF(PartyMember)->vars[2] + 0xF78;
    setXY0(
        prim,
        SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(g_ScratchPad.cells.words[1]), g_ScratchPad.cells.words[0]),
        SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(g_ScratchPad.cells.words[1]), g_ScratchPad.cells.words[0]));
    g_ScratchPad.cells.words[1] = SELF(PartyMember)->vars[2] + 0x888;
    prim->x1 =
        SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(g_ScratchPad.cells.words[1]), g_ScratchPad.cells.words[0]);
    prim->y1 =
        SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(g_ScratchPad.cells.words[1]), g_ScratchPad.cells.words[0]);
    g_ScratchPad.cells.words[1] = SELF(PartyMember)->vars[2] + 0x88;
    prim->x2 =
        SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(g_ScratchPad.cells.words[1]), g_ScratchPad.cells.words[0]);
    prim->y2 =
        SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(g_ScratchPad.cells.words[1]), g_ScratchPad.cells.words[0]);
    g_ScratchPad.cells.words[1] = SELF(PartyMember)->vars[2] + 0x773;
    prim->x3 =
        SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(g_ScratchPad.cells.words[1]), g_ScratchPad.cells.words[0]);
    prim->y3 =
        SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(g_ScratchPad.cells.words[1]), g_ScratchPad.cells.words[0]);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256);
    prim->clut  = GetClut(SELF(PartyMember)->param.timer, 506);
    setUV4(prim, 8, (SELF(PartyMember)->arg.count & 3) * 32 + 8, 0x98, (SELF(PartyMember)->arg.count & 3) * 32 + 8, 8,
           (SELF(PartyMember)->arg.count & 3) * 32 + 0x28, 0x98, (SELF(PartyMember)->arg.count & 3) * 32 + 0x28);
    setRGB0(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2]);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_FT4));
}

/* func_801EFB78 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801EFBDC */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"

/* D_801EFC2C */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_TempestFlashUpdate, Effect_ArmCounterNextStep,
                                                                 Effect_CountUpAndStep, Effect_StepWhileTickUnderTwo,
                                                                 Effect_TickOnTimerZero};

/* D_801EFC40 */
PORT(const) Callback g_BMagicTempestGustModeHandlers[BMAGIC_TEMPEST_GUST_MODE_COUNT] = {BMagic_TempestGustStep};

/* D_801EFC44 */
PORT(const)
Callback g_BMagicTempestGustStepHandlers[BMAGIC_TEMPEST_GUST_STEP_COUNT] = {
    BMagic_TempestGustLaunch, BMagic_TempestGustDrift, BMagic_TempestGustSweep};

/* D_801EFC50 */
s32 g_BMagicTempestFacingAngles[BMAGIC_TEMPEST_FACING_ANGLE_COUNT] = {512, 3584, 2560, 1536};

/* D_801EFC60 */
BattleEffect g_BMagicTempestEffects[BMAGIC_TEMPEST_EFFECT_COUNT] = {0};
