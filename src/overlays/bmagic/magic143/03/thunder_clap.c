/* magic143: one source file; the bytes show no boundary inside this image. */
#include "magic143_03.h"

static void BMagic_ThunderClapStart(void);

/* func_801EEC04 */
MATCH static void BMagic_ThunderClapTask(void) {
    Callback handlers[2] = {BMagic_ThunderClapStart, Effect_StartOnZeroTick};

    SYS_DISPATCH_TASK(handlers, mode, g_Self);
}

/* func_801EEC5C */
MATCH static void BMagic_ThunderClapStart(void) {
    PartyMember* src;
    u32          slot;
    PartyMember* task;

    src                                = g_Battle.selected_actor;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 53) & BYTE_MASK;
    task                               = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].target.party = task;
    g_BattleEffects[slot].pos.x.fixed  = src->pos.x.fixed;
    g_BattleEffects[slot].pos.y.fixed  = src->pos.y.fixed;
    g_BattleEffects[slot].pos.z.fixed  = src->pos.z.fixed;
    SELF(PartyMember)->param.timer     = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EED70 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_ThunderClapBoltDrawBand(s16 band_height, s16 radius, s16 jitter_mask);
static void BMagic_ThunderClapBoltDrawFlash(void);

/* func_801EEDB4 */
MATCH static void BMagic_ThunderClapBoltUpdate(void) {
    SYS_DISPATCH_BYTE((g_BMagicEffectModeHandlers + 1), SELF(PartyMember)->header.step);
    Battle_ProjectRange();
    if (SELF(PartyMember)->header.step != 0 && SELF(PartyMember)->header.flags != 0) {
        Effect_SetActorMatrixRolled();
        BMagic_ThunderClapBoltDrawBand(48, 16, 0x3);
        SELF(PartyMember)->param.timer += 4;
        BMagic_ThunderClapBoltDrawBand(32, 80, 0xF);
        SELF(PartyMember)->param.timer += 2;
        Effect_DrawBolt();
        SELF(PartyMember)->param.timer += 4;
        BMagic_ThunderClapBoltDrawBand(24, BOLT_RADIUS, BOLT_FLICKER_MASK);
        SELF(PartyMember)->param.timer -= 10;
        SELF(PartyMember)->screen_x.value += 16;
        BMagic_ThunderClapBoltDrawFlash();
        SELF(PartyMember)->screen_x.value -= 32;
        BMagic_ThunderClapBoltDrawFlash();
        PopMatrix();
    }
}

/* func_801EEF10 */
MATCH static void BMagic_ThunderClapBoltStart(void) {
    SELF(PartyMember)->param.timer = RANDOM_MASK(15);
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.step++;
}

