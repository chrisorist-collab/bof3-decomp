/* The area sprite draw: object sprites, clut, draw mode and the actor add. */
#include "engine/slus/slus.h"
#include "hooks/viewport.h"

/* Draws the entity of the scratchpad work record g_Self: culls it against the 0x1C0 by 0x170 screen window (setting or clearing the hidden bit 0x80 of the first byte), then queues its sprite cells. */
/* func_8014C4D4 */
MATCH void Area_DrawObjectSprite(void) {
    POLY_FT4*   prim;
    SpriteCell* cell;
    u8*         list;
    u8          count;
    u8          mode;
    u8          clip_x;
    u8          clip_y;
    s8          page_offset;
    u8          width;
    u8          height;
    s16         x;
    s16         y;
    s32         tpage;
    s32         tint;
    u16         clut;

    if (SELF(Actor)->header.flags & ACTOR_FLAG_HIDDEN) {
        return;
    }
    if (!(SELF(Actor)->active_flags & 0x80) && SELF(Actor)->scale_flag == 1) {
        if (SELF(Actor)->screen_depth == 0) {
            SELF(Actor)->scale.x = 0;
            SELF(Actor)->scale.y = 0;
            return;
        }
        SELF(Actor)->scale.x = (0x4650000 / SELF(Actor)->screen_depth) & ~0xFF;
        SELF(Actor)->scale.y = (0x4650000 / SELF(Actor)->screen_depth) & ~0xFF;
    }
    DECOMP_WS_SPRITE_CULL(SELF(Actor), SELF(Actor)->screen_x, SELF(Actor)->screen_y);
    if (SELF(Actor)->active_flags & 0x8) {
        RECT* rect = GFX_CURSOR(RECT);
        g_GfxPrimCursor += sizeof(RECT);
        rect->x = 832;
        rect->y = 256;
        setWH(rect, 192, 256);
        SetDrawArea((DR_AREA*)(rect + 1), rect);
        GFX_AddPrim(SELF(Actor)->draw_layer, sizeof(DR_AREA));
        SELF(Actor)->screen_x += 0x340;
        y                     = SELF(Actor)->screen_y + 0x10;
        SELF(Actor)->screen_y = y + (g_GfxBufferIndex ^ 0x1) * 0xF0;
    }
    list  = SELF(Actor)->range_54.table + SELF(Actor)->frame_cells;
    count = *list;
    cell  = (SpriteCell*)(list + 1);
    Area_BuildClut(&clut);
    for (; count != 0; cell++, count--) {
        mode = cell->size >> 7;
        if (SELF(Actor)->mirror != 0) {
            mode |= 2;
        }
        if (SELF(Actor)->scale_flag != 0) {
            mode |= 4;
        }
        if (mode == 0 || mode == 3) {
            Area_DrawSpriteCell(mode, cell, clut);
        } else {
            if (SELF(Actor)->scale_flag != 0) {
                clip_x = (u32)(SELF(Actor)->scale.x + 0x1E000) > 0x3C000;
                clip_y = (u32)(SELF(Actor)->scale.y + 0x1E000) > 0x3C000;
            } else {
                clip_x = 0;
                clip_y = 0;
            }
            page_offset = 0;
            if (SELF(Actor)->palette_8bit != PALETTE_TYPE_CELL) {
                page_offset = -1;
                if (cell->u >= 0x28) {
                    page_offset = cell->u >= 0xA1;
                }
            }
            prim   = GFX_CURSOR(POLY_FT4);
            width  = g_SpriteSizes[cell->size & GFX_SPRITE_SIZE_MASK].x;
            height = g_SpriteSizes[cell->size & GFX_SPRITE_SIZE_MASK].y;
            SetPolyFT4(prim);
            if (mode == 1) {
                x        = SELF(Actor)->screen_x + (s8)cell->x;
                prim->x0 = x;
                prim->x1 = width + x;
                prim->u1 = cell->u - page_offset * 128 - 1;
                prim->u0 = prim->u1 + width;
            } else if (mode == 2) {
                x        = SELF(Actor)->screen_x - (s8)cell->x;
                prim->x0 = x;
                prim->x1 = x - width;
                prim->u0 = cell->u - page_offset * 128 - 1;
                prim->u1 = prim->u0 + width;
            } else if (mode == 4) {
                prim->x0 = SELF(Actor)->screen_x +
                           Area_RoundSpriteCoordinate((s8)cell->x * SELF(Actor)->scale.x, SELF(Actor)->scale.x);
                prim->x1 = prim->x0 + Area_RoundSpriteCoordinate(width * SELF(Actor)->scale.x, SELF(Actor)->scale.x);
                prim->u0 = cell->u - page_offset * 128;
                prim->u1 = prim->u0 + width - clip_x;
            } else if (mode == 6) {
                prim->x1 = SELF(Actor)->screen_x -
                           Area_RoundSpriteCoordinate((s8)cell->x * SELF(Actor)->scale.x, SELF(Actor)->scale.x);
                prim->x0 = prim->x1 - Area_RoundSpriteCoordinate(width * SELF(Actor)->scale.x, SELF(Actor)->scale.x);
                prim->u1 = clip_x + (cell->u - page_offset * 128 - 1);
                prim->u0 = prim->u1 + width - clip_x;
            } else if (mode == 5) {
                prim->x0 = SELF(Actor)->screen_x +
                           Area_RoundSpriteCoordinate((s8)cell->x * SELF(Actor)->scale.x, SELF(Actor)->scale.x);
                prim->x1 = prim->x0 + Area_RoundSpriteCoordinate(width * SELF(Actor)->scale.x, SELF(Actor)->scale.x);
                prim->u1 = clip_x + (cell->u - page_offset * 128 - 1);
                prim->u0 = prim->u1 + width - clip_x;
            } else if (mode == 7) {
                prim->x1 = SELF(Actor)->screen_x -
                           Area_RoundSpriteCoordinate((s8)cell->x * SELF(Actor)->scale.x, SELF(Actor)->scale.x);
                prim->x0 = prim->x1 - Area_RoundSpriteCoordinate(width * SELF(Actor)->scale.x, SELF(Actor)->scale.x);
                prim->u0 = cell->u - page_offset * 128;
                prim->u1 = prim->u0 + width - clip_x;
            }
            prim->x2 = prim->x0;
            prim->x3 = prim->x1;
            prim->u2 = prim->u0;
            prim->u3 = prim->u1;
            if (mode & 0x4) {
                prim->y0 = SELF(Actor)->screen_y +
                           Area_RoundSpriteCoordinate((s8)cell->y * SELF(Actor)->scale.y, SELF(Actor)->scale.y);
                prim->y2 = prim->y0 + Area_RoundSpriteCoordinate(height * SELF(Actor)->scale.y, SELF(Actor)->scale.y);
            } else {
                y        = SELF(Actor)->screen_y + (s8)cell->y;
                prim->y0 = y;
                prim->y2 = height + y;
            }
            prim->y1    = prim->y0;
            prim->y3    = prim->y2;
            prim->v0    = SELF(Actor)->sheet_row + cell->v;
            prim->v2    = prim->v0 + height - clip_y;
            prim->v1    = prim->v0;
            prim->v3    = prim->v2;
            tint        = SELF(Actor)->tint.rgb.r - 0x80;
            prim->r0    = tint;
            tint        = SELF(Actor)->tint.rgb.g - 0x80;
            prim->g0    = tint;
            tint        = SELF(Actor)->tint.rgb.b - 0x80;
            prim->b0    = tint;
            tpage       = getTPage(SELF(Actor)->palette_8bit ? 1 : 0, SELF(Actor)->tint.rgb.flags,
                                   ((SELF(Actor)->sheet_page + page_offset) % 16) << 6,
                                   ((SELF(Actor)->sheet_page + page_offset) / 16) << 8);
            prim->tpage = tpage;
            prim->clut  = clut;
            SetSemiTrans(prim, (SELF(Actor)->header.flags & ACTOR_FLAG_SEMI_TRANSPARENT) != 0);
            GFX_AddPrim(SELF(Actor)->draw_layer, sizeof(POLY_FT4));
        }
    }
    if (SELF(Actor)->active_flags & 0x8) {
        RECT* rect = GFX_CURSOR(RECT);
        g_GfxPrimCursor += sizeof(RECT);
        *rect = g_GfxCurrentBuffer->draw.clip;
        SetDrawArea(GFX_CURSOR(DR_AREA), rect);
        GFX_AddPrim(SELF(Actor)->draw_layer, sizeof(DR_AREA));
    }
}

