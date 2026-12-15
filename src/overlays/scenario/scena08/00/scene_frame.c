/* scena08: scene modes. */
#define FAKE_DECL_AREA_SCROLL_TARGET_VOLATILE
#define FAKE_DECL_AREA_SCROLL_TARGET_Y_VOLATILE
#include "scena08_00.h"
#include "menu/save_data.h"

#include "overlays/scenario/shared/Scene_DispatchEntity.inc.c"

static void Scene_BillboardSpawn(void);
static void Scene_StepRippleOrb(void);
static void Scene_PushRippleWave(u16 value);

static void          Scene_BillboardsClear(void);
static s32           Scene_BillboardsRun(void);
static void          Scene_DrawRippleDisc(s16 x, s16 y, s16 radius);
static void          Scene_CaptureRippleVRAM(s32 x, s32 y);
static void          Scene_SparkPoolClear(void);
static FallingSpark* Scene_SparkFindFree(void);
static void          Scene_InitSpark(FallingSpark* spark);
static u8            Scene_SparksUpdate(void);
static void          Scene_DrawMineVignette(void);
static void          Scene_DrawShadowDisc(WorldPos* pos, s32 unused, s16 jitter, s32 layer);
static void          Scene_DrawSlashLine(WorldPos* pos, s32* vx);
static void          Party_RebuildAllStats(void);

/* func_801F6F8C */
MATCH void Scene_BillboardEmitterInit(void) {
    Actor* work;

    Scene_BillboardsClear();
    work        = SELF(Actor);
    work->vel.x = 0;
    work->header.mode += 1;
}

