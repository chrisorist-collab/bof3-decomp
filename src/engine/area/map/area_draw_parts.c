/* The area part draw, scene sprite, cell sides and bundle opcodes. */
#include "engine/slus/slus.h"
#include "hooks/viewport.h"
#include "hooks/online.h"

#define PALETTE_TINT_DELTA_COUNT   4
#define CELL_WRITE_PAD_WORDS       2
#define MOVE_ENTRY_PAD_BYTES       3
#define AREA_RECT_HEADER_PAD_BYTES 2

/* Draws the textured quads in part_list: builds the local position and rotation vectors, then per 0x18-byte part pushes the GTE matrix, rotates the part, emits a POLY_FT4 with four packed texture coordinates and appends it with the part's draw mode. */
/* func_80157358 */
MATCH void Area_DrawParts(ScenePart* part_list, s32 x, s32 y) {
    SVECTOR   pos;
    SVECTOR   rot;
    SVECTOR   part_rotation;
    SVECTOR   uv[QUAD_VERTEX_COUNT];
    MATRIX    matrix;
    s32       flag;
    s32       p;
    POLY_FT4* prim;
    s32       scale;
    s32       part_word_offset;
    s32       vertex_index;
    u32       packed_uv;
    u32       shifted_uv;
    u32*      part_words;
    SVECTOR*  vertex;
    s32       coordinate;
    s32       signed_coordinate;
    s32       draw_mode;

    if ((Area_TestCondition(part_list[0].head.id) << 24) == 0) {
        return;
    }
    setVector(&pos, ((x - 0x80) << 0x7) + part_list[1].vertex.x * 2, ((y - 0x80) << 7) + part_list[1].vertex.y * 2,
              part_list[1].raw);
    scale = (g_FrameCount & 0xFFF) * 4;
    setVector(&rot, (part_list[2].raw >> 0x14 & 0x3FF) * scale, (part_list[2].raw >> 0xA & 0x3FF) * scale,
              (part_list[2].raw & 0x3FF) * scale);
    for (part_word_offset = 3; part_word_offset != (part_list[0].head.count); part_word_offset += 6) {
        PushMatrix();
        setVector(&part_rotation, (rot.vx + (((part_list[part_word_offset].raw) >> 0x12) & 0xFFC)) & ANGLE_MASK,
                  (rot.vy + (((part_list[part_word_offset].raw) >> 8) & 0xFFC)) & ANGLE_MASK,
                  (rot.vz + (((part_list[part_word_offset].raw) & 0x3FF) * 4)) & ANGLE_MASK);
        RotTransMatrix(&pos, matrix, &flag);
        Camera_SetModelMatrix(&part_rotation, &matrix);
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        part_words = ((u32*)part_list) + part_word_offset;
        for (vertex_index = 0; vertex_index < 4; vertex_index++) {
            vertex     = &uv[vertex_index];
            packed_uv  = part_words[1 + vertex_index];
            coordinate = (packed_uv >> 0x14);
            vertex->vx = coordinate;
            if (coordinate & 0x200) {
                signed_coordinate = coordinate | (~0x3FF);
                vertex->vx        = signed_coordinate;
            }
            packed_uv  = part_words[1 + vertex_index];
            shifted_uv = packed_uv >> 0xA;
            coordinate = (shifted_uv & 0x3FF);
            vertex->vy = coordinate;
            if (shifted_uv & 0x200) {
                signed_coordinate = coordinate | (~0x3FF);
                vertex->vy        = signed_coordinate;
            }
            packed_uv  = part_words[1 + vertex_index];
            coordinate = (packed_uv & 0x3FF);
            vertex->vz = coordinate;
            if (packed_uv & 0x200) {
                signed_coordinate = coordinate | (~0x3FF);
                vertex->vz        = signed_coordinate;
            }
        }

        RotTransPers4(&uv[1], &uv[2], &uv[3], &uv[0], (s32*)(&prim->x1), (s32*)(&prim->x2), (s32*)(&prim->x3),
                      (s32*)(&prim->x0), &p, &flag);
        Area_ApplyTileToQuad(part_list[part_word_offset + 5].raw, prim, 1);
        draw_mode = 6;
        if ((part_list[part_word_offset + 5].raw & 0x40000000) == 0) {
            draw_mode = g_AreaDrawMode;
        }
        GFX_AddPrim(draw_mode, sizeof(*prim));
        PopMatrix();
    }
}

/* No-op (empty body in retail). */
/* func_8015763C */
MATCH void Area_CellDrawNone(void) {
}

