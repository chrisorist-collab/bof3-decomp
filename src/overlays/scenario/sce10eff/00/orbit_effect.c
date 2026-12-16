#include "sce10eff_00.h"

static void Scene_BandPart2Orbit(void);
static void Scene_BandPart2OrbitFade(void);

/* The state table Scene_UpdateEffectState dispatches through; the step tables follow, then the work pointer Scene_EffectBegin publishes. */
/* D_801D2708 */
PORT(const)
Callback g_SceneBandEffectStates[SCE10EFF_BAND_EFFECT_STATES_COUNT] = {
    Scene_BandPart0Update,
    Scene_BandPart1Update,
    Scene_BandPart2Update,
};
/* D_801D2714 */
PORT(const)
Callback g_SceneBandPart0Steps[SCE10EFF_BAND_PART0_STEPS_COUNT] = {
    Scene_BandPart0Place,
    Scene_BandPart0Grow,
    Scene_BandPart0Wait,
    Scene_BandPart0Fade,
};
/* D_801D2724 */
PORT(const)
Callback g_SceneBandPart1Steps[SCE10EFF_BAND_PART1_STEPS_COUNT] = {
    Scene_BandPart1Place,
    Scene_BandPart1Grow,
    Scene_BandPart1Orbit,
    Scene_BandPart1OrbitFade,
};
/* D_801D2734 */
PORT(const)
Callback g_SceneBandPart2Steps[SCE10EFF_BAND_PART2_STEPS_COUNT] = {
    Scene_BandPart2Place,
    Scene_BandPart2Grow,
    Scene_BandPart2Orbit,
    Scene_BandPart2OrbitFade,
};

/* D_801D2744 */
SceneBandEffect* g_SceneBandParent = 0;

/* func_801D1F50 */
MATCH static void Scene_BandPart2Orbit(void) {
    SceneBandEffect* work;
    s32              counter;
    s32              angle;
    s32*             angle_cell;
    s32              velocity;

    SCENE_PROJECT_ORBIT_STEP(0x10);
}

/* func_801D2064 */
MATCH static void Scene_BandPart2OrbitFade(void) {
    SceneBandEffect* work;
    SceneBandEffect* scratch;
    s32              counter;
    s32              angle;
    s32*             angle_cell;
    s32              velocity;

    SELF(SceneBandEffect)->ticker++;

    work                        = SELF(SceneBandEffect);
    counter                     = work->orbit_counter + 1;
    work->orbit_counter         = counter;
    angle                       = SCE10EFF_ORBIT_ANGLE(counter);
    angle_cell                  = &g_ScratchPad.cells.words[1];
    *angle_cell                 = angle;
    g_ScratchPad.cells.words[0] = 0x18;

    velocity     = rcos(angle) * g_ScratchPad.cells.words[0];
    work         = SELF(SceneBandEffect);
    work->proj.x = g_SceneBandParent->proj.x + velocity;

    velocity        = rsin(*angle_cell) * g_ScratchPad.cells.words[0];
    scratch         = SELF(SceneBandEffect);
    scratch->proj.y = g_SceneBandParent->proj.y + velocity;
    scratch->band -= 2;

    if (SELF(SceneBandEffect)->band == 0) {
        g_SceneBandParent->ticker++;
        Actor_Clear();
    }
}