/* func_801F6FC4 */
MATCH void Scene_BillboardEmitterRun(void) {
    if ((g_FrameCount & 0x3) == 0) {
        Scene_BillboardSpawn();
    }
    Scene_BillboardsRun();
    SELF(Actor)->vel.x = (SELF(Actor)->vel.x + 0x80) & 0xFFF;
    if (--SELF(Actor)->timer == 0) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F7048 */
MATCH void Scene_BillboardEmitterEnd(void) {
    if (Scene_BillboardsRun() & BYTE_MASK) {
        Actor_Clear();
    }
}

/* func_801F707C */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_UpdateActorMode.inc.c"

/* func_801F70C0 */
MATCH void Scene_SparkleStart(void) {
    u8 i;

    SCENA08_SPARKLE_START(i, EMI_SE_ID(SND_BANK_AREA, 0x08));
}

/* func_801F7164 */
MATCH void Scene_SparkleGrow(void) {
    u16 count;
    u16 timer;

    SCENA08_SPARKLE_STEP(count, timer, 0x96);
}

/* func_801F7200 */
MATCH void Scene_SparkleWait(void) {
    Scene_StepRippleOrb();
    SELF(Actor)->script_pc += RANDOM_MASK(BYTE_MASK);
    if (g_ScriptVars[0] == 0xB) {
        SELF(Actor)->frame_cells = 0x20;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F7268 */
MATCH void Scene_SparkleShrink(void) {
    u16 timer;

    Scene_StepRippleOrb();
    SELF(Actor)->script_pc += RANDOM_MASK(BYTE_MASK);
    if ((SELF(Actor)->frame_cells & 0x3) == 0) {
        SELF(Actor)->script_section -= 1;
    }
    if (SELF(Actor)->frame_cells == 2) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x0C));
    }
    timer                    = SELF(Actor)->frame_cells - 1;
    SELF(Actor)->frame_cells = timer;
    if (timer == 0) {
        SELF(Actor)->frame_cells = 0x40;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F7320 */
MATCH void Scene_SparkleRingTighten(void) {
    u16 count;
    u16 timer;

    Scene_DrawRippleDisc((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y, (s16)SELF(Actor)->sort_key);
    if ((SELF(Actor)->frame_cells & 3) == 0) {
        SELF(Actor)->sort_key--;
    }
    timer                    = SELF(Actor)->frame_cells - 1;
    SELF(Actor)->frame_cells = timer;
    if (timer == 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
        SELF(Actor)->frame_cells = 20;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F73D4 */
MATCH void Scene_SparkleRingGrow(void) {
    Actor* work;

    SCENA08_SCREEN_EFFECT_STEP(work, 0x10);
}

/* func_801F743C */
MATCH void Scene_SmallSparkleStart(void) {
    u8 i;

    SCENA08_SPARKLE_START(i, EMI_SE_ID(SND_BANK_AREA, 0x02));
}

/* func_801F74E0 */
MATCH void Scene_SmallSparkleGrow(void) {
    u16 count;
    u16 timer;

    SCENA08_SPARKLE_STEP(count, timer, 0x2D);
}

/* func_801F757C */
MATCH void Scene_SmallSparkleWait(void) {
    Scene_StepRippleOrb();
    SELF(Actor)->script_pc += RANDOM_MASK(BYTE_MASK);
    if (g_ScriptVars[0] == 0xB) {
        SELF(Actor)->frame_cells = 0x20;
        SELF(Actor)->header.mode += 1;
    }
}

/* Draws the sprite at its projected position, advances the animation, and ends the effect when its frame timer runs out. */
/* func_801F75E4 */
MATCH void Scene_SmallSparkleRingTighten(void) {
    u16 count;
    u16 timer;

    Scene_DrawRippleDisc((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y, (s16)SELF(Actor)->sort_key);
    SELF(Actor)->script_pc += RANDOM_MASK(BYTE_MASK);
    if ((SELF(Actor)->frame_cells & 0x3) == 0) {
        SELF(Actor)->script_section -= 1;
    }
    count                    = SELF(Actor)->sort_key - 1;
    timer                    = SELF(Actor)->frame_cells - 1;
    SELF(Actor)->sort_key    = count;
    SELF(Actor)->frame_cells = timer;
    if (timer == 0) {
        Actor_Clear();
    }
}

/* func_801F7688 */
MATCH void Scene_StartRippleDisc(void) {
    s32     pos[3];
    DVECTOR screen;
    MATRIX  camera;
    Actor*  work;

    Camera_SetMatrix(&camera);
    pos[0] = SELF(Actor)->pos.x.fixed;
    pos[1] = SELF(Actor)->pos.y.fixed;
    pos[2] = SELF(Actor)->pos.z.fixed;
    Camera_ProjectPoint(pos, &screen);
    work           = SELF(Actor);
    work->screen_x = screen.vx;
    work->screen_y = screen.vy;
    work->sort_key = 0x140;
    work->header.mode += 1;
    work->frame_cells = 0x14;
    Scene_CaptureRippleVRAM((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y);
    Scene_DrawRippleDisc((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y, (s16)SELF(Actor)->sort_key);
}

/* func_801F774C */
MATCH void Scene_SparkleRingShrink(void) {
    Actor* work;

    SCENA08_SCREEN_EFFECT_STEP(work, -0x10);
}

/* Draw a red-tinted billboard sprite of the given half size at the sprite's world position. */
/* func_801F77B4 */
MATCH static void Scene_DrawRedBillboard(Scena08Billboard* sprite) {
    POLY_FT4* prim;
    DVECTOR   screen;
    DVECTOR   scale;
    VECTOR    pos;

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    screen.vx = sprite->size >> 6;
    pos       = sprite->pos;
    pos.vz <<= 8;
    Game_ProjectWorldPoint(&pos, &screen, &scale);
    Camera_ProjectPoint((s32*)&pos, &screen);
    prim->x0 = prim->x2 = screen.vx - scale.vx;
    prim->x1 = prim->x3 = screen.vx + scale.vx;
    prim->y0 = prim->y1 = screen.vy - scale.vx;
    prim->y2 = prim->y3 = screen.vy + scale.vx;
    setClut(prim, 160, STAGE_PALETTE_Y + 3);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
    setUVWH(prim, 224, 48, 31, 31);
    setRGB0(prim, sprite->shade, 0, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* func_801F7928 */
MATCH static void Scene_UpdateActorMode_801F7928(void) {
    SYS_DISPATCH_TASK(g_SceneBillboardModes, mode, g_Self);
}

/* func_801F796C */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RunActorStep.inc.c"

/* func_801F79B0 */
MATCH void Scene_SparkEmitterInit(void) {
    Actor* work;

    Scene_SparkPoolClear();
    work              = SELF(Actor);
    work->frame_cells = 0x40;
    work->header.step = work->header.step + 1;
}

/* func_801F79EC */
MATCH void Scene_SparkEmitterRun(void) {
    FallingSpark* spark;

    if (SELF(Actor)->frame_cells == 4) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
    }
    if ((SELF(Actor)->frame_cells & 0x7) == 0) {
        spark = Scene_SparkFindFree();
        if (spark != NULL) {
            Scene_InitSpark(spark);
        }
    }
    Scene_SparksUpdate();
    if (--SELF(Actor)->frame_cells == 0) {
        SELF(Actor)->header.step += 1;
    }
}

/* Scene_RunSparksThenClear */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_SparkEmitterEnd.inc.c"

/* func_801F7AD0 */
MATCH void Scene_StepSweepTrail(void) {
    SYS_DISPATCH_TASK(g_SceneSweepTrailSteps, step, g_Self);
    Area_TrailUpdate(SCENA08_TRAIL);
    Area_TrailDraw(SCENA08_TRAIL);
}

/* func_801F7B2C */
MATCH void Scene_StartTrailSweep(void) {
    D_800E4C1E               = 0xC0;
    SELF(Actor)->pos.x.fixed = 7012352;
    SELF(Actor)->pos.y.fixed = 4587520;
    SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(SELF(Actor)->pos.x.fixed, 4587520));
    SELF(Actor)->timer       = 32;
    SELF(Actor)->header.step += 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
}

/* func_801F7BA8 */
MATCH void Scene_AdvanceTrailSweep(void) {
    Actor* work;
    u8     timer;

    work  = SELF(Actor);
    timer = work->timer - 1;
    work->pos.y.fixed += TO_COORD(1);
    work->timer = timer;
    if (timer == 0) {
        SELF(Actor)->timer       = 16;
        SELF(Actor)->header.step = SELF(Actor)->header.step + 1;
    }
}

/* func_801F7C08 */
MATCH void Scene_ResetTrailSweep(void) {
    if (--SELF(Actor)->timer == 0) {
        SELF(Actor)->pos.x.fixed = 6553600;
        SELF(Actor)->pos.y.fixed = 7733248;
        SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(SELF(Actor)->pos.x.fixed, 7733248));
        SELF(Actor)->timer       = 32;
        SELF(Actor)->header.step += 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
    }
}

/* func_801F7C98 */
MATCH void Scene_RetractTrailSweep(void) {
    Actor* work;
    u8     timer;

    work  = SELF(Actor);
    timer = work->timer - 1;
    work->pos.y.fixed -= TO_COORD(1);
    work->timer = timer;
    if (timer == 0) {
        SELF(Actor)->timer       = 128;
        SELF(Actor)->header.step = SELF(Actor)->header.step + 1;
    }
}

/* func_801F7CF8 */
MATCH void Scene_HoldTrailSweep(void) {
    u8 timer;

    timer              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = timer;
    if (timer == 0) {
        SELF(Actor)->timer       = 8;
        SELF(Actor)->header.step = SELF(Actor)->header.step + 1;
    }
}

/* func_801F7D54 */
MATCH void Scene_FadeTrailSweep(void) {
    u8 timer;

    D_800E4C1E -= 0x18;
    timer              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = timer;
    if (timer == 0) {
        Actor_Clear();
    }
}

/* func_801F7DAC */
MATCH static AreaSprite* Scene_BillboardFindFree(void) {
    u8* p;
    u8  i;

    p = (u8*)SCENE_BILLBOARDS;
    for (i = 0; i < 64; i++) {
        if (p[SCRATCH_ROW_OFFSET] == 0) {
            return (AreaSprite*)p;
        }
        p += SCRATCH_ROW_STRIDE;
    }
    return NULL;
}

/* func_801F7DE8 */
MATCH static void Scene_BillboardsClear(void) {
    s32 index;
    s8* cell;

    cell  = (s8*)SCENE_BILLBOARDS;
    index = 0;
    do {
        *cell = 0;
        index += 1;
        cell += 0x28;
    } while ((index & BYTE_MASK) < 0x40U);
}

/* steps the fade phase of each active billboard, draws it and moves it; returns 1 when none is active */
/* func_801F7E14 */
MATCH static s32 Scene_BillboardsRun(void) {
    Scena08Billboard* billboard;
    VECTOR            pos;
    MATRIX            camera;
    s32               drawn;
    u8                i;

    GFX_ADD_DRAW_MODE(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x2C0, 0x100) & HALF_MASK);
    Camera_SetMatrix(&camera);
    drawn     = 1;
    billboard = SCENE_BILLBOARDS;
    for (i = 0; i < 0x40; billboard++, i++) {
        if (billboard->unk_00[0] != 0) {
            drawn = 0;
            switch (billboard->unk_00[2]) {
                case 0:
                    billboard->unk_00[1] = 8;
                    billboard->shade     = 0;
                    billboard->size      = 0;
                    billboard->unk_00[2]++;
                    break;
                case 1:
                    billboard->shade += 8;
                    if (billboard->unk_00[1] == 0) {
                        billboard->unk_00[1] = 0x10;
                        billboard->unk_00[2]++;
                    }
                    break;
                case 2:
                    if (billboard->unk_00[1] == 0) {
                        billboard->unk_00[1] = 8;
                        billboard->unk_00[2]++;
                    }
                    break;
                case 3:
                    billboard->shade -= 8;
                    if (billboard->unk_00[1] == 0) {
                        billboard->unk_00[0] = 0;
                    }
                    break;
            }
            pos = billboard->pos;
            pos.vz <<= 8;
            Scene_DrawRedBillboard(billboard);
            billboard->pos.vx += ((VECTOR*)billboard->unk_14)->vx;
            billboard->pos.vy += ((VECTOR*)billboard->unk_14)->vy;
            billboard->pos.vz += ((VECTOR*)billboard->unk_14)->vz;
            ((VECTOR*)billboard->unk_14)->vz += 0x200;
            billboard->size += 0x200;
            billboard->unk_00[1]--;
        }
    }
    return drawn;
}

/* func_801F802C */
MATCH static void Scene_BillboardSpawn(void) {
    AreaSprite* work;
    u32         angle;

    work = Scene_BillboardFindFree();
    if (work != NULL) {
        work->flags    = 1;
        work->count    = 0;
        work->origin.x = SELF(Actor)->pos.x.fixed;
        work->origin.y = SELF(Actor)->pos.y.fixed;
        work->origin.z = SELF(Actor)->pos.z.fixed >> 8;
        angle          = (u32)rsin(SELF(Actor)->vel.x) >> 4;
        if (SELF(Actor)->vars[3] == 7) {
            angle = (u16)angle;
            angle += ANGLE_180;
        } else {
            angle = (u16)angle;
            angle += ANGLE_90;
        }
        setVector(&work->normal, rcos(angle) * 3, rsin(angle) * 3, 0);
    }
}

/* func_801F8108 */
MATCH static void Scene_CaptureRippleVRAM(s32 x, s32 y) {
    RECT rect;
    s32  width;
    s32  height;
    s32  frame_y;

    width   = 64;
    height  = 128;
    rect.x  = x - 64;
    frame_y = g_GfxBufferIndex * SCREEN_HEIGHT - 64;
    rect.y  = y + frame_y;
    setWH(&rect, width, height);
    SetDrawMove(GFX_CURSOR(DR_MOVE), &rect, 832, 256);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(DR_MOVE));

    rect.x  = x;
    frame_y = g_GfxBufferIndex * SCREEN_HEIGHT - 64;
    rect.y  = y + frame_y;
    setWH(&rect, width, height);
    SetDrawMove(GFX_CURSOR(DR_MOVE), &rect, 832, 384);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(DR_MOVE));
}

/* func_801F81F4 */
MATCH static void Scene_PushRippleWave(u16 value) {
    s32 count;
    s32 index;

    count = 64;
    do {
        index = count & BYTE_MASK;
        count -= 1;
        g_SceneRippleWaves[index] = g_SceneRippleWaves[index - 1];
    } while (count & BYTE_MASK);
    g_SceneRippleWaves[0] = value;
}

/* func_801F823C */
MATCH static void Scene_DrawRippleOrb(s16 x, s16 y, s16 height, s16 width) {
    POLY_GT4* prim;
    s16       row;
    s32       half;
    s32       skew;
    u8        i;

    row = height - 1;
    for (i = 0; i < height * 2; i++) {
        half = SquareRoot0(height * height - row * row);
        skew = (width * rsin(g_SceneRippleWaves[i])) >> 12;
        prim = (POLY_GT4*)g_GfxPrimCursor;
        row--;
        SetPolyGT4(prim);
        SetSemiTrans(prim, 0);
        setXYWH(prim, x - half + skew, i + (y - height), half, 1);
        setUV4(prim, 0x40 - half, i - (height - 0x40), 0x40, i - (height - 0x40), 0x40 - half, i + 0x40 - height + 1,
               0x40, i + 0x40 - height + 1);
        prim->tpage = GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_HALF, 0x340, 0x100);
        prim->g0    = 0x40;
        prim->r0    = 0x40;
        prim->b0    = 0x80;
        prim->b1    = 0x60;
        prim->g1    = 0x60;
        prim->r1    = 0x60;
        prim->g2    = 0x40;
        prim->r2    = 0x40;
        prim->b2    = 0x80;
        prim->b3    = 0x60;
        prim->g3    = 0x60;
        prim->r3    = 0x60;
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_GT4));

        prim = (POLY_GT4*)g_GfxPrimCursor;
        SetPolyGT4(prim);
        SetSemiTrans(prim, 0);
        setXYWH(prim, x + skew, i + (y - height), half, 1);
        setUV4(prim, 0, i + 0x40 - height - 0x80, half, i + 0x40 - height - 0x80, 0, i + 0x40 - height - 0x7F, half,
               i + 0x40 - height - 0x7F);
        prim->tpage = GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_HALF, 0x340, 0x100);
        prim->b0    = 0x60;
        prim->g0    = 0x60;
        prim->r0    = 0x60;
        prim->r1    = 0x80;
        prim->b1    = 0x40;
        prim->g1    = 0x40;
        prim->b2    = 0x60;
        prim->g2    = 0x60;
        prim->r2    = 0x60;
        prim->r3    = 0x80;
        prim->b3    = 0x40;
        prim->g3    = 0x40;
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_GT4));
    }
}