/* Keeps the low 24 bits of the word at record and forces its top byte to 0x25, then runs the (MAP_BUNDLE_BASE + 0x00)-bundle list entry that g_AreaMapBundle.object_list_28 plus the word's low halfword selects. */
/* func_80157644 */
MATCH void Area_RetagBundle25AndRun(u32* record, s32 unused_x, s32 unused_y) {
    u32 word;

    SLUS_RETAG_BUNDLE_AND_RUN(0x25000000);
}

/* Keeps the low 24 bits of the word at record and forces its top byte to 0x23, then runs the (MAP_BUNDLE_BASE + 0x00)-bundle list entry that g_AreaMapBundle.object_list_28 plus the word's low halfword selects. */
/* func_801576A0 */
MATCH void Area_RetagBundle23AndRun(u32* record, s32 unused_x, s32 unused_y) {
    u32 word;

    SLUS_RETAG_BUNDLE_AND_RUN(0x23000000);
}

/* One word of a cell patch list: the list header, a patch head (row, column, selector bits and the patch type in the top byte) or a patch value. */
typedef union AreaPatchWord {
    u32 word;

    struct {
        s16 request;
        u16 count;
    } header;

    struct {
        u8 row;
        u8 column;
        u8 pad_02;
        u8 type;
    } head;
} AreaPatchWord;

/* Applies a cell patch list. */
/* func_801576FC */
MATCH void Area_ApplyCellPatches(u8* record) {
    AreaPatchWord* list = (AreaPatchWord*)record;
    AreaPatchWord* entry;
    POLY_FT4*      prim;
    u32*           dest;
    u32*           slot;
    u32*           cells;
    u32            word;
    s32            i;
    s32            cond;
    s32            count;
    s32            row;
    s32            column;
    s32            type;
    s32            id;
    /* FAKE: unused frame, 16 bytes. */
    FAKE_STACK_PADS(u8, 16);

    i     = 0;
    cond  = Area_TestCondition(list->header.request);
    count = list->header.count;
    list++;
    if (count == 0) {
        return;
    }
    do {
        entry  = &list[i];
        word   = entry->word;
        column = entry->head.column;
        row    = word & BYTE_MASK;
        switch (word >> 24) {
            case AREA_PART_PATCH_TILE:
                dest  = &AREA_MAP_TILES[*(AREA_MAP_GRID + column + row * AREA_MAP_BUNDLE->width)];
                slot  = dest + ((word >> 16) & 0xF);
                *slot = entry[cond + 1].word;
                i++;
            case AREA_PART_PATCH_QUAD:
                type = (entry->word >> 20) & 0xF;
                id   = Area_CellGetId(column, row);
                if (id != 0) {
                    switch (type) {
                        case 0:
                            prim = &g_AreaCellPrims[id][g_GfxBufferIndex];
                            break;
                        case 1:
                            prim = &g_AreaCellPrims[g_AreaCellPrims[id][1].pad2][g_GfxBufferIndex];
                            break;
                        default:
                            prim = &g_AreaCellPrims[g_AreaCellPrims[id][1].pad1][g_GfxBufferIndex];
                            break;
                    }
                    Area_ApplyTileToQuad(entry[cond + 1].word, prim, 1);
                }
                i += 2;
                break;
            case AREA_PART_PATCH_CELL:
                cells                    = (u32*)AREA_MAP_CELLS + row * g_AreaMapBundle.width;
                slot                     = (u32*)(column * 4 + (uptr)cells);
                *slot                    = entry[cond + 1].word;
                g_AreaCameraRefreshCount = 2;
                i += 3;
                break;
            default:
                *(g_AreaCellCodes + column + row * g_AreaMapBundle.width) = entry[1].word >> (cond * 16);
                i += 2;
                break;
        }
    } while (i < count);
}

typedef struct AreaSceneSpriteRecord {
    s16 condition; /* 0x00 */
    u8  pad_02[SCENE_SPRITE_PAD_BYTES];

    union {
        s32 raw;

        struct {
            s16 z;
            s8  dy;
            s8  dx;
        } parts;
    } origin; /* 0x04 */

    u8 period;                                   /* 0x08 */
    u8 frame_count;                              /* 0x09 */
    u8 thresholds[SCENE_SPRITE_THRESHOLD_COUNT]; /* 0x0A */
} AreaSceneSpriteRecord;

ASSERT_OFFSET(AreaSceneSpriteRecord, origin, 0x04);
ASSERT_OFFSET(AreaSceneSpriteRecord, period, 0x08);
ASSERT_SIZE(AreaSceneSpriteRecord, 0x0C);

