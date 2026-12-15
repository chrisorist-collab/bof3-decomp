#include "sce10eff_00.h"

/* Step the scenario band by two and reset the timer at its limit. */
static inline void Scene_AdvanceBand(u32 band_limit) {
    /* A store through the pointer may alias the cell, so each step reloads it. */
    SceneBandEffect* work;

    SELF(SceneBandEffect)->ticker++;
    work = SELF(SceneBandEffect);
    if (work->band < band_limit) {
        work->band += 2;
    } else {
        work->timer = 60;
        work        = SELF(SceneBandEffect);
        work->step_index++;
    }
}

static void Scene_EffectBegin(void);
static void Scene_EffectEnd(void);
static void Scene_UpdateEffectState(void);
static void Scene_DrawBands(s16 band_height, s16 radius, s16 jitter_mask);

typedef StepHandlers3 SceneBandEffectStepHandlers;

/* The overlay's three entry points. @source: read:Scene_UpdateEffect@0x801D0C10 */
/* D_801D0C04 */
static SceneBandEffectStepHandlers s_SceneBandEffectStepHandlers = {
    {Scene_EffectBegin, Scene_EffectEnd, Scene_UpdateEffectState},
};

/* func_801D0C10 */
MATCH static void Scene_UpdateEffect(void) { /* func_801D0C10 */
    SceneBandEffectStepHandlers handlers;

    handlers = s_SceneBandEffectStepHandlers;
    handlers.steps[SELF(SceneBandEffect)->mode]();
}

/* func_801D0C70 */
MATCH static void Scene_EffectBegin(void) { /* func_801D0C70 */
    u8 i;
    u8 slot;

    g_SceneBandParent = SELF(SceneBandEffect);

    slot                               = Actor_FindFreeSpawned();
    g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
    g_SpawnedActors[slot].type         = 0x69;
    g_SpawnedActors[slot].header.mode  = 2;
    g_SpawnedActors[slot].header.step  = 0;
    g_SpawnedActors[slot].sub_step     = 0;

    i = 0;
    do {
        slot                             = Actor_FindFreeSpawned();
        g_SpawnedActors[slot].slot_index = i;
        i++;
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0x69;
        g_SpawnedActors[slot].header.mode  = 2;
        g_SpawnedActors[slot].header.step  = 1;
        g_SpawnedActors[slot].sub_step     = 0;
    } while (i < 4);

    i = 0;
    do {
        slot                             = Actor_FindFreeSpawned();
        g_SpawnedActors[slot].slot_index = i;
        i++;
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0x69;
        g_SpawnedActors[slot].header.mode  = 2;
        g_SpawnedActors[slot].header.step  = 2;
        g_SpawnedActors[slot].sub_step     = 0;
    } while (i < 4);

    SELF(SceneBandEffect)->ticker = 0;
    SELF(SceneBandEffect)->mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
}

/* func_801D0E64 */
MATCH static void Scene_EffectEnd(void) { /* func_801D0E64 */
    if (SELF(SceneBandEffect)->ticker == 9) {
        Actor_Clear();
    }
}

/* func_801D0E9C */
MATCH static void Scene_UpdateEffectState(void) { /* func_801D0E9C */
    g_SceneBandEffectStates[SELF(SceneBandEffect)->state]();
}

/* func_801D0EE0 */
MATCH static void Scene_EffectSetMatrix(void) { /* func_801D0EE0 */
    SceneBandEffect* work;
    SVECTOR          vertex;
    SVECTOR          rotation;
    MATRIX           matrix;
    s32              flag;

    PushMatrix();

    work = SELF(SceneBandEffect);

    setVector(&rotation, 0, 0, ANGLE_90);
    if ((work->flags & 0x1u) != 0u) {
        rotation.vz = 0;
    }

    setVector(&vertex, (work->proj.x >> 9) - AREA_CELL_ORIGIN, (work->proj.y >> 9) - AREA_CELL_ORIGIN,
              (-work->proj_z / 2));

    RotTransMatrix(&vertex, matrix, &flag);
    Camera_SetModelMatrix(&rotation, &matrix);
}