/* func_801F8534 */
MATCH static void Scene_StepRippleOrb(void) {
    s32     point[3];
    DVECTOR sxy;
    u8      camera[0x20];
    u16     screen_y;

    Camera_SetMatrix(camera);
    point[0] = SELF(Actor)->pos.x.fixed;
    point[1] = SELF(Actor)->pos.y.fixed;
    point[2] = SELF(Actor)->pos.z.fixed;
    Camera_ProjectPoint(point, &sxy);
    SELF(Actor)->screen_x = sxy.vx;
    screen_y              = sxy.vy;
    SELF(Actor)->screen_y = screen_y;
    Scene_CaptureRippleVRAM((s16)SELF(Actor)->screen_x, (s16)screen_y);
    Scene_PushRippleWave(SELF(Actor)->script_pc);
    Scene_DrawRippleOrb((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y, (s16)SELF(Actor)->sort_key,
                        (s16)SELF(Actor)->script_section);
}

/* Draw a 16-slice disc of blended quads around (x, y); the colours keep retail's store order, which setRGB0..3 change. */
/* func_801F85F0 */
MATCH static void Scene_DrawRippleDisc(s16 x, s16 y, s16 radius) {
    POLY_GT4* prim;
    u16       angle;
    s32       a;
    s32       b;
    u8        count;

    count = 0;
    angle = 0xFC00;
    do {
        prim = GFX_CURSOR(POLY_GT4);
        SetPolyGT4(prim);
        SetSemiTrans(prim, 0);
        a        = angle;
        prim->x0 = x - FIXED_MUL(radius, rcos(a));
        prim->x1 = x;
        b        = (u16)(angle + 128);
        prim->y0 = prim->y1 = y + FIXED_MUL(radius, rsin(a));
        prim->x2            = x - FIXED_MUL(radius, rcos(b));
        prim->x3            = x;
        prim->y2 = prim->y3 = y + FIXED_MUL(radius, rsin(b));
        prim->u0            = 63 - ((rcos(a) << 5) >> 12);
        prim->u1            = 63;
        prim->v0 = prim->v1 = 64 + ((rsin(a) << 5) >> 12);
        prim->u2            = 63 - ((rcos(b) << 5) >> 12);
        prim->u3            = 63;
        prim->v2 = prim->v3 = 64 + ((rsin(b) << 5) >> 12);
        prim->b0            = 0x80;
        prim->g0            = 0x40;
        prim->r0            = 0x40;
        prim->b1            = 0x60;
        prim->g1            = 0x60;
        prim->r1            = 0x60;
        prim->g2            = 0x40;
        prim->r2            = 0x40;
        prim->b2            = 0x80;
        prim->b3            = 0x60;
        prim->g3            = 0x60;
        prim->r3            = 0x60;
        setTPage(prim, TPAGE_DEPTH_15BIT, TPAGE_ABR_HALF, 0x340, 0x100);
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_GT4));

        prim = GFX_CURSOR(POLY_GT4);
        SetPolyGT4(prim);
        SetSemiTrans(prim, 0);
        prim->x0 = x;
        prim->x1 = x + FIXED_MUL(radius, rcos(a));
        prim->y0 = prim->y1 = y + FIXED_MUL(radius, rsin(a));
        prim->x2            = x;
        prim->x3            = x + FIXED_MUL(radius, rcos(b));
        prim->y2 = prim->y3 = y + FIXED_MUL(radius, rsin(b));
        count += 1;
        angle += 128;
        prim->u0 = 0;
        prim->u1 = (rcos(a) << 5) >> 12;
        prim->v0 = prim->v1 = ((rsin(a) << 5) >> 12) - 64;
        prim->u2            = 0;
        prim->u3            = (rcos(b) << 5) >> 12;
        prim->v2 = prim->v3 = ((rsin(b) << 5) >> 12) - 64;
        prim->b0            = 0x60;
        prim->g0            = 0x60;
        prim->r0            = 0x60;
        prim->b1            = 0x40;
        prim->g1            = 0x40;
        prim->r1            = 0x80;
        prim->b2            = 0x60;
        prim->g2            = 0x60;
        prim->r2            = 0x60;
        prim->r3            = 0x80;
        prim->b3            = 0x40;
        prim->g3            = 0x40;
        setTPage(prim, TPAGE_DEPTH_15BIT, TPAGE_ABR_HALF, 0x340, 0x100);
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_GT4));
    } while (count < 16);
}

