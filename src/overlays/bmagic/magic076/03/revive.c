#include "magic076_03.h"

#define BMAGIC_REVIVE_SPARK_COUNT_COUNT 4
#define BMAGIC_REVIVE_SLOT_MODE_COUNT   1

static u8 s_BMagicReviveSparkCounts[BMAGIC_REVIVE_SPARK_COUNT_COUNT];
static PORT(const) Callback s_BMagicReviveSlotModeHandlers[BMAGIC_REVIVE_SLOT_MODE_COUNT];

/* func_801EEC28 */
MATCH static void BMagic_ReviveUpdate(void) {
    BMagicReviveStepHandlers handlers;
    PartyMember*             saved_task;
    PartyMember*             saved_battler;
    u8                       i;

    handlers = g_BMagicReviveModeHandlers;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);

    BMAGIC_RUN_EFFECT_SLOTS(BMAGIC_EFFECT_SLOTS, BMagic_ReviveSlotUpdate);
}

/* func_801EED48 */
MATCH void BMagic_ReviveStart(void) {
    PartyMember* actor;
    PartyMember* owner;
    u16          i;
    u8           slot;

    BMAGIC_CLEAR_EFFECTS(i);
    SELF(PartyMember)->pick.vars = BMagic_ActionIsNotRaiseDead();
    actor                        = g_Battle.selected_actor;
    SELF(PartyMember)->facing    = actor->facing;
    COORD3_COPY(SELF(PartyMember)->pos, actor->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 60;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.mode += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 98);
    owner                              = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].arg.count    = 1;
    g_BattleEffects[slot].target.party = owner;
    SELF(PartyMember)->param.timer += 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
    for (i = 0; i < AREA_PALETTE_COLORS; i++) {
        g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][i] =
            g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][i] | PSX_COLOR_STP_BIT;
    }
    for (i = 0; i < 16; i++) {
        g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][i] = g_AreaPaletteArena[2][i] | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][0];
    g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][0]   = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW][0];
    g_GfxPalettePending                             = 1;
}

/* func_801EEF5C */
#include "overlays/bmagic/shared/Effect_PreparePalette.inc.c"

#include "overlays/bmagic/shared/Effect_BrightenPalette.inc.c"

/* func_801EF11C */
MATCH void Effect_NextStep(void) {
    BMagic_AdvanceEffectStep(1);
}

