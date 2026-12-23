#include "magic105_03.h"
#include "hooks/viewport.h"

#define BMAGIC_KYRIE_MOTE_STEP_COUNT 2

static void BMagic_KyrieOrbSetMatrix(void);
static PORT(const) Callback s_BMagicKyrieMoteStepHandlers[BMAGIC_KYRIE_MOTE_STEP_COUNT];
static void BMagic_KyrieSlotUpdate(void);
static void BMagic_KyrieMoteDraw(void);
static void BMagic_KyrieDrawOrb(void);
static void BMagic_KyrieStart(void);

/* func_801EEC14 */
MATCH static void BMagic_KyrieTask(void) {
    PartyMember* saved_work;
    PartyMember* saved_active;
    PartyMember* swap;
    s32          count;

    BMagic_DispatchTaskPair(BMagic_KyrieStart, Effect_MarkDamagedOnZeroTick);
    count = 0;
    do {
        if (BMAGIC_EFFECT_SLOTS[(u8)count].header.flags & 0x1) {
            saved_work   = SELF(PartyMember);
            saved_active = g_BattleEffectBattler;
            swap         = BMAGIC_EFFECT_SLOTS[(u8)count].target.party;
            SELF_SET(&BMAGIC_EFFECT_SLOTS[(u8)count]);
            g_BattleEffectBattler = swap;
            BMagic_KyrieSlotUpdate();
            BMagic_KyrieMoteDraw();
            g_BattleEffectBattler = saved_active;
            SELF_SET(saved_work);
        }
        count += 1;
    } while ((u8)count < BMAGIC_EFFECT_COUNT);
}

/* func_801EED1C */
MATCH static void BMagic_KyrieStart(void) {
    PartyMember* owner;
    u8           i;
    u8           slot;

    BMAGIC_CLEAR_EFFECTS(i);
    Battle_CenterCamera();
    SELF(PartyMember)->facing  = g_BattleEffectBattler->facing;
    SELF(PartyMember)->vars[0] = -0x80000;
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->pos.x.fixed = g_AreaScrollTargetCoordX.fixed + SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed = g_AreaScrollTargetCoordY.fixed + SELF(PartyMember)->vars[1];
    SELF(PartyMember)->vars[0]     = ratan2(g_AreaScrollTargetCoordX.fixed - SELF(PartyMember)->pos.x.fixed,
                                            g_AreaScrollTargetCoordY.fixed - SELF(PartyMember)->pos.y.fixed);
    SELF(PartyMember)->param.timer = 0;
    for (i = 0; i < KYRIE_ORB_COUNT; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 51);
        owner                              = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].pick.variant = i;
        g_BattleEffects[slot].target.party = owner;
        SELF(PartyMember)->param.timer++;
    }
    for (i = 0; i < 16; i++) {
        g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][i] =
            g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][i] | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = 0;
    g_GfxPalettePending                             = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
    SELF(PartyMember)->header.mode++;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEF78 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEFBC */
MATCH void BMagic_KyrieOrbUpdate(void) {
    BMagicKyrieOrbStepHandlers handlers;

    handlers = g_BMagicKyrieModeHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 3) {
        BMagic_KyrieOrbSetMatrix();
        BMagic_KyrieDrawOrb();
        PopMatrix();
    }
}

