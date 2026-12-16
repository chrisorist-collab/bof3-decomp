/* magic111: one source file; the bytes show no boundary inside this image. */
#include "hooks/viewport.h"
#include "magic111_03.h"

#define BMAGIC_PRISM_WAVE_STEP_COUNT  4
#define BMAGIC_PRISM_FLASH_STEP_COUNT 3

static void Effect_End(void);
/* func_801EF0F0 */
static void BMagic_PrismActorWait(void);

typedef StepHandlers3 BMagicGridActorStepHandlers;

/* D_801EEC10 */
static const BMagicGridActorStepHandlers s_BMagicPrismActorStepHandlers = {
    {BMagic_PrismActorShow, BMagic_PrismActorWait, Effect_End}
};
static PORT(const) Callback s_BMagicPrismWaveStepHandlers[BMAGIC_PRISM_WAVE_STEP_COUNT];
static PORT(const) Callback s_BMagicPrismFlashStepHandlers[BMAGIC_PRISM_FLASH_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

#include "overlays/bmagic/shared/Effect_CopyActiveBattlerToSlot.inc.c"

/* func_801EEC7C */
MATCH void BMagic_PrismStart(void) {
    PartyMember* work;
    u32          index;
    PartyMember* owner;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
    index = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 87) & BYTE_MASK;
    Effect_CopyActiveBattlerToSlot(index);
    work                                = SELF(PartyMember);
    g_BattleEffects[index].header.mode  = 0;
    g_BattleEffects[index].header.step  = 0;
    g_BattleEffects[index].slot_mode    = 1;
    g_BattleEffects[index].effect_type  = 87;
    g_BattleEffects[index].target.party = work;
    SELF(PartyMember)->param.timer++;
    index                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 87) & BYTE_MASK;
    work                                = SELF(PartyMember);
    g_BattleEffects[index].header.mode  = 1;
    g_BattleEffects[index].target.party = work;
    SELF(PartyMember)->param.timer++;
    index                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 87) & BYTE_MASK;
    owner                               = SELF(PartyMember);
    g_BattleEffects[index].header.mode  = 2;
    g_BattleEffects[index].target.party = owner;
    SELF(PartyMember)->param.timer++;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
}