/* Shared code, placed here for link order. */
#include "shared/Area_RoundSpriteCoordinate.inc.c"

/* Packs the work record's texture-page and CLUT selector into the 16-bit word the caller stores: page base 0x1E0/0x1F0 (bit 0x04 of work byte 0x24) plus the page from byte 0x27 shifted up six, and the sub-page bits from byte 0x28's type. */
/* func_8014CE78 */
MATCH void Area_BuildClut(u16* dest) {
    s32 base;
    u32 sel;

    base = ((SELF(Actor)->active_flags & 0x4) != 0) ? STAGE_PALETTE_Y + 16 : STAGE_PALETTE_Y;
    switch (SELF(Actor)->palette_8bit) {
        case PALETTE_TYPE_CELL:
            sel   = SELF(Actor)->clut_select;
            *dest = (((base + (sel >> 4)) << 6) | (sel & 0xF));
            break;
        case PALETTE_TYPE_ROW: {
            u32 n;

            n     = SELF(Actor)->clut_select;
            *dest = ((base + n) << 6);
            break;
        }
        case PALETTE_TYPE_CELLS_2:
            sel   = SELF(Actor)->clut_select;
            *dest = (((base + (sel >> 3)) << 6) | ((sel & 0x7) * 2));
            break;
        case PALETTE_TYPE_CELLS_4:
            sel   = SELF(Actor)->clut_select;
            *dest = (((base + (sel >> 2)) << 6) | ((sel & 0x3) * 4));
            break;
        case PALETTE_TYPE_CELLS_8:
        default:
            sel   = SELF(Actor)->clut_select;
            *dest = (((base + (sel >> 0x1)) << 6) | ((sel & 1) * 8));
            break;
    }
}