typedef struct AreaSceneSpriteFrame {
    u8 pad_00[SCENE_SPRITE_FRAME_PAD_BYTES];

    union {
        u32 raw;

        struct {
            s8 x_offset;
            s8 width;
            s8 y_offset;
            s8 height;
        } parts;
    } box; /* 0x08 */

    u32 tile; /* 0x0C */
} AreaSceneSpriteFrame;

ASSERT_OFFSET(AreaSceneSpriteFrame, box, 0x08);
ASSERT_OFFSET(AreaSceneSpriteFrame, tile, 0x0C);
ASSERT_SIZE(AreaSceneSpriteFrame, 0x10);

/* Draws one sprite of a scene record as an FT4 primitive: projects the record origin, skips it when it falls outside the screen margin, picks an animation frame from g_FrameCount modulo the frame count and sizes the quad from the frame's byte offsets, scaled by the projected depth. */
/* func_801579A8 */
MATCH void Area_SceneDrawSprite(u8* record, s32 origin_x, s32 origin_y) {
    POLY_FT4*             prim;
    AreaSceneSpriteFrame* frame;
    s32                   z;
    s32                   i;
    s32                   n;
    s32                   x;
    s32                   y;
    s32                   depth;
    s32                   flag;

    if ((Area_TestCondition(((AreaSceneSpriteRecord*)record)->condition) << 24) == 0) {
        return;
    }
    setVector(g_ScratchPadVectors, ((origin_x - 0x80) << 0x7) + ((AreaSceneSpriteRecord*)record)->origin.parts.dx * 2,
              ((origin_y - 0x80) << 7) + ((AreaSceneSpriteRecord*)record)->origin.parts.dy * 2,
              ((AreaSceneSpriteRecord*)record)->origin.raw);
    /* FAKE: retail reads D_1F800034 as u16[]. */
    z = RotTransPers(g_ScratchPadVectors, (s32*)((u16*)g_ScratchPad.screen), &depth, &flag);
    if (DECOMP_WS_SCENE_CULL_X(((u16*)g_ScratchPad.screen)[0])) {
        return;
    }
    /* FAKE: retail reads D_1F800034 as u16[]. */
    if (((u32)(((u16*)g_ScratchPad.screen)[1] + 0x96) & HALF_MASK) >= 0x1C3) {
        return;
    }
    i = 0;
    if (z == 0) {
        return;
    }
    n = g_FrameCount % record[8];
    while (1) {
        if (n < record[0xA + i]) {
            break;
        }
        i++;
    }
    prim = GFX_CURSOR(POLY_FT4);
    n    = (u32)(record[9] + 5) >> 2;
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    /* FAKE: integer address arithmetic keeps the retail add order and reuses the index register. */
    frame    = (AreaSceneSpriteFrame*)((i << 3) + ((n << 2) + (sptr)record));
    /* FAKE: retail reads D_1F800034 as u16[]. */
    x        = ((u16*)g_ScratchPad.screen)[0] - frame->box.parts.x_offset * 1125 / z;
    prim->x0 = prim->x2 = x;
    x += (s8)(frame->box.raw >> 8) * 1125 / z;
    prim->x1 = prim->x3 = x;
    /* FAKE: retail reads D_1F800034 as u16[]. */
    y                   = ((u16*)g_ScratchPad.screen)[1] - frame->box.parts.y_offset * 1125 / z;
    prim->y0 = prim->y1 = y;
    y += frame->box.parts.height * 1125 / z;
    prim->y2 = prim->y3 = y;
#ifdef BOF3_GODOT_ONLINE
    if (!Online_BorrowedQuad(&frame->tile, prim))
#endif
    Area_ApplyTileToQuad(frame->tile, prim, 1);
    GFX_AddPrim((frame->tile & 0x40000000) ? GFX_LAYER_FIELD_SCENE : g_AreaDrawMode, sizeof(POLY_FT4));
}

/* The signed height of corner 0 to 3 of a map cell word: one byte each, corner 0 lowest. */
#define MAP_CELL_CORNER_HEIGHT(word, corner) (Seam_ShlI32((word), (3 - (corner)) * BYTE_WIDTH) >> 3 * BYTE_WIDTH)

