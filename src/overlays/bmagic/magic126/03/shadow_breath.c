#include "magic126_03.h"

#define BMAGIC_SHADOW_BREATH_GLOW_STEP_COUNT   4
#define BMAGIC_SHADOW_BREATH_PILLAR_STEP_COUNT 4
#define BMAGIC_SHADOW_BREATH_ORB_STEP_COUNT    4
#define BMAGIC_SHADOW_BREATH_ORB_TINT_COUNT    8
#define BMAGIC_SHADOW_BREATH_MOTE_MODE_COUNT   1
#define BMAGIC_SHADOW_BREATH_MOTE_STEP_COUNT   4
#define BMAGIC_MAGIC126_SCRATCH_COUNT          16

static PORT(const) Callback s_BMagicShadowBreathGlowStepHandlers[BMAGIC_SHADOW_BREATH_GLOW_STEP_COUNT];
static PORT(const) Callback s_BMagicShadowBreathPillarStepHandlers[BMAGIC_SHADOW_BREATH_PILLAR_STEP_COUNT];
static PORT(const) Callback s_BMagicShadowBreathOrbStepHandlers[BMAGIC_SHADOW_BREATH_ORB_STEP_COUNT];
static BMagicTint s_BMagicShadowBreathOrbTints[BMAGIC_SHADOW_BREATH_ORB_TINT_COUNT];
static PORT(const) Callback s_BMagicShadowBreathMoteModeHandlers[BMAGIC_SHADOW_BREATH_MOTE_MODE_COUNT];
static PORT(const) Callback s_BMagicShadowBreathMoteStepHandlers[BMAGIC_SHADOW_BREATH_MOTE_STEP_COUNT];
static void BMagic_ShadowBreathInit(void);
static void BMagic_ShadowBreathMoteDispatch(void);
static void BMagic_DrawGlowRingOuter(void);
static void BMagic_DrawGlowRingInner(void);
static void BMagic_ShadowBreathDrawShadow(void);
static void BMagic_ShadowBreathDrawPillar(void);
static void BMagic_ShadowBreathDrawOrb(void);
static void BMagic_ShadowBreathMoteProject(void);
static void BMagic_DrawMote(void);
static void BMagic_ShadowBreathMoteFree(void);

/* func_801EEC04 */
MATCH static void BMagic_ShadowBreathUpdate(void) {
    PartyMember* saved_battler;
    PartyMember* mote_battler;
    s32          i;

    BMagic_DispatchTaskPair(BMagic_ShadowBreathInit, Effect_MarkDamagedOnZeroTick);
    i = 0;
    do {
        if (g_BMagicShadowBreathMotes[(u8)i].header.flags & BMAGIC_EFFECT_IN_USE) {
            saved_battler            = g_BattleEffectBattler;
            mote_battler             = g_BMagicShadowBreathMotes[(u8)i].battler;
            g_BMagicShadowBreathMote = (PartyMember*)&g_BMagicShadowBreathMotes[(u8)i];
            g_BattleEffectBattler    = mote_battler;
            BMagic_ShadowBreathMoteDispatch();
            g_BattleEffectBattler = saved_battler;
        }
        i += 1;
    } while ((u8)i < BMAGIC_EFFECT_COUNT);
}

/* func_801EECE4 */
MATCH static void BMagic_ShadowBreathInit(void) {
    u16 i;
    u8  slot;

    for (i = 0; i < BMAGIC_EFFECT_COUNT; i++) {
        g_BMagicShadowBreathMotes[i].header.flags = 0;
        g_BMagicShadowBreathMotes[i].header.mode  = 0;
        g_BMagicShadowBreathMotes[i].header.step  = 0;
    }
    Battle_CenterCamera();
    Battle_ProjectRange();
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < BMAGIC_SHADOW_BREATH_ORB_COUNT; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SHADOW_BREATH);
        g_BattleEffects[slot].target.party = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = BMAGIC_SHADOW_BREATH_EFFECT_ORB;
        g_BattleEffects[slot].param.timer  = i;
        g_BattleEffects[slot].arg.count    = i + 1;
        SELF(PartyMember)->param.timer += 1;
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x02));
    for (i = 0; i < AREA_PALETTE_COLORS; i++) {
        g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][i] =
            g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][i] | PSX_COLOR_STP_BIT;
    }
    g_GfxPalettePending = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEED0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEF14 */
