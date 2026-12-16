/* magic110: one source file; the bytes show no boundary inside this image. */
#include "hooks/viewport.h"
#include "magic110_03.h"

#define BMAGIC_RAGNAROK_SPRITE_CHILD_STEP_COUNT 5
#define BMAGIC_RAGNAROK_SPARK_STEP_COUNT        2

static Callback s_BMagicRagnarokSpriteChildStepHandlers[BMAGIC_RAGNAROK_SPRITE_CHILD_STEP_COUNT];
static Callback s_BMagicRagnarokSparkStepHandlers[BMAGIC_RAGNAROK_SPARK_STEP_COUNT];

#include "overlays/bmagic/shared/Effect_DispatchMode.inc.c"

static void BMagic_RagnarokDrawScreenTint(void);
static void BMagic_RagnarokDrawSpark(void);
static void BMagic_RagnarokSetSparkMatrix(void);

/* func_801EEC94 */
MATCH void BMagic_RagnarokStart(void) {
    PartyMember* work;
    u32          slot;
    s32          i;
    u16*         src;
    u16*         dest;

    Battle_CenterCamera();
    SELF(PartyMember)->facing      = g_BattleEffectBattler->facing;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0x58;
    SELF(PartyMember)->header.mode += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 16) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 1;
    SELF(PartyMember)->param.timer += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 16) & BYTE_MASK;
    work                               = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].arg.count    = 0x28;
    g_BattleEffects[slot].target.party = work;
    SELF(PartyMember)->param.timer += 1;
    SELF(PartyMember)->param.timer += 1;
    /* Copies arena palette rows 26 and 2 into the work copy with STP set, then restores the color 0 of each. */
    dest = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW];
    src  = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
    for (i = 0; i < AREA_PALETTE_COLORS; i++) {
        dest[i] = src[i] | PSX_COLOR_STP_BIT;
    }
    dest = g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW];
    src  = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW];
    for (i = 0; i < 16; i++) {
        dest[i] = src[i] | PSX_COLOR_STP_BIT;
    }
    g_GfxPalettePending                             = 1;
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][0];
    g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][0]   = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW][0];
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EEE68 */
MATCH void BMagic_RagnarokWaitChildren(void) {
    if (SELF(PartyMember)->param.timer == 2) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->timer     = 0;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEEDC */
MATCH void BMagic_RagnarokFadeIn(void) {
    u8 timer;
    u8 count;

    BMagic_RagnarokDrawScreenTint();
    if (g_FrameCount & 0x1) {
        timer = SELF(PartyMember)->timer;
        if (timer < 16U) {
            SELF(PartyMember)->timer = timer + 2;
        }
        count                        = SELF(PartyMember)->arg.count + 1;
        SELF(PartyMember)->arg.count = count;
        if ((count & BYTE_MASK) == 0x10) {
            SELF(PartyMember)->header.mode += 1;
        }
    }
}

/* func_801EEF80 */
MATCH void BMagic_RagnarokBurst(void) {
    u8           i;
    u32          slot;
    PartyMember* work;

    BMagic_RagnarokDrawScreenTint();
    if (SELF(PartyMember)->param.timer == 0) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 16);
        for (i = 0; i < 6; i++) {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 16) & BYTE_MASK;
            work                               = SELF(PartyMember);
            g_BattleEffects[slot].header.mode  = 2;
            g_BattleEffects[slot].param.timer  = i;
            g_BattleEffects[slot].target.party = work;
            SELF(PartyMember)->param.timer += 1;
        }
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EF068 */
MATCH void BMagic_RagnarokFadeOut(void) {
    u8 timer;
    u8 count;

    BMagic_RagnarokDrawScreenTint();
    if (!(g_FrameCount & 0x3)) {
        timer = SELF(PartyMember)->timer;
        if (timer != 0) {
            SELF(PartyMember)->timer = timer - 1;
        }
        count                        = SELF(PartyMember)->arg.count - 1;
        SELF(PartyMember)->arg.count = count;
        if (!(count & BYTE_MASK)) {
            Battle_MarkDamaged(g_Battle.target_selector);
            SELF(PartyMember)->header.mode += 1;
        }
    }
}

/* Shared code, placed here for link order. */
#include "shared/Effect_StartPlaying.inc.c"

