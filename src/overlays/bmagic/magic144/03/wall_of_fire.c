#include "magic144_03.h"

#define BMAGIC_WALL_OF_FIRE_SLOT_MODE_COUNT  2
#define BMAGIC_WALL_OF_FIRE_FLAME_STEP_COUNT 4
#define BMAGIC_WALL_OF_FIRE_GLOW_STEP_COUNT  4

static void BMagic_WallOfFireInit(void);
static PORT(const) Callback s_BMagicWallOfFireSlotModeHandlers[BMAGIC_WALL_OF_FIRE_SLOT_MODE_COUNT];
static PORT(const) Callback s_BMagicWallOfFireFlameStepHandlers[BMAGIC_WALL_OF_FIRE_FLAME_STEP_COUNT];
static PORT(const) Callback s_BMagicWallOfFireGlowStepHandlers[BMAGIC_WALL_OF_FIRE_GLOW_STEP_COUNT];
static void Effect_DrawFlameColumn(void);
static void BMagic_WallOfFireDrawGlow(void);

/* func_801EEC04 */
MATCH static void BMagic_WallOfFireUpdate(void) {
    PartyMember* saved_task;
    PartyMember* saved_battler;
    u8           i;

    BMagic_DispatchTaskPair(BMagic_WallOfFireInit, Effect_StartOnZeroTick);

    BMAGIC_RUN_EFFECT_SLOTS(BMAGIC_EFFECT_SLOTS, BMagic_WallOfFireSlotUpdate);
}