/* Draws the wall quads between a map cell and its left or upper neighbour; the record's byte 3 picks one side or both. */
/* func_80157CE4 */
MATCH void Area_CellDrawSides(u8* record, s32 cell_x, s32 cell_y) {
    SVECTOR          v[QUAD_VERTEX_COUNT];
    s32              p;
    s32              flag;
    AreaCellCorners* cell;
    AreaCellCorners* other;
    AreaCellCorners* row;
    POLY_FT4*        prim;
    s32              count;
    s32              side;
    s32              type;

    type = (u32)(record[3] - 63) >> 1;
    if (type < 4) {
        count = 1;
        side  = type;
    } else {
        count = 2;
        side  = (type - 4) * 2;
    }
    row     = AREA_MAP_CELLS + cell_y * g_AreaMapBundle.width;
    cell    = (AreaCellCorners*)(cell_x * 4 + (uptr)row);
    cell_x  = ((cell_x - 128) << 7) - 64;
    v[0].vx = v[2].vx = cell_x;
    cell_y            = ((cell_y - 128) << 7) - 64;
    v[0].vy = v[2].vy = cell_y;
    while (count > 0) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        v[1].vx = v[3].vx = (side & 1) ? cell_x : cell_x + 128;
        v[1].vy = v[3].vy = cell_y + ((side & 1) << 7);
        if (side & 1) {
            if ((MAP_CELL_CORNER_HEIGHT(cell[0].word, 0) < MAP_CELL_CORNER_HEIGHT(cell[-1].word, 1)) ||
                (MAP_CELL_CORNER_HEIGHT(cell[-1].word, 3) > MAP_CELL_CORNER_HEIGHT(cell[0].word, 2))) {
                v[2].vz = -(MAP_CELL_CORNER_HEIGHT(cell[-1].word, 1) << 4);
                v[3].vz = -(MAP_CELL_CORNER_HEIGHT(cell[-1].word, 3) << 4);
            } else {
                v[2].vz = -(MAP_CELL_CORNER_HEIGHT(cell[0].word, 0) << 4);
                v[3].vz = -((s8)cell->corner_pair[1] << 4);
            }
        } else {
            other = cell - g_AreaMapBundle.width;
            if ((MAP_CELL_CORNER_HEIGHT(cell[0].word, 0) < MAP_CELL_CORNER_HEIGHT(other[0].word, 2)) ||
                (MAP_CELL_CORNER_HEIGHT(other[0].word, 3) > MAP_CELL_CORNER_HEIGHT(cell[0].word, 1))) {
                v[2].vz = -(MAP_CELL_CORNER_HEIGHT(other[0].word, 2) << 4);
                v[3].vz = -(other->corner_height[3] << 4);
            } else {
                v[2].vz = -(MAP_CELL_CORNER_HEIGHT(cell[0].word, 0) << 4);
                v[3].vz = -(MAP_CELL_CORNER_HEIGHT(cell[0].word, 1) << 4);
            }
        }
        v[0].vz = v[2].vz - 128;
        v[1].vz = v[3].vz - 128;
        RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &p, &flag);
        count--;
#ifdef BOF3_GODOT_ONLINE
        if (record[2] <= 1 || !Online_BorrowedQuad((const u32*)(record + 4 + 4 * (record[2] - 2 - count)), prim))
#endif
            Area_ApplyTileToQuad(g_AreaCellSideParts[side], prim, 1);
        side++;
        GFX_AddPrim(g_AreaDrawMode, sizeof(POLY_FT4));
    }
}

typedef union AreaBundleRecordWord {
    u32 word;
    u16 u16_val;
    s16 s16_val;

    struct {
        u16 lo;
        u16 hi;
    } half;

    AreaMapListHeader header;
} AreaBundleRecordWord;

/* Mirrors bit 0 of g_ScenarioState.flags_01 into g_AreaSceneScriptActive, walks the bundle's opcode list g_AreaMapBundle.opcode_list_offset through the g_BundleOpcodes handlers (opcode = low six bits of byte +3, byte +2 the stride), marks the palette dirty via Area_PaletteCycle, then walks g_AreaMapBundle.object_list_28 through Area_ApplyCellPatches; both stop at a zero terminator. */
/* func_80157F98 */
MATCH void Area_BundleRunOpcodes(void) {
    u8* record;

    record                  = AREA_MAP_BYTES + g_AreaMapBundle.opcode_list_offset * 4;
    g_AreaSceneScriptActive = g_ScenarioState.flags_01 & 0x1;
    while (*(u32*)record != 0) {
        g_BundleOpcodes[record[3] & 0x3F](record);
        record += record[2] * 4;
    }
    Area_PaletteCycle();
    record = AREA_MAP_BYTES + g_AreaMapBundle.object_list_28 * 4;
    while (*(u32*)record != 0) {
        Area_ApplyCellPatches(record);
        record += *(u16*)(record + 2) * 4 + 4;
    }
}

