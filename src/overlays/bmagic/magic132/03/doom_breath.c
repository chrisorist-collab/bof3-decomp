/* magic132: one source file; the bytes show no boundary inside this image. */
#include "magic132_03.h"

#define BMAGIC_DOOM_BREATH_ORB_STEP_COUNT 5

static PORT(const) Callback s_BMagicDoomBreathOrbStepHandlers[BMAGIC_DOOM_BREATH_ORB_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_UpdateTaskSteps.inc.c"

/* func_801EEC88 */
MATCH void BMagic_DoomBreathStart(void) {
    u8            slot;
    u32           i;
    u16*          dest;
    u16*          src;
    PartyMember*  work;
    PartyMember** selected;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    Battle_CenterCamera();
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 100);
    work                               = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].arg.count    = 24;
    g_BattleEffects[slot].target.party = work;
    for (i = 0, dest = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW],
        src = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
         i < AREA_PALETTE_COLORS; i++) {
        *dest++ = *src++ | PSX_COLOR_STP_BIT;
    }
    selected            = &g_BattleActiveActor;
    g_GfxPalettePending = 1;
    GFX_PaletteFreeFadeTarget(*selected);
    SELF(PartyMember)->timer = GFX_PaletteAllocFade(*selected, 0, 0, 0, 1);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EEDD0 */
