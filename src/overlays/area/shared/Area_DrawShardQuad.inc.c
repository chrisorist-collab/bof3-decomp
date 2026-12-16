#define AREA_SHARD_SCRATCH_WORDS 8

/* Draws and initializes a projected debris/shard AreaSprite quad. */
/* func_801F2DF8/2FD4 (area024), func_801F2D40/2F1C (area108) */
static inline void Area_DrawShardQuad(AreaSprite* work, s32 abr) {
    DVECTOR   screen;
    u16       size[SCREEN_AXIS_COUNT];
    s16       buf[AREA_SHARD_SCRATCH_WORDS];
    s32*      object;
    POLY_FT4* prim;

    object = &work->origin.x;
    prim   = GFX_CURSOR(POLY_FT4);

    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);

    Camera_ProjectPoint(object, &screen);
    size[0] = work->half_size;
    size[1] = work->half_size;
    Game_ProjectWorldPoint(object, size, size);

    setXY4(prim, screen.vx - ((s16)size[0] >> 1), screen.vy - ((s16)size[1] >> 1),
           (screen.vx - ((s16)size[0] >> 1)) + size[0], screen.vy - ((s16)size[1] >> 1),
           screen.vx - ((s16)size[0] >> 1), (screen.vy - ((s16)size[1] >> 1)) + size[1],
           (screen.vx - ((s16)size[0] >> 1)) + size[0], (screen.vy - ((s16)size[1] >> 1)) + size[1]);
    setUV4(prim, 224u, 48u, 255u, 48u, 224u, 79u, 255u, 79u);
    setClut(prim, 160, STAGE_PALETTE_Y + 3);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, abr, 704, 256);
    setRGB0(prim, work->timer, work->timer, work->timer);

    Area_CellAddPrim(work->origin.x, work->origin.y, 2, sizeof(POLY_FT4));
}

static inline void Area_InitShardSprite(AreaSprite* work, volatile Actor* scratch) {
    work->origin.x = scratch->pos.x.fixed;
    work->origin.y = scratch->pos.y.fixed;
    work->origin.z = scratch->pos.z.fixed;
    setVector(&work->normal, RANDOM_MASK(0xFF) - 0x80, RANDOM_MASK(0xFF) - 0x80, RANDOM_MASK(0x7F));
    VectorNormal(&work->normal, &work->normal);
    work->flags     = 1u;
    work->timer     = 64u;
    work->stage     = 0u;
    work->half_size = 0u;
    work->count     = 4u;
    work->normal.vz <<= 8;
}
