/* magic220: one source file; the bytes show no boundary inside this image. */
#include "magic220_03.h"

#define BMAGIC_GEO_BREATH_CHILD_STEP_COUNT  8
#define BMAGIC_GEO_BREATH_RECORD_MODE_COUNT 1
#define BMAGIC_GEO_BREATH_SPIRAL_STEP_COUNT 3

static PORT(const) Callback s_BMagicGeoBreathChildStepHandlers[BMAGIC_GEO_BREATH_CHILD_STEP_COUNT];
static PORT(const) Callback s_BMagicGeoBreathRecordModeHandlers[BMAGIC_GEO_BREATH_RECORD_MODE_COUNT];
static PORT(const) Callback s_BMagicGeoBreathSpiralStepHandlers[BMAGIC_GEO_BREATH_SPIRAL_STEP_COUNT];

#include "overlays/bmagic/shared/Effect_RunSlots.inc.c"

static void Effect_SetActiveActorMatrix(void);

/* Mode entry: clears the effect slots, moves the task to the scroll target, spawns effect 0x61 and brightens the palette rows. */
/* func_801EED18 */
MATCH void BMagic_GeoBreathStart(void) {
    u16* dest;
    u16* src;
    u32  slot;
    s32  i;

    BMAGIC_CLEAR_EFFECTS(i);
    Battle_CenterCamera();
    SELF(PartyMember)->pos.x.fixed = g_AreaScrollTargetCoordX.fixed;
    SELF(PartyMember)->pos.y.fixed = g_AreaScrollTargetCoordY.fixed;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0x38;
    SELF(PartyMember)->header.mode += 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 97) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    SELF(PartyMember)->param.timer += 1;
    BMAGIC_BRIGHTEN_PALETTE_ROW(dest, src, i);
    i    = 0;
    dest = g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW];
    src  = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW];
    for (; i < 16; i++) {
        *dest++ = *src++ | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][0];
    g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][0]   = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW][0];
    g_GfxPalettePending                             = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_RequestTargetOnTimerZero.inc.c"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEF78 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_GeoBreathChildDrawGlow(void);

