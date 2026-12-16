/* magic159: one source file; the bytes show no boundary inside this image. */
#include "magic159_03.h"

#define BMAGIC_GLOOM_FLARE_STEP_COUNT 4

static PORT(const) Callback s_BMagicGloomFlareStepHandlers[BMAGIC_GLOOM_FLARE_STEP_COUNT];

static void BMagic_GloomInit(void);

/* func_801EEC04 */
MATCH static void BMagic_GloomUpdate(void) {
    Callback handlers[BMAGIC_TASK_PAIR_COUNT] = {BMagic_GloomInit, Effect_MarkDamagedOnZeroTick};

    SYS_DISPATCH_TASK(handlers, mode, g_Self);
}

/* func_801EEC5C */
MATCH static void BMagic_GloomInit(void) {
    PartyMember* work;
    PartyMember* target;
    u16*         src;
    u16*         dest;
    u16          i;
    u32          slot;

    work              = SELF(PartyMember);
    work->pos.x.fixed = g_BattleSelectedActor->pos.x.fixed;
    work->pos.y.fixed = g_BattleSelectedActor->pos.y.fixed;
    work->pos.z.fixed = g_BattleSelectedActor->pos.z.fixed;
    work->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_GLOOM) & BYTE_MASK;
    target                             = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].arg.count    = 8;
    g_BattleEffects[slot].target.party = target;
    SELF(PartyMember)->param.timer += 1;
    BMAGIC_BRIGHTEN_PALETTE_ROW(dest, src, i);
    g_GfxPalettePending = 1;
    Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEDE4 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_GloomDrawFlare(void);

/* func_801EEE28 */
MATCH static void BMagic_GloomFlareUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicGloomFlareStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Battle_ProjectRange();
        SELF(PartyMember)->screen_x.value += 8;
        SELF(PartyMember)->screen_y.value -= 0x10;
        BMagic_GloomDrawFlare();
    }
}

/* func_801EEEC8 */
MATCH static void BMagic_GloomFlareWait(void) {
    PartyMember* src;
    PartyMember* dest;

    if (--SELF(PartyMember)->arg.count == 0) {
        src                      = g_BattleEffectBattler;
        dest                     = SELF(PartyMember);
        dest->pos.x.fixed        = src->pos.x.fixed;
        dest->pos.y.fixed        = src->pos.y.fixed;
        dest->pos.z              = src->pos.z;
        dest->arg.count          = 0x10;
        SELF(PartyMember)->timer = 0;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EEF58 */
MATCH static void BMagic_GloomFlareGrow(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    work->arg.count++;
    work = SELF(PartyMember);
    work->timer += 2;
    if (work->timer == 16) {
        work = SELF(PartyMember);
        work->header.step++;
    }
}

/* func_801EEFC4 */
MATCH static void BMagic_GloomFlareHold(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer > 32) {
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EF014 */
MATCH static void BMagic_GloomFlareEnd(void) {
    PartyMember* work;
    PartyMember* active;
    u8           count;

    work = SELF(PartyMember);
    work->arg.count++;
    work        = SELF(PartyMember);
    count       = work->timer - 2;
    work->timer = count;
    if (count == 0) {
        active = g_BattleEffectBattler;
        active->param.timer--;
        Effect_Reset();
    }
}

/* func_801EF08C */
MATCH static void BMagic_GloomDrawFlare(void) {
    POLY_GT4* prim;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count << 1;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->timer << 3;
    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->timer;
    prim                         = GFX_CURSOR(POLY_GT4);
    SetPolyGT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(3584), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(3584), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(2560), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(2560), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(512), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(512), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(1536), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(1536), g_ScratchPad.cells.halves[0]));
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256);
    prim->clut  = GetClut(0, 506);
    setUVWH(prim, 8, 8, 79, 64);
    setRGB0(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
    setRGB1(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
    setRGB2(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
    setRGB3(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_GT4));
}

/* D_801EF420 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_GloomFlareUpdate};

/* D_801EF424 */
static PORT(const) Callback s_BMagicGloomFlareStepHandlers[BMAGIC_GLOOM_FLARE_STEP_COUNT] = {
    BMagic_GloomFlareWait, BMagic_GloomFlareGrow, BMagic_GloomFlareHold, BMagic_GloomFlareEnd};