MATCH static void BMagic_ShadowBreathGlowUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicShadowBreathGlowStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Effect_SetActorMatrix();
        BMagic_DrawGlowRingOuter();
        BMagic_DrawGlowRingInner();
        BMagic_ShadowBreathDrawShadow();
        PopMatrix();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CopyBattlerCoords.inc.c"

/* func_801EF00C */
MATCH static void BMagic_ShadowBreathGlowGrow(void) {
    SELF(PartyMember)->arg.count += 2;
    SELF(PartyMember)->timer += 24;
    if (SELF(PartyMember)->arg.count == 0x10) {
        BMagic_NextStep();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StepWhileTickUnderTwo.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* The glow ring scratch: the inner and outer radius and the inner-edge colour, then the quad corners (g_ScratchPadVectors). */
#define GLOW_RING_INNER g_ScratchPad.cells.halves[0]
#define GLOW_RING_OUTER g_ScratchPad.cells.halves[1]
#define GLOW_RING_RED   g_ScratchPad.cells.halves[3]
#define GLOW_RING_GREEN g_ScratchPad.cells.halves[4]
#define GLOW_RING_BLUE  g_ScratchPad.cells.halves[5]

/* func_801EF1C8 */
MATCH static void BMagic_ShadowBreathDrawShadow(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    GLOW_RING_INNER = SELF(PartyMember)->timer * 2;
    GLOW_RING_RED   = SELF(PartyMember)->arg.count * 12;
    GLOW_RING_GREEN = SELF(PartyMember)->arg.count * 12;
    GLOW_RING_BLUE  = SELF(PartyMember)->arg.count * 12;
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(0), GLOW_RING_INNER), FIXED_MUL(rcos(0), GLOW_RING_INNER), 0);
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;
    for (i = 1; i <= 32; i++) {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        GFX_STEP_TRIANGLE_FAN(i << 8, GLOW_RING_INNER);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, GLOW_RING_RED, GLOW_RING_GREEN, GLOW_RING_BLUE);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }
}

/* The outer half of the glow ring: 16 additive quads from twice the effect timer (byte 0x0A) out to three times it, plus a random 0 to 3 for flicker, fading out at the outer edge. */
/* func_801EF438 */
MATCH static void BMagic_DrawGlowRingOuter(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;

    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256));
    GLOW_RING_INNER           = SELF(PartyMember)->timer * 2;
    GLOW_RING_OUTER           = SELF(PartyMember)->timer * 3 + (RANDOM_MASK(3));
    GLOW_RING_RED             = SELF(PartyMember)->arg.count * 15;
    GLOW_RING_GREEN           = SELF(PartyMember)->arg.count * 4;
    GLOW_RING_BLUE            = SELF(PartyMember)->arg.count * 15;
    g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(0), GLOW_RING_OUTER);
    g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(0), GLOW_RING_OUTER);
    setVector(&g_ScratchPadVectors[3], FIXED_MUL(rsin(0), GLOW_RING_INNER), FIXED_MUL(rcos(0), GLOW_RING_INNER), 0);
    g_ScratchPadVectors[2].vz = 0;
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;
    for (i = 1; i <= 16; i++) {
        prim                      = GFX_BeginPolyG4(1);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(i << 8), GLOW_RING_OUTER);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i << 8), GLOW_RING_OUTER);
        g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(i << 8), GLOW_RING_INNER);
        g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(i << 8), GLOW_RING_INNER);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, GLOW_RING_RED, GLOW_RING_GREEN, GLOW_RING_BLUE);
        setRGB3(prim, GLOW_RING_RED, GLOW_RING_GREEN, GLOW_RING_BLUE);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G4));
    }
}