/* Shared code, placed here for link order. */
#include "shared/GFX_DrawProjectedDisc.inc.c"

/* func_801F8964 */
MATCH static void Scene_SparkDraw(FallingSpark* spark) {
    GFX_DRAW_PROJECTED_DISC(&spark->pos.vx, spark->header.shade, 0x20, 1);
}

/* func_801F8AE8 */
MATCH static void Scene_SparkPoolClear(void) {
    s32           index;
    FallingSpark* spark;

    spark = AREA_FALLING_SPARKS;
    index = 0;
    do {
        spark->header.active = 0;
        index += 1;
        spark += 1;
    } while ((index & BYTE_MASK) < SCENA08_SPARK_COUNT);
}

/* func_801F8B14 */
MATCH static FallingSpark* Scene_SparkFindFree(void) {
    FallingSpark* spark;
    u8            i;

    spark = AREA_FALLING_SPARKS;
    for (i = 0; i < SCENA08_SPARK_COUNT; i++) {
        if (spark->header.active == 0) {
            return spark;
        }
        spark += 1;
    }
    return NULL;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_InitSpark.inc.c"

/* func_801F8BF8 */
MATCH static u8 Scene_SparksUpdate(void) {
    u8            i;
    s32           live;
    FallingSpark* spark;
    u8            buffer[0x20];

    live = 0;
    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    Camera_SetMatrix(buffer);
    spark = AREA_FALLING_SPARKS;
    for (i = 0; i < SCENA08_SPARK_COUNT; i += 1, spark += 1) {
        if (spark->header.active != 0) {
            g_SceneAdultSparkSteps[spark->header.type](spark);
            live = 1;
            Scene_SparkDraw(spark);
        }
    }
    return live;
}

/* func_801F8CDC */
MATCH void Scene_SparkStepGlow(FallingSpark* spark) {
    u8 life;

    life = spark->header.life - 1;
    spark->header.shade += 6;
    spark->header.life = life;
    if (life == 0) {
        spark->header.life = spark->life_reload;
        spark->header.type += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Actor_Wait.inc.c"

/* func_801F8D4C */
MATCH void Scene_SparkStepFly(FallingSpark* spark) {
    u8  life;
    s32 speed;

    life               = spark->header.life - 1;
    speed              = spark->speed + TO_COORD(4);
    spark->header.life = life;
    spark->speed       = speed;
    spark->pos.vz += speed;
    spark->header.shade += 6;
    if (life == 0) {
        spark->header.active = 0;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Trail_Run.inc.c"

/* func_801F95D4 */
MATCH static void Scene_UpdateActorMode_801F95D4(void) {
    SYS_DISPATCH_TASK(g_SceneVignetteModes, mode, g_Self);
}

/* func_801F9618 */
MATCH void Scene_HoldMineVignette(void) {
    Scene_DrawMineVignette();
    /* kept: the LOHU halfword compare matches retail; the plain u16 lvalue adds four bytes. */
    if (g_GameAreaId != AREA_ID_DAUNA_MINE_WORKER) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F9668 */
MATCH void Scene_ClearActor(void) {
    Actor_Clear();
}

/* Draw the 16 semi-transparent segments of a screen-sized ellipse ring, dark at the inner edge and bright at the outer. */
/* func_801F9688 */
MATCH static void Scene_DrawMineVignette(void) {
    DVECTOR  inner;
    DVECTOR  outer;
    POLY_G4* prim;
    s32      angle;
    u8       i;

    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, 256) & HALF_MASK);
    inner.vx = 240;
    inner.vy = SCREEN_HALF_HEIGHT;
    outer.vx = 400;
    outer.vy = SCREEN_HALF_HEIGHT;
    angle    = 0;
    i        = 0;
    do {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY2(prim, inner.vx, inner.vy, outer.vx, outer.vy);
        angle += 0x100;
        inner.vx = SCREEN_HALF_WIDTH + FIXED_MUL(rcos((u16)angle), 80);
        inner.vy = SCREEN_HALF_HEIGHT + FIXED_MUL(rsin((u16)angle), 60);
        outer.vx = SCREEN_HALF_WIDTH + FIXED_MUL(rcos((u16)angle), 240);
        outer.vy = SCREEN_HALF_HEIGHT + FIXED_MUL(rsin((u16)angle), 180);
        prim->x2 = inner.vx;
        prim->y2 = inner.vy;
        prim->x3 = outer.vx;
        prim->y3 = outer.vy;
        setRGB0(prim, 0, 0, 0);
        setRGB1(prim, 255, 255, 255);
        setRGB2(prim, 0, 0, 0);
        setRGB3(prim, 255, 255, 255);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
        i++;
    } while (i < 16);
}

/* func_801F986C */
MATCH static void Scene_UpdateActorMode_801F986C(void) {
    SYS_DISPATCH_TASK(g_SceneShadowLeapModes, mode, g_Self);
}

/* Stores 60 in timer and increments mode of the current task. */
/* func_801F98B0 */
MATCH void Scene_WaitShadowLeap(void) {
    SELF(Actor)->timer = 60;
    SELF(Actor)->header.mode++;
}

/* func_801F98E0 */
MATCH void Scene_StartShadowArc(void) {
    if (--SELF(Actor)->timer == 0) {
        SELF(Actor)->pos.x.fixed = 5308416;
        SELF(Actor)->pos.y.fixed = 4325376;
        SELF(Actor)->pos.z.fixed = 0x2C00000;
        SELF(Actor)->vel.z       = 8388608;
        SELF(Actor)->header.mode += 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x03));
    }
}

/* func_801F995C */
MATCH void Scene_StepShadowWest(void) {
    SELF(Actor)->pos.x.fixed -= COORD_ONE;
    SELF(Actor)->pos.z.fixed += SELF(Actor)->vel.z;
    SELF(Actor)->vel.z -= 2097152;
    Scene_DrawShadowDisc(&SELF(Actor)->pos, 0x20, 8, 0);
    if (SELF(Actor)->pos.x.fixed == 0x490000) {
        SELF(Actor)->vel.x = 14563;
        SELF(Actor)->vel.y = 65536;
        SELF(Actor)->vel.z = 12116878;
        SELF(Actor)->header.mode += 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    }
}

/* func_801F9A10 */
MATCH void Scene_StepShadowSouth(void) {
    SELF(Actor)->pos.x.fixed += SELF(Actor)->vel.x;
    SELF(Actor)->pos.y.fixed += SELF(Actor)->vel.y;
    SELF(Actor)->pos.z.fixed += SELF(Actor)->vel.z;
    SELF(Actor)->vel.z -= 2097152;
    Scene_DrawShadowDisc(&SELF(Actor)->pos, 0x20, 8, 0);
    if (SELF(Actor)->pos.y.fixed == 0x4B0000) {
        SELF(Actor)->timer = 60;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F9AC0 */
MATCH void Scene_StartShadowExit(void) {
    if (--SELF(Actor)->timer == 0) {
        SELF(Actor)->pos.x.fixed = 4915200;
        SELF(Actor)->pos.y.fixed = 4915200;
        SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(SELF(Actor)->pos.x.fixed, 4915200));
        SELF(Actor)->vel.x       = 0xFFFF4925;
        SELF(Actor)->vel.y       = 0xFFFF0000;
        SELF(Actor)->vel.z       = 4993220;
        SELF(Actor)->header.mode += 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x03));
    }
}

/* func_801F9B68 */
MATCH void Scene_StepShadowExit(void) {
    SELF(Actor)->pos.x.fixed += SELF(Actor)->vel.x;
    SELF(Actor)->pos.y.fixed += SELF(Actor)->vel.y;
    SELF(Actor)->pos.z.fixed += SELF(Actor)->vel.z;
    SELF(Actor)->vel.z -= 1048576;
    Scene_DrawShadowDisc(&SELF(Actor)->pos, 0x20, 8, 0);
    if (SELF(Actor)->pos.y.fixed == 0x360000) {
        Actor_Clear();
    }
}

/* func_801F9C00 */
MATCH void Scene_StartFarmShadow(void) {
    Actor* work;

    work              = SELF(Actor);
    work->pos.x.fixed = TO_COORD(39);
    work->pos.y.fixed = TO_COORD(8);
    work->pos.z.fixed = TO_COORD(2048);
    work->vel.z       = 0;
    work->header.mode += 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
}

/* func_801F9C58 */
MATCH void Scene_StepFarmShadow(void) {
    SELF(Actor)->pos.y.fixed += COORD_ONE;
    SELF(Actor)->pos.z.fixed += SELF(Actor)->vel.z;
    SELF(Actor)->vel.z -= 2097152;
    Scene_DrawShadowDisc(&SELF(Actor)->pos, 0x20, 8, 0);
    if (SELF(Actor)->pos.x.fixed == 0xF0000) {
        Actor_Clear();
    }
}

/* func_801F9CE0 */
MATCH void Scene_StartMikbaShadow(void) {
    Actor* work;

    work              = SELF(Actor);
    work->pos.x.fixed = TO_COORD(25);
    work->pos.y.fixed = TO_COORD(15);
    work->pos.z.fixed = TO_COORD(1536);
    work->vel.z       = 0;
    work->header.mode += 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 10));
}

