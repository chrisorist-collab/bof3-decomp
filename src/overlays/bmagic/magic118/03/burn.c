/* magic118: one source file; the bytes show no boundary inside this image. */
#include "magic118_03.h"

#define BMAGIC_UPDATE_BURN_SPRITES_MODE_COUNT 3

typedef StepHandlers5 BMagicBurnStepHandlers;

static const BMagicBurnStepHandlers s_BMagicBurnStepHandlers;
static PORT(const) Callback s_BMagicUpdateBurnSpritesModeHandlers[BMAGIC_UPDATE_BURN_SPRITES_MODE_COUNT];

static void BMagic_DrawBurnFlameQuads(void);
static void BMagic_DrawBurnFlameTris(void);
static void BMagic_DrawBurnSprites(void);

/* func_801EEC18 */
MATCH static void BMagic_UpdateBurn(void) {
    BMagicBurnStepHandlers handlers;

    handlers = s_BMagicBurnStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.mode);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.mode != 0) {
        Effect_SetActorMatrix();
        BMagic_DrawBurnFlameQuads();
        BMagic_DrawBurnFlameTris();
        PopMatrix();
    }
}

/* func_801EECD4 */
MATCH static void BMagic_SpawnBurnFlames(void) {
    u32          i;
    u8           slot;
    PartyMember* actor;
    PartyMember* task;
    PartyMember* work;
    u16*         src;
    u16*         dest;

    actor = g_Battle.selected_actor;
    task  = SELF(PartyMember);
    WorldPos_Copy(&task->pos, &actor->pos);
    task->param.timer = 0;
    for (i = 0; i < 8; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 47);
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].arg.count    = (i + 1) * 4;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.timer++;
    }
    i    = 1;
    dest = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW];
    src  = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
    for (; i < 16; i++) {
        dest[i]      = src[i] | PSX_COLOR_STP_BIT;
        dest[i + 16] = src[i + 16] | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0]  = 0;
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][16] = 0;
    g_GfxPalettePending                              = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->header.mode += 1;
}

/* Counts the effect timer up; at 16 applies the damage flags 0x10 to the battlers of the target selector and advances the mode. */
/* func_801EEE20 */
MATCH static void BMagic_ApplyBurnDamage(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 16) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_NextStepOnWorkLastTick.inc.c"

#include "overlays/bmagic/shared/Effect_CountDownTimerNextStep.inc.c"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEF6C */
MATCH static void BMagic_UpdateBurnSprites(void) {
    SYS_DISPATCH_BYTE(s_BMagicUpdateBurnSpritesModeHandlers, SELF(PartyMember)->header.mode);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.mode != 0) {
        BMAGIC_DRAW_IN_ACTOR_MATRIX(BMagic_DrawBurnSprites);
    }
}