/* The inner half: from the timer out to twice it, coloured at the outer edge where the outer half starts. */
/* func_801EF7A4 */
MATCH static void BMagic_DrawGlowRingInner(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;

    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256));
    GLOW_RING_INNER           = SELF(PartyMember)->timer;
    GLOW_RING_OUTER           = SELF(PartyMember)->timer * 2;
    GLOW_RING_RED             = SELF(PartyMember)->arg.count * 15;
    GLOW_RING_GREEN           = SELF(PartyMember)->arg.count * 4;
    GLOW_RING_BLUE            = SELF(PartyMember)->arg.count * 15;
    g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(0), GLOW_RING_OUTER);
    g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(0), GLOW_RING_OUTER);
    setVector(&g_ScratchPadVectors[3], FIXED_MUL(rsin(0), GLOW_RING_INNER), FIXED_MUL(rcos(0), GLOW_RING_INNER), 0);
    g_ScratchPadVectors[2].vz = 0;
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;
    for (i = 1; i <= 16; i++) {
        prim                      = GFX_BeginPolyG4(1);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(i << 8), GLOW_RING_OUTER);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i << 8), GLOW_RING_OUTER);
        g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(i << 8), GLOW_RING_INNER);
        g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(i << 8), GLOW_RING_INNER);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        setRGB0(prim, GLOW_RING_RED, GLOW_RING_GREEN, GLOW_RING_BLUE);
        setRGB1(prim, GLOW_RING_RED, GLOW_RING_GREEN, GLOW_RING_BLUE);
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G4));
    }
}

/* func_801EFAF4 */
MATCH static void BMagic_ShadowBreathPillarUpdate(void){
    BMAGIC_DISPATCH_PROJECT_AND_DRAW(s_BMagicShadowBreathPillarStepHandlers, BMagic_ShadowBreathDrawPillar)}

/* func_801EFB74 */
MATCH static void BMagic_ShadowBreathPillarStart(void) {
    u8           timer = SELF(PartyMember)->arg.count - 1;
    PartyMember* work;
    PartyMember* actor;
    s32          z;

    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
        work                         = SELF(PartyMember);
        actor                        = g_BattleEffectBattler;
        work->pos.x.fixed            = actor->pos.x.fixed;
        work->pos.y.fixed            = actor->pos.y.fixed;
        z                            = actor->pos.z.fixed;
        work->param.timer            = 0;
        work->pos.z.fixed            = z;
        SELF(PartyMember)->arg.count = 0x14;
        SELF(PartyMember)->timer     = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpTimersAndStep.inc.c"

/* func_801EFC94 */
MATCH static void BMagic_ShadowBreathPillarRise(void) {
    u8 timer;

    BMAGIC_STEP_TIMER(arg.count, 2, 150);
}

/* func_801EFCE4 */
MATCH static void BMagic_ShadowBreathPillarEnd(void) {
    BMagic_CountDownEffectTimer(1);
}

/* func_801EFD5C */
MATCH static void BMagic_ShadowBreathDrawPillar(void) {
    POLY_GT4* prim;
    s32       tpage;

    g_ScratchPad.cells.halves[0] = 40;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->timer * 8;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[7] = SELF(PartyMember)->screen_y.value;
    tpage                        = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_GT4);
    SetPolyGT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, g_ScratchPad.cells.halves[6] - g_ScratchPad.cells.halves[0],
           -(g_ScratchPad.cells.halves[1] + 16) + g_ScratchPad.cells.halves[7],
           g_ScratchPad.cells.halves[6] + g_ScratchPad.cells.halves[0],
           -(g_ScratchPad.cells.halves[1] + 16) + g_ScratchPad.cells.halves[7],
           g_ScratchPad.cells.halves[6] - g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[7] - 16,
           g_ScratchPad.cells.halves[6] + g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[7] - 16);
    setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256);
    setClut(prim, 0, 506);
    setUV4(prim, 8, 8, 87, 8, 8, g_ScratchPad.cells.halves[1] + 8, 87, g_ScratchPad.cells.halves[1] + 8);
    GFX_SET_RGB_ALL(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_GT4));
    prim = GFX_CURSOR(POLY_GT4);
    SetPolyGT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, g_ScratchPad.cells.halves[6] - g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[7] - 16,
           g_ScratchPad.cells.halves[6] + g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[7] - 16,
           g_ScratchPad.cells.halves[6] - g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[7],
           g_ScratchPad.cells.halves[6] + g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[7]);
    setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256);
    setClut(prim, 0, 506);
    setUV4(prim, 8, g_ScratchPad.cells.halves[1] + 8, 87, g_ScratchPad.cells.halves[1] + 8, 8,
           g_ScratchPad.cells.halves[1] + 24, 87, g_ScratchPad.cells.halves[1] + 24);
    setRGB0(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
    setRGB1(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
    setRGB2(prim, 1, 1, 1);
    setRGB3(prim, 1, 1, 1);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_GT4));
}