/* Walks the bundle record list from g_AreaMapBundle.record_list_offset: a 0x80 record picks the sub-record that the g_FrameCount serial modulo the low byte selects and copies its eight palette words to g_GraphicsPaletteDest, raising the palette stage serial. */
/* func_801580A4 */
MATCH void Area_PaletteCycle(void) {
    u32* record;
    u32* dest;
    u32* src;
    u32  header;
    u32  entry;
    s32  select;
    s32  i;
    u32  tag;
    u32  type;

    record = AREA_MAP_SECTION(g_AreaMapBundle.record_list_offset);
    while (*record != 0) {
        header = *record;
        type   = header >> 24;
        tag    = 0x80;
        /* FAKE: retail reloads the 0x80 tag each record. */
        FAKE_OPAQUE(tag);
        if (type == tag) {
            select = (g_FrameCount % (header & BYTE_MASK)) + 1;
            src    = record + 1;
            do {
                entry = *src++;
            } while ((s32)(entry >> 24) < select);
            i    = 0;
            dest = (u32*)((u8*)g_GraphicsPaletteDest + (((entry >> 4) & BYTE_MASK) << 9) + ((entry & 0xF) << 5));
            src  = (u32*)((u8*)g_GraphicsPaletteDest + (((entry >> 16) & BYTE_MASK) << 9) + ((entry >> 7) & 0x1E0));
            do {
                *dest++ = *src++;
                i++;
            } while (i < 8);
            g_GfxPalettePending = 1;
        }
        record += ((u8*)record)[2];
    }
}

typedef union PaletteTint {
    u32 raw;
    s8  deltas[PALETTE_TINT_DELTA_COUNT];
} PaletteTint;

/* func_801581B4 */
MATCH void Area_ReadTintRecord(u8* record) {
    PaletteTint tint;
    u32         masks;
    u32         lo;
    u32         hi;
    s32         red;
    s32         green;
    s32         blue;
    s8          found;

    found = Area_TestCondition(*(s16*)record);
    record += 4;
    masks = *(u32*)record;
    record += 4;
    lo = masks & HALF_MASK;
    hi = masks >> 16;
    if (found) {
        tint.raw = *(u32*)record;
        red      = tint.deltas[0];
        green    = tint.deltas[1];
        blue     = tint.deltas[2];
    } else {
        blue  = 0;
        green = 0;
        red   = 0;
    }
    Area_PaletteApplyTint(lo, hi, red, green, blue);
}

/* Shifts the 12 palette planes that the mask pair selects (row mask the 0x200-byte plane, column mask the 16-cell rows): each nonzero 15-bit channel is offset by red, green and blue and clamped to 1..0x1F, into the working copy of the 0x600 offset slice, marking the palette dirty. */
/* func_8015822C */
MATCH void Area_PaletteApplyTint(s32 column_mask, s32 row_mask, s32 red, s32 green, s32 blue) {
    s32  plane;
    s32  row;
    s32  cell_index;
    s32  r;
    s32  g;
    s32  b;
    u16* src;
    u16* dest;
    u16* s;
    u16* d;
    u16  cell;

    plane = 3;
    dest  = MEM_PTR(u16, AREA_PALETTE_UPLOAD_ROW(3));
    src   = MEM_PTR(u16, AREA_PALETTE_ARENA_33E00);
    for (; plane < 15; plane++) {
        if (row_mask & 0x1) {
            row = 0;
            s   = src;
            d   = dest;
            for (; row < 16; row++) {
                if (plane != 3 || (column_mask & 0x1)) {
                    for (cell_index = 0; cell_index < 16; cell_index++) {
                        cell = s[row * 16 + cell_index];
                        r    = cell & 0x1F;
                        g    = (cell >> 5) & 0x1F;
                        b    = (cell >> 10) & 0x1F;
                        if (r != 0) {
                            r += red;
                            if (r <= 0) {
                                r = 1;
                            }
                            if (r >= 0x20) {
                                r = 0x1F;
                            }
                        }
                        if (g != 0) {
                            g += green;
                            if (g <= 0) {
                                g = 1;
                            }
                            if (g >= 0x20) {
                                g = 0x1F;
                            }
                        }
                        if (b != 0) {
                            b += blue;
                            if (b <= 0) {
                                b = 1;
                            }
                            if (b >= 0x20) {
                                b = 0x1F;
                            }
                        }
                        d[row * 16 + cell_index] =
                            (s[row * 16 + cell_index] & PSX_COLOR_STP_BIT) | (b << 10) | (g << 5) | r;
                    }
                }
                column_mask /= 2;
            }
        }
        row_mask /= 2;
        dest += 0x100;
        src += 0x100;
    }
    g_GfxPalettePending = 1;
}

typedef struct AreaBundleColorRecord {
    u32 header;

    union {
        s32 word;

        struct {
            u16 lo;
            u16 hi;
        } half;
    } color[2];
} AreaBundleColorRecord;