/* func_801EEF78 */
MATCH static void BMagic_ThunderClapBoltRise(void) {
    u8 timer;

    SELF(PartyMember)->timer += 4;
    SELF(PartyMember)->param.timer += 1;
    timer = SELF(PartyMember)->timer;
    if (timer == 16) {
        GFX_PaletteFreeFadeTarget(g_Battle.selected_actor);
        GFX_PaletteAllocFade(g_Battle.selected_actor, -8, -8, -8, 1);
        Battle_ApplyDamageFlags(g_Battle.target_selector, 16);
        SELF(PartyMember)->arg.count = 32;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF054 */
MATCH static void BMagic_ThunderClapBoltFade(void) {
    u8  timer;
    u8* selector;

    SELF(PartyMember)->param.timer++;
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        selector = &g_Battle.target_selector;
        Battle_MarkDamaged(*selector);
        GFX_PaletteFreeFadeTarget(g_BattleSelectedActor);
        Battle_FadePoisonedBattler(*selector);
        SELF(PartyMember)->header.step++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownByTwoAndEnd.inc.c"

#include "overlays/bmagic/shared/Effect_SetActorMatrixRolled.inc.c"

/* Draws twenty-three steps of four quads: the ring sways with the effect counter and its radius jitters by jitter_mask. */
/* func_801EF23C */
MATCH static void BMagic_ThunderClapBoltDrawBand(s16 band_height, s16 radius, s16 jitter_mask) {
    POLY_G4* prim;
    s32      p;
    s32      flag;
    s32      tpage;
    s32      i;

    g_ScratchPad.cells.words[0] = radius / 2;
    g_ScratchPad.cells.words[1] = (SELF(PartyMember)->param.timer & 0xF) * 256;
    g_ScratchPad.cells.words[2] = SELF(PartyMember)->timer * 8;
    g_ScratchPad.cells.words[3] = SELF(PartyMember)->timer * 13;
    g_ScratchPadVectors[0].vy   = FIXED_MUL(rsin(g_ScratchPad.cells.words[1]), g_ScratchPad.cells.words[0]);
    g_ScratchPadVectors[0].vz   = 0;
    tpage                       = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    for (i = 1; i < 24; i++) {
        g_ScratchPad.cells.words[1] = ((SELF(PartyMember)->param.timer + i) & 0xF) << 8;
        if RANDOM_MASK (1) {
            g_ScratchPad.cells.words[0] = radius + (rand() & jitter_mask);
        } else {
            g_ScratchPad.cells.words[0] = radius - (rand() & jitter_mask);
        }
        g_ScratchPadVectors[2].vx = 0;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[0].vz;
        g_ScratchPadVectors[3].vx = 0;
        g_ScratchPadVectors[3].vy = g_ScratchPadVectors[0].vy - band_height;
        g_ScratchPadVectors[3].vz = g_ScratchPadVectors[0].vz;
        setVector(&g_ScratchPadVectors[0], 0, FIXED_MUL(rsin(g_ScratchPad.cells.words[1]), g_ScratchPad.cells.words[0]),
                  -(i * 48));
        g_ScratchPadVectors[1].vx = 0;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[0].vy - band_height;
        g_ScratchPadVectors[1].vz = -(i * 48);
        prim                      = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2]);
        setRGB1(prim, 1, 1, g_ScratchPad.cells.words[3]);
        if (i == 1) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        } else {
            setRGB2(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2]);
            setRGB3(prim, 1, 1, g_ScratchPad.cells.words[3]);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
        prim = GFX_CURSOR(POLY_G4);
        g_ScratchPadVectors[0].vy -= band_height;
        g_ScratchPadVectors[1].vy -= band_height;
        g_ScratchPadVectors[2].vy -= band_height;
        g_ScratchPadVectors[3].vy -= band_height;
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, 1, 1, g_ScratchPad.cells.words[3]);
        setRGB1(prim, 1, 1, 1);
        if (i == 1) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        } else {
            setRGB2(prim, 1, 1, g_ScratchPad.cells.words[3]);
            setRGB3(prim, 1, 1, 1);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
        prim = GFX_CURSOR(POLY_G4);
        g_ScratchPadVectors[0].vy += band_height * 2;
        g_ScratchPadVectors[1].vy += band_height * 2;
        g_ScratchPadVectors[2].vy += band_height * 2;
        g_ScratchPadVectors[3].vy += band_height * 2;
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, 1, 1, g_ScratchPad.cells.words[3]);
        setRGB1(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2]);
        if (i == 1) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        } else {
            setRGB2(prim, 1, 1, g_ScratchPad.cells.words[3]);
            setRGB3(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2]);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
        prim = GFX_CURSOR(POLY_G4);
        g_ScratchPadVectors[0].vy += band_height;
        g_ScratchPadVectors[1].vy += band_height;
        g_ScratchPadVectors[2].vy += band_height;
        g_ScratchPadVectors[3].vy += band_height;
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, g_ScratchPad.cells.words[3]);
        if (i == 1) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        } else {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, g_ScratchPad.cells.words[3]);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
        g_ScratchPadVectors[0].vy -= band_height * 2;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_DrawBolt.inc.c"

/* func_801EFC74 */
MATCH static void BMagic_ThunderClapBoltDrawFlash(void) {
    POLY_G3* prim;
    s32*     radius;
    s32      i;

    g_ScratchPad.cells.words[0] = RANDOM_MASK(7) + SELF(PartyMember)->timer * 4;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    i      = 0;
    radius = &g_ScratchPad.cells.words[0];
    for (; i < 8; i++) {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY3(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value,
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), *radius),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), *radius),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 9), *radius),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 9), *radius));
        setRGB0(prim, SELF(PartyMember)->timer * 8, SELF(PartyMember)->timer * 8, SELF(PartyMember)->timer * 6);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
    }
}

/* D_801EFEE8 */
Callback g_BMagicEffectModeHandlers[5] = {BMagic_ThunderClapBoltUpdate, BMagic_ThunderClapBoltStart,
                                          BMagic_ThunderClapBoltRise, BMagic_ThunderClapBoltFade,
                                          Effect_CountDownByTwoAndEnd};