/* func_801EF06C */
MATCH void BMagic_KyrieOrbPlace(void) {
    PartyMember* src;
    PartyMember* member;

    src                          = g_BattleEffectBattler;
    member                       = SELF(PartyMember);
    member->pos.x.fixed          = src->pos.x.fixed;
    member->pos.y.fixed          = src->pos.y.fixed;
    member->pos.z                = src->pos.z;
    member->vars[0]              = src->vars[0] + g_BMagicKyrieWaveEdges[member->pick.variant];
    member->vars[1]              = src->vars[0] + g_BMagicKyrieWaveEdges[member->pick.variant + 1];
    member->param.timer          = 0;
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->timer     = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF124 */
MATCH void BMagic_KyrieOrbEmit(void) {
    u8 slot;
    u8 tick;

    if ((g_FrameCount & 0x3) == (SELF(PartyMember)->pick.variant & 0x3)) {
        slot = BMagic_AllocEffect();
        if (slot != GAME_NONE) {
            BMAGIC_EFFECT_SLOTS[slot].target.party = SELF(PartyMember);
            BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
            BMAGIC_EFFECT_SLOTS[slot].header.step  = 0;
            BMAGIC_EFFECT_SLOTS[slot].arg.count    = SELF(PartyMember)->arg.count;
            BMAGIC_EFFECT_SLOTS[slot].vars[1]      = SELF(PartyMember)->vars[1];
            SELF(PartyMember)->param.timer += 1;
        }
    }
    if (g_FrameCount & 0x1) {
        tick                         = SELF(PartyMember)->arg.count + 1;
        SELF(PartyMember)->arg.count = tick;
        if (tick == 32) {
            SELF(PartyMember)->header.step += 1;
        }
    }
}

/* func_801EF250 */
MATCH void BMagic_KyrieOrbHold(void) {
    u8 timer;

    BMAGIC_STEP_TIMER(timer, 1, 64);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickOnZeroTick.inc.c"

/* func_801EF2F0 */
MATCH static void BMagic_KyrieOrbSetMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    rot.vz = 0;
    rot.vy = 0;
    rot.vx = 0;
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}

/* func_801EF3A0 */
MATCH static void BMagic_KyrieDrawOrb(void) {
    POLY_G4*     prim;
    s32          depth;
    s32          flag;
    s32          tpage;
    s32          x;
    s32          y;
    s32          i;
    PartyMember* work;
    u8           row;

    work                         = SELF(PartyMember);
    row                          = work->pick.variant;
    g_ScratchPad.cells.halves[2] = g_BMagicKyrieOrbColors[row][0] - (g_BMagicKyrieOrbColors[row][0] >> 6) * work->timer;
    g_ScratchPad.cells.halves[3] = g_BMagicKyrieOrbColors[row][1] - (g_BMagicKyrieOrbColors[row][1] >> 6) * work->timer;
    g_ScratchPad.cells.halves[4] = g_BMagicKyrieOrbColors[row][2] - (g_BMagicKyrieOrbColors[row][2] >> 6) * work->timer;
    g_ScratchPad.cells.halves[5] =
        g_BMagicKyrieOrbColors[row + 1][0] - (g_BMagicKyrieOrbColors[row + 1][0] >> 6) * work->timer;
    g_ScratchPad.cells.halves[6] =
        g_BMagicKyrieOrbColors[row + 1][1] - (g_BMagicKyrieOrbColors[row + 1][1] >> 6) * work->timer;
    g_ScratchPad.cells.halves[7] =
        g_BMagicKyrieOrbColors[row + 1][2] - (g_BMagicKyrieOrbColors[row + 1][2] >> 6) * work->timer;
    setVector(&g_ScratchPadVectors[0], (u32)rsin(SELF(PartyMember)->vars[0]) >> 6,
              (u32)rcos(SELF(PartyMember)->vars[0]) >> 6, 0);
    setVector(&g_ScratchPadVectors[1], (u32)rsin(SELF(PartyMember)->vars[1]) >> 6,
              (u32)rcos(SELF(PartyMember)->vars[1]) >> 6, 0);
    for (i = 1; i < SELF(PartyMember)->arg.count + 1; i++) {
        g_ScratchPad.cells.halves[1] = -FIXED_MUL(rsin(i << 6), 384);
        g_ScratchPadVectors[2].vx    = g_ScratchPadVectors[0].vx;
        g_ScratchPadVectors[2].vy    = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[2].vz    = g_ScratchPadVectors[0].vz;
        g_ScratchPadVectors[3].vx    = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[3].vy    = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[3].vz    = g_ScratchPadVectors[1].vz;
        g_ScratchPad.cells.halves[0] = (i << 6) + 64;
        setVector(&g_ScratchPadVectors[0], FIXED_MUL(rsin(SELF(PartyMember)->vars[0]), g_ScratchPad.cells.halves[0]),
                  FIXED_MUL(rcos(SELF(PartyMember)->vars[0]), g_ScratchPad.cells.halves[0]),
                  g_ScratchPad.cells.halves[1]);
        setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(SELF(PartyMember)->vars[1]), g_ScratchPad.cells.halves[0]),
                  FIXED_MUL(rcos(SELF(PartyMember)->vars[1]), g_ScratchPad.cells.halves[0]),
                  g_ScratchPad.cells.halves[1]);
        x     = (g_ScratchPadVectors[0].vx << 9) + SELF(PartyMember)->pos.x.fixed;
        y     = (g_ScratchPadVectors[0].vy << 9) + SELF(PartyMember)->pos.y.fixed;
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(x, y, 2, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4]);
        setRGB1(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        setRGB2(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4]);
        setRGB3(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_CellAddPrim(x, y, 2, sizeof(POLY_G4));
    }
}