/* func_801D0FAC */
MATCH void Scene_BandPart0Update(void) {
    g_SceneBandPart0Steps[SELF(SceneBandEffect)->step_index]();
    Scene_BandProjectOrigin();
    if (SELF(SceneBandEffect)->step_index != 0) {
        Scene_EffectSetMatrix();
        Scene_DrawBands(0x60, 32, 7);
        PopMatrix();
    }
}

/* func_801D1034 */
MATCH void Scene_BandPart0Place(void) {
    SceneBandEffect* source;
    SceneBandEffect* work;
    SceneBandEffect* scratch;
    s32              coord_y;
    s16              distance;

    SELF(SceneBandEffect)->ticker = RANDOM_MASK(0xF);
    SELF(SceneBandEffect)->timer  = 0;
    SELF(SceneBandEffect)->band   = 0;

    source       = g_SceneBandParent;
    work         = SELF(SceneBandEffect);
    work->proj.x = source->proj.x;
    coord_y      = source->proj.y;
    work->proj.y = coord_y;
    distance     = Area_HeightSample(work->proj.x, coord_y);

    scratch = SELF(SceneBandEffect);
    scratch->step_index++;
    scratch->proj_z = distance;
}

/* func_801D10C8 */
MATCH void Scene_BandPart0Grow(void) {
    Scene_AdvanceBand(18);
}

/* func_801D1138 */
MATCH void Scene_BandPart0Wait(void) {
    SceneBandEffect* work;

    /* A store through the pointer may alias the cell, so each step reloads it. */
    work = SELF(SceneBandEffect);
    work->ticker++;
    work = SELF(SceneBandEffect);
    work->timer--;
    if (work->timer == 0) {
        work = SELF(SceneBandEffect);
        work->step_index++;
    }
}

/* func_801D11A0 */
MATCH void Scene_BandPart0Fade(void) {
    SceneBandEffect* work;
    u8               count;

    /* A store through the pointer may alias the cell, so each step reloads it. */
    work = SELF(SceneBandEffect);
    work->ticker++;
    work       = SELF(SceneBandEffect);
    count      = work->band - 1;
    work->band = count;
    if (count == 0) {
        g_SceneBandParent->ticker++;
        Actor_Clear();
    }
}

/* func_801D1218 */
MATCH void Scene_BandPart1Update(void) {
    SceneBandEffect* work;

    work = SELF(SceneBandEffect);
    g_SceneBandPart1Steps[work->step_index]();
    Scene_BandProjectOrigin();
    if (SELF(SceneBandEffect)->step_index != 0) {
        Scene_EffectSetMatrix();
        Scene_DrawBands(0x20, 80, 0x1F);
        Scene_DrawBandGlow();
        PopMatrix();
    }
}

/* func_801D12A8 */
MATCH void Scene_BandPart1Place(void) {
    SceneBandEffect* work;
    SceneBandEffect* scratch;
    SceneBandEffect* source;
    s32              counter;
    s32              angle;
    s32*             angle_cell;
    s32              velocity;

    SELF(SceneBandEffect)->ticker = RANDOM_MASK(0xF);
    SELF(SceneBandEffect)->timer  = 0;
    SELF(SceneBandEffect)->band   = 0;

    work                        = SELF(SceneBandEffect);
    counter                     = work->orbit_seed << 5;
    work->orbit_counter         = counter;
    angle                       = SCE10EFF_ORBIT_ANGLE(counter);
    angle_cell                  = &g_ScratchPad.cells.words[1];
    *angle_cell                 = angle;
    g_ScratchPad.cells.words[0] = 0x20;

    velocity     = rcos(angle) * g_ScratchPad.cells.words[0];
    work         = SELF(SceneBandEffect);
    work->proj.x = g_SceneBandParent->proj.x + velocity;

    velocity        = rsin(*angle_cell) * g_ScratchPad.cells.words[0];
    source          = g_SceneBandParent;
    scratch         = SELF(SceneBandEffect);
    scratch->proj.y = source->proj.y + velocity;
    scratch->proj_z = source->proj_z;
    scratch->step_index++;
}

