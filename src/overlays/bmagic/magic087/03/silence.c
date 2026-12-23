#include "magic087_03.h"

#define BMAGIC_SILENCE_ORBIT_STEP_COUNT 4
#define BMAGIC_SILENCE_RISE_STEP_COUNT  2

static PORT(const) Callback s_BMagicSilenceOrbitStepHandlers[BMAGIC_SILENCE_ORBIT_STEP_COUNT];
static PORT(const) Callback s_BMagicSilenceRiseStepHandlers[BMAGIC_SILENCE_RISE_STEP_COUNT];
static void BMagic_SilenceDrawColumn(s32 phase);

/* func_801EFF50 */
static void BMagic_SilenceTriangleMatrix(void);
static void BMagic_SilenceDrawTriangle(void);

#include "overlays/bmagic/shared/Effect_RunSlotsWithSetup.inc.c"

/* Clears the effect slot table and spawns one effect 0x27 at each selectable battler, the enemies (raised by the enemy type's height) when the target selector holds 0x40 and the party otherwise, each starting 8 frames after the one before by slot. */
/* func_801EED04 */
MATCH void BMagic_SilenceStart(void) {
    u8 i;
    u8 slot;
    u8 battler;

    SELF(PartyMember)->param.timer = 0;
    BMAGIC_CLEAR_EFFECTS(i);
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        for (i = 0; i < 8; i++) {
            battler = i + BATTLE_PARTY_CHARACTERS_COUNT;
            if (!Battle_SlotIsBlocked(battler)) {
                slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 39);
                g_BattleEffects[slot].target.party = SELF(PartyMember);
                g_BattleEffects[slot].pick.variant = SELF(PartyMember)->param.timer;
                g_BattleEffects[slot].arg.count    = i * 8 + 1;
                g_BattleEffects[slot].pos.x.fixed  = g_BattleEnemyBattlers[i].pos.x.fixed;
                g_BattleEffects[slot].pos.y.fixed  = g_BattleEnemyBattlers[i].pos.y.fixed;
                g_BattleEffects[slot].pos.z.fixed  = g_BattleEnemyBattlers[i].pos.z.fixed + 0x800000;
                COORD_INT(g_BattleEffects[slot].pos.z) += ENCOUNTER_ENEMIES[g_BattleEnemyBattlers[i].type].height;
                SELF(PartyMember)->param.timer += 1;
            }
        }
    } else {
        for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
            if (!Battle_SlotIsBlocked(i)) {
                slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 39);
                g_BattleEffects[slot].target.party = SELF(PartyMember);
                g_BattleEffects[slot].pick.variant = SELF(PartyMember)->param.timer;
                g_BattleEffects[slot].arg.count    = i * 8 + 1;
                g_BattleEffects[slot].pos.x.fixed  = g_Game.members[i].pos.x.fixed;
                g_BattleEffects[slot].pos.y.fixed  = g_Game.members[i].pos.y.fixed;
                g_BattleEffects[slot].pos.z.fixed  = g_Game.members[i].pos.z.fixed + 0x800000;
                SELF(PartyMember)->param.timer += 1;
            }
        }
    }
    for (i = 1; i < 16; i++) {
        g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][i] = g_AreaPaletteArena[0][i] | PSX_COLOR_STP_BIT;
    }
    g_GfxPalettePending                             = 1;
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = *g_AreaPaletteArena[0];
    SELF(PartyMember)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EF0A8 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF0EC */
MATCH void BMagic_SilenceChildPhase(void) {
    SYS_DISPATCH_TASK(g_BMagicSilenceChildStepHandlers, step, g_Self);
}

