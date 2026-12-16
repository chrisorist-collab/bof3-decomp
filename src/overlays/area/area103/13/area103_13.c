/* area103: one source file; the bytes show no boundary inside this image. */
#include "area103_13.h"

static void Area_ZubloInitSpirals(void);

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(103);

static void Area_ZubloDrawRing(void);

static void Area_ZubloDrawGlow(s32* pos, s16 radius, u8 center_shade, u8 rim_shade);
static void Area_ZubloDrawSpiral(AreaSpinEffect* effect);
static void Area_ColumnDraw(s32 steps, s32 radius);
static void Area_ColumnDrawRing(s32 radius);
static u8   Area_FindTaggedPartySlot(void);

/* func_801F2C04 */
MATCH static void Area_ZubloSpiralUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaZubloSpiralModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Area_ZubloSpiralStart(void) {
    Area_ZubloInitSpirals();
    SELF(Actor)->timer   = 128;
    SELF(Actor)->counter = 0;
    SELF(Actor)->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 10));
}

/* func_801F2CB0 */
MATCH static void Area_ZubloSpiralRise(void) {
    Vec3S32         pos;
    MATRIX          matrix;
    AreaSpinEffect* effect;
    u8              i;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    pos.x = SELF(Actor)->pos.x.fixed;
    pos.y = SELF(Actor)->pos.y.fixed;
    pos.z = SELF(Actor)->pos.z.fixed;
    Area_ZubloDrawGlow(&pos.x, SELF(Actor)->counter << 2, 0x80, 0);
    Camera_SetMatrix(&matrix);
    effect = AREA_WORK_AS(AreaSpinEffect);
    for (i = 0; i < 3; i++) {
        Area_ZubloDrawSpiral(effect);
        effect->shade += 4;
        SELF(Actor)->counter++;
        if (SELF(Actor)->counter > 32) {
            SELF(Actor)->counter = 32;
            effect->shade        = 0x80;
        }
        effect->pos.z -= 0x70000;
        effect->angle += 64;
        effect->scale -= 0x18;
        effect++;
    }
    if (!(--SELF(Actor)->timer & BYTE_MASK)) {
        SELF(Actor)->timer = 32;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2E5C */
MATCH static void Area_ZubloSpiralFade(void) {
    Vec3S32 pos;
    /* FAKE: unused frame, 8 bytes between pos and matrix. */
    FAKE_STACK_PADS(s32, 2);
    MATRIX          matrix;
    AreaSpinEffect* effect;
    s32             timer;
    u8              i;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    pos.x = SELF(Actor)->pos.x.fixed;
    pos.y = SELF(Actor)->pos.y.fixed;
    pos.z = SELF(Actor)->pos.z.fixed;
    Area_ZubloDrawGlow(&pos.x, SELF(Actor)->timer << 2, 0x80, 0);
    Camera_SetMatrix(&matrix);
    effect = AREA_WORK_AS(AreaSpinEffect);
    for (i = 0; i < 3; i++) {
        Area_ZubloDrawSpiral(effect);
        effect->angle += 0x40;
        effect->shade -= 8;
        effect++;
    }
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if (!(timer & BYTE_MASK)) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2F98 */
MATCH static void Area_ClearActor(void) {
    Actor_Clear();
}

/* Draws the ribbon trail of one spin row: thirty-two quads from the projected centre point, each
 * edge turned from the segment direction by the accumulated length. */
/* func_801F2FB8 */
MATCH static void Area_ZubloDrawSpiral(AreaSpinEffect* effect) {
    VECTOR   point;
    VECTOR   from;
    VECTOR   edge;
    DVECTOR  screen;
    DVECTOR  screen2;
    POLY_G4* prim;
    s16      angle;
    s16      scale;
    s16      shade;
    s32      length;
    u8       i;
    /* FAKE: retail reserves 8 frame bytes past the screen points that no statement uses; best pure C 28 rows. */
    FAKE_STACK_PADS(u8, 8);

    angle = effect->angle;
    scale = effect->scale;
    shade = effect->shade;
    setVector(&point, effect->pos.x + ((scale * rcos(angle)) >> 4), effect->pos.y + ((scale * rsin(angle)) >> 4),
              effect->pos.z);
    Camera_ProjectPoint((s32*)&point, &screen);
    screen2 = screen;
    length  = 0;
    for (i = 0; i < 0x20; i++) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, screen.vx, screen.vy);
        prim->x1 = screen2.vx;
        prim->y1 = screen2.vy;
        if (shade < 0) {
            shade = 0;
        } else if (shade >= 0x100) {
            shade = 0xFF;
        }
        angle -= 0x20;
        setRGB0(prim, shade, shade, shade);
        setRGB1(prim, shade, shade, shade);
        point.vz += 0x70000;
        from = point;
        scale += 0x18;
        setVector(&point, effect->pos.x + ((scale * rcos(angle)) >> 4), effect->pos.y + ((scale * rsin(angle)) >> 4),
                  effect->pos.z);
        from.vx = point.vx - from.vx;
        from.vy = point.vy - from.vy;
        from.vz = 0;
        length += SquareRoot0(VectorNormal(&from, &from));
        from.vz = from.vx;
        from.vx = -from.vy;
        from.vy = from.vz;
        from.vz = 0;
        setVector(&edge, point.vx + FIXED_MUL((length * rsin(0x40)) / rcos(0x80), from.vx),
                  point.vy + FIXED_MUL((length * rsin(0x40)) / rcos(0x80), from.vy), point.vz);
        Camera_ProjectPoint((s32*)&edge, &screen);
        setVector(&edge, point.vx - FIXED_MUL((length * rsin(0x40)) / rcos(0x80), from.vx),
                  point.vy - FIXED_MUL((length * rsin(0x40)) / rcos(0x80), from.vy), point.vz);
        Camera_ProjectPoint((s32*)&edge, &screen2);
        prim->x2 = screen.vx;
        prim->y2 = screen.vy;
        prim->x3 = screen2.vx;
        prim->y3 = screen2.vy;
        shade -= 4;
        if (shade < 0) {
            shade = 0;
        } else if (shade >= 0x100) {
            shade = 0xFF;
        }
        setRGB2(prim, shade, shade, shade);
        setRGB3(prim, shade, shade, shade);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    }
}

/* func_801F349C */
MATCH static void Area_ZubloInitSpirals(void) {
    AreaSpinEffect* effect = AREA_WORK_AS(AreaSpinEffect);
    u8              i;
    /* FAKE: retail reserves 0x10 frame bytes nothing in the body uses. */
    FAKE_STACK_PADS(u8, 16);

    for (i = 0; i < 3; i++) {
        effect->pos.x = SELF(Actor)->pos.x.fixed;
        effect->pos.y = SELF(Actor)->pos.y.fixed;
        effect->pos.z = SELF(Actor)->pos.z.fixed + 0x03800000;
        effect->angle = (i << 12) / 3;
        effect->scale = 0xC00;
        effect->shade = 0;
        effect++;
    }
}

/* Draw a shaded disc at a world position after setting the camera matrix: the projected centre and
 * radius scale a 32-segment fan. */
/* func_801F352C */
MATCH static void Area_ZubloDrawGlow(s32* pos, s16 radius, u8 center_shade, u8 rim_shade) {
    DVECTOR  screen;
    Pos2     size;
    Vec2U16  projected;
    MATRIX   matrix;
    POLY_G3* packet;
    u16      angle;
    u16      next;
    u16      other;
    s16      screen_radius;
    s32      scale;

    Camera_SetMatrix(&matrix);
    Camera_ProjectPoint(pos, &screen);
    size.vx = radius;
    Game_ProjectWorldPoint(pos, &size, &projected);

    screen_radius = projected.x + (g_FrameCount & 1);
    angle         = 0;
    do {
        packet = GFX_BeginPolyG3(1);
        next   = angle + ONE / 32;
        other  = next & ANGLE_MASK;
        setXY2(packet, screen.vx, screen.vy, (s16)(screen.vx + (FIXED_MUL(screen_radius, rcos(angle)))),
               (s16)(screen.vy + (FIXED_MUL(screen_radius, rsin(angle)))));
        packet->x2 = (s16)(screen.vx + (FIXED_MUL(screen_radius, rcos(other))));
        scale      = rsin(other);
        packet->y2 = (s16)(screen.vy + (FIXED_MUL(screen_radius, scale)));
        setRGB0(packet, center_shade, center_shade, center_shade);
        setRGB1(packet, rim_shade, rim_shade, rim_shade);
        setRGB2(packet, rim_shade, rim_shade, rim_shade);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
        angle = next;
    } while ((u16)angle < ONE);
}

/* func_801F36D4 */
MATCH static void Area_ZubloRingUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaZubloRingModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F3718 */
MATCH static void Area_ZubloRingStart(void) {
    Actor* work = SELF(Actor);
    Actor* work2;
    s32    x = work->pos.x.fixed;
    s32    y = work->pos.y.fixed;
    s32    z = work->pos.z.fixed;

    work->timer = 60;
    work2       = SELF(Actor);
    /* FAKE: indexed stores across gravity and active_flags preserve the coordinate load order. */
    Area_InitZubloRingWork(work, AREA_EFFECT_ACTIVE_WORD);
    work->vel.x   = x;
    work->vel.y   = y;
    work->vel.z   = z;
    work->args[1] = z;
    work2->header.mode++;
    SND_SEPlay(g_AreaZubloRingSoundBankFlags[0] == 0 ? 0x208 : 0x209);
}

/* func_801F37A0 */
MATCH void Area_ZubloRingGrow(void) {
    s32 limit;

    SELF(Actor)->args[1] += 0x1000000;
    limit = SELF(Actor)->vel.z + 0x8000000;
    if (limit < SELF(Actor)->args[1]) {
        SELF(Actor)->args[1] = limit;
    }
    /* FAKE: gravity is s32 but asm accesses offset 0x20 as u16 */
    LOHU(SELF(Actor)->gravity) -= 0x200;
    Area_ZubloDrawRing();
    if (--SELF(Actor)->timer == 0) {
        SELF(Actor)->timer = 16;
        SELF(Actor)->header.mode += 1;
    }
}

#include "overlays/area/shared/Area_ZubloRingFade.inc.c"

/* func_801F3860 */
MATCH static void Area_ZubloRingFade(void) {
    AREA_ZUBLO_RING_FADE(Area_ZubloDrawRing);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_DrawRingColumn.inc.c"

/* func_801F38DC */
MATCH static void Area_ZubloDrawRing(void) {
    VECTOR    org;
    s32       pt[AREA103_PT_COUNT];
    DVECTOR   a;
    DVECTOR   b;
    u8        camera[AREA103_CAMERA_COUNT];
    POLY_FT4* prim;
    u16       angle;

    Camera_SetMatrix(camera);
    angle = (u16)SELF(Actor)->gravity;
    org   = *(VECTOR*)&SELF(Actor)->vel.x;
    pt[0] = org.vx + (rcos(angle) << 5);
    pt[1] = org.vy + (rsin(angle) << 5);
    pt[2] = org.vz - SELF(AreaRingDepthView)->depth;
    if (pt[2] < SELF(Actor)->vel.z) {
        pt[2] = SELF(Actor)->vel.z;
    }
    Camera_ProjectPoint(pt, &a);
    pt[2] = org.vz;
    if (SELF(Actor)->args[1] < pt[2]) {
        pt[2] = SELF(Actor)->args[1];
    }
    Camera_ProjectPoint(pt, &b);
    while (org.vz < SELF(Actor)->args[1] + TO_COORD(256)) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetSemiTrans(prim, 0);
        setXY2(prim, a.vx, a.vy, b.vx, b.vy);
        angle += ONE / 16;
        org.vz += TO_COORD(16);
        pt[0] = org.vx + (rcos(angle) << 5);
        pt[1] = org.vy + (rsin(angle) << 5);
        pt[2] = org.vz - SELF(AreaRingDepthView)->depth;
        if (pt[2] < SELF(Actor)->vel.z) {
            pt[2] = SELF(Actor)->vel.z;
        }
        Camera_ProjectPoint(pt, &a);
        pt[2] = org.vz;
        if (SELF(Actor)->args[1] < pt[2]) {
            pt[2] = SELF(Actor)->args[1];
        }
        Camera_ProjectPoint(pt, &b);
        prim->x2 = a.vx;
        prim->y2 = a.vy;
        prim->x3 = b.vx;
        prim->y3 = b.vy;
        setUV4(prim, 0x7F, 0xBF, 0x7F, 0xA0, 0x60, 0xBF, 0x60, 0xA0);
        PSX_SET_NEUTRAL_RGB(prim);
        prim->tpage = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
        prim->clut  = GetClut(0, 487);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
    }
}

/* func_801F3BD0 */
MATCH static void Area_ZubloSceneUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaZubloSceneStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3C14 */
MATCH static void Area_ZubloSceneStart(void) {
    Actor* work = SELF(Actor);

    work->timer              = 0;
    work->pos.x.fixed        = TO_COORD(87);
    work->pos.y.fixed        = TO_COORD(20);
    COORD_INT(work->pos.z)   = -0x100;
    work->sort_key           = 0;
    SELF(Actor)->param.value = 0;
    SELF(Actor)->header.step++;
}

/* func_801F3C6C */
MATCH static void Area_ZubloSceneWaitCue(void) {
    s32 slot;

    if (*g_ScriptVars == 0xC) {
        SELF(Actor)->header.step++;
        g_AreaSceneMode                    = 0x23;
        slot                               = Actor_FindFreeSpawned() & BYTE_MASK;
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0x18;
        g_SpawnedActors[slot].header.mode  = 0x17;
        g_SpawnedActors[slot].header.step  = 0x0A;
    }
    Area_StepSceneFrame();
}

/* func_801F3D68 */
MATCH static void Area_ZubloSceneRaise(void) {
    s16 timer;

    timer = SELF(Actor)->sort_key;
    if (timer < 128) {
        SELF(Actor)->sort_key = timer + 1;
    } else {
        SELF(Actor)->header.step++;
        *g_ScriptVars = 0xD;
    }
    Area_StepSceneFrame();
}

/* func_801F3E10 */
MATCH static void Area_ZubloSceneMoveSouth(void) {
    if (COORD_INT(SELF(Actor)->pos.y) < 25) {
        SELF(Actor)->pos.y.fixed += 0x1000;
    } else {
        SELF(Actor)->header.step++;
    }
    Area_StepSceneFrame();
}

/* func_801F3EB4 */
MATCH static void Area_ZubloSceneMoveSouthWest(void) {
    if (COORD_INT(SELF(Actor)->pos.y) < 28) {
        SELF(Actor)->pos.x.fixed -= 0x800;
        SELF(Actor)->pos.y.fixed += 0x800;
    } else {
        SELF(Actor)->header.step++;
    }
    Area_StepSceneFrame();
}

/* func_801F3F60 */
MATCH static void Area_ZubloSceneMoveWest(void) {
    if (COORD_INT(SELF(Actor)->pos.x) >= 79) {
        SELF(Actor)->pos.x.fixed -= 0x1000;
    } else if (((g_FrameCount / 5) & 0x3) == 3) {
        SELF(Actor)->header.step++;
    }
    Area_StepSceneFrame();
}

/* func_801F4030 */
MATCH static void Area_ZubloSceneCount(void) {
    if (SELF(Actor)->timer % 5 == 0) {
        Area_ZubloSceneCopyFrame(SELF(Actor)->timer / 5 + 4);
    }
    SELF(Actor)->timer++;
    Area_ZubloSceneDrawPatch(1);
    if (SELF(Actor)->timer / 5 == 3) {
        g_AreaSceneMode    = 0;
        SELF(Actor)->timer = 1;
        SELF(Actor)->header.step++;
    }
}

/* Steps the entry overlay: the entry gate advances once, the timer wraps at 15
 * frames, every fifth frame moves the beat, and the overlay steps. */
/* func_801F4108 */
MATCH static void Area_ZubloSceneWaitBattle(void) {
    u32* state;
    u8   ticks;

    /* g_GameMode and the entry substate, read as one word. */
    state = (u32*)&g_GameMode;
    if (*state == 0x50005 && (g_BattleEnemyBattlers[0].status & 0x4000) != 0) {
        SELF(Actor)->header.step++;
    }
    if (SELF(Actor)->timer == 15) {
        SELF(Actor)->timer = 0;
    }
    ticks = SELF(Actor)->timer;
    if ((u8)(ticks % 5) == 0) {
        Area_ZubloSceneCopyFrame((u8)(ticks / 5) + 7);
    }
    SELF(Actor)->timer++;
    Area_ZubloSceneDrawPatch(1);
}

/* func_801F41EC */
MATCH static void Area_ZubloSceneSettle(void) {
    s16 remaining;

    if (SELF(Actor)->timer == 15) {
        SELF(Actor)->timer = 0;
    }
    remaining = SELF(Actor)->sort_key;
    if (remaining > 0) {
        SELF(Actor)->sort_key = remaining - 1;
    } else if (!((SELF(Actor)->timer / 5) & BYTE_MASK)) {
        SELF(Actor)->header.step += 1;
    }
    if (!((SELF(Actor)->timer % 5) & BYTE_MASK)) {
        Area_ZubloSceneCopyFrame(((SELF(Actor)->timer / 5) & BYTE_MASK) + 7);
    }
    SELF(Actor)->timer += 1;
    Area_ZubloSceneDrawPatch(1);
}

/* func_801F42E0 */
MATCH static void Area_ZubloSceneEnd(void) {
    u8 frame = SELF(Actor)->timer;
    u8 stage = frame / 5;

    if (stage == 4) {
        Actor_Clear();
    } else {
        if (frame % 5 == 0) {
            Area_ZubloSceneCopyFrame(7 - stage);
        }
        SELF(Actor)->timer++;
        Area_ZubloSceneDrawPatch(1);
    }
}

/* func_801F4374 */
MATCH static void Area_ZubloBeatStart(void) {
    SELF(Actor)->pos.x.fixed      = TO_COORD(67);
    SELF(Actor)->pos.y.fixed      = TO_COORD(26);
    COORD_INT(SELF(Actor)->pos.z) = -0x100;
    SELF(Actor)->sort_key         = 0x80;
    SELF(Actor)->timer            = 0;
    SELF(Actor)->param.value      = 1;
    Area_CellSetPalette(85, 25);
    SELF(Actor)->header.step += 1;
}

/* func_801F43EC */
MATCH static void Area_ZubloBeatWaitCue(void) {
    s32 beat;

    if (*g_ScriptVars == 0xF && (g_FrameCount / 5) % 4 == 3) {
        Area_ZubloSceneCopyFrame(4);
        Area_CellSetPalette(67, 26);
        SELF(Actor)->header.step++;
        return;
    }
    beat = g_FrameCount / 5;
    if (g_FrameCount == beat * 5) {
        Area_ZubloSceneCopyFrame(beat & 0x3);
    }
    Area_ZubloSceneDrawPatch(2);
}

/* func_801F44B0 */
MATCH static void Area_ZubloBeatCount(void) {
    if (SELF(Actor)->timer % 5 == 0) {
        Area_ZubloSceneCopyFrame(SELF(Actor)->timer / 5 + 4);
    }
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer / 5 == 3) {
        SELF(Actor)->header.step++;
        SELF(Actor)->timer = 1;
    }
}