/* func_801F9D30 */
MATCH void Scene_StepMikbaShadow(void) {
    SELF(Actor)->pos.y.fixed += COORD_ONE;
    SELF(Actor)->pos.z.fixed += SELF(Actor)->vel.z;
    SELF(Actor)->vel.z -= 2097152;
    Scene_DrawShadowDisc(&SELF(Actor)->pos, 0x20, 8, 4);
    if (SELF(Actor)->pos.y.fixed > 0x18FFFF) {
        Actor_Clear();
    }
}

/* func_801F9DBC */
MATCH static void Scene_UpdateActorMode_801F9DBC(void) {
    SYS_DISPATCH_TASK(g_SceneSlashLineModes, mode, g_Self);
}

/* func_801F9E00 */
MATCH void Scene_InitSlashLine(void) {
    Actor* work;
    u8     mode;

    work              = SELF(Actor);
    mode              = work->header.mode + 1;
    work->pos.x.fixed = TO_COORD(25) + COORD_HALF;
    work->pos.y.fixed = TO_COORD(25) + COORD_HALF;
    work->pos.z.fixed = TO_COORD(1024);
    work->vel.x       = work->pos.x.fixed + TO_COORD(4);
    work->vel.y       = work->pos.y.fixed;
    work->vel.z       = work->pos.z.fixed;
    work->header.mode = mode;
}

