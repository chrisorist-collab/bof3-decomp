#include "magic040_03.h"

typedef StepHandlers4 BMagicEnlightenRaysStepHandlers;

static const BMagicEnlightenRaysStepHandlers s_BMagicEnlightenRayStepHandlers;

static void BMagic_EnlightenRaysDrawDisc(void);
static void BMagic_EnlightenRingStart(void);

static void BMagic_EnlightenRingStart(void);

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* func_801EEC80 */
MATCH void BMagic_EnlightenStart(void) {
    PartyMember* battler;
    PartyMember* work;
    PartyMember* task;
    PartyMember* owner;
    u16*         dest;
    u16*         src;
    u8           slot;
    u8           i;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    battler                   = g_BattleEffectBattler;
    work                      = SELF(PartyMember);
    WorldPos_Copy(&work->pos, &battler->pos);
    work->param.timer = 0;
    SELF(PartyMember)->header.mode++;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 60);
    task                               = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].target.party = task;
    SELF(PartyMember)->param.timer++;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 60);
    owner                              = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 1;
    g_BattleEffects[slot].target.party = owner;
    SELF(PartyMember)->param.timer++;
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    do {
        dest[i]      = src[i];
        dest[i + 16] = src[i + 16];
        i++;
    } while (i < 16);
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EEDFC */
MATCH void BMagic_EnlightenApply(void) {
    PartyMember* work;
    u8           slot;

    if (SELF(PartyMember)->param.timer != 0) {
        return;
    }
    if ((Battle_TryStatChange(3, g_Battle.target_selector) & BYTE_MASK) != 0) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 72);
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].pick.vars    = 3;
        g_BattleEffects[slot].arg.count    = 1;
        g_BattleEffects[slot].timer        = 0;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.timer += 1;
    } else {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 72);
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].pick.vars    = 8;
        g_BattleEffects[slot].arg.count    = 1;
        g_BattleEffects[slot].timer        = 0;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.timer += 1;
    }
    SELF(PartyMember)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EEF48 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_EnlightenRaysDrawLines(u8 start, u16 radius);
static void BMagic_EnlightenAnchorToActor(void* task);
static void BMagic_DrawShrinkingRing(void);

/* func_801EEF8C */
MATCH static void BMagic_EnlightenRaysUpdate(void) {
    BMagicEnlightenRaysStepHandlers handlers = s_BMagicEnlightenRayStepHandlers;
    u8                              next_09;

    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if ((SELF(PartyMember)->header.flags & BMAGIC_EFFECT_IN_USE) != 0 && SELF(PartyMember)->header.step != 0) {
        BMagic_EnlightenRaysDrawDisc();
        BMagic_EnlightenRaysDrawLines(SELF(PartyMember)->arg.count, SELF(PartyMember)->timer * 3);
        next_09 = SELF(PartyMember)->arg.count + 4;
        BMagic_EnlightenRaysDrawLines(next_09, SELF(PartyMember)->timer * 2);
    }
}