/* func_801D218C */
MATCH void Scene_DrawBandLines(void) {
    LINE_G2* prim;
    s32*     d;
    s32*     cell;
    s16*     vec;
    s32      p;
    s32      flag;
    s32      page;
    s32      i;

    d                           = &g_ScratchPad.cells.words[0];
    vec                         = (s16*)g_ScratchPadVectors;
    d[0]                        = 0x40;
    g_ScratchPadWord1           = ((SELF(SceneBandEffect)->ticker + 2) & 0xF) << 8;
    g_ScratchPad.cells.words[3] = SELF(SceneBandEffect)->band;
    i                           = 1;
    g_ScratchPad.cells.words[2] = RANDOM_MASK(0x3F);
    vec[0]                      = 0;
    g_ScratchPadVectors[0].vy   = FIXED_MUL(rsin(g_ScratchPadWord1), d[0]);
    g_ScratchPadVectors[0].vz   = 0;
    if (i < g_ScratchPad.cells.words[3]) {
        cell = d + 1;
        do {
            GFX_AddDitheredDrawMode(GFX_LAYER_EFFECT_FRONT, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256));
            prim = (LINE_G2*)g_GfxPrimCursor;
            SetLineG2(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            RotTransPers((SVECTOR*)g_ScratchPadVectors, (s32*)&prim->x0, &p, &flag);
            if RANDOM_MASK (1) {
                g_ScratchPad.cells.words[0] = RANDOM_MASK(0x3F) + 0x80;
            } else {
                g_ScratchPad.cells.words[0] = 0x80 - RANDOM_MASK(0x3F);
            }
            page    = ((SELF(SceneBandEffect)->ticker + i + 2) & 0xF) << 8;
            vec[0]  = 0;
            cell[0] = page;
            vec[1]  = FIXED_MUL(rsin(page), cell[-1]);
            vec[2]  = -(i << 6);
            RotTransPers((SVECTOR*)vec, (s32*)&prim->x1, &p, &flag);
            setRGB0(prim, cell[1], cell[1], 32);
            cell[1] = (rand() + 0x40) & 0x3F;
            setRGB1(prim, cell[1], cell[1], 0x20);
            GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(LINE_G2));
            i++;
        } while (i < cell[2]);
    }
}

/* func_801D240C */
MATCH void Scene_DrawBandGlow(void) {
    POLY_G3* prim;
    s32*     angle_ptr;
    s32      angle;
    s32      i;

    g_ScratchPad.cells.words[0] = RANDOM_MASK(7) + SELF(SceneBandEffect)->band * 3;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    i         = 0;
    angle_ptr = &g_ScratchPad.cells.words[0];
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(DR_MODE));

    do {
        prim = GFX_BeginPolyG3(1);

        setXY0(prim, SELF(SceneBandEffect)->origin.x, SELF(SceneBandEffect)->origin.y);
        angle    = i << 9;
        prim->x1 = SELF(SceneBandEffect)->origin.x + FIXED_MUL(rsin(angle), *angle_ptr);
        prim->y1 = SELF(SceneBandEffect)->origin.y + FIXED_MUL(rcos(angle), *angle_ptr);
        i++;
        angle    = i << 9;
        prim->x2 = SELF(SceneBandEffect)->origin.x + FIXED_MUL(rsin(angle), *angle_ptr);
        prim->y2 = SELF(SceneBandEffect)->origin.y + FIXED_MUL(rcos(angle), *angle_ptr);
        setRGB0(prim, SELF(SceneBandEffect)->band * 8, SELF(SceneBandEffect)->band * 8,
                SELF(SceneBandEffect)->band * 6);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G3));
    } while (i < 8);
}

/* func_801D2658 */
MATCH void Scene_BandProjectOrigin(void) {
    s16     vec[QUAD_VERTEX_COUNT];
    TILE_1* prim;

    vec[0] = (SELF(SceneBandEffect)->proj.x >> 9) - AREA_CELL_ORIGIN;
    prim   = GFX_CURSOR(TILE_1);
    vec[1] = (SELF(SceneBandEffect)->proj.y >> 9) - AREA_CELL_ORIGIN;
    vec[2] = -(SELF(SceneBandEffect)->proj_z / 2);
    SetTile1(prim);
    RotTransPers((SVECTOR*)vec, (s32*)&prim->x0, (s32*)vec, (s32*)&vec[2]);
    SELF(SceneBandEffect)->origin.x = prim->x0;
    SELF(SceneBandEffect)->origin.y = prim->y0;
}