/* Latches two record fields into the bundle header color_1A pair, picking the word or halfword fields by the g_AreaSceneScriptActive mode byte. */
/* func_801583BC */
MATCH void Area_LatchBundleColors(void* obj) {
    s32 first;
    /* FAKE: pin the second field result in the retail destination register. */
    FAKE_REG(s32, second, "v1");

    if (g_AreaSceneScriptActive != 0) {
        first  = ((AreaBundleColorRecord*)obj)->color[0].half.hi;
        second = ((AreaBundleColorRecord*)obj)->color[1].half.hi;
    } else {
        first  = ((AreaBundleColorRecord*)obj)->color[0].word;
        second = ((AreaBundleColorRecord*)obj)->color[1].word;
    }
    g_AreaMapBundle.color[0] = first;
    g_AreaMapBundle.color[1] = second;
}

/* Writes one 4-byte cell record into the bundle's cell area: the u16 grid slot under (row, column) holds the record id, and the record is copied from cell+4 (cell+8 while g_AreaSceneScriptActive is zero) to the scaled slot after the 4bpp cell image. */
/* func_80158400 */
MATCH void Area_CellWriteRecord(u8* cell) {
    u32  scratch[CELL_WRITE_PAD_WORDS];
    u32* src;
    u32* dest;

    src  = (u32*)(cell + 4);
    dest = &AREA_MAP_TILES[*(AREA_MAP_GRID + cell[1] + cell[0] * AREA_MAP_BUNDLE->width)];
    if (g_AreaSceneScriptActive == 0) {
        src = (u32*)(cell + 8);
    }
    *dest = *src;
}

/* While bit 2 of g_AreaDrawFlags is set, walks the bundle record list at g_AreaMapBundle.record_list_offset (four-byte units): the opcode (low seven bits of +3) selects the handler in g_BundleRecordOpcodes and the word count at +2 advances. */
/* func_801584A4 */
MATCH void Area_BundleRunRecords(void) {
    AreaBundleRecordWord* record;

    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) != 0) {
        record = (AreaBundleRecordWord*)(AREA_MAP_BYTES + g_AreaMapBundle.record_list_offset * 4);
        while (record->word != 0) {
            g_BundleRecordOpcodes[record->header.opcode & 0x7F]((u8*)record);
            record += record->header.size;
        }
    }
}

/* The constant keeps the lui+ori codegen the original binary uses for the bank. */

/* Searches the palette records for the id g_FrameCount modulo the header word gives, copies the record's 0x20 bytes into the palette bank and raises the palette stage serial; a record id above the wanted id ends the search. */
/* func_80158550 */
MATCH void Area_AnimateClut(u8* palette_list) {
    s32*                  dest;
    s32*                  src;
    s32                   count;
    s32                   id;
    u32                   entry;
    u32                   base;
    AreaBundleRecordWord* ptr;

    ptr = (AreaBundleRecordWord*)palette_list;
    id  = (g_FrameCount % ptr->u16_val) + 1;
    ptr += 1;
    if ((Area_TestCondition(ptr->s16_val) << 24) != 0) {
        base = AREA_PALETTE_WORK;
        for (;;) {
            ptr += 1;
            entry = ptr->word;
            if (id == (entry >> 24)) {
                count = 0;
                dest  = MEM_PTR(s32, (((entry >> 4) & BYTE_MASK) << 9) + (((entry & 0xF) << 5) + base));
                src   = MEM_PTR(s32, (((entry >> 16) & BYTE_MASK) << 9) + (((entry >> 7) & 0x1E0) + base));
                do {
                    *dest = *src;
                    src += 1;
                    count += 1;
                    dest += 1;
                } while (count < 8);
                g_GfxPalettePending = 1;
                return;
            }
            if (id < (s32)(entry >> 24)) {
                break;
            }
        }
    }
}