/* func_801D13C0 */
MATCH void Scene_BandPart1Grow(void) {
    Scene_AdvanceBand(16);
}

/* func_801D1430 */
MATCH void Scene_BandPart1Orbit(void) {
    SceneBandEffect* work;
    s32              counter;
    s32              angle;
    s32*             angle_cell;
    s32              velocity;

    SCENE_PROJECT_ORBIT_STEP(0x20);
}

/* func_801D1544 */
MATCH void Scene_BandPart1OrbitFade(void) {
    SceneBandEffect* work;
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
    g_ScratchPad.cells.words[0] = 0x20;

    velocity     = rcos(angle) * g_ScratchPad.cells.words[0];
    work         = SELF(SceneBandEffect);
    work->proj.x = g_SceneBandParent->proj.x + velocity;

    velocity                      = rsin(*angle_cell) * g_ScratchPad.cells.words[0];
    SELF(SceneBandEffect)->proj.y = g_SceneBandParent->proj.y + velocity;

    if (TIMER_EXPIRED(SELF(SceneBandEffect)->band)) {
        g_SceneBandParent->ticker++;
        Actor_Clear();
    }
}

/* func_801D165C */
MATCH static void Scene_DrawBands(s16 band_height, s16 radius, s16 jitter_mask) {
    s32      depth;
    s32      flag;
    POLY_G4* prim;
    s32*     radius_cell;
    s32*     cell;
    s32      tpage;
    s32      shade;
    s32      i;

    radius_cell                 = &g_ScratchPad.cells.words[0];
    *radius_cell                = 0x10;
    g_ScratchPad.cells.words[1] = (SELF(SceneBandEffect)->ticker & 0xF) << 8;
    g_ScratchPad.cells.words[2] = SELF(SceneBandEffect)->band * 7;
    shade                       = SELF(SceneBandEffect)->band * 13;
    g_ScratchPadVectors[0].vy   = FIXED_MUL(rsin(g_ScratchPad.cells.words[1]), *radius_cell);
    g_ScratchPadVectors[0].vz   = 0;
    tpage                       = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, tpage);
    for (i = 1; i < 18; i++) {
        cell     = &g_ScratchPad.cells.words[1];
        cell[0]  = ((SELF(SceneBandEffect)->ticker + i) & 0xF) << 8;
        cell[-1] = radius + (RANDOM_MASK(1) ? RANDOM_MASK(jitter_mask) : -RANDOM_MASK(jitter_mask));
        /* FAKE: keeps the jittered radius store at the join, ahead of the angle reload (6 rows without). */
        FAKE_BARRIER();
        g_ScratchPadVectors[2].vx = 0;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[0].vz;
        g_ScratchPadVectors[3].vx = 0;
        g_ScratchPadVectors[3].vy = g_ScratchPadVectors[0].vy - band_height;
        g_ScratchPadVectors[3].vz = g_ScratchPadVectors[0].vz;
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = FIXED_MUL(rsin(cell[0]), cell[-1]);
        prim                      = GFX_CURSOR(POLY_G4);
        g_ScratchPadVectors[1].vx = 0;
        g_ScratchPadVectors[0].vz = -(i * 64);
        g_ScratchPadVectors[1].vz = -(i * 64);
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[0].vy - band_height;
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, cell[1], cell[1], cell[1]);
        setRGB1(prim, shade, cell[1], 1);
        if (i == 1) {
            setRGB2(prim, i, i, i);
            setRGB3(prim, i, i, i);
        } else {
            setRGB2(prim, cell[1], cell[1], cell[1]);
            setRGB3(prim, shade, cell[1], 1);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        if (prim->y2 > 0) {
            GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G4));
            prim = GFX_CURSOR(POLY_G4);
            g_ScratchPadVectors[0].vy -= band_height;
            g_ScratchPadVectors[1].vy -= band_height;
            g_ScratchPadVectors[2].vy -= band_height;
            g_ScratchPadVectors[3].vy -= band_height;
            SetPolyG4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            setRGB0(prim, shade, g_ScratchPad.cells.words[2], 1);
            setRGB1(prim, 1, 1, 1);
            if (i == 1) {
                setRGB2(prim, 1, 1, 1);
                setRGB3(prim, 1, 1, 1);
            } else {
                setRGB2(prim, shade, g_ScratchPad.cells.words[2], 1);
                setRGB3(prim, 1, 1, 1);
            }
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);
            GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G4));
            prim = GFX_CURSOR(POLY_G4);
            g_ScratchPadVectors[0].vy += band_height * 2;
            g_ScratchPadVectors[1].vy += band_height * 2;
            g_ScratchPadVectors[2].vy += band_height * 2;
            g_ScratchPadVectors[3].vy += band_height * 2;
            SetPolyG4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            setRGB0(prim, shade, g_ScratchPad.cells.words[2], 1);
            setRGB1(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2]);
            if (i == 1) {
                setRGB2(prim, 1, 1, 1);
                setRGB3(prim, 1, 1, 1);
            } else {
                setRGB2(prim, shade, g_ScratchPad.cells.words[2], 1);
                setRGB3(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2]);
            }
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);
            GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G4));
            prim = GFX_CURSOR(POLY_G4);
            g_ScratchPadVectors[0].vy += band_height;
            g_ScratchPadVectors[1].vy += band_height;
            g_ScratchPadVectors[2].vy += band_height;
            g_ScratchPadVectors[3].vy += band_height;
            SetPolyG4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            setRGB0(prim, 1, 1, 1);
            setRGB1(prim, shade, g_ScratchPad.cells.words[2], 1);
            if (i == 1) {
                setRGB2(prim, 1, 1, 1);
                setRGB3(prim, 1, 1, 1);
            } else {
                setRGB2(prim, 1, 1, 1);
                setRGB3(prim, shade, g_ScratchPad.cells.words[2], 1);
            }
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);
            GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G4));
            g_ScratchPadVectors[0].vy -= band_height * 2;
        }
    }
}

