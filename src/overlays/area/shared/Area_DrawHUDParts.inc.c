/* Draws one sprite at (x, y) from the four-byte (w, h, u0, v0) cell that sprite_id selects in AREA_HUD_SPRITE_CELLS. */
/* func_801F389C (area152), func_801F390C (area033), func_801F3948 (area151), func_801F39D8 (area016, area045), func_801F39DC (area115), func_801F39F0 (area121), func_801F3A0C (area087), func_801F3A10 (area065), func_801F3A9C (area104), func_801F453C (area088) */
MATCH void Area_DrawHUDSprite(s32 x, s32 y, u32 sprite_id) {
    SPRT* sprt;
    s32   tpage;
    s32   index;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 768, 256);
    GFX_AddDrawMode(tpage);

    sprt = GFX_BeginSprite(x, y, WORLD_SPRITE_CLUT);

    index = (sprite_id & BYTE_MASK) << 2;
    setWH(sprt, AREA_HUD_SPRITE_CELLS[index], AREA_HUD_SPRITE_CELLS[index + 1]);
    setUV0(sprt, AREA_HUD_SPRITE_CELLS[index + 2], AREA_HUD_SPRITE_CELLS[index + 3]);

    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* Queues the area screen overlay at (x, y): one sprite per pad mask hit through AREA_HUD_MASK_TABLE, then the gradient diamond. */
/* func_801F39C4 (area152), func_801F3A34 (area033), func_801F3A70 (area151), func_801F3B00 (area016, area045), func_801F3B04 (area115), func_801F3B18 (area121), func_801F3B34 (area087), func_801F3B38 (area065), func_801F3BC4 (area104), func_801F4664 (area088) */
MATCH void Area_DrawHUD(s16 x, s16 y) {
    s32 i;
    s32 type;
    s32 tpage;

    if ((g_AreaDrawFlags & (AREA_DRAW_SORTED_RECORDS | AREA_DRAW_NEGATIVE_DEPTH | AREA_DRAW_APPEND_ACTOR_PRIMITIVES |
                            AREA_DRAW_APPEND_AREA_PRIMITIVES)) == 0) {
        return;
    }

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 768, 256);
    GFX_AddDrawMode(tpage);
    Area_DrawHUDSprite((s16)x, (s16)y, 0);

    type = Area_CellGetCode(COORD_INT(g_AreaScrollTargetCoordX), COORD_INT(g_AreaScrollTargetCoordY));
    if ((u8)(type + 0x60) >= 2 && (u8)type != 0xAE && (g_Game.walk_flags & AREA_WALK_TRANSITION) == 0) {
        Area_DrawHUDSprite((s16)(x + 0x30), (s16)y, 1);
        for (i = 0; i < 6; i++) {
            if (g_InputMasks[FIELD_INPUT_INTERACT] & AREA_HUD_MASK_TABLE[i].mask) {
                Area_DrawHUDSprite((s16)(x + 0x38), (s16)(y + 8), (u8)(AREA_HUD_MASK_TABLE[i].step + 1));
                break;
            }
        }
    } else {
        for (i = 0; i < 6; i++) {
            if (g_InputMasks[FIELD_INPUT_INTERACT] & AREA_HUD_MASK_TABLE[i].mask) {
                Area_DrawHUDSprite((s16)(x + 0x38), (s16)(y + 8), AREA_HUD_MASK_TABLE[i].step);
                break;
            }
        }
    }

    if ((u8)(type + 0x60) >= 2) {
        Area_DrawHUDSprite((s16)(x + 0x30), (s16)(y + 0x10), 2);
        for (i = 0; i < 8; i++) {
            if (g_InputMasks[FIELD_INPUT_PERSONAL_ACTION] & AREA_HUD_MASK_TABLE[i].mask) {
                Area_DrawHUDSprite((s16)(x + 0x38), (s16)(y + 0x10), (u8)(AREA_HUD_MASK_TABLE[i].step + 1));
                break;
            }
        }
    } else {
        for (i = 0; i < 8; i++) {
            if (g_InputMasks[FIELD_INPUT_PERSONAL_ACTION] & AREA_HUD_MASK_TABLE[i].mask) {
                Area_DrawHUDSprite((s16)(x + 0x38), (s16)(y + 0x10), AREA_HUD_MASK_TABLE[i].step);
                break;
            }
        }
    }

    if ((Game_IsWorldMapExitBlockedCell(COORD_INT(g_AreaScrollTargetCoordX), COORD_INT(g_AreaScrollTargetCoordY)) &
         BYTE_MASK) ||
        (g_Game.walk_flags & AREA_WALK_TRANSITION) ||
        (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) == 0xC || (g_Game.flags & 0x4000)) {
        Area_DrawHUDSprite((s16)(x + 0x30), (s16)(y + 0x18), 3);
    }
    Area_DrawGradientDiamond(x + 0x18, y + 0x18);
}

/* Draws a small four-point diamond at the screen position (x, y): rotates the points by the area camera angle, projects them and queues one Gouraud quad. */
/* func_801F3ECC (area016), func_801F3E00 (area033), func_801F3ECC (area045), func_801F3F04 (area065), func_801F3F00
   (area087), func_801F4A30 (area088), func_801F3F90 (area104), func_801F3ED0 (area115), func_801F3EE4 (area121),
   func_801F3E3C (area151), func_801F3D90 (area152) */
MATCH static void Area_DrawGradientDiamond(s16 x, s16 y) {
    MATRIX   matrix;
    s32      depth;
    s32      flag;
    POLY_G4* prim;

    PushMatrix();
    RotMatrix(&g_AreaCameraAngle, &matrix);
    matrix.t[0] = 0;
    matrix.t[1] = 0;
    matrix.t[2] = 0;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    prim = (POLY_G4*)g_GfxPrimCursor;
    setVector(&g_ScratchPadVectors[0], -10, 0, 0);
    setVector(&g_ScratchPadVectors[1], 0, -4, 0);
    setVector(&g_ScratchPadVectors[2], 0, 4, 0);
    setVector(&g_ScratchPadVectors[3], 10, 0, 0);

    SetPolyG4(prim);
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
    setRGB0(prim, 0xFF, 0, 0);
    setRGB1(prim, 0x80, 0, 0x80);
    setRGB2(prim, 0x80, 0, 0x80);
    setRGB3(prim, 0, 0, 0xFF);
    prim->x0 += x - 0x9E;
    prim->y0 += y - 0x76;
    prim->x1 += x - 0x9E;
    prim->y1 += y - 0x76;
    prim->x2 += x - 0x9E;
    prim->y2 += y - 0x76;
    prim->x3 += x - 0x9E;
    prim->y3 += y - 0x76;

    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    PopMatrix();
}