/* func_801F01C0 */
MATCH static void BMagic_ShadowBreathOrbUpdate(void){
    BMAGIC_DISPATCH_PROJECT_AND_DRAW(s_BMagicShadowBreathOrbStepHandlers, BMagic_ShadowBreathDrawOrb)}

/* func_801F0240 */
MATCH static void BMagic_ShadowBreathOrbStart(void) {
    PartyMember* member;
    u8           timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->facing = g_BattleActiveActor->facing;
        member                    = SELF(PartyMember);
        member->pos.x.fixed       = g_BattleActiveActor->pos.x.fixed;
        /* FAKE: retail re-reads the party cell for the next copy. */
        FAKE_BARRIER();
        member->pos.y.fixed = g_BattleActiveActor->pos.y.fixed;
        /* FAKE: retail re-reads the party cell for the next copy. */
        FAKE_BARRIER();
        member->pos.z.fixed = g_BattleActiveActor->pos.z.fixed;
        member->vars[0]     = 0x8000;
        member->vars[1]     = 0;
        Effect_RotatePosition(member);
        SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->vars[1];
        SELF(PartyMember)->pos.z.fixed += 0x800000;
        SELF(PartyMember)->vars[0]   = ratan2(g_BattleEffectBattler->pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                              g_BattleEffectBattler->pos.y.fixed - SELF(PartyMember)->pos.y.fixed);
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F037C */
MATCH static void BMagic_ShadowBreathOrbSeek(void) {
    s32 diff;
    u8  brightness;
    u8  scratch[BMAGIC_MAGIC126_SCRATCH_COUNT]; /* FAKE: unreferenced local pads the frame to 0x28. */

    brightness = SELF(PartyMember)->arg.count;
    if (brightness < 16) {
        SELF(PartyMember)->arg.count = brightness + 4;
    }

    Battle_MoveRangeToward((BattleRange*)g_BattleEffectBattler, 0x60);
    SELF(PartyMember)->vars[1] = SELF(PartyMember)->vars[0];
    SELF(PartyMember)->vars[0] = ratan2(g_BattleEffectBattler->pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                        g_BattleEffectBattler->pos.y.fixed - SELF(PartyMember)->pos.y.fixed);

    if (Battle_IsInRange((BattleRange*)g_BattleEffectBattler, 0xC000) != 0) {
        SELF(PartyMember)->header.step += 1;
        return;
    }

    diff                       = (SELF(PartyMember)->vars[1] & ANGLE_MASK) - (SELF(PartyMember)->vars[0] & ANGLE_MASK);
    SELF(PartyMember)->vars[1] = diff;
    if (diff < 0) {
        SELF(PartyMember)->vars[1] = ~diff + 1;
    }
    if ((u32)(SELF(PartyMember)->vars[1] - 0x601) < 0x3FF) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0494 */
MATCH static void BMagic_ShadowBreathOrbBurst(void) {
    u8 slot;
    u8 i;

    if (SELF(PartyMember)->param.timer == 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x01));
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SHADOW_BREATH);
        g_BattleEffects[slot].target.party = g_BattleEffectBattler;
        g_BattleEffects[slot].header.mode  = BMAGIC_SHADOW_BREATH_EFFECT_GLOW;
        g_BattleEffectBattler->param.timer += 1;
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SHADOW_BREATH);
        g_BattleEffects[slot].target.party = g_BattleEffectBattler;
        g_BattleEffects[slot].header.mode  = BMAGIC_SHADOW_BREATH_EFFECT_PILLAR;
        g_BattleEffects[slot].arg.count    = 46;
        g_BattleEffectBattler->param.timer += 1;
        for (i = 0; i < BMAGIC_SHADOW_BREATH_BURST_MOTES; i++) {
            slot                                        = BMagic_AllocEffect();
            g_BMagicShadowBreathMotes[slot].battler     = g_BattleEffectBattler;
            g_BMagicShadowBreathMotes[slot].header.mode = 0;
            g_BMagicShadowBreathMotes[slot].spawn_index = i;
            g_BMagicShadowBreathMotes[slot].half_width  = ((i & 1) << 4) + RANDOM_MASK(0xF) + 24;
            g_BattleEffectBattler->param.timer += 1;
        }
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
    }
    SELF(PartyMember)->header.step += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickOnTimerNegative.inc.c"