/* func_801EF160 */
MATCH void Effect_DarkenPalette(void) {
    g_PaletteFades[SELF(PartyMember)->timer].offset.r--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b--;
    if (--SELF(PartyMember)->arg.count == 0) {
        GFX_PaletteFreeFadeTarget(g_Battle.selected_actor);
        SELF(PartyMember)->header.mode++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* Whether the queued action is an ability other than Raise Dead (the spell or the skill). */
/* func_801EF2E8 */
MATCH u8 BMagic_ActionIsNotRaiseDead(void) {
    if (LOBU(g_Battle.action_type) == BATTLE_ACTION_ABILITY) {
        switch (g_Battle.action_id) {
            case ABILITY_RAISE_DEAD:
            case ABILITY_RAISE_DEAD_SKILL:
                return 0;
            default:
                return 1;
            case ABILITY_RESURRECT:
                return 1;
        }
    }
    return 0;
}

/* func_801EF330 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_RevivePillarDraw(void);
static void BMagic_DrawRingQuads(void);
static void BMagic_DrawRingTriangles(void);

/* func_801EF374 */
MATCH static void BMagic_RevivePillarUpdate(void){
    BMAGIC_DISPATCH_PROJECT_AND_DRAW(g_BMagicRevivePillarStepHandlers, BMagic_RevivePillarDraw)}

/* func_801EF3F4 */
MATCH static void BMagic_RevivePillarPlace(void) {
    PartyMember* work;
    u8           timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->pick.variant = g_BattleEffectBattler->pick.variant;
        work                            = SELF(PartyMember);
        work->pos.x.fixed               = g_BattleEffectBattler->pos.x.fixed;
        work->pos.y.fixed               = g_BattleEffectBattler->pos.y.fixed;
        work->pos.z.fixed               = g_BattleEffectBattler->pos.z.fixed + 0x00C00000;
        SELF(PartyMember)->arg.count    = 0;
        SELF(PartyMember)->timer        = 60;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF4A8 */
MATCH static void BMagic_RevivePillarSpawnSparks(void) {
    PartyMember* battler;
    u8           tick;
    u8           i;
    u8           slot;

    tick                         = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = tick;
    if (tick == 16) {
        for (i = 0; i < s_BMagicReviveSparkCounts[SELF(PartyMember)->pick.variant]; i++) {
            slot = BMagic_AllocEffect();
            if (slot != GAME_NONE) {
                battler                                = g_BattleEffectBattler;
                BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
                BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;
                BMAGIC_EFFECT_SLOTS[slot].target.party = battler;
                BMAGIC_EFFECT_SLOTS[slot].arg.count    = RANDOM_MASK(0xF) + 16;
                g_BattleEffectBattler->param.timer += 1;
            }
        }
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

/* func_801EF698 */
MATCH static void BMagic_RevivePillarDraw(void) {
    POLY_FT4* prim;
    s16       x;
    s16       y;
    s16       half_w;
    s16       height;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 1, sizeof(DR_MODE));
    if (SELF(PartyMember)->pick.variant != 0) {
        height = 0x60;
        half_w = 0x38;
    } else {
        height = 0x40;
        half_w = 0x18;
    }
    prim                         = GFX_CURSOR(POLY_FT4);
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count << 3;
    x                            = SELF(PartyMember)->screen_x.value;
    y                            = SELF(PartyMember)->screen_y.value;
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, x - half_w, y - height, x + half_w, y - height, x - half_w, y, x + half_w, y);
    prim->tpage = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 0x340, 0x100);
    prim->clut  = GetClut(0, 0x1FA);
    if (SELF(PartyMember)->pick.variant != 0) {
        setUVWH(prim, 8, 8, 112, 96);
    } else {
        setUVWH(prim, 0x78, 8, 48, 64);
    }
    setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 1, sizeof(POLY_FT4));
}

/* func_801EF8A8 */
MATCH void BMagic_ReviveSlotUpdate(void) {
    SYS_DISPATCH_TASK(s_BMagicReviveSlotModeHandlers, mode, g_Self);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_DrawRings.inc.c"

/* func_801EFA60 */
MATCH void BMagic_ReviveSparkLaunch(void) {
    s16* angle;
    s32  speed;
    u8   count;
    u8   phase;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        if (SELF(PartyMember)->param.timer == 0) {
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x01));
        }
        SELF(PartyMember)->vars[0] = 8;
        angle                      = &g_ScratchPad.cells.halves[2];
        phase                      = SELF(PartyMember)->param.timer & 0xF;
        *angle                     = phase << 8;
        SELF(PartyMember)->pos.x.fixed =
            g_BattleEffectBattler->pos.x.fixed + rsin(phase << 8) * SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + rcos(*angle) * SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + 0x800000;
        speed                          = (RANDOM_MASK(3) << 20) + 0x200000;
        SELF(PartyMember)->vars[2]     = speed;
        SELF(PartyMember)->vars[5]     = speed / 16;
        SELF(PartyMember)->tint.rgb.r  = (RANDOM_MASK(7)) + 6;
        SELF(PartyMember)->tint.rgb.g  = (RANDOM_MASK(7)) + 6;
        SELF(PartyMember)->tint.rgb.b  = (RANDOM_MASK(7)) + 6;
        SELF(PartyMember)->arg.count   = 0;
        SELF(PartyMember)->timer       = 16;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFC30 */
/* func_801EFD60 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_RingSpread.inc.c"

/* func_801EFD60 */

/* D_801F0488 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_RevivePillarUpdate};

/* D_801F048C */
PORT(const)
Callback g_BMagicRevivePillarStepHandlers[BMAGIC_REVIVE_PILLAR_STEP_COUNT] = {
    BMagic_RevivePillarPlace, BMagic_RevivePillarSpawnSparks, Effect_CountDownAndStep, Effect_TickOnTimerZero};

/* D_801F049C */
static u8 s_BMagicReviveSparkCounts[BMAGIC_REVIVE_SPARK_COUNT_COUNT] = {0x10, 0x18, 0x00, 0x00};

/* D_801F04A0 */
static PORT(const) Callback s_BMagicReviveSlotModeHandlers[BMAGIC_REVIVE_SLOT_MODE_COUNT] = {Effect_DrawRings};

/* D_801F04A4 */
BattleEffect g_BMagicReviveEffects[BMAGIC_REVIVE_EFFECT_COUNT] = {0};

/* func_801F03D4 */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F0438 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"