/* Draws a Gouraud-shaded quadrangle sized and coloured from the record at record when its corners fall inside the current draw area. */
/* func_8015864C */
MATCH void Area_DrawGouraudQuad(u32* record) {
    AreaBundleRecordWord* src;
    u32                   x_limit;
    u32                   y_limit;
    u32                   packed;
    s32                   tpage;
    POLY_G4*              prim;

    src = (AreaBundleRecordWord*)record;
    if (g_AreaBackdropFlags != 0) {
        src += 1;
        x_limit = (u32)(0x7FFF - g_AreaCamera.x) >> 8;
        y_limit = (0x8000 - g_AreaCamera.y) >> 8;
        packed  = src->word;
        if (((s32)x_limit >= (s32)(packed & BYTE_MASK)) && ((s32)y_limit >= (s32)((packed >> 8) & BYTE_MASK)) &&
            ((s32)((packed >> 16) & BYTE_MASK) >= (s32)x_limit) && ((s32)(packed >> 24) >= (s32)y_limit)) {
            tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
            GFX_AddDitheredDrawMode(GFX_LAYER_BACKDROP, tpage);
            prim = GFX_BeginPolyG4(0);
            setXY4(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT(), 0, HOOK_VIEWPORT_LEFT(), SCREEN_HEIGHT,
                   HOOK_VIEWPORT_RIGHT(), SCREEN_HEIGHT);
            if (g_AreaSceneScriptActive != 0) {
                src += 2;
            } else {
                src += 1;
            }
            setRGB0(prim, prim->r1 = (src->word & 0x1F) * 8, prim->g1 = (src->word >> 2) & 0xF8,
                    prim->b1 = (src->word >> 7) & 0xF8);
            setRGB2(prim, prim->r3 = (src->half.hi & 0x1F) * 8, prim->g3 = (src->word >> 18) & 0xF8,
                    prim->b3 = (src->word >> 23) & 0xF8);
            GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G4));
        }
    }
}

/* One 8-byte move entry. */
typedef union MoveEntry {
    u32 control;

    struct {
        u16 src_xy;
        u16 flags;
    } wide;

    struct {
        u8 pad_00[MOVE_ENTRY_PAD_BYTES];
        u8 index;
        u8 y;
        u8 x;
        u8 h;
        u8 w;
    } bytes;
} MoveEntry;

/* Draws the record's selected move entry as a display rectangle and queues the primitive. */
/* func_80158830 */
MATCH void Area_QueueMoveRect(void* obj) {
    RECT       rect;
    MoveEntry* entry;
    u32        control;
    u32        dividend;
    u32        divisor;
    u32        rem;
    s16        x_part;
    u8*        base;
    u32        index;

    base = obj;
    if ((Area_TestCondition(*(s16*)(base + 4)) << 0x18) != 0) {
        dividend = g_FrameCount;
        divisor  = base[0] + 1;
        rem      = dividend % divisor;
        index    = 2;
        /* The constant-true loop test and the doubled break reproduce the retail scan branch layout. */
        for (; 2 != 0; index += 2) {
            entry = (MoveEntry*)(base + (index << 2));
            if (entry->bytes.index >= (s32)rem) {
                if (entry->bytes.index) {
                    break;
                } else {
                    break;
                }
            }
        }
        entry  = (MoveEntry*)((index << 2) + (uptr)base);
        x_part = ((entry->wide.flags & 0xF) << 7) + SCREEN_WIDTH;
        rect.x = entry->bytes.x;
        setRECT(&rect, x_part + (rect.x >> 1), entry->bytes.y + 256, entry->bytes.w, entry->bytes.h + 1);
        control = entry->control;
        SetDrawMove(GFX_CURSOR(DR_MOVE), &rect,
                    (((entry->control >> 0xD) & 0x780) + SCREEN_WIDTH) + ((control >> 9) & 0x7F),
                    (entry->control & BYTE_MASK) | 0x100);
        GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(DR_MOVE));
    }
}

/* One word of a rectangle list: the header, whose third byte counts the words, or a rectangle packed as x, y, width and height with a flag in bit 0. */
typedef union AreaRectWord {
    u32 rect;

    struct {
        u8 pad_00[AREA_RECT_HEADER_PAD_BYTES];
        u8 count;
        u8 pad_03;
    } header;
} AreaRectWord;