/* func_801F06AC */
MATCH static void BMagic_ShadowBreathDrawOrb(void) {
    POLY_G3* prim;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    g_ScratchPad.cells.halves[2] = 0;
    g_ScratchPad.cells.halves[0] = 24;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[7] = SELF(PartyMember)->screen_y.value;
    g_ScratchPad.cells.halves[3] =
        SELF(PartyMember)->arg.count * s_BMagicShadowBreathOrbTints[SELF(PartyMember)->param.timer].r;
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[5] =
        SELF(PartyMember)->arg.count * s_BMagicShadowBreathOrbTints[SELF(PartyMember)->param.timer].b;
    for (i = 0; i < 16; i++) {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY2(
            prim, g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7],
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
        g_ScratchPad.cells.halves[2] = (i + 1) << 8;
        prim->x2 =
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y2 =
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G3));
    }
}

/* func_801F091C */
MATCH static void BMagic_ShadowBreathMoteDispatch(void) {
    SYS_DISPATCH_TASK(s_BMagicShadowBreathMoteModeHandlers, mode, g_BMagicShadowBreathMote);
}

/* func_801F0960 */
MATCH static void BMagic_ShadowBreathMoteUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicShadowBreathMoteStepHandlers, g_BMagicShadowBreathMote->header.step);
    if (g_BMagicShadowBreathMote->header.flags != 0 && g_BMagicShadowBreathMote->header.step != 0) {
        BMagic_ShadowBreathMoteProject();
        BMagic_DrawMote();
    }
}

/* func_801F09E0 */
MATCH static void BMagic_ShadowBreathMoteStart(void) {
    s16* angle_cell;
    u8   timer;
    s32  angle_step;

    timer                          = g_BMagicShadowBreathMote->slot - 1;
    g_BMagicShadowBreathMote->slot = timer;
    if (timer != 0) {
        return;
    }
    angle_cell                        = &g_ScratchPad.cells.halves[2];
    angle_step                        = g_BMagicShadowBreathMote->pick.vars & 0xF;
    *angle_cell                       = angle_step << 8;
    g_ScratchPadHalves                = ((g_BMagicShadowBreathMote->pick.vars >> 4) + 1) << 3;
    g_BMagicShadowBreathMote->vars[1] = g_BattleEffectBattler->pos.x.fixed + rsin(*angle_cell) * g_ScratchPadHalves;
    g_BMagicShadowBreathMote->vars[2] = g_BattleEffectBattler->pos.y.fixed + rcos(*angle_cell) * g_ScratchPadHalves;
    g_BMagicShadowBreathMote->vars[3] = g_BattleEffectBattler->pos.z.fixed + 0x800000;
    MAGIC126_MOTE->vz = g_BMagicShadowBreathMote->slot = 0;
    g_BMagicShadowBreathMote->pad_06                   = 0;
    g_BMagicShadowBreathMote->fade.vars                = (u16)g_ScratchPadHalves;
    g_BMagicShadowBreathMote->header.step += 1;
}

/* func_801F0B34 */
MATCH static void BMagic_ShadowBreathMoteRise(void) {
    s16* angle_cell;
    s32  angle;
    u8   frames;

    if (g_FrameCount & 1) {
        g_BMagicShadowBreathMote->slot += 1;
        g_BMagicShadowBreathMote->fade.vars += 1;
    }
    angle       = g_BMagicShadowBreathMote->pick.vars & 0xF;
    angle_cell  = &g_ScratchPad.cells.halves[2];
    *angle_cell = angle << 8;
    g_BMagicShadowBreathMote->vars[1] =
        g_BattleEffectBattler->pos.x.fixed + rsin((s16)(angle << 8)) * g_BMagicShadowBreathMote->fade.vars;
    g_BMagicShadowBreathMote->vars[2] =
        g_BattleEffectBattler->pos.y.fixed + rcos(*angle_cell) * g_BMagicShadowBreathMote->fade.vars;
    g_BMagicShadowBreathMote->vars[3] += PARTY_MEMBER_WORD_08(g_BMagicShadowBreathMote);
    frames                           = g_BMagicShadowBreathMote->pad_06 + 1;
    g_BMagicShadowBreathMote->pad_06 = frames;
    if (frames == 16) {
        g_BMagicShadowBreathMote->header.step += 1;
    }
}