/* func_801F457C */
MATCH static void Area_ZubloBeatWaitBattle(void) {
    u32* state;
    u8   ticks;

    /* g_GameMode and the entry substate, read as one word. */
    state = (u32*)&g_GameMode;
    if (*state == 0x50005 && (g_BattleEnemyBattlers[1].status & 0x4000) != 0) {
        SELF(Actor)->header.step++;
    }
    if (SELF(Actor)->timer == 15) {
        SELF(Actor)->timer = 0;
    }
    ticks = SELF(Actor)->timer;
    if ((u8)(ticks % 5) == 0) {
        Area_ZubloSceneCopyFrame((u8)(ticks / 5) + 7);
    }
    SELF(Actor)->timer++;
}

/* func_801F465C */
MATCH static void Area_ZubloBeatSettle(void) {
    s16 count;

    if (SELF(Actor)->timer == 15) {
        SELF(Actor)->timer = 0;
    }
    count = SELF(Actor)->sort_key;
    if (count > 0) {
        SELF(Actor)->sort_key = count - 1;
    } else if (!((SELF(Actor)->timer / 5) & BYTE_MASK)) {
        SELF(Actor)->header.step += 1;
    }
    if (!((SELF(Actor)->timer % 5) & BYTE_MASK)) {
        Area_ZubloSceneCopyFrame(((SELF(Actor)->timer / 5) & BYTE_MASK) + 7);
    }
    SELF(Actor)->timer += 1;
    Area_CellSetPalette(66, (s16)(((s16)SELF(Actor)->sort_key / 6) + 0x18));
}

