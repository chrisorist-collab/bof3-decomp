#include "magic166_03.h"
#include "overlays/bmagic/shared/BMagic_SetupEffectMatrix.h"

#define BMAGIC_MONOPOLIZE_STAR_STEP_COUNT 2

static PORT(const) Callback s_BMagicMonopolizeStarStepHandlers[BMAGIC_MONOPOLIZE_STAR_STEP_COUNT];

/* func_801EED04 */
static void BMagic_SpawnHiddenEffects(void);
static void BMagic_DispatchEffectMode(void);
static void BMagic_MonopolizeStarSetMatrix(void);
static void BMagic_MonopolizeStarDraw(void);

/* func_801EEC04 */
MATCH static void BMagic_MonopolizeTask(void) {
    PartyMember* saved_task;
    PartyMember* saved_battler;
    u8           i;

    BMagic_DispatchTaskPair(BMagic_SpawnHiddenEffects, Effect_MarkDamagedOnZeroTick);

    BMAGIC_RUN_EFFECT_SLOTS(g_BMagicMonopolizeEffects, BMagic_DispatchEffectMode);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_SpawnHiddenEffects.inc.c"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEEF0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEF34 */
MATCH void BMagic_MonopolizeStarRun(void) {
    BMAGIC_DISPATCH_AND_DRAW_IN_OWN_MATRIX(s_BMagicMonopolizeStarStepHandlers, BMagic_MonopolizeStarSetMatrix,
                                           BMagic_MonopolizeStarDraw);
}

/* At the ticker's zero, places the effect on the battler offset by the angle byte 0x0B and starts its fall from a random tint row. */
/* func_801EEFBC */
MATCH static void BMagic_MonopolizeStarPlace(void) {
    u8   count;
    s32  phase;
    s32  entry;
    s16* angle_cell;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        angle_cell  = &g_ScratchPad.cells.halves[2];
        phase       = SELF(PartyMember)->param.timer & 0xF;
        *angle_cell = phase << 8;
        /* kept: (s16) types the rsin angle; without it GCC folds the two shifts. */
        SELF(PartyMember)->pos.x.fixed =
            g_BattleEffectBattler->pos.x.fixed + FIXED_MUL(rsin((s16)(phase << 8)), 0x8000);
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + FIXED_MUL(rcos(*angle_cell), 0x8000);
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
        entry                          = RANDOM_MASK(7) * 3;
        SELF(PartyMember)->tint.rgb.r  = g_BMagicMonopolizeTintColors[entry];
        SELF(PartyMember)->tint.rgb.g  = g_BMagicMonopolizeTintColors[entry + 1];
        SELF(PartyMember)->tint.rgb.b  = g_BMagicMonopolizeTintColors[entry + 2];
        SELF(PartyMember)->vars[2]     = 0x80;
        SELF(PartyMember)->vars[5]     = -8;
        SELF(PartyMember)->arg.count   = 1;
        SELF(PartyMember)->timer       = 16;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF138 */
MATCH static void BMagic_MonopolizeStarDrift(void) {
    s16* angle_cell;
    u8   phase;
    u8   count;

    angle_cell  = &g_ScratchPad.cells.halves[2];
    phase       = SELF(PartyMember)->param.timer & 0x1F;
    *angle_cell = phase << 7;
    SELF(PartyMember)->pos.x.fixed += FIXED_MUL(rsin(phase << 7), 0x1000);
    SELF(PartyMember)->pos.y.fixed += FIXED_MUL(rcos(*angle_cell), 0x1000);
    SELF(PartyMember)->vars[2] += SELF(PartyMember)->vars[5];
    COORD_INT(SELF(PartyMember)->pos.z) += SELF(PartyMember)->vars[2];
    count = SELF(PartyMember)->arg.count;
    if ((count & BYTE_MASK) != 0x10) {
        SELF(PartyMember)->arg.count = count + 1;
    } else if (--SELF(PartyMember)->timer == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.flags = 0;
        SELF(PartyMember)->header.mode  = 0;
        SELF(PartyMember)->header.step  = 0;
        SELF(PartyMember)->sub.sub_step = 0;
        SELF(PartyMember)->pick.vars    = 0;
    }
}

/* func_801EF284 */
MATCH static void BMagic_MonopolizeStarSetMatrix(void) {
    BMAGIC_SETUP_EFFECT_MATRIX();
}

/* func_801EF380 */
#include "overlays/bmagic/shared/BMagic_DrawStarQuads.inc.c"

/* func_801EF380 */
MATCH static void BMagic_MonopolizeStarDraw(void) {
    BMAGIC_DRAW_STAR_QUADS();
}

#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* D_801EF700 */
u8 g_BMagicMonopolizeTintColors[BMAGIC_MONOPOLIZE_TINT_COLOR_COUNT] ALIGNED(4) = {
    0x0C, 0x02, 0x02, 0x0C, 0x08, 0x08, 0x0C, 0x0C, 0x02, 0x06, 0x0C, 0x06,
    0x06, 0x06, 0x0C, 0x0A, 0x0C, 0x04, 0x0C, 0x02, 0x0B, 0x02, 0x0C, 0x06};
/* D_801EF718 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_MonopolizeStarRun};

/* func_801EF69C */

/* D_801EF71C */
static PORT(const) Callback s_BMagicMonopolizeStarStepHandlers[BMAGIC_MONOPOLIZE_STAR_STEP_COUNT] = {
    BMagic_MonopolizeStarPlace, BMagic_MonopolizeStarDrift};

/* D_801EF724 */
BattleEffect g_BMagicMonopolizeEffects[BMAGIC_EFFECT_COUNT] ALIGNED(4) = {{0}};