/* func_801F0C7C */
MATCH static void BMagic_ShadowBreathMoteAccelerate(void) {
    s16* angle_cell;
    s32  angle;

    if (g_FrameCount & 0x1) {
        g_BMagicShadowBreathMote->fade.vars += 1;
    }
    PARTY_MEMBER_WORD_08(g_BMagicShadowBreathMote) += 0x80000;
    angle       = g_BMagicShadowBreathMote->pick.vars & 0xF;
    angle_cell  = &g_ScratchPad.cells.halves[2];
    *angle_cell = angle << 8;
    g_BMagicShadowBreathMote->vars[1] =
        g_BattleEffectBattler->pos.x.fixed + rsin((s16)(angle << 8)) * g_BMagicShadowBreathMote->fade.vars;
    g_BMagicShadowBreathMote->vars[2] =
        g_BattleEffectBattler->pos.y.fixed + rcos(*angle_cell) * g_BMagicShadowBreathMote->fade.vars;
    g_BMagicShadowBreathMote->vars[3] += PARTY_MEMBER_WORD_08(g_BMagicShadowBreathMote);
    if ((s32)PARTY_MEMBER_WORD_08(g_BMagicShadowBreathMote) > 0x7FFFFF) {
        g_BMagicShadowBreathMote->header.step += 1;
    }
}

/* func_801F0DA4 */
MATCH static void BMagic_ShadowBreathMoteEnd(void) {
    s16* angle_cell;
    s32  angle;
    u8   frames;

    if (g_FrameCount & 0x1) {
        g_BMagicShadowBreathMote->fade.vars += 1;
    }
    angle       = g_BMagicShadowBreathMote->pick.vars & 0xF;
    angle_cell  = &g_ScratchPad.cells.halves[2];
    *angle_cell = angle << 8;
    g_BMagicShadowBreathMote->vars[1] =
        g_BattleEffectBattler->pos.x.fixed + rsin((s16)(angle << 8)) * g_BMagicShadowBreathMote->fade.vars;
    g_BMagicShadowBreathMote->vars[2] =
        g_BattleEffectBattler->pos.y.fixed + rcos(*angle_cell) * g_BMagicShadowBreathMote->fade.vars;
    g_BMagicShadowBreathMote->vars[3] += PARTY_MEMBER_WORD_08(g_BMagicShadowBreathMote);
    frames                           = g_BMagicShadowBreathMote->pad_06 - 1;
    g_BMagicShadowBreathMote->pad_06 = frames;
    if (frames == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        BMagic_ShadowBreathMoteFree();
    }
}

/* The mote's quad: the screen point at unk_0C/unk_0E, half-width unk_05, height unk_05*4, coloured by unk_06*6, blitted from the 0x340/0x100 page. */
/* func_801F0ED0 */
MATCH static void BMagic_DrawMote(void) {
    POLY_FT4* prim;

    g_ScratchPad.cells.halves[0] = MAGIC126_MOTE->half_width;
    g_ScratchPad.cells.halves[1] = MAGIC126_MOTE->half_width * 4;
    g_ScratchPad.cells.halves[2] = MAGIC126_MOTE->fade_frame * 6;
    g_ScratchPad.cells.halves[6] = MAGIC126_MOTE->screen_x;
    g_ScratchPad.cells.halves[7] = MAGIC126_MOTE->screen_y;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(MAGIC126_MOTE->world_x, MAGIC126_MOTE->world_y, 2, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, g_ScratchPad.cells.halves[6] - g_ScratchPad.cells.halves[0],
           g_ScratchPad.cells.halves[7] - g_ScratchPad.cells.halves[1],
           g_ScratchPad.cells.halves[6] + g_ScratchPad.cells.halves[0],
           g_ScratchPad.cells.halves[7] - g_ScratchPad.cells.halves[1],
           g_ScratchPad.cells.halves[6] - g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[7],
           g_ScratchPad.cells.halves[6] + g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[7]);
    setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256);
    setClut(prim, 0, 506);
    setUVWH(prim, 88, 8, 16, 64);
    setRGB0(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
    Area_CellAddPrim(MAGIC126_MOTE->world_x, MAGIC126_MOTE->world_y, 2, sizeof(POLY_FT4));
}