/* Area_ZubloSceneClose */
/* Area_ZubloSceneClose */
/* func_801F478C */
MATCH static void Area_ZubloSceneClose(void) {
    s32 beat;

    beat = SELF(Actor)->timer / 5;
    if (beat == 4) {
        Area_CellClearPalette(67, 26);
        Actor_Clear();
        return;
    }
    if (SELF(Actor)->timer % 5 == 0) {
        Area_ZubloSceneCopyFrame(7 - beat);
    }
    SELF(Actor)->timer++;
}

/* Area_ZubloSceneScrollTexture */
/* Area_ZubloSceneScrollTexture */
/* Area_ZubloSceneScrollTexture */
/* func_801F482C */
MATCH void Area_ZubloSceneScrollTexture(void) {
    RECT rect;
    s32  x;
    s32  y;

    x = (((SELF(Actor)->pos.x.fixed >> 12) & 0x1F) ^ 0x10) >> 1;
    y = (SELF(Actor)->pos.y.fixed >> 12) & 0x1F;

    setRECT(&rect, 368, 416, x, y);
    SetDrawMove(GFX_CURSOR(DR_MOVE), &rect, 624 - x, 288 - y);
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(DR_MOVE));

    setRECT(&rect, x + 368, 416, 16 - x, y);
    SetDrawMove(GFX_CURSOR(DR_MOVE), &rect, 608, 288 - y);
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(DR_MOVE));

    setRECT(&rect, 368, y + 416, x, 32 - y);
    SetDrawMove(GFX_CURSOR(DR_MOVE), &rect, 624 - rect.w, 256);
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(DR_MOVE));

    setRECT(&rect, x + 368, y + 416, 16 - x, 32 - y);
    SetDrawMove(GFX_CURSOR(DR_MOVE), &rect, 608, 256);
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(DR_MOVE));
}