/* func_801D1D58 */
MATCH void Scene_BandPart2Update(void) {
    g_SceneBandPart2Steps[SELF(SceneBandEffect)->step_index]();
    Scene_BandProjectOrigin();
    if (SELF(SceneBandEffect)->step_index != 0) {
        Scene_EffectSetMatrix();
        Scene_DrawBandLines();
        Scene_DrawBandGlow();
        PopMatrix();
    }
}

/* func_801D1DE0 */
MATCH void Scene_BandPart2Place(void) {
    SceneBandEffect* work;
    s32              counter;
    s32              angle;
    s32*             angle_cell;
    s32              velocity;

    SELF(SceneBandEffect)->ticker = RANDOM_MASK(0xF);
    SELF(SceneBandEffect)->timer  = 0;
    SELF(SceneBandEffect)->band   = 0;

    work                        = SELF(SceneBandEffect);
    counter                     = (work->orbit_seed << 5) + 0x10;
    angle                       = SCE10EFF_ORBIT_ANGLE(counter);
    work->orbit_counter         = counter;
    angle_cell                  = &g_ScratchPad.cells.words[1];
    *angle_cell                 = angle;
    g_ScratchPad.cells.words[0] = 0x18;

    velocity                      = rcos(angle) * g_ScratchPad.cells.words[0];
    SELF(SceneBandEffect)->proj.x = g_SceneBandParent->proj.x + velocity;

    velocity                      = rsin(*angle_cell) * g_ScratchPad.cells.words[0];
    SELF(SceneBandEffect)->proj.y = g_SceneBandParent->proj.y + velocity;

    SELF(SceneBandEffect)->proj_z = g_SceneBandParent->proj_z;
    SELF(SceneBandEffect)->step_index++;
}

/* func_801D1EFC */
MATCH void Scene_BandPart2Grow(void) {
    SceneBandEffect* work;

    work = SELF(SceneBandEffect);
    if (work->band < 16) {
        work->band += 2;
    } else {
        work->timer = 60;
        work        = SELF(SceneBandEffect);
        work->step_index++;
    }
}