/* Marks the layer and marker bytes of every entry whose rectangle contains one of the three layer points or the base point. */
/* func_80158940 */
MATCH void Area_UpdateLayerRects(void* obj) {
    AreaRectWord* cursor = obj;
    u8*           flag;
    u8*           marker;
    s32           count;
    s32           i;
    s32           j;
    u8            x;
    u8            y;
    u8            width;
    u8            height;
    s32           point_x;
    s32           point_y;

    if (g_AreaDrawMode == GFX_LAYER_BATTLE_SCENE) {
        return;
    }
    count = cursor->header.count - 1;
    cursor++;
    for (i = 0; i < count; i++) {
        j      = 0;
        flag   = &g_Game.members[0].draw_layer;
        marker = &g_Game.members[0].status.stat_multipliers[0];
        x      = cursor->rect >> 24;
        y      = cursor->rect >> 16;
        width  = (cursor->rect >> 9) & 0x7F;
        height = (cursor->rect >> 2) & 0x7F;
        for (; j < PARTY_SLOT_COUNT; flag += sizeof(PartyMember), marker += sizeof(PartyMember), j++) {
            point_x = g_Game.members[j].pos.x.fixed + COORD_HALF;
            point_y = g_Game.members[j].pos.y.fixed + COORD_HALF;
            if (FIX_INT(point_x) >= x && FIX_INT(point_x) < width + x && FIX_INT(point_y) >= y &&
                FIX_INT(point_y) < height + y) {
                if (cursor->rect & 1) {
                    *marker |= 1;
                    *flag = 4;
                } else {
                    *marker &= 0xFE;
                    *flag = g_AreaDrawMode;
                }
            }
        }
        point_x = g_Game.indicator.pos.x.fixed + COORD_HALF;
        point_y = g_Game.indicator.pos.y.fixed + COORD_HALF;
        if (FIX_INT(point_x) >= x && FIX_INT(point_x) < width + x && FIX_INT(point_y) >= y &&
            FIX_INT(point_y) < height + y) {
            if (cursor->rect & 1) {
                g_Game.indicator.param.value |= 1;
            } else {
                g_Game.indicator.param.value &= 0xFE;
            }
        }
        cursor++;
    }
}

/* func_80158B24 */
MATCH void Area_CellIndex(void) {
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);
    s16* table_base;
    s16* value;
    s16* cell;
    u8*  record;
    u8*  table;
    s32  origin_x;
    s32  origin_y;
    s32  row_offset;
    s32  column_offset;
    s32  row;
    s32  column;
    s32  dy;
    uptr base;
    u16  record_index;

    table_base = (s16*)&g_AreaCellGrid;
    for (row = 0; row < AREA_CELL_GRID_ROWS; row++) {
        column = AREA_CELL_GRID_COLS - 1;
        value  = table_base + row * AREA_CELL_GRID_COLS + AREA_CELL_GRID_COLS - 1;
        do {
            *value = 0;
            column--;
            value--;
        } while (column >= 0);
    }

    record = AREA_MAP_BYTES + g_AreaMapBundle.cell_record_offset * 4;
    if (*(u32*)record != 0) {
        table         = (u8*)&g_AreaCellGrid;
        origin_x      = g_AreaMap.tile_origin_x;
        origin_y      = g_AreaMap.tile_origin_y;
        row_offset    = g_AreaMap.grid_row;
        column_offset = g_AreaMap.grid_column;
        do {
            /* FAKE: Reuse v1 for the x delta, difference and adjusted column. */
            FAKE_REG(sptr, difference, "v1");
            s32 raw_row;
            difference = ((AreaMapCellHeader*)record)->x_01 - origin_x;
            dy         = ((AreaMapCellHeader*)record)->y_00 - origin_y;
            raw_row    = difference + dy;
            difference = difference - dy;
            if (((u32)raw_row < AREA_CELL_GRID_ROWS) && ((u32)difference < AREA_CELL_GRID_ROWS)) {
                {
                    s32 row_delta;
                    /* FAKE: Pin wrapped row to a0. */
                    FAKE_REG(s32, table_row, "a0");
                    row_delta = raw_row + 1;
                    raw_row   = row_offset + row_delta;
                    if (raw_row < AREA_CELL_GRID_ROWS) {
                        table_row = raw_row;
                    } else {
                        table_row = raw_row - AREA_CELL_GRID_ROWS;
                    }
                    raw_row = table_row;
                }
                /* FAKE: Preserve row scheduling. */
                FAKE_BARRIER();
                {
                    /* FAKE: Pin column step to v0 for the retail calculation. */
                    FAKE_REG(s32, column_delta, "v0");
                    /* FAKE: Pin wrapped column to a0 after row use ends. */
                    FAKE_REG(s32, table_column, "a0");
                    column_delta = difference / 2 + 1;
                    difference   = column_offset + column_delta;
                    if (difference < AREA_CELL_GRID_COLS) {
                        table_column = difference;
                    } else {
                        table_column = difference - AREA_CELL_GRID_COLS;
                    }
                    difference = -(sptr)AREA_MAP_BYTES;
                    base       = raw_row * 0x38 + (uptr)table;
                    cell       = (s16*)((table_column * 2) + base);
                    /* FAKE: Preserve wrapped-index order. */
                    FAKE_BARRIER();
                    record_index = g_AreaMapBundle.cell_record_offset;
                    difference += (sptr)record;
                    difference -= record_index * 4;
                    difference = (difference >> 2) + 1;
                    *cell      = difference;
                }
            }
            record += ((AreaMapCellHeader*)record)->words_02 * 4;
        } while (*(u32*)record != 0);
    }
}