/* Draws sixteen textured cells around the actor, with corner heights sampled from the ground. */
/* Area_ZubloSceneDrawPatch */
/* Area_ZubloSceneDrawPatch */
/* func_801F49A0 */
MATCH void Area_ZubloSceneDrawPatch(s32 phase) {
    POLY_FT4*        prim;
    s16              x;
    s16              y;
    s16              height;
    s32              i;
    s32              cell_x;
    s32              cell_y;
    s32              row_step;
    LightPillarQuad* quad;
    u8               tile;
    u8               page;
    s32              depth;
    s32              flag;

    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) == 0) {
        return;
    }
    SPAD_SCREEN_U16[0] = (SELF(Actor)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN;
    SPAD_SCREEN_U16[1] = (SELF(Actor)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN;
    for (i = 0; i < 16; i++) {
        GFX_SET_DRAW_MODE(getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
        cell_y = i >> 2;
        cell_x = i & 3;
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, (s8)(cell_y + cell_x - 1),
                         sizeof(DR_MODE));

        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);

        x                         = SPAD_SCREEN_U16[0] + cell_x * 128 - 0x40;
        y                         = SPAD_SCREEN_U16[1] + cell_y * 128 - 0x40;
        g_ScratchPadVectors[0].vx = x;
        g_ScratchPadVectors[0].vy = y;
        height                    = Area_HeightSample((x + 0x4000) << 9, (y + 0x4000) << 9);
        g_ScratchPadVectors[0].vz =
            (-height / 2) - (g_AreaZubloLightPillarQuads[i].shade[0] * SELF(Actor)->sort_key) / 128;

        x                         = SPAD_SCREEN_U16[0] + cell_x * 128 + 0x40;
        y                         = SPAD_SCREEN_U16[1] + cell_y * 128 - 0x40;
        row_step                  = cell_y * 128;
        g_ScratchPadVectors[1].vx = x;
        g_ScratchPadVectors[1].vy = y;
        height                    = Area_HeightSample((x + 0x4000) << 9, (y + 0x4000) << 9);
        g_ScratchPadVectors[1].vz =
            (-height / 2) - (g_AreaZubloLightPillarQuads[i].shade[1] * SELF(Actor)->sort_key) / 128;

        x                         = SPAD_SCREEN_U16[0] + cell_x * 128 - 0x40;
        y                         = SPAD_SCREEN_U16[1] + cell_y * 128 + 0x40;
        g_ScratchPadVectors[2].vx = x;
        g_ScratchPadVectors[2].vy = y;
        height                    = Area_HeightSample((x + 0x4000) << 9, (y + 0x4000) << 9);
        g_ScratchPadVectors[2].vz =
            (-height / 2) - (g_AreaZubloLightPillarQuads[i].shade[2] * SELF(Actor)->sort_key) / 128;

        x                         = SPAD_SCREEN_U16[0] + cell_x * 128 + 0x40;
        y                         = SPAD_SCREEN_U16[1] + row_step + 0x40;
        g_ScratchPadVectors[3].vx = x;
        g_ScratchPadVectors[3].vy = y;
        height                    = Area_HeightSample((x + 0x4000) << 9, (y + 0x4000) << 9);
        g_ScratchPadVectors[3].vz =
            (-height / 2) - (g_AreaZubloLightPillarQuads[i].shade[3] * SELF(Actor)->sort_key) / 128;

        if (g_AreaZubloLightPillarQuads[i].page != 0) {
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x1, (s32*)&prim->x0, (s32*)&prim->x3, (s32*)&prim->x2,
                          &depth, &flag);
        } else {
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);
        }
        quad = &g_AreaZubloLightPillarQuads[i];
        tile = quad->tile[phase];
        page = g_AreaZubloLightPillarQuads[i].page;
        Area_ApplyTileToQuad(((page | (phase ? 0x2580 : 0x2180)) << 16) | tile, prim, 1);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, (s8)((i >> 2) + (i & 3) - 1),
                         sizeof(POLY_FT4));
    }
}