/* func_801EF130 */
MATCH void BMagic_SilenceChildSpawn(void) {
    PartyMember* work;
    u8           slot;
    u8           i;

    SELF(PartyMember)->param.timer = 0;
    for (i = 0; i < 4; i++) {
        slot                                   = BMagic_AllocEffect();
        work                                   = SELF(PartyMember);
        BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
        BMAGIC_EFFECT_SLOTS[slot].pick.variant = i;
        BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;
        BMAGIC_EFFECT_SLOTS[slot].arg.count    = i * 2 + 1;
        BMAGIC_EFFECT_SLOTS[slot].target.party = work;
        SELF(PartyMember)->param.timer++;
    }
    for (i = 0; i < 4; i++) {
        slot                                   = BMagic_AllocEffect();
        work                                   = SELF(PartyMember);
        BMAGIC_EFFECT_SLOTS[slot].header.mode  = 1;
        BMAGIC_EFFECT_SLOTS[slot].pick.variant = i;
        BMAGIC_EFFECT_SLOTS[slot].arg.count    = i * 2 + 1;
        BMAGIC_EFFECT_SLOTS[slot].target.party = work;
        SELF(PartyMember)->param.timer++;
    }
    SELF(PartyMember)->header.step++;
    if (SELF(PartyMember)->pick.variant == 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
}

/* func_801EF2C0 */
MATCH void BMagic_SilenceChildWait(void) {
    if (SELF(PartyMember)->param.timer == 2) {
        SELF(PartyMember)->pick.variant = 0;
        SELF(PartyMember)->arg.count    = 8;
        SELF(PartyMember)->timer        = 16;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF324 */
MATCH void BMagic_SilenceChildRing(void) {
    PartyMember* work;
    u8           count;
    u8           slot;
    u8           timer;

    if (SELF(PartyMember)->pick.variant == 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x01));
    }
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        slot                                   = BMagic_AllocEffect();
        work                                   = SELF(PartyMember);
        BMAGIC_EFFECT_SLOTS[slot].header.mode  = 2;
        BMAGIC_EFFECT_SLOTS[slot].target.party = work;
        slot                                   = BMagic_AllocEffect();
        work                                   = SELF(PartyMember);
        BMAGIC_EFFECT_SLOTS[slot].header.mode  = 3;
        BMAGIC_EFFECT_SLOTS[slot].target.party = work;
        SELF(PartyMember)->arg.count           = 8;
        timer                                  = SELF(PartyMember)->timer - 1;
        SELF(PartyMember)->timer               = timer;
        if (timer == 0) {
            SELF(PartyMember)->param.timer = 130;
            SELF(PartyMember)->arg.count   = 0;
            SELF(PartyMember)->header.step += 1;
        }
    }
    SELF(PartyMember)->pick.variant += 1;
    Battle_ProjectRange();
    BMagic_SilenceDrawColumn(0);
    BMagic_SilenceDrawColumn(0xF);
}

/* func_801EF4A0 */
MATCH void BMagic_SilenceChildGrow(void) {
    u8 counter;

    counter                      = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = counter;
    if ((counter & BYTE_MASK) == 0x10) {
        SELF(PartyMember)->header.step += 1;
        return;
    }
    SELF(PartyMember)->pick.variant += 1;
    Battle_ProjectRange();
    BMagic_SilenceDrawColumn(0);
    BMagic_SilenceDrawColumn(0xF);
}

/* func_801EF530 */
MATCH void BMagic_SilenceChildEnd(void) {
    PartyMember* work;

    if (SELF(PartyMember)->param.timer == 128) {
        work              = (PartyMember*)g_BattleEffectBattler;
        work->param.timer = work->param.timer - 1;
        Effect_Reset();
    }
}