/* func_801EEFBC */
MATCH static void BMagic_GeoBreathChildUpdate(void) {
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(s_BMagicGeoBreathChildStepHandlers, SELF(PartyMember)->header.step);
    if ((SELF(PartyMember)->header.flags & BMAGIC_EFFECT_IN_USE) != 0 && SELF(PartyMember)->header.step != 0) {
        Area_AddGridActor();
        Effect_SetActiveActorMatrix();
        BMagic_GeoBreathChildDrawGlow();
        BMagic_DrawDarkRing();
        PopMatrix();
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EF078 */
MATCH static void BMagic_GeoBreathChildStart(void) {
    SELF(PartyMember)->pos.x.fixed          = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed          = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed          = g_BattleEffectBattler->pos.z.fixed + TO_COORD(0x160);
    SELF(PartyMember)->sheet_page           = 0x1D;
    SELF(PartyMember)->sheet_row            = 0;
    SELF(PartyMember)->clut_select          = 0x1A;
    SELF(PartyMember)->palette_8bit         = 1;
    SELF(PartyMember)->scale.x              = 0x10000;
    SELF(PartyMember)->scale.y              = 0x10000;
    SELF(PartyMember)->scale_flag           = 0;
    SELF(PartyMember)->tint.rgb.r           = 0;
    SELF(PartyMember)->tint.rgb.g           = 0;
    SELF(PartyMember)->tint.rgb.b           = 0;
    SELF(PartyMember)->tint.rgb.flags       = 0;
    SELF(PartyMember)->mirror               = 0;
    SELF(PartyMember)->draw_layer           = 4;
    SELF(PartyMember)->script_section.value = 0;
    SELF(PartyMember)->rotation             = 0;
    SELF(PartyMember)->active_flags         = 0;
    Script_Select(0U);
    SELF(PartyMember)->tint.rgb.r  = 0x10;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 10;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF1F4 */
MATCH static void BMagic_GeoBreathChildSwirl(void) {
    u8 count;

    Script_AnimStepOnce();
    SELF(PartyMember)->param.timer += 12;
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->arg.count = 0x1E;
        SELF(PartyMember)->timer     = 3;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF294 */
MATCH static void BMagic_GeoBreathChildBurst(void) {
    PartyMember* battler;
    PartyMember* member;
    u8           i;
    u8           slot;

    if (--SELF(PartyMember)->arg.count == 0) {
        if (--SELF(PartyMember)->timer != 0) {
            for (i = 0; i < 16; i++) {
                slot = BMagic_AllocEffect();
                if (slot != GAME_NONE) {
                    battler                                = g_BattleEffectBattler;
                    BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
                    BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;
                    BMAGIC_EFFECT_SLOTS[slot].target.party = battler;
                    g_BattleEffectBattler->param.timer += 1;
                }
            }
            if (SELF(PartyMember)->timer == 2) {
                SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
            }
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 2));
            member            = SELF(PartyMember);
            member->arg.count = 4;
            member->vars[0]   = 0x800;
            SELF(PartyMember)->header.step += 1;
        } else {
            g_AreaCameraRefreshCount       = 93;
            SELF(PartyMember)->arg.count   = 60;
            SELF(PartyMember)->header.step = 4;
        }
    }
}

/* func_801EF40C */
MATCH static void BMagic_GeoBreathChildJolt(void) {
    if (g_FrameCount & 0x1) {
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed - SELF(PartyMember)->vars[0];
    } else {
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed - SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[0];
    }
    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->arg.count = 8;
        SELF(PartyMember)->header.step--;
    }
}

/* Sways and spawns (MAGIC220_SWAY_AND_SPAWN), shakes the area camera with the ticker's low bit and steps the handler at zero. */
/* func_801EF4EC */
MATCH static void BMagic_GeoBreathChildQuake(void) {
    PartyMember* battler;
    u8           i;
    u8           slot;
    u8           timer;

    MAGIC220_SWAY_AND_SPAWN();
    if (SELF(PartyMember)->arg.count & 0x1) {
        g_AreaCameraOffsetX = 16;
    } else {
        g_AreaCameraOffsetX = 0;
    }
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->arg.count = 32;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Sways and spawns (MAGIC220_SWAY_AND_SPAWN), shakes the area camera by half the ticker on odd ticks and steps the handler at zero. */
/* func_801EF6B8 */
MATCH static void BMagic_GeoBreathChildSettle(void) {
    PartyMember* battler;
    u8           i;
    u8           slot;
    u8           timer;

    MAGIC220_SWAY_AND_SPAWN();
    if (SELF(PartyMember)->arg.count & 0x1) {
        g_AreaCameraOffsetX = SELF(PartyMember)->arg.count >> 1;
    } else {
        g_AreaCameraOffsetX = 0;
    }
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        g_AreaCameraOffsetX          = 0;
        SELF(PartyMember)->arg.count = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StepWhileTickUnderThree.inc.c"

/* func_801EF8CC */
MATCH static void BMagic_GeoBreathChildEnd(void) {
    s8 count;

    count = SELF(PartyMember)->tint.rgb.r;
    if (count != 0) {
        SELF(PartyMember)->tint.rgb.r = count - 2;
    }
    if (Script_AnimStepOnce() & BYTE_MASK) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActiveActorMatrix.inc.c"

/* func_801EF9F0 */
MATCH static void BMagic_GeoBreathChildDrawGlow(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->param.timer;
    g_ScratchPad.cells.halves[5] = LOB(SELF(PartyMember)->tint.rgb.r) * 4;
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]), 0);
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;

    for (i = 1; i <= 64; i++) {
        prim = GFX_BeginPolyG3(1);
        GFX_STEP_TRIANGLE_FAN(i << 6, g_ScratchPad.cells.halves[0]);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        setRGB1(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        setRGB2(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DarkRingQuads.inc.c"

static void BMagic_GeoBreathRecordDraw(void);

/* func_801EFC40 */
MATCH void BMagic_DrawDarkRing(void) {
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256));
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->param.timer;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->param.timer * 2;
    g_ScratchPad.cells.halves[5] = (s8)SELF(PartyMember)->tint.rgb.r * 4;
    BMAGIC_DRAW_DARK_RING_QUADS(BMAGIC_LAYER_BEHIND_BATTLERS, 5);
}

/* func_801EFF60 */
MATCH void BMagic_GeoBreathRecordTask(void) {
    SYS_DISPATCH_TASK(s_BMagicGeoBreathRecordModeHandlers, mode, g_Self);
}

/* BMagic_GeoBreathRecordRun */
/* BMagic_GeoBreathRecordRun */
/* func_801EFFA4 */
MATCH static void BMagic_GeoBreathRecordRun(void) {
    BMAGIC_DISPATCH_AND_DRAW(s_BMagicGeoBreathSpiralStepHandlers, BMagic_GeoBreathRecordDraw);
}

/* func_801F002C */
MATCH static void BMagic_GeoBreathRecordStart(void) {
    s16* angle_cell;
    u8   phase;

    angle_cell                     = &g_ScratchPad.cells.halves[2];
    phase                          = SELF(PartyMember)->param.timer;
    *angle_cell                    = phase << 8;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + rsin((s8)phase << 8) * 24;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + rcos(*angle_cell) * 24;
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
    SELF(PartyMember)->arg.count   = 8;
    SELF(PartyMember)->timer       = 16;
    SELF(PartyMember)->header.step += 1;
}

/* func_801F010C */
MATCH static void BMagic_GeoBreathRecordSpiralFast(void) {
    s16* angle_cell;
    s32  phase;
    u8   count;

    angle_cell  = &g_ScratchPad.cells.halves[2];
    phase       = SELF(PartyMember)->param.timer;
    *angle_cell = phase << 8;
    SELF(PartyMember)->pos.x.fixed += rsin((s16)(phase << 8)) * 3;
    SELF(PartyMember)->pos.y.fixed += rcos(*angle_cell) * 3;
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F01C8 */
MATCH static void BMagic_GeoBreathRecordSpiralSlow(void) {
    s16* angle_cell;
    s32  phase;
    u8   count;

    angle_cell  = &g_ScratchPad.cells.halves[2];
    phase       = SELF(PartyMember)->param.timer;
    *angle_cell = phase << 8;
    SELF(PartyMember)->pos.x.fixed += rsin((s16)(phase << 8)) * 2;
    SELF(PartyMember)->pos.y.fixed += rcos(*angle_cell) * 2;
    count                    = SELF(PartyMember)->timer - 2;
    SELF(PartyMember)->timer = count;
    if (count == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        Actor_Clear();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* Draw the magic220 glow as a textured diamond around the effect, its shade set by the timer. */
/* func_801F0334 */
MATCH static void BMagic_GeoBreathRecordDraw(void) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    g_ScratchPad.cells.halves[0] = 0x100;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->timer * 6;
    setVector(&g_ScratchPadVectors[0], FIXED_MUL(rcos(ANGLE_45), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(ANGLE_45), g_ScratchPad.cells.halves[0]), 0);
    setVector(&g_ScratchPadVectors[1], FIXED_MUL(rcos(1536), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(1536), g_ScratchPad.cells.halves[0]), 0);
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rcos(3584), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(3584), g_ScratchPad.cells.halves[0]), 0);
    setVector(&g_ScratchPadVectors[3], FIXED_MUL(rcos(2560), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(2560), g_ScratchPad.cells.halves[0]), 0);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256);
    prim->clut  = GetClut(0, 482);
    setUVWH(prim, 0, 128, 32, 32);
    setRGB0(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_FT4));
}

/* func_801F0628 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F068C */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"

/* D_801F06DC */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_GeoBreathChildUpdate};

