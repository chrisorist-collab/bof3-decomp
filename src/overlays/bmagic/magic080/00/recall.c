/* magic080: one source file; the bytes show no boundary inside this image. */
#include "magic080_00.h"

static void BMagic_RecallDrawGlyphs(void);
/* func_801EED94 */
static void BMagic_RecallDrawCells(void);

static void BMagic_RecallRun(void);
static void BMagic_RecallStart(void);

/* func_801EEC04 */
MATCH static void BMagic_RecallTask(void) {
    ACTOR_RUN_MODE_HANDLER(BMagic_RecallStart, BMagic_RecallRun);
}

/* func_801EEC5C */
MATCH static void BMagic_RecallStart(void) {
    PartyMember* work;
    s32*         channel;
    s32          y;

    work                                = SELF(PartyMember);
    channel                             = &g_AreaScrollTargetX;
    work->pos.x.fixed                   = channel[0];
    y                                   = channel[1];
    work->pos.y.fixed                   = y;
    COORD_INT(SELF(PartyMember)->pos.z) = Area_HeightSample(work->pos.x.fixed, y);
    SELF(PartyMember)->param.timer      = RANDOM_MASK(0x3F);
    SELF(PartyMember)->arg.count        = 0x30;
    SELF(PartyMember)->header.mode += 1;
}

/* The two handlers read the variant byte already loaded in a0, so the calls pass no argument: a call with an argument adds a zero-extension the retail code folds away. */
/* func_801EECE4 */
MATCH static void BMagic_RecallRun(void) {
    u8 ticks;
    u8 count;

    Battle_ProjectRange();
    ticks = SELF(PartyMember)->param.timer;
    SELF(PartyMember)->screen_x.value -= 0x24;
    if (ticks != 0) {
        BMagic_RecallDrawGlyphs();
    } else {
        BMagic_RecallDrawCells();
    }
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        Battle_MarkDamaged(g_Battle.target_selector);
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    }
}

/* func_801EED94 */
MATCH static void BMagic_RecallDrawCells(void) {
    POLY_FT4* prim;
    s32       i;

    MAGIC080_DRAW_CELLS(6, g_BMagicRecallCellUVs, 0x100);
}

/* func_801EEF5C */
MATCH static void BMagic_RecallDrawGlyphs(void) {
    POLY_FT4* prim;
    s32       i;

    MAGIC080_DRAW_CELLS(7, g_BMagicRecallGlyphUVs, 0);
}