/* func_801EF074 */
MATCH static void BMagic_EnlightenRaysPlace(void) {
    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    COORD3_COPY(SELF(PartyMember)->pos, g_BattleEffectBattler->pos);
    BMagic_EnlightenAnchorToActor(g_Self);
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->timer     = 0;
    SELF(PartyMember)->header.step += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpTimersAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_CountUpAndStepAt32.inc.c"

/* func_801EF1D0 */
MATCH static void Effect_CountDownTimer(void) {
    BMagic_CountDownEffectTimer(1);
}

static void BMagic_EnlightenRingShrink(void);

/* func_801EF248 */
MATCH static void BMagic_EnlightenRingUpdate(void) {
    Callback handlers[BMAGIC_TASK_PAIR_COUNT] = {BMagic_EnlightenRingStart, BMagic_EnlightenRingShrink};

    handlers[SELF(PartyMember)->header.step]();
    if (SELF(PartyMember)->header.flags & 0x1) {
        if (SELF(PartyMember)->header.step != 0) {
            BMagic_DrawShrinkingRing();
        }
    }
}

/* func_801EF2D8 */
MATCH static void BMagic_EnlightenRingStart(void) {
    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    COORD3_COPY(SELF(PartyMember)->pos, g_BattleEffectBattler->pos);
    BMagic_EnlightenAnchorToActor(g_Self);
    SELF(PartyMember)->param.timer = 11;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 128;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF388 */
MATCH static void BMagic_EnlightenRingShrink(void) {
    SELF(PartyMember)->param.timer -= 1;
    SELF(PartyMember)->arg.count += SELF(PartyMember)->param.timer;
    SELF(PartyMember)->timer -= 12;
    if (SELF(PartyMember)->param.timer == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_OffsetByTargetPose.inc.c"

/* func_801EF430 */
MATCH static void BMagic_EnlightenAnchorToActor(void* task) {
    PartyMember* work;
    u32          slot;
    u8           type;

    EFFECT_OFFSET_BY_TARGET_POSE(g_BMagicEnlightenFormTypes, g_BMagicEnlightenFormOffsets,
                                 g_BMagicEnlightenCharacterOffsets);
}

#include "overlays/bmagic/shared/BMagic_DrawSpokeLines.inc.c"

/* func_801EF600 */
MATCH static void BMagic_EnlightenRaysDrawLines(u8 start, u16 radius) {
    BMAGIC_DRAW_SPOKE_LINES(u8, 32, 8, 0x1F, 7, 0x80, 0x70, 0x60);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_DrawGlowFan.inc.c"

/* func_801EF7FC */
MATCH static void BMagic_EnlightenRaysDrawDisc(void) {
    POLY_G3* poly;
    s32      tpage;
    s32      i;

    EFFECT_DRAW_GLOW_FAN(SELF(PartyMember)->timer, 0x80);
}

/* func_801EFA3C */
MATCH static void BMagic_DrawShrinkingRing(void) {
    LINE_F2* line;
    s32      tpage;
    s32      i;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    i                            = 0;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->screen_y.value;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->timer;
    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->arg.count;
    for (i = 0; i < 32; i++) {
        line = GFX_CURSOR(LINE_F2);
        SetLineF2(line);
        PSX_SET_SEMI_TRANSPARENT(line);
        g_ScratchPad.cells.halves[4] = i << 7;
        setXY0(line, g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin((s16)(i << 7)), g_ScratchPad.cells.halves[2]),
               g_ScratchPad.cells.halves[1] +
                   FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]));
        g_ScratchPad.cells.halves[4] = (i + 1) << 7;
        line->x1 = g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin((s16)((i + 1) << 7)), g_ScratchPad.cells.halves[2]);
        line->y1 =
            g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]);
        setRGB0(line, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(LINE_F2));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

/* D_801EEC10 */
static const BMagicEnlightenRaysStepHandlers s_BMagicEnlightenRayStepHandlers = {
    {BMagic_EnlightenRaysPlace, Effect_CountUpTimersAndStep, Effect_HoldWaveStep, Effect_CountDownTimer}
};

/* D_801EFC6C */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_EnlightenRaysUpdate,
                                                                 BMagic_EnlightenRingUpdate};

/* D_801EFC74 */
Pos2 g_BMagicEnlightenCharacterOffsets[BMAGIC_ENLIGHTEN_CHARACTER_OFFSET_COUNT][VEC2_AXIS_COUNT] ALIGNED(4) = {
    {{0, -20},  {1, -23} },
    {{-7, -28}, {2, -26} },
    {{9, -43},  {-7, -40}},
    {{2, -22},  {1, -20} },
    {{4, -41},  {2, -38} },
    {{-5, -34}, {-9, -32}},
    {{0, -7},   {0, -6}  },
    {{-3, -26}, {9, -20} },
    {{7, -32},  {-1, -33}},
    {{0, 0},    {0, 0}   },
    {{0, 0},    {0, 0}   }
};
/* D_801EFCCC */
Pos2 g_BMagicEnlightenFormOffsets[BMAGIC_ENLIGHTEN_FORM_OFFSET_COUNT][VEC2_AXIS_COUNT] ALIGNED(4) = {
    {{22, -6},  {12, -12} },
    {{51, -15}, {54, -26} },
    {{-8, -52}, {-12, -55}},
    {{7, -5},   {53, -26} },
    {{25, -13}, {29, -27} },
    {{33, 6},   {29, -20} },
    {{7, -5},   {16, -10} },
    {{24, -36}, {20, -44} },
    {{14, -29}, {49, -55} },
    {{14, -37}, {11, -36} },
    {{-3, -26}, {9, -20}  }
};
/* D_801EFD24 */
u8 g_BMagicEnlightenFormTypes[BMAGIC_ENLIGHTEN_FORM_TYPE_COUNT] ALIGNED(4) = {
    0x00, 0x01, 0x02, 0x03, 0x0A, 0x01, 0x00, 0x0A, 0x0A, 0x00, 0x00, 0x08,
    0x02, 0x03, 0x04, 0x09, 0x09, 0x06, 0x06, 0x00, 0x00, 0x05, 0x05, 0x07};