/* Draws a column of up to eight semi-transparent 8 by 8 textured quads rising from the effect's screen point, each edge swayed by a sine of the frame counter plus the row and phase, brightening up the column to row 6 and fading after it. */
/* func_801EF580 */
MATCH static void BMagic_SilenceDrawColumn(s32 phase) {
    POLY_GT4* prim;
    s32       count;
    s32       i;
    s32       start;
    s32       offset;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.words[2] = 1;
    start                       = 0;
    count                       = 8;
    if (SELF(PartyMember)->pick.variant < 16) {
        count = (SELF(PartyMember)->pick.variant >> 1) + 1;
    }
    if (SELF(PartyMember)->header.step == 3) {
        start = SELF(PartyMember)->arg.count >> 1;
    }
    for (i = start; i < count; i++) {
        prim = GFX_CURSOR(POLY_GT4);
        SetPolyGT4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPad.cells.words[1] = ((SELF(PartyMember)->pick.variant + i + phase + 1) & 0x1F) << 7;
        offset                      = FIXED_MUL(rsin(g_ScratchPad.cells.words[1]), 8) + 4;
        setXY2(prim, SELF(PartyMember)->screen_x.value - offset, SELF(PartyMember)->screen_y.value - (i + 1) * 8,
               prim->x0 + 8, SELF(PartyMember)->screen_y.value - (i + 1) * 8);
        g_ScratchPad.cells.words[1] = ((SELF(PartyMember)->pick.variant + phase + i) & 0x1F) << 7;
        offset                      = FIXED_MUL(rsin(g_ScratchPad.cells.words[1]), 8) + 4;
        prim->x2                    = SELF(PartyMember)->screen_x.value - offset;
        prim->y2                    = SELF(PartyMember)->screen_y.value - i * 8;
        prim->x3                    = prim->x2 + 8;
        prim->y3                    = SELF(PartyMember)->screen_y.value - i * 8;
        setRGB2(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2]);
        setRGB3(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2]);
        if (i < 6) {
            g_ScratchPad.cells.words[2] = (i + 1) * 16;
        } else {
            g_ScratchPad.cells.words[2] = 0x61 - (i - 5) * 48;
        }
        setRGB0(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2]);
        setRGB1(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2]);
        prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, 0x100);
        prim->clut  = GetClut(0, 0x1FA);
        setUV4(prim, 0, (i * 8 + SELF(PartyMember)->pick.variant * 2) & 0x1F, 8,
               (i * 8 + SELF(PartyMember)->pick.variant * 2) & 0x1F, 0,
               ((i * 8 + SELF(PartyMember)->pick.variant * 2) & 0x1F) + 8, 8,
               ((i * 8 + SELF(PartyMember)->pick.variant * 2) & 0x1F) + 8);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_GT4));
    }
}

/* func_801EF958 */
MATCH void BMagic_SilenceSlotUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicSilenceSlotModeHandlers, mode, g_Self);
}

/* func_801EF99C */
MATCH void BMagic_SilenceOrbitUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicSilenceOrbitStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        if (SELF(PartyMember)->header.step != 0 && SELF(PartyMember)->header.step != 3) {
            BMagic_SilenceTriangleMatrix();
            BMagic_SilenceDrawTriangle();
            PopMatrix();
        }
    }
}