/* func_801EEF44 */
MATCH void BMagic_PrismEnd(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        Battle_SelectActiveBattlerScript(4, 0);
        g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        Battle_MarkDamaged(g_Battle.target_selector);
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Effect_StartPlaying.inc.c"

/* func_801EEFF8 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF03C */
MATCH static void BMagic_PrismActorUpdate(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_ALIVE(BMagicGridActorStepHandlers, s_BMagicPrismActorStepHandlers)}

/* func_801EF0C0 */
MATCH void BMagic_PrismActorShow(void) {
    PartyMember* work;

    work              = SELF(PartyMember);
    work->draw_layer  = 2;
    work              = SELF(PartyMember);
    work->header.step = (work->header.step + 1);
}

/* func_801EF0F0 */
MATCH static void BMagic_PrismActorWait(void) {
    u8           step;
    PartyMember* work;

    work = (PartyMember*)g_BattleEffectBattler;
    step = work->param.timer;
    if (step < 2) {
        work->param.timer              = step - 1;
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EF138 */
MATCH static void Effect_End(void) {
    Effect_Reset();
}

/* func_801EF158 */
MATCH void BMagic_PrismWaveUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicPrismWaveStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        SELF(PartyMember)->vars[0]++;
        SELF(PartyMember)->vars[1]++;
        BMagic_PrismDrawWave();
    }
}

/* func_801EF1D4 */
MATCH static void BMagic_PrismWaveStart(void) {
    s32 start;

    start                        = RANDOM_MASK(0x3F);
    SELF(PartyMember)->vars[0]   = start;
    SELF(PartyMember)->vars[1]   = start + 0x1F;
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->timer     = 60;
    SELF(PartyMember)->header.step += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_CountDownAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

/* func_801EF970 */
static void BMagic_PrismDrawFlash(void);

/* Draws a full-screen semi-transparent glow quad. */
/* func_801EF330 */
MATCH void BMagic_PrismDrawWave(void) {
    POLY_G4* prim;
    s32      tpage;
    u8       r;
    u8       g;
    u8       b;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXYWH(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_WIDTH() - 1, 239);
    g_ScratchPad.cells.halves[0] = (SELF(PartyMember)->vars[0] & 0x3F) << 6;
    g_ScratchEntryWord           = (SELF(PartyMember)->vars[1] & 0x3F) << 6;
    r = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchPad.cells.halves[0]), 6) + 8);
    g = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchEntryWord), 6) + 8);
    b = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchEntryWord), 6) + 8);
    setRGB0(prim, r, g, b);
    g_ScratchPad.cells.halves[0] = ((SELF(PartyMember)->vars[0] + 0xF) & 0x3F) << 6;
    g_ScratchEntryWord           = ((SELF(PartyMember)->vars[1] + 0xF) & 0x3F) << 6;
    r                            = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchEntryWord), 6) + 8);
    g = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchPad.cells.halves[0]), 6) + 8);
    b = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchEntryWord), 6) + 8);
    setRGB1(prim, r, g, b);
    g_ScratchPad.cells.halves[0] = ((SELF(PartyMember)->vars[0] + 0x1F) & 0x3F) << 6;
    g_ScratchEntryWord           = ((SELF(PartyMember)->vars[1] + 0x1F) & 0x3F) << 6;
    r                            = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchEntryWord), 6) + 8);
    g                            = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchEntryWord), 6) + 8);
    b = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchPad.cells.halves[0]), 6) + 8);
    setRGB2(prim, r, g, b);
    g_ScratchPad.cells.halves[0] = ((SELF(PartyMember)->vars[0] + 0x2F) & 0x3F) << 6;
    g_ScratchEntryWord           = ((SELF(PartyMember)->vars[1] + 0x2F) & 0x3F) << 6;
    r = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchPad.cells.halves[0]), 6) + 8);
    g = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchPad.cells.halves[0]), 6) + 8);
    b = SELF(PartyMember)->arg.count * (FIXED_MUL(rsin(g_ScratchEntryWord), 6) + 8);
    setRGB3(prim, r, g, b);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

/* func_801EF7F8 */
MATCH static void BMagic_PrismFlashUpdate(void){
    BMAGIC_DISPATCH_AND_CALL_RUNNING(s_BMagicPrismFlashStepHandlers, BMagic_PrismDrawFlash)}

/* func_801EF870 */
MATCH static void BMagic_PrismFlashWait(void) {
    if (g_BattleEffectBattler->param.timer < 3U) {
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpByTwoAndStep.inc.c"

/* func_801EF914 */
MATCH static void BMagic_PrismFlashHold(void) {
    PartyMember* work;

    BMAGIC_TICK_ON_TIMER_ZERO(2);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_DrawFullScreenQuad.inc.c"

/* func_801EF970 */
MATCH static void BMagic_PrismDrawFlash(void) {
    POLY_F4* prim;
    s32      shade;
    s32      tpage;

    EFFECT_DRAW_FULL_SCREEN_QUAD(BMAGIC_LAYER_OVER_BATTLERS);
}

/* D_801EFA9C */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_PrismActorUpdate, BMagic_PrismWaveUpdate,
                                                                 BMagic_PrismFlashUpdate};

/* D_801EFAA8 */
static PORT(const) Callback s_BMagicPrismWaveStepHandlers[BMAGIC_PRISM_WAVE_STEP_COUNT] = {
    BMagic_PrismWaveStart, Effect_CountUpAndStep, Effect_CountDownAndStep, Effect_TickOnTimerZero};
/* D_801EFAB8 */
static PORT(const) Callback s_BMagicPrismFlashStepHandlers[BMAGIC_PRISM_FLASH_STEP_COUNT] = {
    BMagic_PrismFlashWait, Effect_CountUpByTwoAndStep, BMagic_PrismFlashHold};