/* func_801F9E50 */
MATCH void Scene_SweepSlashLine(void) {
    SELF(Actor)->pos.x.fixed -= TO_COORD(2);
    SELF(Actor)->vel.x -= TO_COORD(2);
    Scene_DrawSlashLine(&SELF(Actor)->pos, &SELF(Actor)->vel.x);
    if (SELF(Actor)->pos.x.fixed == 0x98000) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F9EC4 */
MATCH void Scene_CloseSlashLine(void) {
    SELF(Actor)->vel.x -= TO_COORD(2);
    Scene_DrawSlashLine(&SELF(Actor)->pos, &SELF(Actor)->vel.x);
    if (SELF(Actor)->vel.x == 622592) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F9F2C */
MATCH void Scene_StepAdvanceActorMode(void) {
    Scene_AdvanceActorMode();
}

/* func_801F9F4C */
MATCH void Scene_EndSlashLine(void) {
    Scene_AdvanceActorMode();
}

/* func_801F9F6C */
MATCH void Scene_ClearActor_801F9F6C(void) {
    Actor_Clear();
}

/* Draws a dark half-transparent disc of line rows at the position, each row shifted by a random wobble. */
/* func_801F9F8C */
MATCH static void Scene_DrawShadowDisc(WorldPos* pos, s32 unused, s16 jitter, s32 layer) {
    LINE_F2* line;
    DVECTOR  screen;
    DVECTOR  size;
    DVECTOR  scale;
    MATRIX   camera;
    s32      angle;
    s16      i;
    s32      depth;
    s32      root;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, 0x100) & HALF_MASK,
                NULL);
    {
        Coord cell_x = {pos->x.fixed};
        Coord cell_y = {pos->y.fixed};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, (s8)layer, sizeof(DR_MODE));
    }
    Camera_SetMatrix(&camera);
    Camera_ProjectPoint(&pos->x.fixed, &screen);
    size.vx = size.vy = 0x50;
    Game_ProjectWorldPoint(pos, &size, &scale);
    angle = RANDOM_MASK(ANGLE_MASK);
    depth = layer;
    for (i = -scale.vx; i <= scale.vx; i++) {
        root = SquareRoot0((scale.vx * scale.vx) - (i * i));
        line = GFX_CURSOR(LINE_F2);
        SetLineF2(line);
        PSX_SET_SEMI_TRANSPARENT(line);
        line->x0 = jitter + (screen.vx + FIXED_MUL(rsin((u16)angle), 16)) - root;
        line->x1 = root + (jitter + (screen.vx + FIXED_MUL(rsin((u16)angle), 16)));
        line->y0 = line->y1 = screen.vy + i;
        setRGB0(line, 0, 0, 0);
        {
            Coord cell_x = {pos->x.fixed};
            Coord cell_y = {pos->y.fixed};

            Area_CellAddPrim(cell_x.fixed, cell_y.fixed, (s8)depth, sizeof(LINE_F2));
        }
        jitter = -jitter;
        angle += RANDOM_MASK(0xFF);
    }
}