/* func_801EFA2C */
MATCH static void BMagic_SilenceOrbitStart(void) {
    u8 frames_left;

    frames_left                  = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = frames_left;
    if (!(frames_left & BYTE_MASK)) {
        SELF(PartyMember)->vars[0] = 0x100;
        SELF(PartyMember)->vars[3] = 4;
        if (SELF(PartyMember)->header.mode != 0) {
            SELF(PartyMember)->param.timer = 0;
            SELF(PartyMember)->arg.count   = 0;
        } else {
            SELF(PartyMember)->param.timer = 8;
            SELF(PartyMember)->arg.count   = 0x1F;
        }
        SELF(PartyMember)->timer = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFAD4 */
MATCH static void BMagic_SilenceOrbitSpin(void) {
    PartyMember* work;
    PartyMember* battler;
    s32          offset;

    SELF(PartyMember)->param.timer += 1;
    g_ScratchPad.cells.words[1] = (++SELF(PartyMember)->arg.count & 0x3F) << 6;
    g_ScratchPad.cells.words[0] = SELF(PartyMember)->vars[0] -= SELF(PartyMember)->vars[3];
    SELF(PartyMember)->pos.x.fixed =
        g_BattleEffectBattler->pos.x.fixed + ((rsin(g_ScratchPad.cells.words[1]) * g_ScratchPad.cells.words[0]) >> 3);
    offset            = rcos(g_ScratchPad.cells.words[1]) * g_ScratchPad.cells.words[0];
    battler           = g_BattleEffectBattler;
    work              = SELF(PartyMember);
    work->pos.y.fixed = battler->pos.y.fixed + (offset >> 3);
    work->pos.z.fixed = battler->pos.z.fixed;
    if (work->timer < 33) {
        work->timer += 1;
    }
    if (SELF(PartyMember)->vars[0] == 0) {
        if (SELF(PartyMember)->pick.variant != 0) {
            g_BattleEffectBattler->param.timer -= 1;
            SELF(PartyMember)->header.flags = 0;
            SELF(PartyMember)->header.mode  = 0;
            SELF(PartyMember)->header.step  = 0;
            SELF(PartyMember)->sub.sub_step = 0;
            SELF(PartyMember)->pick.variant = 0;
        } else {
            SELF(PartyMember)->header.step += 1;
        }
    }
}

/* func_801EFCA0 */
MATCH static void BMagic_SilenceOrbitWait(void) {
    PartyMember* active;
    PartyMember* work;

    active = g_BattleEffectBattler;
    if (active->param.timer == 130) {
        work              = SELF(PartyMember);
        work->header.step = work->header.step + 1;
    }
}

/* func_801EFCE0 */
MATCH static void BMagic_SilenceOrbitEnd(void) {
    u8 timer;

    timer                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer;
    if (!(timer & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.flags = 0;
        SELF(PartyMember)->header.mode  = 0;
        SELF(PartyMember)->header.step  = 0;
        SELF(PartyMember)->sub.sub_step = 0;
        SELF(PartyMember)->pick.variant = 0;
    }
}

/* BMagic_SilenceTriangleRun */
/* BMagic_SilenceTriangleRun */
/* func_801EFD7C */
MATCH void BMagic_SilenceTriangleRun(void) {
    BMAGIC_DISPATCH_AND_DRAW_IN_OWN_MATRIX(s_BMagicSilenceRiseStepHandlers, BMagic_SilenceTriangleMatrix,
                                           BMagic_SilenceDrawTriangle);
}

/* func_801EFE04 */
MATCH static void BMagic_SilenceRiseStart(void) {
    COORD3_COPY(SELF(PartyMember)->pos, g_BattleEffectBattler->pos);
    if (SELF(PartyMember)->header.mode == 2) {
        SELF(PartyMember)->param.timer = 0;
    } else {
        SELF(PartyMember)->param.timer = 8;
    }
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->timer     = 32;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EFE90 */
MATCH static void BMagic_SilenceTriangleRise(void) {
    PartyMember* work;
    u8           timer;

    work            = SELF(PartyMember);
    work->arg.count = work->arg.count + 1;
    work->pos.z.fixed -= 0x80000;
    timer                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer;
    if (!(timer & BYTE_MASK)) {
        SELF(PartyMember)->header.step += 1;
        SELF(PartyMember)->header.flags = 0;
        SELF(PartyMember)->header.mode  = 0;
        SELF(PartyMember)->header.step  = 0;
        SELF(PartyMember)->sub.sub_step = 0;
        SELF(PartyMember)->pick.variant = 0;
    }
}

/* func_801EFF50 */
MATCH static void BMagic_SilenceTriangleMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    ;
    PushMatrix();
    setVector(&rot, 0, 0, (SELF(PartyMember)->param.timer & 0x3f) << 6);
    setVector(&pos, (SELF(PartyMember)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN,
              (SELF(PartyMember)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN,
              -(COORD_INT(SELF(PartyMember)->pos.z) + 0x200) / 2);
    RotTransMatrix(&pos, matrix, &flags);
    Camera_SetModelMatrix(&rot, &matrix);
}

/* Outlines a square around the effect with two semi-transparent gouraud line triangles (corners at 45, 135, 225 and 315 degrees). */
/* func_801F0014 */
MATCH static void BMagic_SilenceDrawTriangle(void) {
    LINE_G3* prim;
    s32      tpage;
    s32      depth;
    s32      flag;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));

    prim = GFX_CURSOR(LINE_G3);
    SetLineG3(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    if (SELF(PartyMember)->header.mode < 2) {
        g_ScratchPad.cells.words[0] = 0x80;
    } else {
        g_ScratchPad.cells.words[0] = SELF(PartyMember)->arg.count * 4 + 0x80;
    }
    setVector(&g_ScratchPadVectors[0], FIXED_MUL(rsin(ANGLE_45), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rcos(ANGLE_45), g_ScratchPad.cells.words[0]), 0);
    setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(0x600), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rcos(0x600), g_ScratchPad.cells.words[0]), 0);
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(0xA00), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rcos(0xA00), g_ScratchPad.cells.words[0]), 0);
    RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                  (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
    g_ScratchPad.cells.words[2] =
        SELF(PartyMember)->timer * g_BMagicSilenceRadiusScales[SELF(PartyMember)->pick.variant];
    setRGB0(prim, g_ScratchPad.cells.words[2], 1, g_ScratchPad.cells.words[2]);
    setRGB1(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], 1);
    setRGB2(prim, g_ScratchPad.cells.words[2], 1, g_ScratchPad.cells.words[2]);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(LINE_G3));

    prim = GFX_CURSOR(LINE_G3);
    SetLineG3(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setVector(&g_ScratchPadVectors[0], FIXED_MUL(rsin(0xA00), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rcos(0xA00), g_ScratchPad.cells.words[0]), 0);
    setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(0xE00), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rcos(0xE00), g_ScratchPad.cells.words[0]), 0);
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(ANGLE_45), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rcos(ANGLE_45), g_ScratchPad.cells.words[0]), 0);
    RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                  (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
    setRGB0(prim, g_ScratchPad.cells.words[2], 1, g_ScratchPad.cells.words[2]);
    setRGB1(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], 1);
    setRGB2(prim, g_ScratchPad.cells.words[2], 1, g_ScratchPad.cells.words[2]);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(LINE_G3));
}

