/* Draws the four rays of a sparkle from its point out to the radius, tinted at the centre and white at the far end. Every change must verify all member images. */
/* func_801EF810 (magic070), func_801EF810 (magic071), func_801EF810 (magic072), func_801EFBF8 (magic073), func_801EFBE4 (magic074), func_801EF80C (magic162), func_801EF80C (magic168) */
MATCH static void Effect_SparkleDrawRays(u16 angle, u16 radius) {
    LINE_G2* prim;
    s32      tpage;
    s32      i;

    g_ScratchPad.cells.ray.x = EFFECT_SPARKLE_TASK->unk_20;
    g_ScratchPad.cells.ray.y = EFFECT_SPARKLE_TASK->unk_22;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 1, tpage, NULL);
    Area_CellAddPrim(EFFECT_SPARKLE_TASK->pos.x.fixed, EFFECT_SPARKLE_TASK->pos.y.fixed, 2, sizeof(DR_MODE));

    g_ScratchPad.cells.ray.shade.r = EFFECT_SPARKLE_TASK->timer_05 * 6;
    g_ScratchPad.cells.ray.shade.g = EFFECT_SPARKLE_TASK->timer_05 * 6;
    g_ScratchPad.cells.ray.shade.b = EFFECT_SPARKLE_TASK->timer_05 * 6;

    for (i = angle; i < angle + 0x20; i += 8) {
        prim = (LINE_G2*)g_GfxPrimCursor;
        SetLineG2(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPad.cells.ray.angle = (i & 0x1F) << 7;
        setXY0(prim, g_ScratchPad.cells.ray.x, g_ScratchPad.cells.ray.y);
        prim->x1 = g_ScratchPad.cells.ray.x + FIXED_MUL(rcos(g_ScratchPad.cells.ray.angle), radius);
        prim->y1 = g_ScratchPad.cells.ray.y + FIXED_MUL(rsin(g_ScratchPad.cells.ray.angle), radius);
        setRGB0(prim, g_ScratchPad.cells.ray.shade.r, g_ScratchPad.cells.ray.shade.g, g_ScratchPad.cells.ray.shade.b);
        setRGB1(prim, 1, 1, 1);
        Area_CellAddPrim(EFFECT_SPARKLE_TASK->pos.x.fixed, EFFECT_SPARKLE_TASK->pos.y.fixed, 2,
                         GFX_PADDED_SIZE(LINE_G2, BMAGIC_RAY_CELL_SIZE));
    }
}

/* Every change must verify all member images. */
/* func_801EFA44 (magic070), func_801EFA44 (magic071), func_801EFA44 (magic072), func_801EFE2C (magic073), func_801EFE18 (magic074), func_801EFA40 (magic162), func_801EFA40 (magic168) */
MATCH static void Effect_SparkleDrawWedges(u16 angle, u16 radius) {
    LINE_G3* prim;
    s32      tpage;
    s32      i;

    g_ScratchPad.cells.ray.x = EFFECT_SPARKLE_TASK->unk_20;
    g_ScratchPad.cells.ray.y = EFFECT_SPARKLE_TASK->unk_22;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 1, tpage, NULL);
    Area_CellAddPrim(EFFECT_SPARKLE_TASK->pos.x.fixed, EFFECT_SPARKLE_TASK->pos.y.fixed, 2, sizeof(DR_MODE));

    g_ScratchPad.cells.ray.shade.r = EFFECT_SPARKLE_TASK->timer_05 * 6;
    g_ScratchPad.cells.ray.shade.g = EFFECT_SPARKLE_TASK->timer_05 * 6;
    g_ScratchPad.cells.ray.shade.b = EFFECT_SPARKLE_TASK->timer_05 * 6;

    for (i = angle; i < angle + 0x20; i += 8) {
        prim = (LINE_G3*)g_GfxPrimCursor;
        SetLineG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPad.cells.ray.angle = (i & 0x1F) << 7;
        setXY0(prim, g_ScratchPad.cells.ray.x, g_ScratchPad.cells.ray.y);
        prim->x1 = g_ScratchPad.cells.ray.x + FIXED_MUL(rcos(g_ScratchPad.cells.ray.angle), radius >> 1);
        prim->y1 = g_ScratchPad.cells.ray.y + FIXED_MUL(rsin(g_ScratchPad.cells.ray.angle), radius >> 1);
        prim->x2 = g_ScratchPad.cells.ray.x + FIXED_MUL(rcos(g_ScratchPad.cells.ray.angle), radius);
        prim->y2 = g_ScratchPad.cells.ray.y + FIXED_MUL(rsin(g_ScratchPad.cells.ray.angle), radius);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, g_ScratchPad.cells.ray.shade.r, g_ScratchPad.cells.ray.shade.g, g_ScratchPad.cells.ray.shade.b);
        setRGB2(prim, 1, 1, 1);
        Area_CellAddPrim(EFFECT_SPARKLE_TASK->pos.x.fixed, EFFECT_SPARKLE_TASK->pos.y.fixed, 2,
                         GFX_PADDED_SIZE(LINE_G3, BMAGIC_RAY_CELL_SIZE));
    }
}

