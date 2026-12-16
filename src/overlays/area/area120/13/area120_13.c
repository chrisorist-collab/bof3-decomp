/* area120: one source file; the bytes show no boundary inside this image. */
#include "area120_13.h"

#define AREA120_POINT_COUNT      3
#define AREA120_SCRATCH_BYTES    32
#define AREA120_SCREEN_COUNT     7
#define AREA120_PART_WORDS_COUNT 2

static void Area_GaistInitSparks(void);
static void Area_GaistAddSpark(void);
static u8   Area_GaistRunSparks(void);
static void Area_GaistDrawPulse(s32 part, s32 span, s32 phase_step, s32 offset);

/* func_801F2C18 */
MATCH static void Area_GaistSparksUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaCliffGaistSparkModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C5C */
MATCH void Area_GaistSparksStart(void) {
    Actor* actor;

    Area_GaistInitSparks();
    actor           = SELF(Actor);
    actor->vars[3]  = 0;
    actor->sort_key = 0x78;
    SELF(Actor)->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
}

/* func_801F2CB4 */
MATCH void Area_GaistSparksGather(void) {
    s16 timer;

    Area_GaistAddSpark();
    Area_GaistAddSpark();
    Area_GaistAddSpark();
    Area_GaistAddSpark();
    Area_GaistRunSparks();
    timer                 = SELF(Actor)->sort_key - 1;
    SELF(Actor)->sort_key = timer;
    if (timer == 0) {
        SELF(Actor)->vars[3]  = 1;
        SELF(Actor)->sort_key = 0x3C;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2D40 */
MATCH void Area_GaistSparksWait(void) {
    Area_GaistRunSparks();
    if (g_ScriptVars[0] == 0x11) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x03));
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
        SELF(Actor)->vars[3] = 2;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2DB0 */
MATCH void Area_GaistSparksClear(void) {
    if (!(Area_GaistRunSparks() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* func_801F2DE4 */
MATCH static void Area_GaistTilesUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaCliffGaistTileModeHandlers, SELF(Actor)->header.mode);
}

/* Spawns a copy of the g_Actors[2] row in a free actor slot and advances the current task's mode. */
/* func_801F2E28 */
MATCH void Area_GaistTilesCapture(void) {
    SpawnedActor* slot;
    Actor*        previous;
    u8            index;

    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        slot = &g_SpawnedActors[index];
        GFX_ClearRect(832, 256, 128, 256);
        *slot              = *(SpawnedActor*)&g_Actors[2];
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->pos.x.fixed  = g_Actors[2].pos.x.fixed;
        slot->pos.y.fixed  = g_Actors[2].pos.y.fixed;
        slot->pos.z.fixed  = g_Actors[2].pos.z.fixed;
        slot->screen_x     = g_AreaCliffGaistImageRect.signed_box.x;
        slot->screen_y     = g_AreaCliffGaistImageRect.signed_box.y;
        slot->active_flags |= 0x88;
        previous = SELF(Actor);
        SELF_SET(slot);
        Area_AddGridActor();
        Actor_Clear();
        SELF_SET(previous);
        previous->timer = 2;
    }
    SELF(Actor)->header.mode += 1;
}

/* func_801F2F84 */
MATCH void Area_GaistTilesReadImage(void) {
    Actor* actor = SELF(Actor);
    RECT   rect;

    actor->timer--;
    if (actor->timer == 0) {
        setRECT(&rect, 832, 256, g_AreaCliffGaistImageRect.signed_box.w, g_AreaCliffGaistImageRect.signed_box.h);
        StoreImage(&rect, (u32*)AREA_CAPTURE_IMAGE);
        SELF(Actor)->header.mode++;
    }
}

/* func_801F3010 */
MATCH void Area_GaistTilesScatter(void) {
    s32           point[AREA120_POINT_COUNT];
    DVECTOR       screen;
    u8            scratch[AREA120_SCRATCH_BYTES];
    u16*          pixels;
    AreaRiseTile* tile;
    u8            row;
    u8            col;

    for (row = 0; row < AREA120_TILE_HEIGHT_COUNT; row++) {
        g_AreaCliffGaistTileHeightLimits[row] = 0;
    }
    Camera_SetMatrix(scratch);
    point[0] = g_Actors[2].pos.x.fixed;
    point[1] = g_Actors[2].pos.y.fixed;
    point[2] = g_Actors[2].pos.z.fixed;
    Camera_ProjectPoint(point, &screen);
    pixels                        = AREA_CAPTURE_IMAGE;
    tile                          = AREA_CAPTURE_PARTICLES(AreaRiseTile, AREA_GAIST_PIXELS);
    g_AreaCliffGaistRiseTileCount = 0;
    for (row = 0; row < LOH(g_AreaCliffGaistImageRect.signed_box.h); row++) {
        for (col = 0; (s16)col < (s16)g_AreaCliffGaistImageRect.signed_box.w; col++) {
            if (*pixels != 0) {
                tile->color = *pixels;
                tile->x     = (col + (screen.vx - g_AreaCliffGaistImageRect.box.x)) << 4;
                tile->y     = (screen.vy - g_AreaCliffGaistImageRect.box.y + row) << 4;
                if (g_AreaCliffGaistTileHeightLimits[col] < (s16)tile->y) {
                    g_AreaCliffGaistTileHeightLimits[col] = tile->y;
                }
                tile->timer = g_AreaCliffGaistImageRect.box.h - row + RANDOM_MASK(7);
                tile->step  = RANDOM_MASK(0x1F);
                tile->limit = col;
                tile++;
                g_AreaCliffGaistRiseTileCount++;
            }
            pixels++;
        }
    }
    SELF(Actor)->header.mode++;
}

/* func_801F3224 */
MATCH void Area_GaistTilesActivate(void) {
    u8* row;
    u16 i;

    row = AREA_WORK_AS(u8) + 0x2D00;
    for (i = 0; i < g_AreaCliffGaistRiseTileCount; i++) {
        *row = 3;
        row += 12;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
    SELF(Actor)->header.mode++;
}

/* Steps the rising tiles: pulse the colour, grow the height, then drop the tile past its limit. */
/* func_801F3298 */
MATCH void Area_GaistTilesFall(void) {
    AreaRiseTile* tile;
    TILE_1*       prim;
    u16           y;
    u8            flags;
    u8            timer;
    u8            missed;
    u16           i;

    missed = 1;
    tile   = AREA_CAPTURE_PARTICLES(AreaRiseTile, AREA_GAIST_PIXELS);
    i      = 0;
    g_Actors[2].header.flags |= ACTOR_FLAG_HIDDEN;
    if (g_AreaCliffGaistRiseTileCount != 0) {
        do {
            flags = tile->flags;
            if ((flags & 0x1) != 0) {
                switch (flags & 0xF0) {
                    case 0:
                        timer       = tile->timer - 1;
                        tile->timer = timer;
                        if (timer == 0) {
                            tile->flags += 0x10;
                            tile->timer = 16;
                        }
                        break;
                    case 0x10:
                        tile->step += 2;
                        y       = tile->y + tile->step;
                        tile->y = y;
                        if (g_AreaCliffGaistTileHeightLimits[tile->limit] < (s16)y) {
                            tile->flags = 0;
                        }
                        break;
                }
                prim = GFX_CURSOR(TILE_1);
                SetTile1(prim);
                setXY0(prim, (s16)tile->x >> 4, (s16)tile->y >> 4);
                setRGB0(prim, PSX_COLOR_R(tile->color) << 3, (tile->color & 0x3E0) >> 2, (tile->color & 0x7C00) >> 7);
                GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(TILE_1));
                missed = 0;
            }
            tile++;
            i++;
        } while (i < g_AreaCliffGaistRiseTileCount);
    }
    if (missed != 0) {
        Actor_Clear();
    }
}

/* func_801F3468 */
MATCH static void Area_GaistDrawSpark(AreaEffect* effect) {
    SVECTOR screen[AREA120_SCREEN_COUNT];
    TILE_1* dot;
    TILE*   tile;
    u8      blue;

    GFX_SET_DRAW_MODE(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    Area_CellAddPrim(effect->x, effect->z, 0, sizeof(DR_MODE));
    Camera_ProjectPoint(&effect->x, (DVECTOR*)&screen[0]);

    dot = GFX_CURSOR(TILE_1);
    SetTile1(dot);
    PSX_SET_SEMI_TRANSPARENT(dot);
    setXY0(dot, screen[0].vx, screen[0].vy);
    dot->g0 = 0x80;
    dot->r0 = 0x80;
    blue    = RANDOM_MASK(1) << 7;
    dot->b0 = blue;
    Area_CellAddPrim(effect->x, effect->z, 0, sizeof(TILE_1));

    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    setXY0(tile, screen[0].vx - 1, screen[0].vy - 1);
    setWH(tile, 3, 3);
    tile->g0 = 0x20;
    tile->r0 = 0x20;
    blue     = RANDOM_MASK(1) << 5;
    tile->b0 = blue;
    Area_CellAddPrim(effect->x, effect->z, 0, sizeof(TILE));
}

/* func_801F35B8 */
MATCH static void Area_GaistInitSparks(void) {
    u8* p;
    u16 i;

    SELF(Actor)->pos.x.fixed = TO_COORD(37);
    SELF(Actor)->pos.y.fixed = TO_COORD(116) + COORD_HALF;
    SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(SELF(Actor)->pos.x.fixed, TO_COORD(116) + COORD_HALF));
    p                        = (u8*)AREA_GAIST_SPARKS;
    for (i = 0; i < AREA_EFFECT_COUNT; i++) {
        *p = 0;
        p += AREA_EFFECT_STRIDE;
    }
}

/* func_801F3630 */
MATCH static void Area_GaistAddSpark(void) {
    u8* p;
    u16 i;

    p = (u8*)AREA_GAIST_SPARKS;
    for (i = 0; i < AREA_EFFECT_COUNT; i++) {
        if (p[0] == 0) {
            p[0] = 1;
            p[2] = 0;
            p[3] = g_AreaCliffGaistSparkSideToggle;
            g_AreaCliffGaistSparkSideToggle ^= 1;
            return;
        }
        p += AREA_EFFECT_STRIDE;
    }
}

/* func_801F36B0 */
MATCH static u8 Area_GaistRunSparks(void) {
    AreaEffect* effect;
    u8          scratch[AREA120_SCRATCH_BYTES];
    u16         i;
    u8          handled;

    Camera_SetMatrix(scratch);

    handled = 0;
    effect  = AREA_GAIST_SPARKS;
    i       = 0;
    do {
        if (effect->active != 0) {
            switch (effect->state) {
                case 0:
                    effect->timer = 32;
                    effect->x     = SELF(Actor)->pos.x.fixed;
                    effect->z = SELF(Actor)->pos.y.fixed + (effect->side != 0 ? TO_COORD_HALF(2) : -TO_COORD_HALF(2));
                    effect->y = SELF(Actor)->pos.z.fixed + TO_COORD(384);
                    effect->speed = TO_COORD(RANDOM_MASK(0x1FF) - 0x180) / 32;
                    effect->state += 1;
                    break;
                case 1:
                    effect->x -= 0x2C00;
                    effect->z += effect->side != 0 ? -0xC00 : 0xC00;
                    effect->y += effect->speed;
                    if (--effect->timer == 0) {
                        effect->angle = RANDOM_MASK(0x1F) | (effect->side != 0 ? ANGLE_90 : -ANGLE_90);
                        effect->state += SELF(Actor)->vars[3] + 1;
                        effect->timer = 32;
                    }
                    break;
                case 2:
                    effect->x     = (rcos(effect->angle) << 4) + SELF(Actor)->pos.x.fixed - TO_COORD_HALF(5);
                    effect->z     = (rsin(effect->angle) << 4) + SELF(Actor)->pos.y.fixed;
                    effect->angle = (effect->angle + (effect->side != 0 ? 128 : -128)) & ANGLE_MASK;
                    if (--effect->timer == 0) {
                        effect->active = 0;
                    }
                    break;
                case 3:
                    effect->x     = (rcos(effect->angle) << 4) + SELF(Actor)->pos.x.fixed - TO_COORD_HALF(5);
                    effect->z     = (rsin(effect->angle) << 4) + SELF(Actor)->pos.y.fixed;
                    effect->angle = (effect->angle + (effect->side != 0 ? 128 : -128)) & ANGLE_MASK;
                    if (SELF(Actor)->vars[3] == 2) {
                        effect->speed = RANDOM_MASK(0x7F) + 128;
                        effect->timer = 16;
                        effect->state += 1;
                    }
                    break;
                case 4:
                    effect->x += (effect->speed * rcos(effect->angle)) >> 4;
                    effect->z += (effect->speed * rsin(effect->angle)) >> 4;
                    if (--effect->timer == 0) {
                        effect->active = 0;
                    }
                    break;
            }
            Area_GaistDrawSpark(effect);
            handled = 1;
        }
        effect++;
        i++;
    } while (i < AREA_EFFECT_COUNT);
    return handled;
}

/* func_801F3A38 */
MATCH static void Area_GaistPulseUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaCliffGaistPulseStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3A7C */
MATCH void Area_GaistPulsePlace(void) {
    s16 index;

    index                    = COORD_INT(SELF(Actor)->pos.x);
    SELF(Actor)->pos.x.fixed = TO_COORD(g_AreaCliffGaistPulseCells[index].x);
    SELF(Actor)->pos.y.fixed = TO_COORD(g_AreaCliffGaistPulseCells[index].y);
    if (sizeof(void*) == 4) {
        SELF(Actor)->vel.x = (sptr)(D_801EB748 + index * sizeof(EnemyBattler));
    } else {
        SELF(Actor)->vel.x = index;
    }
    SELF(Actor)->timer   = 0;
    SELF(Actor)->counter = 0;
    SELF(Actor)->header.step += 1;
    Area_GaistDrawPulse(0x80, 0x40, 1, 0);
}

/* func_801F3B28 */
MATCH void Area_GaistPulseWaitBattle(void) {
    if (g_GameEntryStateWord == 0x50005) {
        SELF(Actor)->header.step += 1;
    }
    Area_GaistDrawPulse(0x80, 0x40, 1, 0);
}

static inline u32 Area_GaistStateWord(Actor* actor) {
    if (sizeof(void*) == 4) {
        return *(u32*)(uptr)actor->vel.x;
    }
    return *(u32*)&g_BattleEnemyBattlers[actor->vel.x + 1];
}

/* func_801F3B84 */
MATCH void Area_GaistPulseTrackBattle(void) {
    s32 arg;

    if (g_GameMode == GAME_MODE_BATTLE && g_GameEntrySubstate != g_GameMode) {
        SELF(Actor)->header.step -= 1;
    }
    if ((Area_GaistStateWord(SELF(Actor)) & 0xFFFF00) == 0x20800) {
        SELF(Actor)->header.step = 4;
    }
    if ((Area_GaistStateWord(SELF(Actor)) & 0xFFFF00) == 0x10600) {
        SELF(Actor)->header.step = 6;
    }
    if ((Area_GaistStateWord(SELF(Actor)) & 0xFFFF00) == 0x20600) {
        SELF(Actor)->header.step = 6;
    }
    if ((Area_GaistStateWord(SELF(Actor)) & 0xFFFF00) == 0x30600) {
        SELF(Actor)->header.step = 5;
    }
    if ((Area_GaistStateWord(SELF(Actor)) & 0xFFFF00) == 0x40600) {
        SELF(Actor)->header.step = 3;
    }
    arg = 0x80;
    if ((Area_GaistStateWord(SELF(Actor)) & 0xFFFF00) == 0x10300) {
        arg = (g_Battle.blink * 6 + 0x3F) & 0xF8;
    }
    Area_GaistDrawPulse(arg, 0x40, 1, 0);
}

/* func_801F3D14 */
MATCH void Area_GaistPulseFadeOut(void) {
    u8 step;

    SELF(Actor)->timer += 2;
    step = SELF(Actor)->timer;
    Area_GaistDrawPulse(0x80 - (step * 2), 0x40 - step, 1, 0);
    if (SELF(Actor)->timer >= 64U) {
        Actor_Clear();
    }
}

/* func_801F3D94 */
MATCH void Area_GaistPulseFlare(void) {
    if ((Area_GaistStateWord(SELF(Actor)) & 0xFFFF00) != 0x20800) {
        SELF(Actor)->header.step = 2;
    }
    Area_GaistDrawPulse(0xE0, 0x70, 2, 0);
}

/* func_801F3DF0 */
MATCH void Area_GaistPulseStep(void) {
    Actor* t;
    FAKE_REG(u32, timer, "v1");
    FAKE_REG(s32, a, "a0");
    s32 v;

    SELF(Actor)->timer++;
    t     = SELF(Actor);
    timer = t->timer;
    a     = 8;
    v     = a - timer;
    if (v < 0) {
        v = -v;
    }
    a = a - v;
    if (timer >= 16) {
        t->timer                 = 0;
        SELF(Actor)->header.step = 2;
    }
    Area_GaistDrawPulse(0x80, 0x40, 1, -a << 4);
}

/* func_801F3E7C */
MATCH void Area_GaistPulseRecoil(void) {
    s32 x;
    s32 y;

    if (((s32)Area_GaistStateWord(SELF(Actor)) & 0xFFFF00) == 0x30600) {
        SELF(Actor)->timer       = 0;
        SELF(Actor)->header.step = 5;
        Area_GaistPulseStep();
    } else {
        SELF(Actor)->timer += 8;
        x = abs(64 - SELF(Actor)->timer) + 0x40;
        y = abs(0x20 - (SELF(Actor)->timer >> 1)) + 0x20;
        if (SELF(Actor)->timer >= 128) {
            SELF(Actor)->timer       = 0;
            SELF(Actor)->header.step = 2;
        }
        Area_GaistDrawPulse(x, y, 1, 0);
    }
}

#define AREA_EFFECT_PART_TAG  (0xBF00u << 16)
#define AREA_EFFECT_PART_TILE 0x9111u
#define AREA_EFFECT_PART_WORD (AREA_EFFECT_PART_TAG | AREA_EFFECT_PART_TILE)

/* Draws the two ground quads of a field-effect part at the task's position: each
 * one projects the four scratchpad corners and queues a textured tile. The task's
 * phase byte advances by phase_step and wraps at twelve; halved, it picks the two
 * tiles of the pair, the second one two rows on and wrapping at six. */
/* func_801F3F5C */
MATCH static void Area_GaistDrawPulse(s32 part, s32 span, s32 phase_step, s32 offset) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    u32       part_words[AREA120_PART_WORDS_COUNT];
    s32       x;
    s32       y;
    s32       tpage;
    s32       i;

    SELF(Actor)->counter += phase_step;
    SELF(Actor)->counter = (SELF(Actor)->counter < 12) ? SELF(Actor)->counter : SELF(Actor)->counter - 12;
    part_words[0]        = SELF(Actor)->counter >> 1;
    part_words[1]        = (part_words[0] + 2 < 6U) ? part_words[0] + 2 : part_words[0] - 4;
    for (i = 0; i < 2; i++) {
        part_words[i] = (((u32)part << 16) | AREA_EFFECT_PART_WORD) + part_words[i];
    }

    y = ((COORD_INT(SELF(Actor)->pos.y) - 0x80) << 7) + 0x10;
    x = ((COORD_INT(SELF(Actor)->pos.x) - 0x80) << 7) + 0x10;
    for (i = 0; i < 2; i++) {
        tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
        GFX_SET_DRAW_MODE(tpage);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);

        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx = x + i * span;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx = x - i * span;
        g_ScratchPadVectors[0].vy                             = (i == 0) ? y + span - offset : y - offset;
        g_ScratchPadVectors[2].vy                             = (i == 0) ? y + span : y;
        g_ScratchPadVectors[1].vy                             = (i == 0) ? y - span - offset : y - offset;
        g_ScratchPadVectors[3].vy                             = (i == 0) ? y - span : y;
        g_ScratchPadVectors[0].vz                             = g_ScratchPadVectors[1].vz =
            -(s16)Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) / 2 - (s16)(span * 2 + 0xC0);
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz =
            -(s16)Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) / 2 - 0xC0;

        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad(part_words[i], prim, 1);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_FT4));
    }
}

/* func_801F42F0 */
MATCH void Area_AnswerPickScript(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_ARMED()) {
        g_ScriptVars[0] = 0x14;
    } else {
        g_ScriptVars[0] = 0xA;
    }
}

/* func_801F4320 */
MATCH void Area_AnswerGaistScript(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_ARMED()) {
        g_ScriptVars[0] = 0x1E;
    } else {
        g_ScriptVars[0] = 0x28;
    }
}

/* func_801F4350 */
MATCH void Area_AnswerTakeYourTime(void) {
    u16* count;

    if (g_UIMessageChoice == 0) {
        count = &g_ScriptActor->script_cursor;
        MESSAGE_REQUEST_CLEAR();
        *count += 1;
        g_ScenarioState.step     = 0xD;
        g_ScenarioState.sub_step = 8;
    } else {
        g_UIMessageState.request = MSG_AREA120_DECLINE_TAKE_TIME;
    }
}
