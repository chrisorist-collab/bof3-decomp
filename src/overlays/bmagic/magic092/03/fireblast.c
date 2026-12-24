#include "magic092_03.h"

#define BMAGIC_FIREBLAST_SLOT_MODE_COUNT  2
#define BMAGIC_FIREBLAST_FLAME_STEP_COUNT 4
#define BMAGIC_FIREBLAST_GLOW_STEP_COUNT  4

static void BMagic_FireblastInit(void);
static PORT(const) Callback s_BMagicFireblastSlotModeHandlers[BMAGIC_FIREBLAST_SLOT_MODE_COUNT];
static PORT(const) Callback s_BMagicFireblastFlameStepHandlers[BMAGIC_FIREBLAST_FLAME_STEP_COUNT];
static PORT(const) Callback s_BMagicFireblastGlowStepHandlers[BMAGIC_FIREBLAST_GLOW_STEP_COUNT];
static void Effect_DrawFlameColumn(void);
static void BMagic_FireblastDrawGlow(void);

/* func_801EEC04 */
MATCH static void BMagic_FireblastUpdate(void) {
    PartyMember* saved_task;
    PartyMember* saved_battler;
    u8           i;

    BMagic_DispatchTaskPair(BMagic_FireblastInit, Effect_StartOnZeroTick);

    BMAGIC_RUN_EFFECT_SLOTS(BMAGIC_EFFECT_SLOTS, BMagic_FireblastSlotUpdate);
}

/* func_801EED04 */
MATCH static void BMagic_FireblastInit(void) {
    u32 i;
    u32 slot;
    u32 count;
    u8  index;
    u8  battler;

    count = 0;
    BMAGIC_CLEAR_EFFECTS(i);
    SELF(PartyMember)->param.timer = 0;
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        for (i = 0; i < 8; i++) {
            index   = i;
            battler = i + BATTLE_PARTY_CHARACTERS_COUNT;
            if (!Battle_SlotIsBlocked(battler)) {
                slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_FIREBLAST) & BYTE_MASK;
                g_BattleEffects[slot].target.party = SELF(PartyMember);
                g_BattleEffects[slot].sub.battler  = index;
                COORD3_COPY(g_BattleEffects[slot].pos, g_BattleEnemyBattlers[i].pos);
                g_BattleEffects[slot].arg.count = count * BMAGIC_FIREBLAST_TARGET_DELAY + 1;
                count++;
                SELF(PartyMember)->param.timer += 1;
            }
        }
    } else {
        for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
            if (!Battle_SlotIsBlocked(i & BYTE_MASK)) {
                slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_FIREBLAST) & BYTE_MASK;
                g_BattleEffects[slot].target.party = SELF(PartyMember);
                g_BattleEffects[slot].sub.battler  = i;
                COORD3_COPY(g_BattleEffects[slot].pos, g_Game.members[i].pos);
                g_BattleEffects[slot].arg.count = count * BMAGIC_FIREBLAST_TARGET_DELAY + 1;
                count++;
                SELF(PartyMember)->param.timer += 1;
            }
        }
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = 0;
    for (i = 1; i < 16; i++) {
        g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][i] =
            g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][i] | PSX_COLOR_STP_BIT;
    }
    g_GfxPalettePending = 1;
    SELF(PartyMember)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EF000 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF044 */
MATCH void BMagic_FireblastTargetUpdate(void) {
    BMAGIC_DISPATCH_AND_DRAW(g_BMagicFireblastTargetStepHandlers, BMagic_FireblastDrawShadow);
}