/* Draws the disc of the current sparkle as eight POLY_G3 wedges around its screen point. */
/* Effect_SparkleDrawDisc (magic070, magic071, magic072, magic073, magic074, magic162, magic168) */
/* func_801EFCD8 (magic162, magic168), func_801EFCDC (magic070, magic071, magic072), func_801F00B0 (magic074), func_801F00C4 (magic073) */
MATCH static void Effect_SparkleDrawDisc(void) {
    POLY_G3* prim;
    s32      i;

    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(EFFECT_SPARKLE_TASK->pos.x.fixed, EFFECT_SPARKLE_TASK->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[2] = EFFECT_SPARKLE_TASK->unk_06 + RANDOM_MASK(3);
    g_ScratchPad.cells.halves[0] = EFFECT_SPARKLE_TASK->unk_20;
    g_ScratchPad.cells.halves[1] = EFFECT_SPARKLE_TASK->unk_22;
    g_ScratchPad.cells.halves[4] = EFFECT_SPARKLE_COLORS[EFFECT_SPARKLE_TASK->unk_04][EFFECT_SPARKLE_TASK->unk_03][0] *
                                   EFFECT_SPARKLE_TASK->timer_05;
    g_ScratchPad.cells.halves[5] = EFFECT_SPARKLE_COLORS[EFFECT_SPARKLE_TASK->unk_04][EFFECT_SPARKLE_TASK->unk_03][1] *
                                   EFFECT_SPARKLE_TASK->timer_05;
    g_ScratchPad.cells.halves[6] = EFFECT_SPARKLE_COLORS[EFFECT_SPARKLE_TASK->unk_04][EFFECT_SPARKLE_TASK->unk_03][2] *
                                   EFFECT_SPARKLE_TASK->timer_05;
    g_ScratchPad.cells.halves[7] = EFFECT_SPARKLE_TASK->timer_05;
    for (i = 0; i < 8; i++) {
        prim = GFX_BeginPolyG3(1);
        setXY3(prim, g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1],
               g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[2]),
               g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[2]),
               g_ScratchPad.cells.halves[0] + FIXED_MUL(rsin((i + 1) << 9), g_ScratchPad.cells.halves[2]),
               g_ScratchPad.cells.halves[1] + FIXED_MUL(rcos((i + 1) << 9), g_ScratchPad.cells.halves[2]));
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7]);
        setRGB2(prim, g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7]);
        Area_CellAddPrim(EFFECT_SPARKLE_TASK->pos.x.fixed, EFFECT_SPARKLE_TASK->pos.y.fixed, 2, sizeof(POLY_G3));
    }
}