/* D_801F06E0 */
static PORT(const) Callback s_BMagicGeoBreathChildStepHandlers[BMAGIC_GEO_BREATH_CHILD_STEP_COUNT] = {
    BMagic_GeoBreathChildStart, BMagic_GeoBreathChildSwirl,  BMagic_GeoBreathChildBurst,     BMagic_GeoBreathChildJolt,
    BMagic_GeoBreathChildQuake, BMagic_GeoBreathChildSettle, Effect_StepWhileTickUnderThree, BMagic_GeoBreathChildEnd};

/* D_801F0700 */
static PORT(const) Callback s_BMagicGeoBreathRecordModeHandlers[BMAGIC_GEO_BREATH_RECORD_MODE_COUNT] = {
    BMagic_GeoBreathRecordRun};

/* D_801F0704 */
static PORT(const) Callback s_BMagicGeoBreathSpiralStepHandlers[BMAGIC_GEO_BREATH_SPIRAL_STEP_COUNT] = {
    BMagic_GeoBreathRecordStart, BMagic_GeoBreathRecordSpiralFast, BMagic_GeoBreathRecordSpiralSlow};

/* D_801F0710 */
BattleEffect g_BMagicGeoBreathEffects[BMAGIC_GEO_BREATH_EFFECT_COUNT] = {0};