/* Area_ZubloSceneCopyFrame */
/* Area_ZubloSceneCopyFrame */
/* func_801F4E70 */
MATCH void Area_ZubloSceneCopyFrame(s32 frame) {
    RECT rect;

    setRECT(&rect, g_AreaZubloSceneFrameOrigins[frame].x + 576, g_AreaZubloSceneFrameOrigins[frame].y + 256, 32, 64);
    SetDrawMove(GFX_CURSOR(DR_MOVE), &rect, SELF(Actor)->param.value * 48 + 576, 256);
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(DR_MOVE));
}

/* func_801F4F00 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

/* Area_ColumnGrow */
/* Area_ColumnGrow */
/* func_801F4F44 */
MATCH static void Area_ColumnGrow(void) {
    Area_ColumnDraw(SELF(Actor)->timer, 0x80);
    Area_ColumnDrawRing(SELF(Actor)->timer);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 8U) {
        SELF(Actor)->header.step += 1;
    }
}

/* Area_ColumnHold */
/* Area_ColumnHold */
/* func_801F4FD4 */
MATCH static void Area_ColumnHold(void) {
    u8 frame;

    Area_ColumnDraw(7, 0x80);
    frame = SELF(Actor)->timer;
    if (frame < 16U) {
        Area_ColumnDrawRing(frame);
    }
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 32U) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
}

/* Area_ColumnShrink */
/* Area_ColumnShrink */
/* func_801F507C */
MATCH static void Area_ColumnShrink(void) {
    s32 delta;
    s32 steps;

    delta = 31 - SELF(Actor)->timer;
    steps = delta;
    if (delta < 0) {
        steps = delta + 3;
    }
    Area_ColumnDraw(steps >> 2, delta * 4);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 25U) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
}

/* Area_ColumnWaitEnd */
/* Area_ColumnWaitEnd */
/* func_801F511C */
MATCH static void Area_ColumnWaitEnd(void) {
    Actor* work = SELF(Actor);

    work->timer++;
    if (SELF(Actor)->timer >= 29) {
        Actor_Clear();
    }
}