/* func_801EF880 */
MATCH static void BMagic_KyrieSlotUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicKyrieSlotModeHandlers, mode, g_Self);
}

/* func_801EF8C4 */
MATCH void BMagic_KyrieMoteUpdate(void) {
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(s_BMagicKyrieMoteStepHandlers, SELF(PartyMember)->header.step);
    Battle_ProjectRange();
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EF930 */
MATCH static void BMagic_KyrieMoteStart(void) {
    u16*         cell;
    s8           tint;
    s32          height;
    PartyMember* member;

    cell                         = &g_ScratchPad.cells.halves[1];
    *cell                        = ((u32)(rsin(SELF(PartyMember)->arg.count << 6) * 3) >> 4);
    g_ScratchPad.cells.halves[0] = (SELF(PartyMember)->arg.count << 6) + 0x40;
    SELF(PartyMember)->pos.x.fixed =
        g_BattleEffectBattler->pos.x.fixed + ((rsin(SELF(PartyMember)->vars[1]) * g_ScratchPad.cells.halves[0]) >> 3);
    SELF(PartyMember)->pos.y.fixed =
        g_BattleEffectBattler->pos.y.fixed + ((rcos(SELF(PartyMember)->vars[1]) * g_ScratchPad.cells.halves[0]) >> 3);
    COORD_INT(SELF(PartyMember)->pos.z) = (COORD_INT(g_BattleEffectBattler->pos.z) + *cell) - 0x20;
    height             = TO_COORD(Area_HeightSample(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed));
    member             = SELF(PartyMember);
    member->sheet_page = 0x1D;
    member->vars[2]    = height >> 16;
    SELF(PartyMember)->sheet_row    = 0;
    SELF(PartyMember)->clut_select  = 0xA0;
    SELF(PartyMember)->palette_8bit = 0;
    SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    tint                                    = -0x40;
    SELF(PartyMember)->tint.rgb.r           = tint;
    SELF(PartyMember)->tint.rgb.g           = tint;
    SELF(PartyMember)->tint.rgb.b           = tint;
    SELF(PartyMember)->tint.rgb.flags       = 1;
    SELF(PartyMember)->mirror               = 0;
    SELF(PartyMember)->draw_layer           = 3;
    SELF(PartyMember)->active_flags         = 4;
    SELF(PartyMember)->script_section.value = 0;
    SELF(PartyMember)->rotation             = 0;
    Script_Select((RANDOM_MASK(1)) + 1);
    SELF(PartyMember)->timer = RANDOM_MASK(0x3F);
    SELF(PartyMember)->header.step += 1;
}

/* func_801EFB68 */
MATCH static void BMagic_KyrieMoteDrift(void) {
    SELF(PartyMember)->timer += 1;
    SELF(PartyMember)->pos.x.fixed += (rsin((SELF(PartyMember)->timer & 0x3F) << 8) * 8) >> 3;
    SELF(PartyMember)->pos.y.fixed += (rcos((SELF(PartyMember)->timer & 0x3F) << 8) * 8) >> 3;
    COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(SELF(PartyMember)->pos.z) - 8;
    if ((Script_AnimStepOnce() & BYTE_MASK) || (COORD_INT(SELF(PartyMember)->pos.z) < SELF(PartyMember)->vars[2])) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.flags = 0;
        SELF(PartyMember)->header.mode  = 0;
        SELF(PartyMember)->header.step  = 0;
    }
}

