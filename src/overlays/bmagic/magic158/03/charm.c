#include "magic158_03.h"
#include "overlays/bmagic/shared/BMagic_SetupEffectMatrix.h"

#define BMAGIC_CHARM_MOTE_STEP_COUNT 3

static void BMagic_CharmMoteSetMatrix(void);
static PORT(const) Callback s_BMagicCharmMoteStepHandlers[BMAGIC_CHARM_MOTE_STEP_COUNT];

/* func_801EED04 */
static void BMagic_SpawnHiddenEffects(void);
static void BMagic_CharmMoteDraw(void);
static void BMagic_DispatchEffectMode(void);

#include "overlays/bmagic/shared/Effect_RunSlotsWithSetup.inc.c"

#include "overlays/bmagic/shared/BMagic_SpawnHiddenEffects.inc.c"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEEF0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEF34 */
MATCH void BMagic_CharmMoteRun(void) {
    BMAGIC_DISPATCH_AND_DRAW_IN_OWN_MATRIX(s_BMagicCharmMoteStepHandlers, BMagic_CharmMoteSetMatrix,
                                           BMagic_CharmMoteDraw);
}

/* At the ticker's zero, places the effect half a cell from the battler by the angle byte 0x0B and starts its rise from a random tint row. */
/* func_801EEFBC */
MATCH static void BMagic_CharmMoteStart(void) {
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
        /* kept: (s16) types the rsin angle; without it GCC folds the two shifts and the body is 4 bytes short. */
        SELF(PartyMember)->pos.x.fixed =
            g_BattleEffectBattler->pos.x.fixed + FIXED_MUL(rsin((s16)(phase << 8)), 0x8000);
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + FIXED_MUL(rcos(*angle_cell), 0x8000);
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + TO_COORD(1152);
        entry                          = RANDOM_MASK(7) * 3;
        SELF(PartyMember)->tint.rgb.r  = g_BMagicCharmTintColors[entry];
        SELF(PartyMember)->tint.rgb.g  = g_BMagicCharmTintColors[entry + 1];
        SELF(PartyMember)->tint.rgb.b  = g_BMagicCharmTintColors[entry + 2];
        SELF(PartyMember)->vars[2]     = 0x80;
        SELF(PartyMember)->vars[5]     = -0x10;
        SELF(PartyMember)->arg.count   = 8;
        SELF(PartyMember)->timer       = 2;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF140 */
MATCH static void BMagic_CharmMoteToOwner(void) {
    u8 count;
    u8 timer;

    count                               = SELF(PartyMember)->arg.count;
    COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(SELF(PartyMember)->pos.z) - 0x60;
    if ((count & BYTE_MASK) != 0x10) {
        SELF(PartyMember)->arg.count = count + 1;
    }
    timer = SELF(PartyMember)->timer;
    if (timer != 16) {
        SELF(PartyMember)->timer = timer + 2;
    }
    if (COORD_INT(SELF(PartyMember)->pos.z) == COORD_INT(g_BattleEffectBattler->pos.z)) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF1C8 */
MATCH static void BMagic_CharmMoteDrift(void) {
    s16* angle_cell;
    u8   phase;

    angle_cell  = &g_ScratchPad.cells.halves[2];
    phase       = SELF(PartyMember)->param.timer & 0xF;
    *angle_cell = phase << 8;
    SELF(PartyMember)->pos.x.fixed += FIXED_MUL(rsin(phase << 8), 0x1000);
    SELF(PartyMember)->pos.y.fixed += FIXED_MUL(rcos(*angle_cell), 0x1000);
    SELF(PartyMember)->vars[2] += SELF(PartyMember)->vars[5];
    COORD_INT(SELF(PartyMember)->pos.z) += SELF(PartyMember)->vars[2];
    if (--SELF(PartyMember)->timer == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.flags = 0;
        SELF(PartyMember)->header.mode  = 0;
        SELF(PartyMember)->header.step  = 0;
        SELF(PartyMember)->sub.sub_step = 0;
        SELF(PartyMember)->pick.vars    = 0;
    }
}

/* func_801EF2F0 */
MATCH static void BMagic_CharmMoteSetMatrix(void) {
    BMAGIC_SETUP_EFFECT_MATRIX();
}

/* func_801EF3EC */
#include "overlays/bmagic/shared/BMagic_DrawStarQuads.inc.c"

/* func_801EF3EC */
MATCH static void BMagic_CharmMoteDraw(void) {
    BMAGIC_DRAW_STAR_QUADS();
}

#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* D_801EF76C */
u8 g_BMagicCharmTintColors[BMAGIC_CHARM_TINT_COLOR_COUNT] ALIGNED(4) = {0x0C, 0x02, 0x02, 0x0C, 0x08, 0x08, 0x0C, 0x0C,
                                                                        0x02, 0x06, 0x0C, 0x06, 0x06, 0x06, 0x0C, 0x0A,
                                                                        0x0C, 0x04, 0x0C, 0x02, 0x0B, 0x02, 0x0C, 0x06};
/* D_801EF784 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_CharmMoteRun};

/* func_801EF708 */

/* D_801EF788 */
static PORT(const) Callback s_BMagicCharmMoteStepHandlers[BMAGIC_CHARM_MOTE_STEP_COUNT] = {
    BMagic_CharmMoteStart, BMagic_CharmMoteToOwner, BMagic_CharmMoteDrift};

/* D_801EF794 */
BattleEffect g_BMagicCharmEffects[BMAGIC_EFFECT_COUNT] ALIGNED(4) = {{0}};