/* FAKE: reload the scratch cursor cell through v0. */
#define SPAD_CURSOR     ((Actor*)SPAD_CURSOR_REF)
#define SPAD_CURSOR_REF (scratch_base = (u8*)&g_ScratchPad, *((void* volatile*)&((ScratchPad*)scratch_base)->self))

/* Draws one status sprite from the scratch cursor. */
/* func_8014CF9C */
MATCH void Area_DrawSpriteCell(s32 mirror, SpriteCell* cell, u16 clut) {
    u16         tpage;
    s32         delta;
    SPRT*       sprite;
    u8*         scratch_base;
    /* FAKE: copies of the arguments take the s1/s3/s2 homes in retail order. */
    SpriteCell* sprite_cell   = cell;
    s32         sprite_mirror = mirror;
    s16         sprite_clut   = clut;

    tpage = getTPage(SELF(Actor)->palette_8bit != PALETTE_TYPE_CELL, SELF(Actor)->tint.rgb.flags,
                     SELF(Actor)->sheet_page << 6, (SELF(Actor)->sheet_page >> 4) << 8);
    GFX_ADD_LAYER_DRAW_MODE(SPAD_CURSOR->draw_layer, tpage);
    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    setWH(sprite, g_SpriteSizes[sprite_cell->size & GFX_SPRITE_SIZE_MASK].x,
          g_SpriteSizes[sprite_cell->size & GFX_SPRITE_SIZE_MASK].y);
    sprite->y0 = SPAD_CURSOR->screen_y + (s8)sprite_cell->y;
    setUV0(sprite, sprite_cell->u, SPAD_CURSOR->sheet_row + sprite_cell->v);
    delta        = SPAD_CURSOR->tint.rgb.r - 0x80;
    sprite->r0   = delta;
    delta        = SPAD_CURSOR->tint.rgb.g - 0x80;
    sprite->g0   = delta;
    delta        = SPAD_CURSOR->tint.rgb.b - 0x80;
    sprite->b0   = delta;
    sprite->clut = sprite_clut;
    delta        = sprite_mirror & BYTE_MASK;
    if (!delta) {
        sprite->x0 = SPAD_CURSOR->screen_x + (s8)sprite_cell->x;
    } else {
        sprite->x0 = (SPAD_CURSOR->screen_x - (s8)sprite_cell->x) - sprite->w;
    }
    SetSemiTrans(sprite, (SPAD_CURSOR->header.flags >> 5) & 0x1);
    GFX_AddPrim(SPAD_CURSOR->draw_layer, sizeof(SPRT));
}

/* Stages the shared mode byte g_AreaDrawMode into the work-area state byte at +0x29, then runs the work-area update at Area_AddGridActor. */
/* func_8014D260 */
MATCH void Area_SetDrawMode(void) {
    Actor* work;

    work             = SELF(Actor);
    work->draw_layer = g_AreaDrawMode;
    Area_AddGridActor();
}