/* func_801EF0CC */
MATCH void BMagic_FireblastTargetSpawn(void) {
    PartyMember* work;
    u8           count;
    u8           i;
    u8           slot;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        SELF(PartyMember)->param.timer = 0;
        for (i = 0; i < 3; i++) {
            slot = BMagic_AllocEffect();
            if (slot != GAME_NONE) {
                work = SELF(PartyMember);
                BMAGIC_EFFECT_SLOTS[slot].header.mode =
                    (i != 0) ? BMAGIC_FIREBLAST_SLOT_GLOW : BMAGIC_FIREBLAST_SLOT_FLAME;
                BMAGIC_EFFECT_SLOTS[slot].header.step = 0;
                BMAGIC_EFFECT_SLOTS[slot].param.timer = i;
                BMAGIC_EFFECT_SLOTS[slot].header.flags |= BMAGIC_EFFECT_IN_USE | ACTOR_FLAG_HIDDEN;
                BMAGIC_EFFECT_SLOTS[slot].target.party = work;
                SELF(PartyMember)->param.timer += 1;
            }
        }
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF1F0 */
MATCH void BMagic_FireblastTargetHit(void) {
    void* battler;
    u8    count;

    count                        = SELF(PartyMember)->arg.count + 2;
    SELF(PartyMember)->arg.count = count;
    if (count == 0x10) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            battler = &g_BattleEnemyBattlers[SELF(PartyMember)->sub.battler];
            GFX_PaletteFreeFadeTarget(battler);
            GFX_PaletteAllocFade(battler, -8, -8, -8, 1);
            Battle_ApplyDamageFlags((SELF(PartyMember)->sub.battler + BATTLE_PARTY_CHARACTERS_COUNT) & BYTE_MASK, 0x10);
        } else {
            battler = &g_Game.members[SELF(PartyMember)->sub.battler];
            GFX_PaletteFreeFadeTarget(battler);
            GFX_PaletteAllocFade(battler, -8, -8, -8, 1);
            Battle_ApplyDamageFlags(SELF(PartyMember)->sub.battler, 0x10);
        }
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StepOnOwnTickFlag.inc.c"

/* func_801EF388 */
MATCH void BMagic_FireblastTargetEnd(void) {
    u8 count;

    count = SELF(PartyMember)->arg.count;
    if (count != 0) {
        SELF(PartyMember)->arg.count = count - 1;
    }
    if (SELF(PartyMember)->param.timer == 128) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            GFX_PaletteFreeFadeTarget(&g_BattleEnemyBattlers[SELF(PartyMember)->sub.battler]);
            Battle_FadePoisonedBattler((SELF(PartyMember)->sub.battler + BATTLE_PARTY_CHARACTERS_COUNT) & BYTE_MASK);
            Battle_MarkDamaged((SELF(PartyMember)->sub.battler + BATTLE_PARTY_CHARACTERS_COUNT) & BYTE_MASK);
        } else {
            GFX_PaletteFreeFadeTarget((EnemyBattler*)&g_Game.members[SELF(PartyMember)->sub.battler]);
            Battle_FadePoisonedBattler(SELF(PartyMember)->sub.battler);
            Battle_MarkDamaged(SELF(PartyMember)->sub.battler);
        }
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF580 */
MATCH void BMagic_FireblastDrawShadow(void) {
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
        g_ScratchPad.cells.halves[7] = SELF(PartyMember)->arg.count * 8;
    } else {
        g_ScratchPad.cells.halves[7] = 0x80;
    }

    for (i = 1; i <= 8; i++) {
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

/* func_801EF7FC */
MATCH void BMagic_FireblastSlotUpdate(void) {
    SYS_DISPATCH_TASK(s_BMagicFireblastSlotModeHandlers, mode, g_Self);
}

/* func_801EF840 */
MATCH static void BMagic_FireblastFlameUpdate(void){
    BMAGIC_DISPATCH_PROJECT_AND_DRAW(s_BMagicFireblastFlameStepHandlers, Effect_DrawFlameColumn)}
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartAtTarget.inc.c"

/* func_801EF940 */
MATCH static void BMagic_FireblastFlameGrow(void) {
    EFFECT_ADVANCE_AT_COUNT(4, 0x11);
}

/* func_801EFB04 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_FlameColumn.inc.c"

/* func_801EFB04 */

/* func_801F0260 */
MATCH static void BMagic_FireblastGlowUpdate(void) {
    PartyMember* work;
    u16          x;
    u16          y;

    SYS_DISPATCH_BYTE(s_BMagicFireblastGlowStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Battle_ProjectRange();
        work = SELF(PartyMember);
        if (work->param.timer == 1) {
            x = work->screen_x.value - BMAGIC_FIREBLAST_GLOW_DRIFT_X;
            y = work->screen_y.value;
        } else {
            x = work->screen_x.value + BMAGIC_FIREBLAST_GLOW_DRIFT_X;
            y = work->screen_y.value;
        }
        y -= BMAGIC_FIREBLAST_GLOW_RISE_Y;
        work->screen_x.value = x;
        work->screen_y.value = y;
        BMagic_FireblastDrawGlow();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_AppearAtTarget.inc.c"

/* func_801F038C */
MATCH static void BMagic_FireblastGlowGrow(void) {
    EFFECT_ADVANCE_AT_COUNT(2, 0x10);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickSteps.inc.c"

/* Draws the glow fan at the effect point. */
/* func_801F04BC */
MATCH static void BMagic_FireblastDrawGlow(void) {
    POLY_G3* prim;
    s32      angle;
    s32      i;

    g_ScratchPad.cells.halves[0] = RANDOM_MASK(0xF) + 0x40;
    i                            = 0;
    g_ScratchPad.cells.halves[7] = SELF(PartyMember)->arg.count * 10;
    do {
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256), NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
        prim = GFX_BeginPolyG3(1);
        setXY0(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value);
        angle    = i << 9;
        prim->x1 = SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(angle), g_ScratchPad.cells.halves[0]);
        prim->y1 = SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(angle), g_ScratchPad.cells.halves[0]);
        i++;
        angle    = i << 9;
        prim->x2 = SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(angle), g_ScratchPad.cells.halves[0]);
        prim->y2 = SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(angle), g_ScratchPad.cells.halves[0]);
        setRGB0(prim, g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7] / 5, g_ScratchPad.cells.halves[7] / 5);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
    } while (i < 8);
}

#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* D_801F07BC */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_FireblastTargetUpdate};

/* func_801F0758 */

/* D_801F07C0 */
PORT(const)
Callback g_BMagicFireblastTargetStepHandlers[BMAGIC_FIREBLAST_TARGET_STEP_COUNT] = {
    BMagic_FireblastTargetSpawn, BMagic_FireblastTargetHit, Effect_StepOnOwnTickFlag, BMagic_FireblastTargetEnd};

/* D_801F07D0 */
static PORT(const) Callback s_BMagicFireblastSlotModeHandlers[BMAGIC_FIREBLAST_SLOT_MODE_COUNT] = {
    BMagic_FireblastFlameUpdate, BMagic_FireblastGlowUpdate};

/* D_801F07D8 */
static PORT(const) Callback s_BMagicFireblastFlameStepHandlers[BMAGIC_FIREBLAST_FLAME_STEP_COUNT] = {
    Effect_StartAtTarget, BMagic_FireblastFlameGrow, Effect_FlameColumnRise, Effect_CountDownByTwoEndAtOne};

/* D_801F07E8 */
static PORT(const) Callback s_BMagicFireblastGlowStepHandlers[BMAGIC_FIREBLAST_GLOW_STEP_COUNT] = {
    Effect_AppearAtTarget, BMagic_FireblastGlowGrow, Effect_StepOnTickFlag, Effect_TickCounter};

/* D_801F07F8 */
BattleEffect g_BMagicFireblastEffects[BMAGIC_FIREBLAST_EFFECT_COUNT] = {0};