/* Covers the screen with two semi-transparent quads in one flat shade of timer times 15; the shade from byte 0x09 is stored first and overwritten. */
/* func_801EF148 */
MATCH static void BMagic_RagnarokDrawScreenTint(void) {
    POLY_G4* prim;
    s16*     shade;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256));
    shade  = &g_ScratchPad.cells.halves[2];
    prim   = GFX_CURSOR(POLY_G4);
    *shade = SELF(PartyMember)->arg.count * 15;
    *shade = SELF(PartyMember)->timer * 15;
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXYWH(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_WIDTH() - 1, 120);
    GFX_SET_RGB_ALL(prim, *shade, *shade, *shade);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXYWH(prim, HOOK_VIEWPORT_LEFT(), 0x78, HOOK_VIEWPORT_WIDTH() - 1, 239);
    GFX_SET_RGB_ALL(prim, *shade, *shade, *shade);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    GFX_AddDitheredDrawMode(GFX_LAYER_UI, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256));
}

/* func_801EF3F8 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF43C */
MATCH static void BMagic_RagnarokSpriteChild(void) {
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(s_BMagicRagnarokSpriteChildStepHandlers, SELF(PartyMember)->header.step);
    if ((SELF(PartyMember)->header.flags & 0x1) && SELF(PartyMember)->header.step >= 2) {
        Area_AddGridActor();
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownTimerStep.inc.c"

static void BMagic_RagnarokDrawDisc(void);

/* func_801EF528 */
MATCH static void BMagic_RagnarokSpriteInit(void) {
    PartyMember* work;
    PartyMember* next;

    work                            = SELF(PartyMember);
    work->screen_x.value            = 0xA0;
    work->sheet_page                = 0x1D;
    next                            = SELF(PartyMember);
    work->screen_y.value            = 0x12C;
    next->sheet_row                 = 0;
    SELF(PartyMember)->clut_select  = 0x1A;
    SELF(PartyMember)->palette_8bit = 1;
    SELF(PartyMember)->active_flags = 0x80;
    {
        PartyMember* task;

        task             = SELF(PartyMember);
        task->scale_flag = 2;
        task->scale.x    = 0x30000;
        task->scale.y    = 0xC000;
    }
    SELF(PartyMember)->tint.rgb.r           = 0;
    SELF(PartyMember)->tint.rgb.g           = 0;
    SELF(PartyMember)->tint.rgb.b           = 0;
    SELF(PartyMember)->tint.rgb.flags       = 0;
    SELF(PartyMember)->mirror               = 0;
    SELF(PartyMember)->draw_layer           = 2;
    SELF(PartyMember)->script_section.value = 0;
    SELF(PartyMember)->rotation             = 1;
    Script_Select(0);
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF648 */
MATCH static void BMagic_RagnarokSpriteRise(void) {
    PartyMember* work;

    SELF(PartyMember)->screen_x.value = (RANDOM_MASK(3)) + 0x9F;
    work                              = SELF(PartyMember);
    work->screen_y.value -= 2;
    work->scale.y += 0x2000;
    if (work->scale.y > 0x17FFF) {
        work->header.step++;
    }
}

/* func_801EF6B4 */
MATCH static void BMagic_RagnarokSpriteClimb(void) {
    u16 position;

    SELF(PartyMember)->screen_x.value = RANDOM_MASK(3) + 0x9F;
    position                          = SELF(PartyMember)->screen_y.value - 4;
    SELF(PartyMember)->screen_y.value = position;
    if ((s16)position < 178) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF740 */
MATCH static void BMagic_RagnarokSpriteLeave(void) {
    u16 position;

    SELF(PartyMember)->screen_x.value = RANDOM_MASK(3) + 0x9F;
    position                          = SELF(PartyMember)->screen_y.value - 2;
    SELF(PartyMember)->screen_y.value = position;
    if ((s16)position < 128) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* func_801EF7B4 */
MATCH static void BMagic_RagnarokRingUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicRagnarokRingStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Effect_SetActorMatrix();
        BMagic_RagnarokDrawDisc();
        BMagic_DrawDarkRing();
        PopMatrix();
    }
}

/* func_801EF844 */
MATCH static void BMagic_RagnarokRingInit(void) {
    PartyMember* member;

    member              = SELF(PartyMember);
    member->vars[0]     = 0x60000;
    member->vars[1]     = 0x60000;
    member->pos.x.fixed = g_AreaScrollTargetCoordX.fixed + member->vars[0];
    member->pos.y.fixed = g_AreaScrollTargetCoordY.fixed + member->vars[1];
    member->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
    member->arg.count   = 0x10;
    member->vars[2]     = 0x100;
    SELF(PartyMember)->header.step++;
}

/* func_801EF8C0 */
MATCH static void BMagic_RagnarokRingGrow(void) {
    PartyMember* member;

    member = SELF(PartyMember);
    if ((member->vars[2] += 0x40) == 0xC00) {
        member->header.step++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StepWhileTickUnderThree.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EFA48 */
#include "overlays/bmagic/shared/BMagic_DrawSubDisc.inc.c"

/* func_801EFA48 */
MATCH static void BMagic_RagnarokDrawDisc(void) {
    BMAGIC_DRAW_SUB_DISC(BMAGIC_LAYER_FOREGROUND, 2);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DarkRingQuads.inc.c"

/* func_801EFC98 */
MATCH void BMagic_DrawDarkRing(void) {
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_FOREGROUND, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256));
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[2];
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->vars[2] + 0x80;
    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->arg.count * 4;
    BMAGIC_DRAW_DARK_RING_QUADS(BMAGIC_LAYER_FOREGROUND, 2);
}

/* BMagic_RagnarokSparkRun */
/* BMagic_RagnarokSparkRun */
/* func_801EFFB8 */
MATCH static void BMagic_RagnarokSparkRun(void) {
    BMAGIC_DISPATCH_AND_DRAW_IN_OWN_MATRIX(s_BMagicRagnarokSparkStepHandlers, BMagic_RagnarokSetSparkMatrix,
                                           BMagic_RagnarokDrawSpark);
}

/* func_801F0040 */
MATCH static void BMagic_RagnarokSparkInit(void) {
    PartyMember* work;
    s32*         channel;

    work                     = SELF(PartyMember);
    channel                  = &g_AreaScrollTargetX;
    work->pos.x.fixed        = channel[0] + g_BMagicRagnarokSparkOffsets[work->param.timer].x;
    work->pos.y.fixed        = channel[1] + g_BMagicRagnarokSparkOffsets[work->param.timer].y;
    work->pos.z.fixed        = g_BattleEffectBattler->pos.z.fixed;
    work->arg.count          = 0x60;
    SELF(PartyMember)->timer = 64;
    SELF(PartyMember)->header.step += 1;
}

/* func_801F00D8 */
MATCH static void BMagic_RagnarokSparkFade(void) {
    PartyMember* work;

    work            = SELF(PartyMember);
    work->arg.count = work->arg.count + 2;
    work            = SELF(PartyMember);
    work->timer     = work->timer - 1;
    if (work->timer == 0) {
        Effect_Reset();
    }
}

/* func_801F0138 */
MATCH static void BMagic_RagnarokSetSparkMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    BMAGIC_SET_ACTOR_MATRIX();
}

/* func_801F01E8 */
MATCH static void BMagic_RagnarokDrawSpark(void) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 3;
    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->timer * 2;
    setVector(&g_ScratchPadVectors[0], FIXED_MUL(rcos(ANGLE_45), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(ANGLE_45), g_ScratchPad.cells.halves[0]), 0);
    setVector(&g_ScratchPadVectors[1], FIXED_MUL(rcos(1536), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(1536), g_ScratchPad.cells.halves[0]), 0);
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rcos(3584), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(3584), g_ScratchPad.cells.halves[0]), 0);
    setVector(&g_ScratchPadVectors[3], FIXED_MUL(rcos(2560), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(2560), g_ScratchPad.cells.halves[0]), 0);
    setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256);
    prim->clut = GetClut(0, 482);
    setUVWH(prim, 0, 128, 32, 32);
    setRGB0(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_FT4));
}