/* func_801FA19C */
MATCH static void Scene_DrawSlashLine(WorldPos* pos, s32* vx) {
    LINE_G2* prim;
    DVECTOR  xy;
    MATRIX   camera;

    GFX_ADD_DRAW_MODE(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, 256));
    prim = GFX_CURSOR(LINE_G2);
    SetLineG2(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    Camera_SetMatrix(&camera);
    Camera_ProjectPoint(&pos->x.fixed, &xy);
    setXY0(prim, xy.vx, xy.vy);
    Camera_ProjectPoint(vx, &xy);
    prim->x1 = xy.vx;
    prim->y1 = xy.vy;
    setRGB0(prim, 64, 64, 64);
    setRGB1(prim, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_G2));
}

/* func_801FA294 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RunFrame.inc.c"

/* func_801FA2D0 */
MATCH void Scene_ModeStart(void) {
    g_SaveData.scene_flag_rows[SCENARIO_ADULT_DAUNA][0] = 0;
    g_ScriptVarsWord                                    = 0;
    g_ScenarioMode                                      = 1;
    Party_RebuildAllStats();
    Scene_ReplacePassportWithOldPassport();
    SYS_SetFlag(g_SaveData.scene_event_flags, 67);
}

/* func_801FA32C */
MATCH static void Party_RebuildAllStats(void) {
    u8 i;

    for (i = 0; i < CHAR_INDEX_COUNT; i++) {
        g_SaveData.characters[i].party_flags |= PARTY_FLAG_JOINED;
    }
    Char_RebuildPartyStats();
    for (i = 1; i < CHAR_INDEX_COUNT; i++) {
        g_SaveData.characters[i].party_flags &= ~PARTY_FLAG_JOINED;
    }
}