/* func_801EED04 */
MATCH static void BMagic_WallOfFireInit(void) {
    PartyMember* actor;
    PartyMember* task;
    u32          i;
    u32          slot;
    u16*         src;
    u16*         dest;

    SELF(PartyMember)->param.timer = 0;
    BMAGIC_CLEAR_EFFECTS(i);
    actor = g_Battle.selected_actor;
    slot  = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_WALL_OF_FIRE) & BYTE_MASK;
    i     = 1;
    dest  = BATTLE_EFFECT_PALETTE_COLORS;
    src   = BATTLE_PALETTE_SOURCE_COLORS;
    task  = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = BMAGIC_WALL_OF_FIRE_EFFECT_TARGET;
    g_BattleEffects[slot].target.party = task;
    COORD3_COPY(g_BattleEffects[slot].pos, actor->pos);
    SELF(PartyMember)->param.timer = 1;
    for (; i < 16; i++) {
        *dest++ = *src++ | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = 0;
    g_GfxPalettePending                             = 1;
    SELF(PartyMember)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EEE9C */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEEE0 */
MATCH void BMagic_WallOfFireTargetUpdate(void) {
    BMAGIC_DISPATCH_AND_DRAW(g_BMagicWallOfFireTargetStepHandlers, BMagic_WallOfFireDrawShadow);
}

/* func_801EEF68 */
MATCH void BMagic_WallOfFireTargetSpawn(void) {
    PartyMember* work;
    u8           i;
    u8           effect_index;

    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->param.timer = 0;
    for (i = 0; i < 3; i++) {
        effect_index = BMagic_AllocEffect();
        if (effect_index != GAME_NONE) {
            work = SELF(PartyMember);
            BMAGIC_EFFECT_SLOTS[effect_index].header.mode =
                (i != 0) ? BMAGIC_WALL_OF_FIRE_SLOT_GLOW : BMAGIC_WALL_OF_FIRE_SLOT_FLAME;
            BMAGIC_EFFECT_SLOTS[effect_index].header.step = 0;
            BMAGIC_EFFECT_SLOTS[effect_index].param.timer = i;
            BMAGIC_EFFECT_SLOTS[effect_index].header.flags |= BMAGIC_EFFECT_IN_USE | ACTOR_FLAG_HIDDEN;
            BMAGIC_EFFECT_SLOTS[effect_index].target.party = work;
            SELF(PartyMember)->param.timer += 1;
        }
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF078 */
MATCH void BMagic_WallOfFireTargetHit(void) {
    u8            timer;
    PartyMember** actor;
    timer                        = SELF(PartyMember)->arg.count + 2;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 16) {
        actor = &g_Battle.selected_actor;
        GFX_PaletteFreeFadeTarget(*actor);
        GFX_PaletteAllocFade(*actor, -8, -8, -8, 1);
        Battle_MarkDamaged(g_Battle.target_selector);
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StepOnOwnTickFlag.inc.c"

/* func_801EF154 */
MATCH void BMagic_WallOfFireTargetEnd(void) {
    u8 count;

    count = SELF(PartyMember)->arg.count;
    if (count != 0) {
        SELF(PartyMember)->arg.count = count - 1;
    }
    if (SELF(PartyMember)->param.timer == 128) {
        GFX_PaletteFreeFadeTarget(g_Battle.selected_actor);
        Battle_FadePoisonedBattler(g_Battle.target_selector);
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF294 */
MATCH void BMagic_WallOfFireDrawShadow(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = 0x180;
    g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    if (SELF(PartyMember)->arg.count < 16) {
        g_ScratchPad.cells.halves[7] = SELF(PartyMember)->arg.count << 3;
    } else {
        g_ScratchPad.cells.halves[7] = 0x80;
    }

    for (i = 1; i < 9; i++) {
        prim                      = GFX_BeginPolyG3(1);
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        copyVector2(&g_ScratchPadVectors[1], &g_ScratchPadVectors[2]);
        setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]),
                  FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]), 0);
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7]);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EF510 */
MATCH void BMagic_WallOfFireSlotUpdate(void) {
    SYS_DISPATCH_TASK(s_BMagicWallOfFireSlotModeHandlers, mode, g_Self);
}

/* func_801EF554 */
MATCH static void BMagic_WallOfFireFlameUpdate(void){
    BMAGIC_DISPATCH_PROJECT_AND_DRAW(s_BMagicWallOfFireFlameStepHandlers, Effect_DrawFlameColumn)}
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartAtTarget.inc.c"

/* func_801EF654 */
MATCH static void BMagic_WallOfFireFlameGrow(void) {
    EFFECT_ADVANCE_AT_COUNT(4, 0x11);
}

/* func_801EF818 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_FlameColumn.inc.c"

/* func_801EF818 */

/* func_801EFF74 */
MATCH static void BMagic_WallOfFireGlowUpdate(void) {
    PartyMember* work;
    u16          x;
    u16          y;

    SYS_DISPATCH_BYTE(s_BMagicWallOfFireGlowStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Battle_ProjectRange();
        work = SELF(PartyMember);
        if (work->param.timer == 1) {
            x = work->screen_x.value - BMAGIC_WALL_OF_FIRE_GLOW_DRIFT_X;
            y = work->screen_y.value;
        } else {
            x = work->screen_x.value + BMAGIC_WALL_OF_FIRE_GLOW_DRIFT_X;
            y = work->screen_y.value;
        }
        y -= BMAGIC_WALL_OF_FIRE_GLOW_RISE_Y;
        work->screen_x.value = x;
        work->screen_y.value = y;
        BMagic_WallOfFireDrawGlow();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_AppearAtTarget.inc.c"

/* func_801F00A0 */
MATCH static void BMagic_WallOfFireGlowGrow(void) {
    EFFECT_ADVANCE_AT_COUNT(2, 0x10);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickSteps.inc.c"

/* func_801F01D0 */
MATCH static void BMagic_WallOfFireDrawGlow(void) {
    POLY_G3* prim;
    s32      i;
    s32      tpage;

    g_ScratchPad.cells.halves[0] = RANDOM_MASK(0xF) + 0x40;
    g_ScratchPad.cells.halves[7] = SELF(PartyMember)->arg.count * 10;
    for (i = 0; i < 8; i++) {
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY3(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value,
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 9), g_ScratchPad.cells.halves[0]));
        setRGB0(prim, g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7] / 5, g_ScratchPad.cells.halves[7] / 5);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
    }
}

#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* D_801F04D0 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_WallOfFireTargetUpdate};

/* func_801F046C */

/* D_801F04D4 */
PORT(const)
Callback g_BMagicWallOfFireTargetStepHandlers[BMAGIC_WALL_OF_FIRE_TARGET_STEP_COUNT] = {
    BMagic_WallOfFireTargetSpawn, BMagic_WallOfFireTargetHit, Effect_StepOnOwnTickFlag, BMagic_WallOfFireTargetEnd};

/* D_801F04E4 */
static PORT(const) Callback s_BMagicWallOfFireSlotModeHandlers[BMAGIC_WALL_OF_FIRE_SLOT_MODE_COUNT] = {
    BMagic_WallOfFireFlameUpdate, BMagic_WallOfFireGlowUpdate};

/* D_801F04EC */
static PORT(const) Callback s_BMagicWallOfFireFlameStepHandlers[BMAGIC_WALL_OF_FIRE_FLAME_STEP_COUNT] = {
    Effect_StartAtTarget, BMagic_WallOfFireFlameGrow, Effect_FlameColumnRise, Effect_CountDownByTwoEndAtOne};

/* D_801F04FC */
static PORT(const) Callback s_BMagicWallOfFireGlowStepHandlers[BMAGIC_WALL_OF_FIRE_GLOW_STEP_COUNT] = {
    Effect_AppearAtTarget, BMagic_WallOfFireGlowGrow, Effect_StepOnTickFlag, Effect_TickCounter};

/* D_801F050C */
BattleEffect g_BMagicWallOfFireEffects[BMAGIC_WALL_OF_FIRE_EFFECT_COUNT] = {0};