/* func_801EEFF4 */
MATCH static void BMagic_BurnFlameStart(void) {
    PartyMember* src;
    PartyMember* dest;
    s32          z;

    if (--SELF(PartyMember)->arg.count == 0) {
        src                            = g_BattleEffectBattler;
        dest                           = SELF(PartyMember);
        dest->pos.x.fixed              = src->pos.x.fixed;
        dest->pos.y.fixed              = src->pos.y.fixed;
        z                              = src->pos.z.fixed;
        dest->vars[5]                  = 8;
        dest->timer                    = 2;
        dest->pos.z.fixed              = z;
        dest->vars[2]                  = 0;
        SELF(PartyMember)->param.timer = 16;
        SELF(PartyMember)->arg.count   = 0x20;
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EF0A4 */
MATCH static void BMagic_BurnFlameRise(void) {
    PartyMember* member;
    s32          sum;

    member          = SELF(PartyMember);
    sum             = member->vars[5] + member->timer;
    member->vars[5] = sum;
    member->vars[2] += sum;
    member->arg.count -= 2;
    if (SELF(PartyMember)->arg.count == 16) {
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EF108 */
MATCH void BMagic_BurnFlameFade(void) {
    PartyMember* member;
    u8           timer;

    SELF(PartyMember)->param.timer--;
    member            = SELF(PartyMember);
    timer             = member->arg.count - 1;
    member->arg.count = timer;
    member->vars[5] += member->timer;
    member->vars[2] += member->vars[5];
    if (timer == 0) {
        g_BattleEffectBattler->param.timer--;
        Effect_Reset();
    }
}

/* Draws the flame's ring of 32 textured quads around the effect cell, its texture row scrolling with the frame count. */
/* func_801EF194 */
MATCH static void BMagic_DrawBurnSprites(void) {
    POLY_GT4* prim;
    s32       depth;
    s32       flag;
    s32       i;
    s32       tpage;
    s32       x;
    s32       y;

    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->param.timer * 8;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 4;
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->vars[2] + 0x20;
    g_ScratchPad.cells.halves[4] = (g_FrameCount & 0xF) << 8;
    g_ScratchPadVectors[1].vx    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[1].vy    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[1].vz    = -(g_ScratchPad.cells.halves[3] + FIXED_MUL(rsin(0), 0x20));
    setVector(&g_ScratchPadVectors[3], FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]), 0);
    for (i = 1; i <= 32; i++) {
        g_ScratchPad.cells.halves[4] = ((i + g_FrameCount) & 0xF) << 8;
        g_ScratchPadVectors[0].vx    = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy    = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vz    = g_ScratchPadVectors[1].vz;
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rcos(i << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rsin(i << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz =
            -(g_ScratchPad.cells.halves[3] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), 0x20));
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[2].vz = 0;
        g_ScratchPadVectors[3].vx = FIXED_MUL(rcos(i << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[3].vy = FIXED_MUL(rsin(i << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[3].vz = 0;
        x                         = (g_ScratchPadVectors[1].vx << 9) + SELF(PartyMember)->pos.x.fixed;
        y                         = (g_ScratchPadVectors[1].vx << 9) + SELF(PartyMember)->pos.y.fixed;
        tpage                     = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(x, y, 2, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_GT4);
        SetPolyGT4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        setRGB3(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x340, 0x100);
        prim->clut  = GetClut(0, 0x1FA);
        setUV4(prim, i << 3, SELF(PartyMember)->timer * 4 + 0x20, (i << 3) + 8, SELF(PartyMember)->timer * 4 + 0x20,
               i << 3, SELF(PartyMember)->timer * 4 + 0x28, (i << 3) + 8, SELF(PartyMember)->timer * 4 + 0x28);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_CellAddPrim(x, y, 2, sizeof(POLY_GT4));
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* The dark ring scratch. */
#define DARK_RING_INNER g_ScratchPad.cells.halves[1]
#define DARK_RING_OUTER g_ScratchPad.cells.halves[2]
#define DARK_RING_SHADE g_ScratchPad.cells.halves[5]

/* A ring of 32 subtractive quads from radius 128 to 192 that darkens toward its inner edge by six times the effect counter (byte 0x09), then the draw mode back to plain blending. */
/* func_801EF6BC */
MATCH static void BMagic_DrawBurnFlameQuads(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;

    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256));
    DARK_RING_INNER           = 0x80;
    DARK_RING_OUTER           = 0xC0;
    DARK_RING_SHADE           = SELF(PartyMember)->arg.count * 6;
    g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(0), DARK_RING_OUTER);
    g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(0), DARK_RING_OUTER);
    setVector(&g_ScratchPadVectors[3], FIXED_MUL(rsin(0), DARK_RING_INNER), FIXED_MUL(rcos(0), DARK_RING_INNER), 0);
    g_ScratchPadVectors[2].vz = 0;
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;
    for (i = 1; i <= 32; i++) {
        prim                      = GFX_BeginPolyG4(1);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(i << 7), DARK_RING_OUTER);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i << 7), DARK_RING_OUTER);
        g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(i << 7), DARK_RING_INNER);
        g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(i << 7), DARK_RING_INNER);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, DARK_RING_SHADE, DARK_RING_SHADE, DARK_RING_SHADE);
        setRGB3(prim, DARK_RING_SHADE, DARK_RING_SHADE, DARK_RING_SHADE);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G4));
    }
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256));
}

/* func_801EFA1C */
MATCH static void BMagic_DrawBurnFlameTris(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = 0x80;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->arg.count * 4;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->arg.count * 6;
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]), 0);
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;

    for (i = 1; i <= 32; i++) {
        prim = GFX_BeginPolyG3(1);
        GFX_STEP_TRIANGLE_FAN(i << 7, g_ScratchPad.cells.halves[0]);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[6]);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* D_801EEC04 */
static const BMagicBurnStepHandlers s_BMagicBurnStepHandlers = {
    {BMagic_SpawnBurnFlames, BMagic_ApplyBurnDamage, Effect_NextStepOnWorkLastTick, Effect_CountDownTimerNextStep,
     Effect_MarkDamagedOnZeroTick}
};

/* D_801EFCD4 */
static PORT(const) Callback s_BMagicUpdateBurnSpritesModeHandlers[BMAGIC_UPDATE_BURN_SPRITES_MODE_COUNT] = {
    BMagic_BurnFlameStart, BMagic_BurnFlameRise, BMagic_BurnFlameFade};