/* func_801F1110 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F116C */
MATCH static void BMagic_ShadowBreathMoteFree(void) {
    g_BMagicShadowBreathMote->header.flags = 0;
    g_BMagicShadowBreathMote->header.mode  = 0;
    g_BMagicShadowBreathMote->header.step  = 0;
    g_BMagicShadowBreathMote->sub.sub_step = 0;
}

/* func_801F11AC */
MATCH static void BMagic_ShadowBreathMoteProject(void) {
    PartyMember* work;
    s16          vec[QUAD_VERTEX_COUNT];
    TILE_1*      prim;

    work   = g_BMagicShadowBreathMote;
    vec[0] = (work->vars[1] >> 9) - AREA_CELL_ORIGIN;
    prim   = GFX_CURSOR(TILE_1);
    vec[1] = (work->vars[2] >> 9) - AREA_CELL_ORIGIN;
    vec[2] = -((s16)(*(u16*)((u8*)work + 0x1A)) / 2);
    SetTile1(prim);
    RotTransPers((SVECTOR*)vec, (s32*)&prim->x0, (s32*)vec, (s32*)&vec[2]);
    LOH(g_BMagicShadowBreathMote->vars[0])        = prim->x0;
    ((s16*)&g_BMagicShadowBreathMote->vars[0])[1] = prim->y0;
}

/* D_801F125C */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {
    BMagic_ShadowBreathGlowUpdate, BMagic_ShadowBreathPillarUpdate, BMagic_ShadowBreathOrbUpdate};

/* D_801F1268 */
static PORT(const) Callback s_BMagicShadowBreathGlowStepHandlers[BMAGIC_SHADOW_BREATH_GLOW_STEP_COUNT] = {
    Effect_CopyBattlerCoords, BMagic_ShadowBreathGlowGrow, Effect_StepWhileTickUnderTwo, Effect_TickOnTimerZero};

/* D_801F1278 */
static PORT(const) Callback s_BMagicShadowBreathPillarStepHandlers[BMAGIC_SHADOW_BREATH_PILLAR_STEP_COUNT] = {
    BMagic_ShadowBreathPillarStart, Effect_CountUpTimersAndStep, BMagic_ShadowBreathPillarRise,
    BMagic_ShadowBreathPillarEnd};

/* D_801F1288 */
static PORT(const) Callback s_BMagicShadowBreathOrbStepHandlers[BMAGIC_SHADOW_BREATH_ORB_STEP_COUNT] = {
    BMagic_ShadowBreathOrbStart, BMagic_ShadowBreathOrbSeek, BMagic_ShadowBreathOrbBurst, Effect_TickOnTimerNegative};

/* D_801F1298 */
static BMagicTint s_BMagicShadowBreathOrbTints[BMAGIC_SHADOW_BREATH_ORB_TINT_COUNT] = {
    {0x0C, 0x0E},
    {0x0A, 0x0C},
    {0x08, 0x0A},
    {0x06, 0x08},
    {0x04, 0x06},
    {0x03, 0x04},
    {0x01, 0x02},
    {0x01, 0x01}
};

/* D_801F12A8 */
static PORT(const) Callback s_BMagicShadowBreathMoteModeHandlers[BMAGIC_SHADOW_BREATH_MOTE_MODE_COUNT] = {
    BMagic_ShadowBreathMoteUpdate};

/* D_801F12AC */
static PORT(const) Callback s_BMagicShadowBreathMoteStepHandlers[BMAGIC_SHADOW_BREATH_MOTE_STEP_COUNT] = {
    BMagic_ShadowBreathMoteStart, BMagic_ShadowBreathMoteRise, BMagic_ShadowBreathMoteAccelerate,
    BMagic_ShadowBreathMoteEnd};

/* D_801F12BC */
ShadowBreathMote                      g_BMagicShadowBreathMotes[BMAGIC_SHADOW_BREATH_MOTE_COUNT] ALIGNED(4) = {{0}};
/* D_801F22BC */
PartyMember* g_BMagicShadowBreathMote ALIGNED(4)                                                            = NULL;