/* Advances the scratchpad work record's sort key from its grid position, retires the record when the key leaves the ordering table, and otherwise writes the packed key, projects its 16.16 position through the GTE and publishes the resulting screen pair. */
/* FAKE: the key readers load unk_32 unsigned; the s16 member takes a (u16) cast at the two reads. */
/* FAKE: the pins keep the column, key, whole-X flag and table pointers in retail's registers.
 * The clobber keeps the origin load out of a1, and the extra use keeps the fraction load out of t0.
 * The final count assignment keeps the flag copy apart from the flag. */
/* func_8014D290 */
MATCH void Area_AddGridActor(void) {
    SVECTOR vec;
    DVECTOR sxy;
    s32     p;
    s32     flag;
    FAKE_REG(s32, whole_x, "t0");
    s32 row;
    FAKE_REG(s32, col, "a1");
    const s8* table;
    s16       sort;
    s32       rot;
    Actor*    work;
    FAKE_REG(const s8*, cell, "v1");
    Actor* task;
    s32    sum;
    s32    frac_x;
    s32    origin_x;
    s32    cell_x;
    s32    rotation;
    s32    count;
    FAKE_REG(s32, key, "a2");
    s32 offset;
    s32 next;
    FAKE_REG(const s8*, base, "v0");

    if (((Actor*)SPAD(0u)->self)->active_flags & 0x80) {
        Area_AddActor();
        return;
    }
    work     = ((Actor*)SPAD(0u)->self);
    cell_x   = COORD_INT(work->pos.x);
    origin_x = g_AreaTileOriginX;
    FAKE_CLOBBER("a1");
    col = cell_x - origin_x;
    row = COORD_INT(work->pos.y) - g_AreaTileOriginY;
    if (COORD_FRAC(work->pos.x) != 0) {
        row++;
    }
    key      = col + row;
    table    = g_SpriteCellRotations;
    frac_x   = COORD_FRAC(SELF(Actor)->pos.x);
    whole_x  = (frac_x == 0);
    rotation = SELF(Actor)->rotation;
    count    = whole_x;
    FAKE_USE(frac_x); /* FAKE: keeps the fraction in the retail register. */
    table = rotation * 3 + table;
    cell  = table;
    if (COORD_FRAC(SELF(Actor)->pos.y) == 0) {
        base = table + 1;
        cell = base + whole_x;
    } else {
        cell += count;
    }
    offset = *cell;
    if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
        next = offset + 1;
        sum  = key + next;
    } else {
        sum = key + offset;
    }
    work->sort_key = sum;
    count          = 0;
    task           = SELF(Actor);
    if ((u16)task->sort_key >= 0x37) {
        task->header.flags |= ACTOR_FLAG_OFFSCREEN;
        return;
    }
    sort           = (u16)task->sort_key << 8;
    task->sort_key = sort;
    if (g_AreaDrawMode == GFX_LAYER_BATTLE_SCENE) {
        if (g_AreaBattleSortX != 0) {
            sort |= (task->pos.x.fixed >> 15) & BYTE_MASK;
        } else {
            sort |= (task->pos.y.fixed >> 15) & BYTE_MASK;
        }
    } else {
        sort |= (((u16)COORD_INT(task->pos.z) >> 5) & BYTE_MASK) ^ 0x80;
    }
    task->sort_key = sort;
    Actor_ReadValue();

    setVector(&vec, (SELF(Actor)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN,
              (SELF(Actor)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN, -COORD_INT(SELF(Actor)->pos.z) / 2);
    rot = RotTransPers(&vec, (s32*)&sxy, &p, &flag);

    SELF(Actor)->screen_depth = rot;
    SELF(Actor)->screen_x     = (u16)sxy.vx;
    SELF(Actor)->screen_y     = (u16)sxy.vy;
    if ((u8)g_AreaGridActorCount < AREA_GRID_ACTOR_CAPACITY) {
        g_AreaGridActors[(u8)g_AreaGridActorCount] = (sptr)g_Self;
        g_AreaGridActorCount++;
        if (SELF(Actor)->header.flags & ACTOR_FLAG_SELECTION_EFFECT) {
            SND_UpdateSelectionVolume((uptr)g_Self);
        }
    }
}

/* func_8014D4E0 */
MATCH void Area_AddActor(void) {
    u8     byte;
    u32    index;
    Actor* work;

    byte  = g_AreaDrawActorCount;
    index = byte;
    if (index < AREA_DRAW_ACTOR_CAPACITY) {
        work                    = SELF(Actor);
        g_AreaDrawActorCount    = byte + 1;
        g_AreaDrawActors[index] = work;
        if (work->header.flags & ACTOR_FLAG_SELECTION_EFFECT) {
            SND_UpdateSelectionVolume(index);
        }
    }
}