/* starts the scene events of the area and cell the party enters */
/* func_801FA3E4 */
MATCH void Scene_ModeEnterArea(void) {
    u8  i;
    u8  slot;
    u8* flags;

    if (g_GameAreaId == AREA_ID_MCNEIL && g_GameCellType == 0 && !SYS_TestFlag(g_SceneFlags, 10)) {
        SYS_SetFlag(g_SceneFlags, 10);
        Scene_RunScenario(3);
        Scene_SetupParty(5);
    }
    if (g_GameAreaId == AREA_ID_DAUNA_MINE_ADULT) {
        if (g_GameCellType == 2 && !SYS_TestFlag(g_SceneFlags, 6)) {
            Game_SetScriptActive();
            Scene_SetupParty(3);
            Area_ScrollAdvance(
                Area_HeightSample(g_AreaScrollTargetX = TO_COORD_HALF(81), g_AreaScrollTargetY = TO_COORD_HALF(30)));
            Area_InitMapRenderer();
            g_Actors[0].header.mode  = 4;
            g_Actors[0].script_index = 13;
            g_Actors[1].script_index = 14;
            g_Actors[1].header.mode  = 4;
            g_ScenarioState.step     = 4;
            g_ScenarioState.sub_step = 10;
        }
    }
    if (g_GameAreaId == AREA_ID_DAUNA_MINE_WORKER && SYS_TestFlag(g_SceneFlags, 6) && !SYS_TestFlag(g_SceneFlags, 7)) {
        slot                        = Actor_FindFreeSpawned();
        g_ScratchPad.cells.bytes[0] = slot;
        g_AreaCameraAngle.vx        = -0x23C;
        if (slot != GAME_NONE) {
            g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x302;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0xFF;
        }
    }
    if (g_GameAreaId == AREA_ID_CEDAR_WOODS_BUNYAN) {
        if (!SYS_TestFlag(g_SceneFlags, 14)) {
            Scene_RunScenario(3);
            flags = &g_Game.members[1].header.flags;
            *flags |= 0x40;
        }
    }
    if (g_GameAreaId == AREA_ID_CEDAR_WOODS_HOUSE_AFTER_BALIO_SUNDER && !SYS_TestFlag(g_SceneFlags, 12) &&
        SYS_TestFlag(g_SceneFlags, 11)) {
        Game_SetScriptActive();
        g_AreaDrawFlags          = 0;
        g_ScenarioState.step     = 8;
        g_ScenarioState.sub_step = 0;
        g_SceneSavedFacing       = g_Game.members[0].facing;
        g_SceneSavedPosX         = g_Game.members[0].pos.x.fixed;
        g_SceneSavedPosY         = g_Game.members[0].pos.y.fixed;
    }
    if (g_GameAreaId == AREA_ID_MCNEIL_MANOR_AREA) {
        if (SYS_TestFlag(g_SceneFlags, 14) && !SYS_TestFlag(g_SceneFlags, 15)) {
            Game_SetScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 9;
            g_ScenarioState.sub_step = 0;
            Scene_RunScenario(4);
            Scene_SetupParty(10);
        }
    }
    if (g_GameAreaId == AREA_ID_YRAAL_ROAD && !SYS_TestFlag(g_SceneFlags, 23)) {
        i = 0;
        do {
            Area_CellSetCode(i + 26, 24, 16);
            i++;
        } while (i < 11);
    }
    if (g_GameAreaId == AREA_ID_SYN_CITY && g_GameCellType == 0) {
        g_ScriptVars[3] = 0;
        if (SYS_TestFlag(g_SceneFlags, 15)) {
            if (!SYS_TestFlag(g_SceneFlags, 17)) {
                SND_BGMRequest(0x74);
                while (!EMI_IsReady()) {
                    SYS_ThreadWait(1);
                }
                Scene_SetupParty(0);
                Area_ScrollAdvance(
                    Area_HeightSample(g_AreaScrollTargetX = TO_COORD_HALF(41), g_AreaScrollTargetY = TO_COORD(13)));
                Area_InitMapRenderer();
                SYS_SetFlag(g_SceneFlags, 17);
            }
            if (SYS_TestFlag(g_SceneFlags, 19) && !SYS_TestFlag(g_SceneFlags, 20)) {
                Game_SetScriptActive();
                Scene_SetupParty(2);
                Area_ScrollAdvance(
                    Area_HeightSample(g_AreaScrollTargetX = TO_COORD_HALF(10), g_AreaScrollTargetY = TO_COORD(20)));
                Area_InitMapRenderer();
                /* Retail uses the low byte of the flags address as the index. Dropping 20 from a2 moves the branch at +0x478. */
                FAKE_CALL_WITH_EXTRA(SYS_SetFlag, 20, g_SceneFlags, PSX_GUEST_ADDR(g_SceneFlags));
                g_ScenarioState.step     = 10;
                g_ScenarioState.sub_step = 10;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_DAUNA_MINE_GARR) {
        if (g_GameCellType == 5) {
            if (!SYS_TestFlag(g_SceneFlags, 0)) {
                Game_SetScriptActive();
                g_AreaDrawFlags = 0;
                Scene_SetupParty(0);
                g_ScenarioState.step     = 1;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.timer    = 150;
            }
        }
        if (g_GameCellType == 1) {
            if (!SYS_TestFlag(g_SceneFlags, 0)) {
                Scene_SetupParty(1);
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            } else if (!SYS_TestFlag(g_SceneFlags, 1)) {
                Scene_RunScenario(1);
                Scene_SetupParty(2);
                g_AreaDrawFlags = 0;
            }
        }
        if (g_GameCellType == 0 && !SYS_TestFlag(g_SceneFlags, 2)) {
            Scene_RunScenario(2);
            Scene_SetupParty(3);
            SYS_SetFlag(g_SceneFlags, 2);
            g_GameFlags &= 0xFFDF;
        }
    }
    g_ScenarioMode = 2;
}

/* func_801FAB5C */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801FAB98 */
MATCH void Scene_ModeIdle(void) {
}

/* func_801FABA0 */
MATCH void Scene_RunAdultAwakening(void) {
    SpawnedActor* actor;
    SpawnedActor* spawned;
    u8*           character;
    u8            slot;
    u8            index;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            SND_BGMStart(0x2B, BGM_CUE_LEVEL_DEFAULT, 0x40);
            g_ScenarioState.timer    = 0x3C;
            g_ScenarioState.sub_step = 1;
            /* fallthrough */
        case 1:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_ScenarioState.timer    = 0;
            g_ScenarioState.sub_step = 2;
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScriptVars[0]          = 1;
            break;
        case 2:
            if (g_ScriptVars[0] != 4) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if (slot != GAME_NONE) {
                actor               = &g_SpawnedActors[slot];
                actor->pos.x.fixed  = TO_COORD(0x8E);
                actor->header.flags = ACTOR_FLAG_IN_USE;
                actor->type         = 0x52;
                actor->header.mode  = 0;
                actor->pos.y.fixed  = TO_COORD(0x55);
                actor->pos.z.fixed  = TO_COORD(Area_HeightSample(actor->pos.x.fixed, TO_COORD(0x55)));
            }
            g_ScenarioState.timer    = 0x3C;
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (g_ScriptVars[0] != 7) {
                break;
            }
            index                       = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = index;
            if (index != GAME_NONE) {
                spawned               = &g_SpawnedActors[index];
                spawned->header.flags = ACTOR_FLAG_IN_USE;
                spawned->type         = 0x52;
                spawned->header.mode  = 1;
            }
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (g_ScriptVars[0] != 0x10) {
                break;
            }
            UI_ModeSet(UI_MODE_SLOW_FADE_OUT);
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags       = 0;
            g_ScenarioState.timer = 0x40;
            /* FAKE: a writable table read keeps the slot load below the two stores, as retail has it. */
            SND_StartDecrescendo(g_SelectionSepSlots[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE],
                                 g_SelectionSequences[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE], BGM_CUE_LEVEL_DEFAULT,
                                 0x40);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            SND_SeqStop(g_SelectionSepSlots[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE],
                        g_SelectionSequences[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE]);
            character                                              = &D_80181B17;
            g_SaveData.characters[*character].character_id         = CHAR_ID_RYU_ADULT;
            g_SaveData.characters[*character].base.surprise_chance = 0x37;
            g_SaveData.characters[*character].base.evasion         = 8;
            g_SaveData.characters[*character].base.accuracy        = 0x64;
            g_SaveData.characters[D_80181B18].character_id         = CHAR_ID_NINA_ADULT;
            g_SaveData.characters[D_80181B18].base.evasion         = 0xC;
            Scene_RunScenario(0);
            Game_RequestAreaChange(AREA_ID_DAUNA_MINE_GARR, TO_COORD(101), TO_COORD(8), FACING_UP);
            g_GamePrevSelection      = GAME_NONE;
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            if (g_ScriptVars[0] != 0x16) {
                break;
            }
            Game_RequestAreaChange(AREA_ID_DAUNA_MINE_GARR, TO_COORD(100), TO_COORD(18), FACING_UP);
            g_GamePrevSelection = GAME_NONE;
            SYS_SetFlag(g_SceneFlags, 0);
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.timer    = 0x1E;
            g_ScenarioState.sub_step = 9;
            break;
        case 9:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScenarioState.sub_step = 0xA;
            break;
        case 10:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScriptVars[0]          = 0x17;
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            if (g_ScriptVars[0] != 0x1D) {
                break;
            }
            Game_RequestAreaChange(AREA_ID_DAUNA_MINE_GARR, TO_COORD(100), TO_COORD(20), FACING_DOWN);
            SYS_SetFlag(g_SceneFlags, 1);
            g_ScenarioState.sub_step = 0xC;
            g_GameFlags |= 0x20;
            break;
        case 12:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* func_801FB168 */
MATCH void Scene_EnterDaunaMine(void) {
    u8* step;

    step = &g_ScenarioState.sub_step;
    switch (*step) {
        case 0:
            g_PartyActors[0].script_index  = 3;
            g_PartyActors[0].script_cursor = 0;
            *step                          = 1;
            break;
        case 1:
            if (g_ScriptVars[3] == 0x12) {
                g_ScenarioState.timer = 0x10;
                *step                 = 2;
            }
            break;
        case 2:
            if (g_ScenarioState.timer-- == 0) {
                SYS_SetFlag(g_SceneFlags, 3);
                g_SaveData.scene_event_timer = 1;
                g_SaveData.scene_event.mode  = SCENE_EVENT_MINE_ENTRY;
                g_SaveData.scene_event.step  = 3;
                g_ScenarioState.step         = 0;
                *step                        = 0;
            }
            break;
    }
}

/* D_801FE964 */
Callback g_SceneFrameHandlers[3] = {Scene_ModeStart, Scene_ModeEnterArea, Scene_ModeRun};
