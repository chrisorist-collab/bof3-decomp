#include "magic042_03.h"

typedef StepHandlers5 BMagicCounterFlareStepHandlers;

static const BMagicCounterFlareStepHandlers s_BMagicCounterFlareStepHandlers;

static void BMagic_CounterInit(void);
static void BMagic_CounterDrawGlow(void);
static void BMagic_CounterDrawRays(u8 start, u16 radius);
static void BMagic_CounterDrawSpokes(u8 start, u16 radius);
static void BMagic_CounterFlareOffset(void);

/* func_801EEC18 */
MATCH static void BMagic_CounterUpdate(void) {
    BMagic_DispatchTaskPair(BMagic_CounterInit, Effect_MarkDamagedOnZeroTick);
}

/* func_801EEC70 */
MATCH static void BMagic_CounterInit(void) {
    u32 slot;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    COORD3_COPY(SELF(PartyMember)->pos, g_BattleEffectBattler->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_COUNTER) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    SELF(PartyMember)->param.timer += 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEDA4 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEDE8 */
MATCH static void BMagic_CounterFlareUpdate(void) {
    BMagicCounterFlareStepHandlers handlers;

    handlers = s_BMagicCounterFlareStepHandlers;
    SYS_DISPATCH_TASK(handlers.steps, step, g_Self);
    if (SELF(PartyMember)->header.flags & 0x1 && SELF(PartyMember)->header.step != 0) {
        BMagic_CounterDrawGlow();
        BMagic_CounterDrawRays(0, SELF(PartyMember)->arg.count);
        BMagic_CounterDrawSpokes(SELF(PartyMember)->param.timer + 8, SELF(PartyMember)->timer);
        BMagic_CounterDrawSpokes(SELF(PartyMember)->param.timer + 0x10, SELF(PartyMember)->timer);
        BMagic_CounterDrawSpokes(SELF(PartyMember)->param.timer + 0x18, SELF(PartyMember)->timer);
    }
}

/* func_801EEF08 */
MATCH static void BMagic_CounterFlareStart(void) {
    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    COORD3_COPY(SELF(PartyMember)->pos, g_BattleEffectBattler->pos);
    BMagic_CounterFlareOffset();
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EEFB8 */
MATCH static void BMagic_CounterFlareOpen(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    work->param.timer++;
    work = SELF(PartyMember);
    work->timer++;
    if (work->timer == 4) {
        work = SELF(PartyMember);
        work->header.step++;
    }
}

/* func_801EF024 */
MATCH static void BMagic_CounterFlareLengthen(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    work->param.timer++;
    work = SELF(PartyMember);
    work->arg.count += 8;
    if (work->arg.count == 80) {
        work = SELF(PartyMember);
        work->header.step++;
    }
}

/* func_801EF090 */
MATCH static void BMagic_CounterFlareGrow(void) {
    u8 timer;

    SELF(PartyMember)->param.timer += 1;
    SELF(PartyMember)->arg.count += 4;
    timer                    = SELF(PartyMember)->timer + 4;
    SELF(PartyMember)->timer = timer;
    if ((timer & BYTE_MASK) == 32) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF118 */
MATCH static void BMagic_CounterFlareEnd(void) {
    u8 count;
    u8 timer_next;

    SELF(PartyMember)->param.timer += 1;
    count = SELF(PartyMember)->arg.count;
    if (count != 0) {
        SELF(PartyMember)->arg.count = count - 0xC;
    }
    timer_next               = SELF(PartyMember)->timer - 4;
    SELF(PartyMember)->timer = timer_next;
    if (!(timer_next & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_OffsetByTargetPose.inc.c"

/* func_801EF1B0 */
MATCH static void BMagic_CounterFlareOffset(void) {
    PartyMember* work;
    u32          slot;
    u8           type;

    EFFECT_OFFSET_BY_TARGET_POSE(g_BMagicCounterFormTypes, g_BMagicCounterFormOffsets, g_BMagicCounterCharacterOffsets);
}

/* func_801EF380 */
MATCH static void BMagic_CounterDrawRays(u8 start, u16 radius) {
    LINE_G2* line;
    s32      tpage;
    u8       i;

    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->screen_y.value;
    tpage                        = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    for (i = start; i < start + 32; i += 16) {
        line = GFX_CURSOR(LINE_G2);
        SetLineG2(line);
        PSX_SET_SEMI_TRANSPARENT(line);
        g_ScratchPad.cells.halves[4] = (i & 0x1F) << 7;
        setXY2(line, g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1],
               g_ScratchPad.cells.halves[0] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), radius),
               g_ScratchPad.cells.halves[1] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), radius));
        setRGB0(line, 0xC0, 0xC0, 0xC0);
        setRGB1(line, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(LINE_G2));
        g_ScratchPad.cells.halves[2] = radius / 3 * 2;
        line                         = GFX_CURSOR(LINE_G2);
        SetLineG2(line);
        PSX_SET_SEMI_TRANSPARENT(line);
        g_ScratchPad.cells.halves[4] = (i & 0x1F) << 7;
        setXY2(line, g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1] - 1,
               g_ScratchPad.cells.halves[0] +
                   FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]),
               g_ScratchPad.cells.halves[1] +
                   FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]) - 1);
        PSX_SET_NEUTRAL_RGB(line);
        setRGB1(line, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(LINE_G2));
        line = GFX_CURSOR(LINE_G2);
        SetLineG2(line);
        PSX_SET_SEMI_TRANSPARENT(line);
        g_ScratchPad.cells.halves[4] = (i & 0x1F) << 7;
        setXY2(line, g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1] + 1,
               g_ScratchPad.cells.halves[0] +
                   FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]),
               g_ScratchPad.cells.halves[1] +
                   FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[2]) + 1);
        PSX_SET_NEUTRAL_RGB(line);
        setRGB1(line, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(LINE_G2));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