/* D_801F046C */
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_RagnarokSpriteChild, BMagic_RagnarokRingUpdate,
                                                                 BMagic_RagnarokSparkRun};

/* D_801F0478 */
static Callback s_BMagicRagnarokSpriteChildStepHandlers[BMAGIC_RAGNAROK_SPRITE_CHILD_STEP_COUNT] = {
    Effect_CountDownTimerStep, BMagic_RagnarokSpriteInit, BMagic_RagnarokSpriteRise, BMagic_RagnarokSpriteClimb,
    BMagic_RagnarokSpriteLeave};
/* D_801F048C */
Callback g_BMagicRagnarokRingStepHandlers[BMAGIC_RAGNAROK_RING_STEP_COUNT] = {
    BMagic_RagnarokRingInit, BMagic_RagnarokRingGrow, Effect_StepWhileTickUnderThree, Effect_TickOnTimerZero};
/* D_801F049C */
static Callback s_BMagicRagnarokSparkStepHandlers[BMAGIC_RAGNAROK_SPARK_STEP_COUNT] = {BMagic_RagnarokSparkInit,
                                                                                       BMagic_RagnarokSparkFade};

/* D_801F04A4 */
Offset2 g_BMagicRagnarokSparkOffsets[BMAGIC_RAGNAROK_SPARK_OFFSET_COUNT] = {
    {131072,  0      },
    {-262144, 0      },
    {-65536,  196608 },
    {-163840, -327680},
    {131072,  131072 },
    {131072,  -196608}
};