/* func_801EFC8C */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801EFCF0 */
MATCH static void BMagic_KyrieMoteDraw(void) {
    SPRT*        prim;
    u8*          cell;
    u8*          head;
    s32          shade;
    PartyMember* work;
    PartyMember* task;
    u8           count;
    u16          clut;
    u16          tpage;

    if (SELF(PartyMember)->header.flags & 0x40) {
        return;
    }
    if (!DECOMP_WS_PART_VISIBLE_X(SELF(PartyMember)->screen_x.value, 0x40, 0x1C1)) {
        return;
    }
    if ((u16)(SELF(PartyMember)->screen_y.value + 0x40) >= 0x171) {
        return;
    }
    head  = (u8*)SELF(PartyMember)->range_54 + SELF(PartyMember)->frame_cells;
    count = *head;
    cell  = head + 1;
    if (SELF(PartyMember)->palette_8bit) {
        clut = getClut(0, SELF(PartyMember)->clut_select + 0x1E0);
    } else {
        clut = getClut((SELF(PartyMember)->clut_select & 0xF) << 4, (SELF(PartyMember)->clut_select >> 4) + 0x1F0);
    }
    for (; count != 0; count--) {
        tpage = getTPage(SELF(PartyMember)->palette_8bit != 0, SELF(PartyMember)->tint.rgb.flags, 832, 256);
        GFX_ADD_LAYER_DRAW_MODE((u8)SELF(PartyMember)->draw_layer, tpage);
        prim = GFX_CURSOR(SPRT);
        SetSprt(prim);
        setWH(prim, g_BMagicKyrieSpriteSizes[cell[0] & 0xF].x, g_BMagicKyrieSpriteSizes[cell[0] & 0xF].y);
        setUV0(prim, cell[3], SELF(PartyMember)->sheet_row + cell[4]);
        prim->clut = clut;
        shade      = SELF(PartyMember)->tint.rgb.r - 0x80;
        prim->r0   = shade;
        shade      = SELF(PartyMember)->tint.rgb.g - 0x80;
        prim->g0   = shade;
        shade      = SELF(PartyMember)->tint.rgb.b - 0x80;
        prim->b0   = shade;
        if ((cell[0] & 0x80) && (work = SELF(PartyMember), (u8)work->mirror != 0)) {
            setXY0(prim, work->screen_x.value - (s8)cell[1] - prim->w, work->screen_y.value + (s8)cell[2]);
        } else {
            task = SELF(PartyMember);
            setXY0(prim, task->screen_x.value + (s8)cell[1], task->screen_y.value + (s8)cell[2]);
        }
        SetSemiTrans(prim, (SELF(PartyMember)->header.flags >> 5) & 1);
        GFX_AddPrim((u8)SELF(PartyMember)->draw_layer, sizeof(SPRT));
        cell += 5;
    }
}

/* D_801F0048 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_KyrieOrbUpdate};
/* D_801F004C */
s16      g_BMagicKyrieWaveEdges[KYRIE_ORB_COUNT + 1] ALIGNED(4)          = {-288, -192, -128, -64, 0, 64, 128, 224};
/* D_801F005C */
u8       g_BMagicKyrieOrbColors[BMAGIC_KYRIE_ORB_COLOR_COUNT][BMAGIC_RGB_CHANNELS] ALIGNED(4) = {
    {0x01, 0x01, 0x01},
    {0x80, 0x01, 0x01},
    {0x80, 0x40, 0x01},
    {0x80, 0x80, 0x01},
    {0x01, 0x80, 0x01},
    {0x01, 0x01, 0x80},
    {0x40, 0x01, 0x80},
    {0x01, 0x01, 0x01}
};
/* D_801F0074 */
Callback g_BMagicKyrieSlotModeHandlers[BMAGIC_KYRIE_SLOT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_KyrieMoteUpdate};
/* D_801F0078 */
static PORT(const) Callback s_BMagicKyrieMoteStepHandlers[BMAGIC_KYRIE_MOTE_STEP_COUNT] = {BMagic_KyrieMoteStart,
                                                                                           BMagic_KyrieMoteDrift};
/* D_801F0080 */
Size2U8 g_BMagicKyrieSpriteSizes[BMAGIC_KYRIE_SPRITE_SIZE_COUNT]                        = {
    {8,  8 },
    {16, 8 },
    {24, 8 },
    {32, 8 },
    {8,  16},
    {16, 16},
    {24, 16},
    {32, 16},
    {8,  24},
    {16, 24},
    {24, 24},
    {32, 24},
    {8,  32},
    {16, 32},
    {24, 32},
    {32, 32}
};
/* D_801F00A0 */
BattleEffect g_BMagicKyrieEffects[BMAGIC_KYRIE_EFFECT_COUNT] ALIGNED(4) = {{0}};