#include "overlays/bmagic/shared/BMagic_DrawSpokeLines.inc.c"

/* func_801EF71C */
MATCH static void BMagic_CounterDrawSpokes(u8 start, u16 radius) {
    BMAGIC_DRAW_SPOKE_LINES(s16, 128, 32, 0x7F, 5, 0x80, 0x80, 0x20);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_DrawGlowFan.inc.c"

/* func_801EF920 */
MATCH static void BMagic_CounterDrawGlow(void) {
    POLY_G3* poly;
    s32      tpage;
    s32      i;

    EFFECT_DRAW_GLOW_FAN((SELF(PartyMember)->timer >> 1) + RANDOM_MASK(3), 0x60);
}

/* D_801EEC04 */
static const BMagicCounterFlareStepHandlers s_BMagicCounterFlareStepHandlers = {
    {BMagic_CounterFlareStart, BMagic_CounterFlareOpen, BMagic_CounterFlareLengthen, BMagic_CounterFlareGrow,
     BMagic_CounterFlareEnd}
};

/* D_801EFB70 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_CounterFlareUpdate};

/* D_801EFB74 */
Pos2 g_BMagicCounterCharacterOffsets[BMAGIC_COUNTER_CHARACTER_OFFSET_COUNT][VEC2_AXIS_COUNT] ALIGNED(4) = {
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
/* D_801EFBCC */
Pos2 g_BMagicCounterFormOffsets[BMAGIC_COUNTER_FORM_OFFSET_COUNT][VEC2_AXIS_COUNT] ALIGNED(4) = {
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
/* D_801EFC24 */
u8 g_BMagicCounterFormTypes[BMAGIC_COUNTER_FORM_TYPE_COUNT] ALIGNED(4) = {
    0x00, 0x01, 0x02, 0x03, 0x0A, 0x01, 0x00, 0x0A, 0x0A, 0x00, 0x00, 0x08,
    0x02, 0x03, 0x04, 0x09, 0x09, 0x06, 0x06, 0x00, 0x00, 0x05, 0x05, 0x07};