/* Draws eight stacked quads under the actor, each wider and fainter than the last, shifted by the frame phase. */
/* Area_ColumnDraw */
/* Area_ColumnDraw */
/* func_801F5174 */
MATCH static void Area_ColumnDraw(s32 steps, s32 radius) {
    POLY_FT4* prim;
    SVECTOR*  corners;
    s32       depth;
    s32       flag;
    s32       i;
    s32       offset;
    s32       x;
    s32       y;
    s32       size;
    s32       part;
    s32       phase;
    s32       span;
    s32       z;
    s32       height;

    x       = (COORD_INT(SELF(Actor)->pos.x) - 0x80) << 7;
    y       = (COORD_INT(SELF(Actor)->pos.y) - 0x80) << 7;
    height  = (s16)Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) / 2;
    height  = -height;
    i       = 0;
    corners = g_ScratchPadVectors;
    phase   = (g_FrameCount << 2) & 7;
    span    = phase * steps;
    z       = (s16)height - span;
    for (; i < 8; i++) {
        offset = i * steps;
        prim   = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        size                   = span / 4 + 8 + offset * 2;
        corners[0].vx          = x - size;
        SPAD(0)->vectors[0].vy = y - size;
        SPAD(0)->vectors[0].vz = z - offset * 8 + steps * 16;
        corners[1].vx          = x + size;
        SPAD(0)->vectors[1].vy = y - size;
        SPAD(0)->vectors[1].vz = z - offset * 8;
        corners[2].vx          = x - size;
        SPAD(0)->vectors[2].vy = y + size;
        SPAD(0)->vectors[2].vz = z - offset * 8;
        corners[3].vx          = x + size;
        SPAD(0)->vectors[3].vy = y + size;
        SPAD(0)->vectors[3].vz = z - offset * 8 - steps * 16;
        RotTransPers4(&corners[1], &corners[2], &corners[3], &corners[0], (s32*)&prim->x1, (s32*)&prim->x2,
                      (s32*)&prim->x3, (s32*)&prim->x0, &depth, &flag);
        part   = (7 - i) * 8 + (7 - phase);
        radius = part * (radius << 18) / 128 & (0xF8 << 16);
        Area_ApplyTileToQuad((part / 4 << 19) | (0xBA00 << 16) | 0x9124, prim, 1);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 2, sizeof(POLY_FT4));
    }
}

/* Draws a ring of 64 flickering one-pixel tiles of the given radius around the actor's projected position. */
/* Area_ColumnDrawRing */
/* Area_ColumnDrawRing */
/* func_801F53F0 */
MATCH static void Area_ColumnDrawRing(s32 radius) {
    TILE_1* tile;
    s32     x;
    s32     y;
    s32     z;
    s32     shade;
    s32     alternate;
    s32     i;
    s32     offset;
    u16     tpage;
    s32     depth;
    s32     flag;

    x = (COORD_INT(SELF(Actor)->pos.x) - 0x80) << 7;
    y = (COORD_INT(SELF(Actor)->pos.y) - 0x80) << 7;
    z = (s16)Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) / 2;
    z = -z;
    setVector(&g_ScratchPadVectors[0], x, y, z);
    RotTransPers(g_ScratchPadVectors, (s32*)SPAD_SCREEN_U16, &depth, &flag);

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, tpage, NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));

    radius <<= 2;
    for (i = 0; i < 64; i++) {
        tile = GFX_CURSOR(TILE_1);
        SetTile1(tile);
        PSX_SET_SEMI_TRANSPARENT(tile);
        tile->x0  = SPAD_SCREEN_U16[0] + ((rsin(i << 7) * radius) >> 14);
        offset    = ((rcos(i << 7) * radius) >> 15) + 8;
        tile->y0  = SPAD_SCREEN_U16[1] + offset;
        shade     = radius ^ 0x3F;
        alternate = shade << 1;
        setRGB0(tile, alternate, alternate * (g_FrameCount & 1), shade * (g_FrameCount & 1));
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 2, sizeof(DR_MODE));
    }
}

/* Area_StartTaggedMemberMessage */
/* Area_StartTaggedMemberMessage */
/* func_801F560C */
MATCH static void Area_StartTaggedMemberMessage(void) {
    g_ScriptState->message_id = Area_FindTaggedPartySlot() + 2;
    Actor_StartMessage(g_ScriptState);
    g_ScriptState->flags &= 0xEF;
    if (SELF(Actor)->option_flags & ACTOR_OPT_NO_SCRIPT_START) {
        g_ScriptState->flags &= 0xDF;
    } else {
        g_ScriptState->flags |= 0x20;
    }
}

/* func_801F56B0 */
MATCH static u8 Area_FindTaggedPartySlot(void) {
    u8 slot;
    u8 member;

    for (slot = 0; slot < 3; slot++) {
        for (member = 0; member < g_Game.party_size; member++) {
            if (g_AreaZubloTaggedCharacterIds[slot] == g_Game.members[member].chr.character_id) {
                return slot;
            }
        }
    }
    return 0xFF;
}

/* func_801F5738 */
MATCH static void Area_SkipScriptUnlessRyuYoung(void) {
    if (g_Game.current->chr.character_id != CHAR_ID_RYU_YOUNG) {
        g_ScriptState->cursor += 0x17;
    }
}

/* Area_CountYoungRyuLeader */
/* Area_CountYoungRyuLeader */
/* func_801F5778 */
MATCH static void Area_CountYoungRyuLeader(void) {
    if (g_Game.current->chr.character_id == CHAR_ID_RYU_YOUNG) {
        u8* script_vars = &g_ScriptVars[0];

        script_vars[0] += 1;
    }
}

/* func_801F57B4 */
MATCH static void Area_ZubloShakeCameraHeight(void) {
    s32 offset = g_AreaZubloCameraShakeOffsets[g_FrameCount & 0x3];

    g_AreaCameraRefreshCount = 2;
    g_AreaCameraHeight += offset * 8;
}

/* func_801F57FC */
MATCH static void Area_ActorSetGroundHeight(void) {
    s32 ground_z = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);

    COORD_INT(SELF(Actor)->pos.z) = ground_z;
}