/* func_801F04A4 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* D_801F0508 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_SilenceChildPhase};
/* D_801F050C */
Callback g_BMagicSilenceChildStepHandlers[BMAGIC_SILENCE_CHILD_STEP_COUNT] ALIGNED(4) = {
    (Callback)BMagic_SilenceChildSpawn, (Callback)BMagic_SilenceChildWait, (Callback)BMagic_SilenceChildRing,
    (Callback)BMagic_SilenceChildGrow, (Callback)BMagic_SilenceChildEnd};
/* D_801F0520 */
Callback g_BMagicSilenceSlotModeHandlers[BMAGIC_SILENCE_SLOT_MODE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_SilenceOrbitUpdate, (Callback)BMagic_SilenceOrbitUpdate, (Callback)BMagic_SilenceTriangleRun,
    (Callback)BMagic_SilenceTriangleRun};

/* D_801F0530 */
static PORT(const) Callback s_BMagicSilenceOrbitStepHandlers[BMAGIC_SILENCE_ORBIT_STEP_COUNT] = {
    BMagic_SilenceOrbitStart, BMagic_SilenceOrbitSpin, BMagic_SilenceOrbitWait, BMagic_SilenceOrbitEnd};
/* D_801F0540 */
static PORT(const) Callback s_BMagicSilenceRiseStepHandlers[BMAGIC_SILENCE_RISE_STEP_COUNT] = {
    BMagic_SilenceRiseStart, BMagic_SilenceTriangleRise};

/* D_801F0548 */
u8 g_BMagicSilenceRadiusScales[BMAGIC_SILENCE_RADIUS_SCALE_COUNT] = {6, 4, 3, 2};

/* D_801F054C */
BattleEffect g_BMagicSilenceEffects[BMAGIC_SILENCE_EFFECT_COUNT] ALIGNED(4) = {{0}};