MATCH void BMagic_DoomBreathBrighten(void) {
    g_PaletteFades[SELF(PartyMember)->timer].offset.r++;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g++;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b++;
    if (++SELF(PartyMember)->arg.count == 16) {
        g_BattleActiveActor->draw_layer = 2;
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EEEF4 */
MATCH void BMagic_DoomBreathFade(void) {
    g_PaletteFades[SELF(PartyMember)->timer].offset.r--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b--;
    if (--SELF(PartyMember)->arg.count == 0) {
        GFX_PaletteFreeFadeTarget(g_BattleActiveActor);
        Battle_FadePoisonedBattler(g_Battle.active_battler);
        SELF(PartyMember)->arg.count = 16;
        SELF(PartyMember)->header.mode++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_RequestTargetOnTimerZero.inc.c"

/* func_801EF0A4 */
MATCH void BMagic_DoomBreathEnd(void) {
    if (SELF(PartyMember)->param.timer == 0xFF) {
        g_BattleActiveActor->draw_layer = 4;
        Battle_MarkDamaged(g_Battle.target_selector);
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    }
}

/* func_801EF114 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF4A4 */
static void BMagic_DoomBreathMatrix(void);
static void BMagic_DoomBreathOrbDrawStream(void);
static void BMagic_DoomBreathOrbDrawGlow(void);

/* func_801EF158 */
MATCH static void BMagic_DoomBreathOrbUpdate(void) {
    s_BMagicDoomBreathOrbStepHandlers[SELF(PartyMember)->header.step]();
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        if (SELF(PartyMember)->header.step >= 2) {
            SELF(PartyMember)->timer += 1;
        }
        BMagic_DoomBreathMatrix();
        BMagic_DoomBreathOrbDrawStream();
        BMagic_DoomBreathOrbDrawGlow();
        PopMatrix();
    }
}

/* func_801EF200 */
MATCH static void BMagic_DoomBreathOrbLaunch(void) {
    u8  timer;
    s32 z;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if ((timer & BYTE_MASK) == 0) {
        SELF(PartyMember)->facing  = g_BattleEffectBattler->facing;
        SELF(PartyMember)->vars[0] = -0x80000;
        SELF(PartyMember)->vars[1] = -0xF0000;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->pos.x.fixed = g_AreaScrollTargetX + SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = g_AreaScrollTargetY + SELF(PartyMember)->vars[1];
        z                              = g_BattleEffectBattler->pos.z.fixed + 0x800000;
        SELF(PartyMember)->vars[0]     = 0x8000;
        SELF(PartyMember)->vars[1]     = 0;
        SELF(PartyMember)->pos.z.fixed = z;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->param.timer = 26;
        SELF(PartyMember)->arg.count   = 0x2C;
        SELF(PartyMember)->timer       = 0;
        SELF(PartyMember)->vars[4]     = 0;
        SELF(PartyMember)->vars[5]     = 0x80;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF324 */
MATCH static void BMagic_DoomBreathOrbFly(void) {
    PartyMember* member;
    u8           count;

    member            = SELF(PartyMember);
    count             = member->arg.count - 1;
    member->arg.count = count;
    member->pos.x.fixed += member->vars[0];
    member->pos.y.fixed += member->vars[1];
    if (count == 0) {
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF388 */
MATCH static void BMagic_DoomBreathOrbGrow(void) {
    s32 phase;

    SELF(PartyMember)->param.timer = (SELF(PartyMember)->param.timer - 1) & 0x3F;
    phase                          = SELF(PartyMember)->vars[4] + 2;
    SELF(PartyMember)->vars[4]     = phase;
    if (phase == 0x80) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF3E0 */
MATCH static void BMagic_DoomBreathOrbShrink(void) {
    SELF(PartyMember)->param.timer = (SELF(PartyMember)->param.timer - 1) & 0x3F;
    SELF(PartyMember)->vars[4] -= 2;
    SELF(PartyMember)->vars[5] -= 2;
    if (SELF(PartyMember)->vars[4] == 0x20) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF44C */
MATCH static void BMagic_DoomBreathOrbEnd(void) {
    SELF(PartyMember)->vars[4] -= 1;
    SELF(PartyMember)->vars[5] -= 2;
    if (SELF(PartyMember)->vars[4] == 0) {
        g_BattleEffectBattler->param.timer = 0xFF;
        Effect_Reset();
    }
}

/* func_801EF4A4 */
MATCH static void BMagic_DoomBreathMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    rot.vx = 0;
    rot.vy = 0;
    switch (SELF(PartyMember)->facing) {
        case 0:
            rot.vz = 1024;
            break;
        case 1:
            rot.vz = 2048;
            break;
        case 2:
            rot.vz = 3072;
            break;
        default:
            rot.vz = 0;
            break;
    }
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}

/* Draw the magic132 breath as a strip of 63 textured quads whose height follows a sine wave running with the effect ticker. */
/* func_801EF5B0 */
MATCH static void BMagic_DoomBreathOrbDrawStream(void) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       i;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[5];
    g_ScratchPad.cells.halves[1] = (SELF(PartyMember)->param.timer & 0x3F) << 7;
    if (SELF(PartyMember)->header.step == 4) {
        g_ScratchPad.cells.halves[2] = (SELF(PartyMember)->vars[4] / 2) << 3;
    } else {
        g_ScratchPad.cells.halves[2] = 0x80;
    }
    setVector(&g_ScratchPadVectors[2], 0, 0,
              FIXED_MUL(rsin(g_ScratchPad.cells.halves[1]), g_ScratchPad.cells.halves[0]));
    for (i = 1; i < 64; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy;
        g_ScratchPadVectors[0].vz = g_ScratchPadVectors[2].vz;
        setVector(&g_ScratchPadVectors[1], 0xE00, g_ScratchPadVectors[2].vy, g_ScratchPadVectors[2].vz);
        g_ScratchPad.cells.halves[1] = ((SELF(PartyMember)->param.timer + i) & 0x3F) << 7;
        setVector(&g_ScratchPadVectors[2], 0, i << 6,
                  FIXED_MUL(rsin(g_ScratchPad.cells.halves[1]), g_ScratchPad.cells.halves[0]));
        setVector(&g_ScratchPadVectors[3], 0xE00, g_ScratchPadVectors[2].vy, g_ScratchPadVectors[2].vz);
        setRGB0(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
        prim->tpage                  = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 832, 256);
        prim->clut                   = GetClut(0, 506);
        g_ScratchPad.cells.halves[3] = ((SELF(PartyMember)->timer + i) % 14) * 16 + 8;
        setUV4(prim, 8, g_ScratchPad.cells.halves[3], 248, g_ScratchPad.cells.halves[3], 8,
               g_ScratchPad.cells.halves[3] + 16, 248, g_ScratchPad.cells.halves[3] + 16);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_FT4));
    }
    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
}

/* Draw the two magic132 breath bands as shaded quads along the sine wave of the effect ticker. */
/* func_801EF914 */
MATCH static void BMagic_DoomBreathOrbDrawGlow(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;
    s32      phase;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    if (SELF(PartyMember)->header.step == 4) {
        g_ScratchPad.cells.halves[2] = (SELF(PartyMember)->vars[4] / 2) << 3;
    } else {
        g_ScratchPad.cells.halves[2] = 0x80;
    }
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[5];
    phase                        = SELF(PartyMember)->param.timer & 0x3F;
    g_ScratchPadVectors[2].vx    = 0;
    g_ScratchPadVectors[2].vy    = -0x80;
    g_ScratchPad.cells.halves[1] = phase << 7;
    g_ScratchPadVectors[2].vz    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[1]), g_ScratchPad.cells.halves[0]);
    for (i = 1; i < 3; i++) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPadVectors[0].vx    = 0;
        g_ScratchPadVectors[0].vy    = g_ScratchPadVectors[2].vy;
        g_ScratchPadVectors[0].vz    = g_ScratchPadVectors[2].vz;
        g_ScratchPadVectors[1].vx    = 0xC00;
        g_ScratchPadVectors[1].vy    = g_ScratchPadVectors[2].vy;
        g_ScratchPadVectors[1].vz    = g_ScratchPadVectors[2].vz;
        g_ScratchPad.cells.halves[1] = ((SELF(PartyMember)->param.timer + i) & 0x3F) << 7;
        setVector(&g_ScratchPadVectors[2], 0, (i - 1) << 6,
                  FIXED_MUL(rsin(g_ScratchPad.cells.halves[1]), g_ScratchPad.cells.halves[0]));
        g_ScratchPadVectors[3].vx = 0xC00;
        g_ScratchPadVectors[3].vy = g_ScratchPadVectors[2].vy;
        g_ScratchPadVectors[3].vz = g_ScratchPadVectors[2].vz;
        if (SELF(PartyMember)->header.step == 4) {
            g_ScratchPad.cells.halves[2] = (SELF(PartyMember)->vars[4] / 2) * 12;
        } else {
            g_ScratchPad.cells.halves[2] = 0xC0;
        }
        if (i == 1) {
            setRGB0(prim, 1, 1, 1);
            setRGB1(prim, 1, 1, 1);
            setRGB2(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2] / 4,
                    g_ScratchPad.cells.halves[2] / 4);
            setRGB3(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2] / 4,
                    g_ScratchPad.cells.halves[2] / 4);
        } else {
            setRGB0(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2] / 4,
                    g_ScratchPad.cells.halves[2] / 4);
            setRGB1(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2] / 4,
                    g_ScratchPad.cells.halves[2] / 4);
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G4));
    }
    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
}

/* D_801EFD58 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_DoomBreathOrbUpdate};

/* D_801EFD5C */
static PORT(const) Callback s_BMagicDoomBreathOrbStepHandlers[BMAGIC_DOOM_BREATH_ORB_STEP_COUNT] = {
    BMagic_DoomBreathOrbLaunch, BMagic_DoomBreathOrbFly, BMagic_DoomBreathOrbGrow, BMagic_DoomBreathOrbShrink,
    BMagic_DoomBreathOrbEnd};