/* Area_SpawnType4DAtActor */
/* Area_SpawnType4DAtActor */
/* func_801F5834 */
MATCH static void Area_SpawnType4DAtActor(void) {
    s32 slot = Actor_FindFreeSpawned() & BYTE_MASK;

    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0x4D;
        g_SpawnedActors[slot].pos.x.fixed  = SELF(Actor)->pos.x.fixed;
        g_SpawnedActors[slot].pos.y.fixed  = SELF(Actor)->pos.y.fixed;
        g_SpawnedActors[slot].pos.z.fixed  = SELF(Actor)->pos.z.fixed;
    } else {
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F58F4 */
MATCH static void Area_ZubloStartEvent2CSelection8(void) {
    Scene_StartEvent(0x2C, 0);
    g_SaveData.scene_event.selection = 8;
}

/* D_801F5934 */
PORT(const)
Callback g_AreaZubloSpiralModeHandlers[AREA103_SPIRAL_MODE_HANDLERS_COUNT] = {
    Area_ZubloSpiralStart, Area_ZubloSpiralRise, Area_ZubloSpiralFade, Area_ClearActor};

/* D_801F5944 */
u8 g_AreaZubloRingSoundBankFlags[AREA103_RING_SOUND_BANK_FLAGS_COUNT] = {0, 0, 0, 0};

/* D_801F5948 */
PORT(const)
Callback g_AreaZubloRingModeHandlers[AREA103_RING_MODE_HANDLERS_COUNT] = {Area_ZubloRingStart, Area_ZubloRingGrow,
                                                                          Area_ZubloRingFade};

/* D_801F5954 */
PORT(const)
Callback g_AreaZubloSceneStepHandlers[AREA103_SCENE_STEP_HANDLERS_COUNT] = {
    Area_ZubloSceneStart,         Area_ZubloSceneWaitCue,   Area_ZubloSceneRaise, Area_ZubloSceneMoveSouth,
    Area_ZubloSceneMoveSouthWest, Area_ZubloSceneMoveWest,  Area_ZubloSceneCount, Area_ZubloSceneWaitBattle,
    Area_ZubloSceneSettle,        Area_ZubloSceneEnd,       Area_ZubloBeatStart,  Area_ZubloBeatWaitCue,
    Area_ZubloBeatCount,          Area_ZubloBeatWaitBattle, Area_ZubloBeatSettle, Area_ZubloSceneClose};

/* D_801F5994 */
LightPillarQuad g_AreaZubloLightPillarQuads[AREA103_LIGHT_PILLAR_QUADS_COUNT] = {
    {{0, 0, 0, 64},    1, {4, 0},   6 },
    {{0, 0, 64, 64},   0, {5, 1},   7 },
    {{0, 0, 64, 64},   0, {4, 2},   8 },
    {{0, 0, 64, 0},    0, {5, 3},   9 },
    {{0, 64, 0, 64},   0, {20, 16}, 22},
    {{64, 64, 64, 96}, 1, {21, 17}, 23},
    {{64, 64, 96, 64}, 0, {20, 18}, 24},
    {{64, 0, 64, 0},   0, {21, 19}, 25},
    {{0, 64, 0, 64},   0, {4, 32},  38},
    {{64, 96, 64, 64}, 0, {5, 33},  39},
    {{96, 64, 64, 64}, 1, {4, 34},  40},
    {{64, 0, 64, 0},   0, {5, 35},  41},
    {{0, 64, 0, 0},    0, {20, 48}, 54},
    {{64, 64, 0, 0},   0, {21, 49}, 55},
    {{64, 64, 0, 0},   0, {20, 50}, 56},
    {{64, 0, 0, 0},    1, {21, 51}, 57},
};

Vec2U8 g_AreaZubloSceneFrameOrigins[AREA103_SCENE_FRAME_COUNT] = {
    {0,  64 },
    {32, 64 },
    {64, 64 },
    {96, 64 },
    {0,  128},
    {32, 128},
    {64, 128},
    {96, 128},
    {0,  192},
    {32, 192}
};

/* D_801F5A28 */
PORT(const)
Callback g_AreaStepHandlers[AREA103_STEP_HANDLERS_COUNT] = {Area_ColumnGrow, Area_ColumnHold, Area_ColumnShrink,
                                                            Area_ColumnWaitEnd};

u8 g_AreaExits[AREA103_EXITS_BYTES] = {28,  68, 102, 0,  128, 28, 0,  5, 0,  2,  5,   0,  5,   25, 103, 0,
                                       128, 76, 0,   13, 0,   2,  5,  0, 76, 12, 103, 0,  128, 5,  0,   24,
                                       0,   2,  1,   0,  7,   6,  88, 0, 0,  55, 0,   56, 0,   2,  4,   0};

u8 g_AreaSetupStream[AREA103_SETUP_STREAM_BYTES] = {
    240, 0,   7,   240, 8,   0,   241, 2,   3, 112, 1,   115, 3,   3,  0,   75, 0,   14,  4,  1,  0,   24,  255,
    255, 1,   2,   112, 1,   131, 3,   3,   1, 80,  1,   29,  4,   2,  0,   25, 255, 255, 2,  0,  112, 1,   131,
    3,   3,   1,   68,  1,   27,  4,   2,   0, 89,  255, 255, 3,   1,  224, 24, 0,   0,   0,  0,  23,  254, 254,
    254, 240, 0,   14,  240, 2,   19,  241, 2, 20,  16,  1,   115, 0,  3,   3,  0,   75,  0,  28, 6,   0,   0,
    88,  255, 255, 254, 254, 254, 241, 16,  8, 0,   2,   121, 0,   3,  3,   0,  47,  0,   51, 4,  2,   0,   72,
    192, 0,   0,   254, 144, 0,   75,  0,   0, 59,  0,   42,  58,  58, 1,   0,  0,   144, 0,  75, 0,   0,   9,
    0,   10,  59,  25,  0,   0,   0,   144, 0, 75,  0,   0,   64,  0,  61,  90, 8,   0,   0,  0,  255, 0};

u8 g_AreaScript0[AREA103_SCRIPT0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA103_SCRIPT1_BYTES] = {
    160, 0,   161, 1,  14,  1,   1,   1,   60, 60,  14,  0,   1,   1,   161, 2,   149, 0,   25, 159, 236, 162,
    227, 1,   14,  1,  1,   1,   242, 5,   20, 14,  0,   1,   1,   217, 236, 162, 161, 5,   14, 2,   1,   1,
    95,  95,  95,  95, 162, 95,  95,  227, 5,  88,  149, 0,   25,  159, 178, 1,   14,  3,   1,  1,   227, 6,
    228, 88,  14,  2,  1,   0,   253, 227, 7,  162, 161, 8,   14,  0,   1,   1,   14,  4,   1,  0,   253, 162,
    236, 227, 8,   10, 0,   222, 3,   4,   15, 3,   64,  1,   64,  0,   10,  1,   236, 161, 17, 14,  0,   1,
    0,   14,  2,   1,  1,   227, 9,   14,  5,  1,   1,   162, 161, 19,  230, 255, 0,   0};

u8 g_AreaScript2[AREA103_SCRIPT2_BYTES] = {244, 255, 128, 0,   161, 15, 178, 6, 222, 5,   87, 235, 87,  14,
                                           1,   0,   0,   253, 14,  0,  0,   1, 162, 161, 19, 230, 255, 0};

u8 g_AreaScript3[AREA103_SCRIPT3_BYTES] = {244, 255, 128, 0,   161, 16, 178, 7, 222, 5,   87, 235, 87,  14,
                                           1,   0,   0,   253, 14,  0,  0,   1, 162, 161, 19, 230, 255, 0};

u8 g_AreaScript4[AREA103_SCRIPT4_BYTES] = {222, 4, 2, 254, 60, 230, 0, 0};

u8* g_AreaScripts[AREA103_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3, g_AreaScript4};

u8 g_AreaScript14_0[AREA103_SCRIPT14_0_BYTES] = {195, 0, 1, 2};

u8 g_AreaScript14_1[AREA103_SCRIPT14_1_BYTES] = {195, 3, 3, 3};

u8 g_AreaScript14_2[AREA103_SCRIPT14_2_BYTES] = {
    24, 161, 4,  140, 146, 159, 222, 0,   162, 161, 6,   140, 147, 159, 161, 7,   222, 1,  14, 37,
    0,  0,   82, 14,  1,   0,   0,   82,  14,  45,  0,   0,   82,  14,  1,   0,   0,   82, 2,  236,
    2,  222, 2,  161, 9,   140, 147, 159, 161, 15,  140, 145, 159, 161, 19,  133, 239, 0,  0,  0};

u8 g_AreaScript14_3[AREA103_SCRIPT14_3_BYTES] = {24,  161, 4,   140, 146, 159, 161, 6,   140, 147, 159, 161, 7,   222,
                                                 1,   14,  37,  0,   0,   82,  14,  1,   0,   0,   82,  14,  45,  0,
                                                 0,   82,  14,  1,   0,   0,   82,  2,   236, 2,   222, 2,   161, 9,
                                                 140, 147, 159, 161, 15,  140, 145, 159, 161, 19,  239, 0,   0,   0};

u8 g_AreaScript14_4[AREA103_SCRIPT14_4_BYTES] = {24,  161, 4,   140, 146, 159, 161, 6,   140, 147, 159, 161, 7,   222,
                                                 1,   14,  37,  0,   0,   82,  14,  1,   0,   0,   82,  14,  45,  0,
                                                 0,   82,  14,  1,   0,   0,   82,  2,   236, 2,   222, 2,   161, 9,
                                                 140, 147, 159, 161, 15,  140, 145, 159, 161, 19,  239, 0,   0,   0};

u8 g_AreaScript14_5[AREA103_SCRIPT14_5_BYTES] = {255, 0, 0, 0};

u8* g_AreaScripts14[AREA103_SCRIPTS14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2,
                                                g_AreaScript14_3, g_AreaScript14_4, g_AreaScript14_5};

u8 g_AreaCameraScript0[AREA103_CAMERA_SCRIPT0_BYTES] = {
    232, 3,   242, 1,   30,  162, 161, 3, 242, 5, 28, 161, 9, 13,  75,  0, 28, 0, 131, 162, 161, 11, 243, 2,
    20,  255, 0,   162, 161, 13,  232, 2, 250, 5, 26, 255, 0, 162, 243, 7, 18, 1, 0,   162, 239, 0,  0,   0};

u8* g_AreaCameraScripts[AREA103_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

u8 g_AreaSetupChain0[AREA103_SETUP_CHAIN0_COUNT] = {241, 11, 7,   241, 11,  0,   208, 0,   32,  248, 253,
                                                    208, 0,  32,  249, 208, 8,   128, 35,  254, 253, 208,
                                                    0,   32, 249, 208, 8,   128, 35,  254, 255, 0};

u8* g_AreaSetupLists[AREA103_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

PORT(const)
Callback g_AreaAreaScripts[AREA103_AREA_SCRIPTS_COUNT] = {Area_StartTaggedMemberMessage, Area_SkipScriptUnlessRyuYoung,
                                                          Area_CountYoungRyuLeader,      Area_ZubloShakeCameraHeight,
                                                          Area_ActorSetGroundHeight,     Area_SpawnType4DAtActor};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[2],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       3,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

u8 g_AreaZubloTaggedCharacterIds[AREA103_TAGGED_CHAR_COUNT]  = {5, 1, 2, 0};
s8 g_AreaZubloCameraShakeOffsets[AREA103_CAMERA_SHAKE_COUNT] = {0, 1, 0, -1, 0, 0, 0, 0};
