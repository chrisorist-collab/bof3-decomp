/* scena15: scene modes. */
#include "scena15_00.h"

static void Scene_GlowFollow(void);
#include "menu/save_data.h"
#include "overlays/scenario/shared/Scene_AdvanceBandMotion.h"

#include "shared/Area_DrawScreenTint.inc.c"

#include "overlays/scenario/shared/Scene_DispatchEntity.inc.c"

static void Scene_GlowFollow(void);

static void Scene_GlowDrawBright(s16 x, s16 y);

static void Scene_DrawLightPillar(u8 fade);
static bool Scene_DrawSparks(void);
static void Scene_DrawDarkenLayer(void);
static void Scene_GlowProject(Vec2U16* out);
static void Scene_GlowDraw(s16 x, s16 y);
static void Scene_TintPartyExceptRyu(void);
/* func_801F8958 */
static void Scene_HighlightMyriaActors(void);
static void Scene_BandDrawLines(Coord* position, s32* step);
static void Scene_BandDrawFlash(Coord* position, s32* step);
/* func_801F9A20 */
static void Scene_BandDrawGlow(WorldPos* pos, s32* vx);
/* func_801F9500 */
static void Scene_BandDrawSprite(WorldPos* pos, s32* vx);
static void Scene_BandDrawWall(WorldPos* pos, s32* arg);

/* func_801F6F7C */
MATCH static void Scene_InitTaskArea(void) {
    Actor* work;

    work           = SELF(Actor);
    work->screen_x = 640;
    work->screen_y = 1536;
    work->timer    = 0;
    Area_ClearWorkColumn();
    SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
}

/* func_801F6FCC */
MATCH static void Scene_LightPillarGrow(void) {
    Scene_DrawLightPillar(SELF(Actor)->timer);
    if (g_FrameCount & 0x1) {
        Area_AddSpark();
    }
    Scene_DrawSparks();
    SELF(Actor)->timer = SELF(Actor)->timer + 4;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->timer       = 32;
        SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
    }
}

/* func_801F7078 */
MATCH static void Scene_LightPillarHold(void) {
    Scene_DrawLightPillar(0xFF);
    if (g_FrameCount & 0x1) {
        Area_AddSpark();
    }
    Scene_DrawSparks();
    if (g_ScriptVars[0] == 0x1F) {
        SELF(Actor)->timer       = 252;
        SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
    }
}

/* func_801F7100 */
MATCH static void Scene_LightPillarFade(void) {
    Scene_DrawLightPillar(SELF(Actor)->timer);
    Scene_DrawSparks();
    SELF(Actor)->timer = SELF(Actor)->timer - 4;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
    }
}

/* func_801F717C */
MATCH static void Scene_LightPillarEnd(void) {
    if (!(Scene_DrawSparks() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* Draws a pillar of light at the task's position. */
/* func_801F71B0 */
MATCH static void Scene_DrawLightPillar(u8 fade) {
    DVECTOR  last_inner;
    DVECTOR  last_outer;
    DVECTOR  inner;
    DVECTOR  outer;
    s32      point[VEC3_AXIS_COUNT];
    MATRIX   matrix;
    POLY_G4* prim;
    s32      angle;
    s32      shade;
    u32      color;
    u8       i;

    Camera_SetMatrix(&matrix);
    angle    = 0;
    point[0] = SELF(Actor)->pos.x.fixed + (((s16)SELF(Actor)->screen_x * rcos(0)) >> 4);
    point[1] = SELF(Actor)->pos.y.fixed + (((s16)SELF(Actor)->screen_x * rsin(0)) >> 4);
    point[2] = SELF(Actor)->pos.z.fixed;
    Camera_ProjectPoint(point, &inner);
    point[2] = SELF(Actor)->pos.z.fixed + TO_COORD(SELF(Actor)->screen_y);
    Camera_ProjectPoint(point, &outer);
    shade = ((g_FrameCount & 1) << 2) | 0x40;
    for (i = 0; i < 32; i++) {
        last_inner = inner;
        last_outer = outer;
        angle += 0x80;
        point[0] = SELF(Actor)->pos.x.fixed + (((s16)SELF(Actor)->screen_x * rcos((u16)angle)) >> 4);
        point[1] = SELF(Actor)->pos.y.fixed + (((s16)SELF(Actor)->screen_x * rsin((u16)angle)) >> 4);
        point[2] = SELF(Actor)->pos.z.fixed;
        Camera_ProjectPoint(point, &inner);
        point[2] = SELF(Actor)->pos.z.fixed + TO_COORD(SELF(Actor)->screen_y);
        Camera_ProjectPoint(point, &outer);

        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y),
                    NULL);
        if ((u8)(i - 11) >= 17) {
            GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));
        }
        prim = GFX_BeginPolyG4(1);
        setXY4(prim, last_inner.vx, last_inner.vy, last_outer.vx, last_outer.vy, inner.vx, inner.vy, outer.vx,
               outer.vy);
        color = (u32)(fade * (u8)shade) >> 8;
        setRGB0(prim, color, color, color);
        setRGB1(prim, color, color, color);
        if ((u8)(i - 8) >= 16) {
            shade += 8;
        } else {
            shade -= 8;
        }
        color = (u32)(fade * (u8)shade) >> 8;
        setRGB2(prim, color, color, color);
        setRGB3(prim, color, color, color);
        if ((u8)(i - 11) >= 17) {
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
        }
    }
}

/* func_801F752C */
MATCH static void Scene_DrawSparkDot(AreaSpark* spark) {
    DVECTOR screen;
    TILE_1* tile;
    u8      shade;

    Camera_ProjectPoint(&spark->pos.vx, &screen);
    tile = GFX_CURSOR(TILE_1);
    SetTile1(tile);
    SetSemiTrans(tile, 0);
    setXY0(tile, screen.vx, screen.vy);
    shade    = -RANDOM_MASK(1);
    tile->b0 = shade;
    tile->g0 = shade;
    tile->r0 = shade;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE_1));
}

/* Shared code, placed here for link order. */
#include "shared/Area_ClearWorkColumn.inc.c"

#include "shared/Area_AddSpark.inc.c"

/* func_801F7748 */
MATCH static bool Scene_DrawSparks(void) {
    AreaSpark* spark;
    u8         i;
    bool       alive;

    alive = false;
    spark = AREA_SPARKS;
    i     = 0;
    do {
        if (spark->active != 0) {
            spark->pos.vz -= spark->fall_speed << 8;
            Scene_DrawSparkDot(spark);
            if (spark->pos.vz < SELF(Actor)->pos.z.fixed) {
                spark->active = 0;
            }
            alive = true;
        }
        spark++;
        i++;
    } while (i < AREA_SPARK_COUNT);
    return alive;
}

/* func_801F77F8 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_UpdateActorMode.inc.c"

/* func_801F783C */
MATCH static void Scene_DarkenStart(void) {
    Actor*       work;
    PartyMember* battler;
    s32          i;
    s8           tint;

    work = SELF(Actor);
    i    = 0;
    if (g_PartySize != 0) {
        do {
            battler = &g_Game.members[i & BYTE_MASK];
            SELF_SET(battler);
            battler->draw_layer = 3;
            Area_AddGridActor();
            i += 1;
        } while ((u32)(i & BYTE_MASK) < g_PartySize);
    }
    SELF_SET(work);
    tint                     = -0x80;
    work->tint.rgb.b         = tint;
    work->tint.rgb.g         = tint;
    work->tint.rgb.r         = tint;
    SELF(Actor)->header.mode = 1;
}

/* func_801F7900 */
MATCH static void Scene_DarkenRun(void) {
    Scene_DrawDarkenLayer();
}

/* func_801F7920 */
MATCH static void Scene_TintFadeOutStep(void) {
    Actor* work;
    u8*    counter;

    work = SELF(Actor);
    if (work->tint.delta.r != 0) {
        work->tint.delta.r -= 2;
        SELF(Actor)->tint.rgb.g -= 2;
        SELF(Actor)->tint.rgb.b -= 2;
    } else {
        counter           = &g_ScenarioState.sub_step;
        *counter          = *counter + 1;
        work->header.mode = 3;
    }
    Scene_DrawDarkenLayer();
}

/* func_801F79BC */
MATCH static void Scene_DarkenIdle(void) {
}

/* func_801F79C4 */
MATCH static void Scene_DrawDarkenLayer(void) {
    GFX_DrawTintLayer(GFX_LAYER_EFFECT, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
}

/* func_801F7AA8 */
MATCH static void Scene_UpdateGlowMode(void) {
    SYS_DISPATCH_TASK(g_GlowModeHandlers, mode, g_Self);
}

/* func_801F7AEC */
MATCH static void Scene_GlowStart(void) {
    TILE* tile;
    u8*   cursor;
    u32   index;

    if (g_GameRequest == 3 || g_GameRequest == 1) {
        return;
    }

    index = SELF(Actor)->param.value;
    g_Actors[index].active_flags |= 8;
    {
        Actor* task;
        s32    px;
        s32    pz;

        task                     = SELF(Actor);
        px                       = g_Actors[index].pos.x.fixed;
        g_Actors[index].screen_x = task->screen_x;
        g_Actors[index].screen_y = task->screen_y;
        task->pos.x.fixed        = px;
        task->pos.y.fixed        = g_Actors[index].pos.y.fixed;
        pz                       = g_Actors[index].pos.z.fixed;
        task->tint.rgb.b         = 0;
        task->tint.rgb.g         = 0;
        task->tint.rgb.r         = 0;
        task->pos.z.fixed        = pz;
    }

    cursor             = g_GfxPrimCursor;
    g_GfxPrimCursor    = cursor + sizeof(RECT);
    ((RECT*)cursor)->x = 0x340;
    ((RECT*)cursor)->y = 0x100;
    ((RECT*)cursor)->w = 0xC0;
    ((RECT*)cursor)->h = 0x100;
    SetDrawArea(GFX_CURSOR(DR_AREA), (RECT*)cursor);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(DR_AREA));

    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    {
        Actor* task;

        task = SELF(Actor);
        setXY0(tile, task->screen_x + 0x334, (u16)(task->screen_y + (((g_GfxBufferIndex ^ 1) * 0xF0) - 0x15)));
    }
    setWH(tile, 0x18, 0x30);
    setRGB0(tile, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(TILE));

    cursor          = g_GfxPrimCursor;
    g_GfxPrimCursor = cursor + sizeof(RECT);
    memcpy(cursor, &g_GfxCurrentBuffer->draw.clip, sizeof(RECT));
    SetDrawArea(GFX_CURSOR(DR_AREA), (RECT*)cursor);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(DR_AREA));

    if (SELF(Actor)->vars[3] == 0) {
        Scene_GlowFollow();
        SELF(Actor)->header.mode = 1;
    } else {
        SELF(Actor)->header.mode = 2;
    }
}

/* func_801F7D1C */
MATCH static void Scene_GlowFollow(void) {
    Vec2U16 pos;

    if (g_GameRequest == 3 || g_GameRequest == 1) {
        g_Actors[SELF(Actor)->param.actor_slot].active_flags &= 0xF7;
        SELF(Actor)->header.mode = 0;
    } else {
        Scene_GlowProject(&pos);
        SELF(Actor)->timer += 8;
        SELF(Actor)->tint.delta.r = rsin(SELF(Actor)->timer << 4) >> 7;
        SELF(Actor)->tint.delta.g = rcos(SELF(Actor)->timer << 4) >> 7;
        Scene_GlowDrawBright(pos.x, pos.y);
    }
}

/* func_801F7E2C */
MATCH static void Scene_GlowFadeIn(void) {
    Vec2U16 pos;

    Scene_GlowProject(&pos);
    if (SELF(Actor)->tint.delta.r < 0x70) {
        SELF(Actor)->tint.delta.r += 2;
    }
    if (SELF(Actor)->tint.delta.g < 0x30) {
        SELF(Actor)->tint.delta.g += 1;
    }
    Scene_GlowDraw(pos.x, pos.y);
    if (g_GameRequest == 3 || g_GameRequest == 1) {
        g_Actors[SELF(Actor)->param.actor_slot].active_flags &= 0xF7;
        SELF(Actor)->header.mode = 0;
    }
    if ((SELF(Actor)->tint.raw & 0xFFFF00) == 0x307000) {
        SELF(Actor)->vars[3]     = 0;
        SELF(Actor)->header.mode = 1;
    }
}

/* func_801F7F5C */
MATCH static void Scene_GlowFadeOut(void) {
    Vec2U16 pos;

    Scene_GlowProject(&pos);
    if (SELF(Actor)->tint.delta.r != 0) {
        SELF(Actor)->tint.delta.r -= 2;
    }
    if (SELF(Actor)->tint.delta.g != 0) {
        SELF(Actor)->tint.delta.g -= 1;
    }
    Scene_GlowDraw(pos.x, pos.y);
    if ((SELF(Actor)->tint.raw & 0xFFFF00) == 0) {
        Actor_Clear();
    }
}

/* Draw the sprite quad in a fixed grey with the tint's red and green lifted into the lower vertices. */
/* func_801F7FFC */
MATCH static void Scene_GlowDrawBright(s16 x, s16 y) {
    POLY_GT4* prim;
    u8        red;
    u8        green;

    prim  = GFX_CURSOR(POLY_GT4);
    red   = SELF(Actor)->tint.rgb.r + 0x20;
    green = SELF(Actor)->tint.rgb.g + 0x20;
    SetPolyGT4(prim);
    SCENA15_SPRITE_GEOMETRY(prim, x, y);
    setRGB0(prim, 0x90, 0x90, 0x90);
    setRGB1(prim, 0x90, 0x90, 0x90);
    setRGB2(prim, 0, red, 0);
    setRGB3(prim, 0, green, 0);
    SCENA15_SPRITE_END(prim);
}

/* Draw the 24 by 48 tinted sprite at the screen point, its texture window centred on the work record's screen position. */
/* func_801F81D8 */
MATCH static void Scene_GlowDraw(s16 x, s16 y) {
    POLY_GT4* prim;
    u8        red;
    u8        green;

    prim  = GFX_CURSOR(POLY_GT4);
    red   = SELF(Actor)->tint.rgb.r;
    green = SELF(Actor)->tint.rgb.g;
    SetPolyGT4(prim);
    SCENA15_SPRITE_GEOMETRY(prim, x, y);
    setRGB0(prim, red, red, red);
    setRGB1(prim, red, red, red);
    setRGB2(prim, green, green, green);
    setRGB3(prim, green, green, green);
    SCENA15_SPRITE_END(prim);
}

/* func_801F83AC */
MATCH static void Scene_GlowProject(Vec2U16* out) {
    SVECTOR vec;
    s32     depth;
    s32     flag;
    u8      slot;

    slot                    = SELF(Actor)->param.actor_slot;
    g_Actors[slot].screen_x = SELF(Actor)->screen_x;
    g_Actors[slot].screen_y = SELF(Actor)->screen_y;
    setVector(&vec, (SELF(Actor)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN,
              (SELF(Actor)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN, -COORD_INT(SELF(Actor)->pos.z) / 2);
    SELF(Actor)->screen_depth = RotTransPers(&vec, (s32*)out, &depth, &flag);
    out->x -= 12;
    out->y -= 37;
}

/* func_801F8488 */
MATCH static void Scene_UpdatePartyDarken(void) {
    SYS_DISPATCH_TASK(g_PartyDarkenHandlers, mode, g_Self);
}

/* The statements of Scene_PartySetup and Scene_MyriaDarkenStart, byte-identical twins: set +0x29 of every party battler row to 3, clear the three tint bytes of the current work and move it to step 1. */
#define SCENA15_PARTY_SETUP()             \
    work = SELF(Actor);                   \
    for (i = 0; i < g_PartySize; i++) {   \
        g_Game.members[i].draw_layer = 3; \
    }                                     \
    SELF_SET(work);                       \
    work->tint.rgb.b         = 0;         \
    work->tint.rgb.g         = 0;         \
    work->tint.rgb.r         = 0;         \
    SELF(Actor)->header.mode = 1

/* func_801F84CC */
MATCH static void Scene_PartySetup(void) {
    Actor* work;
    u8     i;

    SCENA15_PARTY_SETUP();
}

/* func_801F8548 */
MATCH static void Scene_TintFadeInStep(void) {
    Actor* work;
    u8*    counter;

    work = SELF(Actor);
    if (work->tint.delta.r < 0x7C) {
        work->tint.delta.r += 4;
        SELF(Actor)->tint.rgb.g += 4;
        SELF(Actor)->tint.rgb.b += 4;
    } else {
        counter           = g_ScriptVars;
        *counter          = *counter + 1;
        work->header.mode = 2;
    }
    Scene_DrawDarkenLayer();
    Scene_TintPartyExceptRyu();
}

/* func_801F85F0 */
MATCH static void Scene_DarkenPartyRun(void) {
    Scene_DrawDarkenLayer();
    Scene_TintPartyExceptRyu();
}

/* func_801F8618 */
MATCH static void Scene_DarkenPartyEnd(void) {
    u8 i;

    if (SELF(Actor)->tint.delta.r != 0) {
        SELF(Actor)->tint.delta.r -= 2;
        SELF(Actor)->tint.rgb.g -= 2;
        SELF(Actor)->tint.rgb.b -= 2;
    } else {
        for (i = 0; i < g_PartySize; i++) {
            g_Game.members[i].draw_layer = g_AreaDrawMode;
        }
        Actor_Clear();
        return;
    }
    Scene_DrawDarkenLayer();
    Scene_TintPartyExceptRyu();
}

/* func_801F8704 */
MATCH static void Scene_TintPartyExceptRyu(void) {
    Actor*       actor;
    PartyMember* member;
    s32          shade;
    u8           i;

    actor = SELF(Actor);
    shade = -((s8)actor->tint.rgb.r / 2); /* kept: retail sign-extends the u8 load (lbu, sll, sra); steps emits lb. */
    for (i = 0; i < g_PartySize; i++) {
        if (g_Game.members[i].chr.character_id != CHAR_ID_RYU_ADULT) {
            member                       = &g_Game.members[i];
            member->tint.rgb.b           = shade;
            member->tint.rgb.g           = shade;
            g_Game.members[i].tint.rgb.r = shade;
        }
    }
    SELF_SET(actor);
}

/* func_801F87B4 */
MATCH static void Scene_UpdateMyriaDarken(void) {
    SYS_DISPATCH_TASK(g_MyriaDarkenHandlers, mode, g_Self);
}

/* func_801F87F8 */
MATCH static void Scene_MyriaDarkenStart(void) {
    Actor* work;
    u8     i;

    SCENA15_PARTY_SETUP();
}

/* func_801F8874 */
MATCH static void Scene_MyriaDarkenGrow(void) {
    Actor* work;
    u8*    counter;

    work = SELF(Actor);
    if (work->tint.rgb.r < 0xF8) {
        work->tint.rgb.r += 8;
        SELF(Actor)->tint.rgb.g += 8;
        SELF(Actor)->tint.rgb.b += 8;
    } else {
        work->tint.delta.b       = -1;
        work->tint.delta.g       = -1;
        work->tint.delta.r       = -1;
        counter                  = &g_ScenarioState.sub_step;
        *counter                 = *counter + 1;
        SELF(Actor)->header.mode = 2;
    }
    Scene_DrawDarkenLayer();
    Scene_HighlightMyriaActors();
}

/* func_801F8930 */
MATCH void Scene_MyriaDarkenHold(void) {
    Scene_DrawDarkenLayer();
    Scene_HighlightMyriaActors();
}

/* func_801F8958 */
MATCH static void Scene_HighlightMyriaActors(void) {
    Actor* actor;
    Actor* work;
    u8     i;

    actor = SELF(Actor);
    for (i = 0; i < ACTOR_COUNT; i++) {
        if (Area_GetSceneActorDefId(g_Actors[i].script_section) == 0x261) {
            work = &g_Actors[i];
            SELF_SET(work);
            work->draw_layer = 3;
            Area_AddGridActor();
        }
        if (Area_GetSceneActorDefId(g_Actors[i].script_section) == 0x308 && SYS_TestFlag(g_SceneFlags, 0x11)) {
            work = &g_Actors[i];
            SELF_SET(work);
            work->draw_layer = 3;
            Area_AddGridActor();
        }
    }
    SELF_SET(actor);
}

/* func_801F8A5C */
MATCH static void Scene_UpdateBandMode(void) {
    SYS_DISPATCH_TASK(g_BandModeHandlers, mode, g_Self);
}

/* func_801F8AA0 */
MATCH static void Scene_BandStart(void) {
    s32 cue;

    SELF(Actor)->vel.x = 0;
    SELF(Actor)->vel.y = 0;
    SELF(Actor)->vel.z = 0;
    if (!(SELF(Actor)->vars[3] & 0x1)) {
        SELF(Actor)->args[0] = 0x3000;
        SELF(Actor)->args[1] = 0;
    } else {
        SELF(Actor)->args[0] = 0;
        SELF(Actor)->args[1] = 0x3000;
    }
    SELF(Actor)->gravity = 0x200000;
    if (SELF(Actor)->vars[3] & 0x8) {
        SELF(Actor)->vel.x += SELF(Actor)->args[0] << 3;
        SELF(Actor)->vel.y += SELF(Actor)->args[1] << 3;
        SELF(Actor)->vel.z += SELF(Actor)->gravity << 3;
        SELF(Actor)->header.mode += 3;
    } else {
        SELF(Actor)->timer       = 8;
        SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
    }
    if (!(SELF(Actor)->param.value & 0x1)) {
        cue = 0x202;
        if (!(SELF(Actor)->vars[3] & 0x4)) {
            cue = 0x207;
        }
        SND_SEPlay(cue);
    }
}

/* func_801F8BC4 */
MATCH static void Scene_BandGrow(void) {
    SCENE_ADVANCE_BAND_MOTION(+, Scene_BandDrawLines);
}

/* func_801F8C78 */
MATCH static void Scene_BandFlash(void) {
    MATRIX matrix;
    Actor* work;

    Camera_SetMatrix(&matrix);
    Scene_BandDrawLines(&SELF(Actor)->pos.x, &SELF(Actor)->vel.x);
    Scene_BandDrawFlash(&SELF(Actor)->pos.x, &SELF(Actor)->vel.x);
    work                  = SELF(Actor);
    g_SceneBandVelocity.x = -work->vel.x;
    g_SceneBandVelocity.y = -work->vel.y;
    g_SceneBandVelocity.z = -work->vel.z;
    work->timer           = 128;
    SELF(Actor)->header.mode++;
}

/* Spin the actor's sweep value, shift its position on alternate frames, and advance when the script variable equals its option. */
/* func_801F8D30 */
MATCH void Scene_BandHold(void) {
    MATRIX camera;
    s32*   cell;

    cell = &g_SceneBandVelocity.z;
    *cell += SELF(Actor)->gravity >> 1;
    if (*cell == SELF(Actor)->vel.z) {
        *cell = -*cell;
    }
    Camera_SetMatrix(&camera);
    if (g_FrameCount & 1) {
        Scene_BandDrawGlow(&SELF(Actor)->pos, &SELF(Actor)->vel.x);
        if (!(SELF(Actor)->vars[3] & 1)) {
            SELF(Actor)->pos.x.fixed += 0x4000;
        } else {
            SELF(Actor)->pos.y.fixed += 0x4000;
        }
        Scene_BandDrawSprite(&SELF(Actor)->pos, &SELF(Actor)->vel.x);
        if (!(SELF(Actor)->vars[3] & 1)) {
            SELF(Actor)->pos.x.fixed -= 0x4000;
        } else {
            SELF(Actor)->pos.y.fixed -= 0x4000;
        }
    } else {
        Scene_BandDrawWall(&SELF(Actor)->pos, cell - 2);
    }
    if (g_ScriptVarsReq.byte == SELF(Actor)->option_flags) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801F8EA8 */
MATCH static void Scene_BandClose(void) {
    MATRIX matrix;
    Actor* work;
    s32    cue;

    Camera_SetMatrix(&matrix);
    work = SELF(Actor);
    Scene_BandDrawFlash(&work->pos.x, &work->vel.x);
    SELF(Actor)->timer       = 8;
    SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
    if (!(SELF(Actor)->param.value & 0x2)) {
        cue = 0x203;
        if (!(SELF(Actor)->vars[3] & 0x4)) {
            cue = 0x208;
        }
        SND_SEPlay(cue);
    }
}

/* func_801F8F4C */
MATCH static void Scene_BandShrink(void) {
    SCENE_ADVANCE_BAND_MOTION(-, Scene_BandDrawLines);
}

/* func_801F9000 */
MATCH void Scene_ClearActor(void) {
    Actor_Clear();
}

/* func_801F9020 */
MATCH static void Scene_BandDrawLines(Coord* position, s32* step) {
    LINE_F4* line4;
    LINE_F2* line2;
    s32      point[VEC3_AXIS_COUNT];
    DVECTOR  screen[QUAD_VERTEX_COUNT];

    point[0] = position[0].fixed + step[0];
    point[1] = position[1].fixed + step[1];
    point[2] = position[2].fixed + step[2];
    Camera_ProjectPoint(point, &screen[0]);

    if (!(SELF(Actor)->vars[3] & 1)) {
        point[0] = position[0].fixed - step[0];
        point[1] = position[1].fixed + step[1];
        point[2] = position[2].fixed + step[2];
    } else {
        point[0] = position[0].fixed + step[0];
        point[1] = position[1].fixed - step[1];
        point[2] = position[2].fixed + step[2];
    }
    Camera_ProjectPoint(point, &screen[1]);

    if (!(SELF(Actor)->vars[3] & 1)) {
        point[0] = position[0].fixed + step[0];
        point[1] = position[1].fixed - step[1];
        point[2] = position[2].fixed - step[2];
    } else {
        point[0] = position[0].fixed - step[0];
        point[1] = position[1].fixed + step[1];
        point[2] = position[2].fixed - step[2];
    }
    Camera_ProjectPoint(point, &screen[2]);

    point[0] = position[0].fixed - step[0];
    point[1] = position[1].fixed - step[1];
    point[2] = position[2].fixed - step[2];
    Camera_ProjectPoint(point, &screen[3]);

    line4 = GFX_CURSOR(LINE_F4);
    SetLineF4(line4);
    SetSemiTrans(line4, 0);
    setXY4(line4, screen[0].vx, screen[0].vy, screen[1].vx, screen[1].vy, screen[3].vx, screen[3].vy, screen[2].vx,
           screen[2].vy);
    setRGB0(line4, 0xFF, 0xFF, 0xFF);
    {
        Coord cell_x = {position[0].fixed};
        Coord cell_y = {position[1].fixed};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(LINE_F4));
    }

    line2 = GFX_CURSOR(LINE_F2);
    SetLineF2(line2);
    SetSemiTrans(line2, 0);
    setXY2(line2, screen[0].vx, screen[0].vy, screen[2].vx, screen[2].vy);
    setRGB0(line2, 0xFF, 0xFF, 0xFF);
    {
        Coord cell_x = {position[0].fixed};
        Coord cell_y = {position[1].fixed};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(LINE_F2));
    }
}

/* func_801F92F0 */
MATCH static void Scene_BandDrawFlash(Coord* position, s32* step) {
    POLY_F4* poly;
    s32*     delta;
    Coord*   origin;
    s32      point[QUAD_VERTEX_COUNT];

    poly   = GFX_CURSOR(POLY_F4);
    delta  = step;
    origin = position;
    SetPolyF4(poly);
    SetSemiTrans(poly, 0);

    point[0] = origin[0].fixed + delta[0];
    point[1] = origin[1].fixed + delta[1];
    point[2] = origin[2].fixed + delta[2];
    Camera_ProjectPoint(point, (DVECTOR*)&poly->x0);
    if (!(SELF(Actor)->vars[3] & 1)) {
        point[0] = origin[0].fixed - delta[0];
        point[1] = origin[1].fixed + delta[1];
        point[2] = origin[2].fixed + delta[2];
    } else {
        point[0] = origin[0].fixed + delta[0];
        point[1] = origin[1].fixed - delta[1];
        point[2] = origin[2].fixed + delta[2];
    }
    Camera_ProjectPoint(point, (DVECTOR*)&poly->x1);
    if (!(SELF(Actor)->vars[3] & 1)) {
        point[0] = origin[0].fixed + delta[0];
        point[1] = origin[1].fixed - delta[1];
        point[2] = origin[2].fixed - delta[2];
    } else {
        point[0] = origin[0].fixed - delta[0];
        point[1] = origin[1].fixed + delta[1];
        point[2] = origin[2].fixed - delta[2];
    }
    Camera_ProjectPoint(point, (DVECTOR*)&poly->x2);

    point[0] = origin[0].fixed - delta[0];
    point[1] = origin[1].fixed - delta[1];
    point[2] = origin[2].fixed - delta[2];
    Camera_ProjectPoint(point, (DVECTOR*)&poly->x3);
    setRGB0(poly, 255, 255, 255);
    {
        Coord cell_x = {origin[0].fixed};
        Coord cell_y = {origin[1].fixed};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(POLY_F4));
    }
}

/* func_801F9500 */
MATCH static void Scene_BandDrawSprite(WorldPos* pos, s32* vx) {
    POLY_FT4*          prim;
    Scena15SpriteCell* cell;
    s32                point[VEC3_AXIS_COUNT];

    cell = g_SceneBandSpriteCells;
    if (SELF(Actor)->vars[3] & 0x4) {
        cell++;
    }
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);

    if (!(SELF(Actor)->vars[3] & 1)) {
        point[0] = pos->x.fixed - vx[0];
        point[1] = pos->y.fixed + vx[1];
        point[2] = pos->z.fixed + vx[2];
    } else {
        point[0] = pos->x.fixed + vx[0];
        point[1] = pos->y.fixed - vx[1];
        point[2] = pos->z.fixed + vx[2];
    }
    Camera_ProjectPoint(point, (DVECTOR*)&prim->x0);

    point[0] = pos->x.fixed + vx[0];
    point[1] = pos->y.fixed + vx[1];
    point[2] = pos->z.fixed + vx[2];
    Camera_ProjectPoint(point, (DVECTOR*)&prim->x1);

    point[0] = pos->x.fixed - vx[0];
    point[1] = pos->y.fixed - vx[1];
    point[2] = pos->z.fixed - vx[2];
    Camera_ProjectPoint(point, (DVECTOR*)&prim->x2);

    if (!(SELF(Actor)->vars[3] & 1)) {
        point[0] = pos->x.fixed + vx[0];
        point[1] = pos->y.fixed - vx[1];
        point[2] = pos->z.fixed - vx[2];
    } else {
        point[0] = pos->x.fixed - vx[0];
        point[1] = pos->y.fixed + vx[1];
        point[2] = pos->z.fixed - vx[2];
    }
    Camera_ProjectPoint(point, (DVECTOR*)&prim->x3);

    setUV4(prim, cell->u, cell->v, cell->u + 0x18, cell->v, cell->u, cell->v + 0x10, cell->u + 0x18, cell->v + 0x10);
    prim->tpage = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, cell->page_x, cell->page_y);
    setClut(prim, 0xA0, 0x1F0);
    setRGB0(prim, 0x20, 0x20, 0x20);
    {
        Coord cell_x = {pos->x.fixed};
        Coord cell_y = {pos->y.fixed};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(POLY_FT4));
    }
}

/* func_801F97CC */
MATCH static void Scene_BandDrawWall(WorldPos* pos, s32* arg) {
    POLY_F4* poly;
    s32      point[VEC3_AXIS_COUNT];
    s32      lift;
    poly = GFX_CURSOR(POLY_F4);
    SetPolyF4(poly);
    SetSemiTrans(poly, 0);
    point[0] = pos->x.fixed + arg[0];
    point[1] = pos->y.fixed + arg[1];
    point[2] = pos->z.fixed + arg[2];
    Camera_ProjectPoint(point, (DVECTOR*)(&poly->x0));
    if (!(((Actor*)g_Self)->vars[3] & 1)) {
        point[0] = pos->x.fixed - arg[0];
        point[1] = pos->y.fixed + arg[1];
    } else {
        point[0] = pos->x.fixed + arg[0];
        point[1] = pos->y.fixed - arg[1];
    }
    point[2] = pos->z.fixed + arg[2];
    FAKE_ORDER_FENCE(); /* FAKE: keeps the preceding stores ahead of call setup. */
    Camera_ProjectPoint(point, (DVECTOR*)(&poly->x1));
    point[0] = pos->x.fixed + arg[0];
    point[1] = pos->y.fixed + arg[1];
    lift     = 0x100000;
    point[2] = (pos->z.fixed + arg[2]) + lift;
    Camera_ProjectPoint(point, (DVECTOR*)(&poly->x2));
    if (!(((Actor*)g_Self)->vars[3] & 1)) {
        point[0] = pos->x.fixed - arg[0];
        point[1] = pos->y.fixed + arg[1];
    } else {
        point[0] = pos->x.fixed + arg[0];
        point[1] = pos->y.fixed - arg[1];
    }
    point[2] = (pos->z.fixed + arg[2]) + lift;
    FAKE_ORDER_FENCE(); /* FAKE: keeps the preceding stores ahead of call setup. */
    Camera_ProjectPoint(point, (DVECTOR*)(&poly->x3));
    setRGB0(poly, (SELF(Actor)->vars[3] & 2) != 0 ? 0x80 : 0, (SELF(Actor)->vars[3] & 2) == 0 ? 0x80 : 0, 0);
    {
        Coord x = {pos->x.fixed};
        Coord y = {pos->y.fixed};

        Area_CellAddPrim(x.fixed, y.fixed, 0, sizeof(POLY_F4));
    }
}

/* func_801F9A20 */
MATCH static void Scene_BandDrawGlow(WorldPos* pos, s32* vx) {
    POLY_F4* poly;
    s32      point[VEC3_AXIS_COUNT];

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1,
                GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK, NULL);
    {
        Coord cell_x = {pos->x.fixed};
        Coord cell_y = {pos->y.fixed};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(DR_MODE));
    }
    poly = GFX_CURSOR(POLY_F4);
    SetPolyF4(poly);
    PSX_SET_SEMI_TRANSPARENT(poly);

    point[0] = pos->x.fixed + vx[0];
    point[1] = pos->y.fixed + vx[1];
    point[2] = pos->z.fixed + vx[2];
    Camera_ProjectPoint(point, (DVECTOR*)&poly->x0);

    if (!(SELF(Actor)->vars[3] & 1)) {
        point[0] = pos->x.fixed - vx[0];
        point[1] = pos->y.fixed + vx[1];
        point[2] = pos->z.fixed + vx[2];
    } else {
        point[0] = pos->x.fixed + vx[0];
        point[1] = pos->y.fixed - vx[1];
        point[2] = pos->z.fixed + vx[2];
    }
    Camera_ProjectPoint(point, (DVECTOR*)&poly->x1);

    if (!(SELF(Actor)->vars[3] & 1)) {
        point[0] = pos->x.fixed + vx[0];
        point[1] = pos->y.fixed - vx[1];
        point[2] = pos->z.fixed - vx[2];
    } else {
        point[0] = pos->x.fixed - vx[0];
        point[1] = pos->y.fixed + vx[1];
        point[2] = pos->z.fixed - vx[2];
    }
    Camera_ProjectPoint(point, (DVECTOR*)&poly->x2);

    point[0] = pos->x.fixed - vx[0];
    point[1] = pos->y.fixed - vx[1];
    point[2] = pos->z.fixed - vx[2];
    Camera_ProjectPoint(point, (DVECTOR*)&poly->x3);

    setRGB0(poly, (SELF(Actor)->vars[3] & 2) != 0 ? 0x80 : 0, (SELF(Actor)->vars[3] & 2) == 0 ? 0x80 : 0, 0);
    {
        Coord cell_x = {pos->x.fixed};
        Coord cell_y = {pos->y.fixed};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(POLY_F4));
    }
}

/* func_801F9CAC */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RunFrame.inc.c"

/* func_801FA6BC */

/* func_801F9CE8 */
MATCH void Scene_ModeStart(void) {
    g_ScenarioMode = 1;
}

/* Sets up the scene of the area being entered. */
/* func_801F9CFC */
MATCH void Scene_ModeEnterArea(void) {
    u8 slot;

    if (g_GameAreaId == AREA_ID_DAUNA_MINE_WORKER && SYS_TestFlag(g_SceneFlags, 7) && !SYS_TestFlag(g_SceneFlags, 8)) {
        g_AreaDrawFlags = 0;
    }
    if (g_GameAreaId == AREA_ID_WYNDIA_WORLD_MAP && SYS_TestFlag(g_SceneFlags, 9) && !SYS_TestFlag(g_SceneFlags, 0xA)) {
        g_AreaCameraOffsetZ      = 0x5DC;
        g_AreaCameraRefreshCount = 2;
    }
    if (g_GameAreaId == AREA_ID_CAER_XHAN_LIFT_RIDE && SYS_TestFlag(g_SceneFlags, 0x16)) {
        g_PartyActors[0].script_index  = 2;
        g_AreaSceneMode                = 2;
        g_AreaCameraOffsetZ            = 0xD00;
        g_PartyActors[0].script_cursor = 0;
        g_SceneShakeActive             = 0;
        g_AreaFocusX += TO_COORD(12);
        Scene_SpawnActor(0x31, g_AreaCameraAngle.vx, g_AreaCameraAngle.vy, g_AreaCameraAngle.vz, 0xFF, 0);
    }
    if (g_GameAreaId == AREA_ID_DRAGNIER_WORLD_MAP && SYS_TestFlag(g_SceneFlags, 0xA) &&
        !SYS_TestFlag(g_SceneFlags, 0xB)) {
        g_AreaCameraOffsetZ      = 0x5DC;
        g_AreaCameraRefreshCount = 2;
    }
    if (g_GameAreaId == AREA_ID_BOSS_LOOKALIKE_SAMPLE_1) {
        if (g_GameCellType == 0 && !SYS_TestFlag(g_SceneFlags, 0x20)) {
            Scene_BeginSampleFight(0);
        }
        if (g_GameCellType == 1 && !SYS_TestFlag(g_SceneFlags, 0x21)) {
            SYS_SetFlag(g_SceneFlags, 0x21);
        }
    }
    if (g_GameAreaId == AREA_ID_BOSS_LOOKALIKE_SAMPLE_2) {
        if (g_GameCellType == 0 && !SYS_TestFlag(g_SceneFlags, 0x22)) {
            Scene_BeginSampleFight(1);
        }
        if (g_GameCellType == 1 && !SYS_TestFlag(g_SceneFlags, 0x23)) {
            SYS_SetFlag(g_SceneFlags, 0x23);
        }
    }
    if (g_GameAreaId == AREA_ID_BOSS_LOOKALIKE_SAMPLE_3) {
        if (g_GameCellType == 0 && !SYS_TestFlag(g_SceneFlags, 0x24)) {
            SYS_SetFlag(g_SceneFlags, 0x24);
        }
        if (g_GameCellType == 1 && !SYS_TestFlag(g_SceneFlags, 0x25)) {
            Scene_BeginSampleFight(2);
        }
    }
    if (g_GameAreaId == AREA_ID_BOSS_LOOKALIKE_SAMPLE_4) {
        if (g_GameCellType == 0 && !SYS_TestFlag(g_SceneFlags, 0x26)) {
            SYS_SetFlag(g_SceneFlags, 0x26);
        }
        if (g_GameCellType == 1 && !SYS_TestFlag(g_SceneFlags, 0x27)) {
            Scene_BeginSampleFight(3);
        }
    }
    if (g_GameAreaId == AREA_ID_BOSS_LOOKALIKE_SAMPLE_5_6) {
        if (g_GameCellType == 0 && !SYS_TestFlag(g_SceneFlags, 0x28)) {
            Scene_BeginSampleFight(4);
        }
        if (g_GameCellType == 1 && !SYS_TestFlag(g_SceneFlags, 0x29)) {
            Scene_BeginSampleFight(5);
        }
    }
    if (g_GameAreaId == AREA_ID_BOSS_LOOKALIKE_SAMPLE_7) {
        if (g_GameCellType == 0 && !SYS_TestFlag(g_SceneFlags, 0x2A)) {
            Scene_BeginSampleFight(6);
        }
        if (g_GameCellType == 1 && !SYS_TestFlag(g_SceneFlags, 0x2B)) {
            SYS_SetFlag(g_SceneFlags, 0x2B);
        }
    }
    if (g_GameAreaId == AREA_ID_BOSS_LOOKALIKE_SAMPLE_8 && g_GameCellType == 0 && !SYS_TestFlag(g_SceneFlags, 0x2C)) {
        Scene_BeginSampleFight(7);
    }
    if (g_GameAreaId == AREA_ID_BOSS_LOOKALIKE_SAMPLE_9) {
        if (g_GameCellType == 0 && !SYS_TestFlag(g_SceneFlags, 0x2D)) {
            SYS_SetFlag(g_SceneFlags, 0x2D);
        }
        if (g_GameCellType == 1 && !SYS_TestFlag(g_SceneFlags, 0x2E)) {
            Scene_BeginSampleFight(8);
        }
    }
    if (g_GameAreaId == AREA_ID_BOSS_LOOKALIKE_SAMPLE_10_11_12 && g_GameCellType == 0 &&
        !SYS_TestFlag(g_SceneFlags, 0x2F)) {
        Scene_BeginSampleFight(9);
    }
    if (g_GameAreaId == AREA_ID_EDEN_TEEPO_FIGHT && SYS_TestFlag(g_SceneFlags, 0x12)) {
        g_AreaDrawFlags = 0;
    }
    if (g_GameAreaId == AREA_ID_MYRIA_STATION_AFTER_SAMPLES && g_GameCellType == 2) {
        if (!SYS_TestFlag(g_SceneFlags, 0)) {
            SYS_SetFlag(g_SceneFlags, 0);
            Scene_SetupParty(3);
        }
        if (SYS_TestFlag(g_SceneFlags, 0x15) && !SYS_TestFlag(g_SceneFlags, 0x16)) {
            slot = Actor_FindFreeSpawned();
            if (slot != 0xFF) {
                g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[slot].type         = 0xAF;
            }
            Scene_BandSpawn(TO_COORD_HALF(46), TO_COORD(109), 2, 3, 3);
            Scene_RunScenario(3);
            Scene_SetupParty(0xA);
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
        }
    }
    if (g_GameAreaId == AREA_ID_MYRIA_STATION_MYRIA_ROOM) {
        if (SYS_TestFlag(g_SceneFlags, 2) && !SYS_TestFlag(g_SceneFlags, 3)) {
            Scene_BandSpawn(TO_COORD(68), TO_COORD(2), 0xC, 6, 1);
        }
        if (SYS_TestFlag(g_SceneFlags, 0xA) && !SYS_TestFlag(g_SceneFlags, 0xB)) {
            SND_BGMRequest(0xA2);
            g_AreaDrawFlags = 0;
        }
        if (SYS_TestFlag(g_SceneFlags, 0x13)) {
            if (!SYS_TestFlag(g_SceneFlags, 0x14)) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                Scene_RunScenario(2);
                Scene_SetupParty(0x13);
            } else if (!SYS_TestFlag(g_SceneFlags, 0x15)) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_DESERT_OF_DEATH_MAP &&
        SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], DESERT_FLAG_INTRO)) {
        g_SpawnedActors[0].header.flags |= ACTOR_FLAG_HIDDEN;
    }
    if (g_GameAreaId == AREA_ID_MYRIA_STATION_MYRIA_FIGHT) {
        if (SYS_TestFlag(g_SceneFlags, 0x13)) {
            slot = Actor_FindFreeSpawned();
            if (slot != 0xFF) {
                g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[slot].type         = 0xAB;
            }
            slot = Actor_FindFreeSpawned();
            if (slot != 0xFF) {
                g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[slot].type         = 0xB0;
            }
            g_SceneShakeShift = 4;
            g_AreaDrawFlags   = AREA_DRAW_ALL_FLAGS;
        }
        if (SYS_TestFlag(g_SceneFlags, 0x14) && !SYS_TestFlag(g_SceneFlags, 0x15)) {
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
        }
        if (SYS_TestFlag(g_SceneFlags, 0x15) && !SYS_TestFlag(g_SceneFlags, 0x16)) {
            g_SceneShakeShift = 4;
            g_AreaDrawFlags   = AREA_DRAW_ALL_FLAGS;
        }
    }
    g_ScenarioMode = 2;
}

/* func_801FA6BC */
MATCH void Scene_BeginSampleFight(u8 point) {
    u8  slot;
    s32 row;
    s32 x;
    s32 y;

    Game_SetScriptActive();
    g_ScriptVars[0]  = 1;
    slot             = Actor_FindFreeSpawned();
    g_SceneActorSlot = slot;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags     = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[g_SceneActorSlot].type = 0x89;
        g_SpawnedActors[g_SceneActorSlot].link = point;
    }
    row                 = point * 10;
    g_AreaScrollTargetX = LOH(g_SampleEncounters[row]) << 8;
    g_AreaScrollTargetY = LOH(g_SampleEncounters[row + 2]) << 8;
    Area_InitMapRenderer();
    g_Game.gather.active = 0;
    Scene_SetupParty(0);
    x = LOH(g_SampleEncounters[row + 4]) << 8;
    y = LOH(g_SampleEncounters[row + 6]) << 8;
    g_Game.walk_flags &= ~AREA_WALK_ACCEPT_LOCK;
    Game_BattleStartEncounter(x, y, g_SampleEncounters[row + 9]);
    g_AreaDrawMode           = GFX_LAYER_BATTLE_SCENE;
    g_ScenarioState.step     = 2;
    g_ScenarioState.sub_step = 0;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_SpawnActor.inc.c"

/* func_801FA854 */
MATCH bool Scene_SpawnActor(u8 type, s16 angle_x, s16 angle_y, s16 angle_z, u8 layer,
                            s32 vx){SCENE_SPAWN_ACTOR(g_SceneActorSlot)}

/* func_801FA998 */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801FA9D4 */
MATCH void Scene_ModeIdle(void) {
}

/* func_801FA9DC */
MATCH void Scene_RunDesertGuide(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 0;
                Scene_SetupParty(1);
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 1) {
                u8* flags;

                SYS_SetFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], DESERT_FLAG_INTRO);
                Game_RequestAreaChange(AREA_ID_DESERT_OF_DEATH_MAP, TO_COORD(0x1000), TO_COORD(0x1400),
                                       FACING_UP_RIGHT);
                flags                          = &g_ScenarioState.flags_01;
                g_SaveData.return_point.facing = FACING_UP_RIGHT;
                g_SaveData.desert.clock        = 0;
                g_ScenarioState.sub_step       = 2;
                g_GamePrevSelection            = g_SaveData.snd_bgm_id;
                *flags |= 1;
            }
            break;
        case 2:
            if (!WINDOW_EFFECT_BUSY()) {
                SCENARIO_MESSAGE_WAIT(MSG_SCENA15_018, 3);
            }
            break;
        case 3:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Scene_SpawnActor(0x13, g_AreaCameraAngle.vx, g_AreaCameraAngle.vy, -ANGLE_45, 0x20, 0);
                g_ScenarioState.sub_step = 4;
            } else {
                UI_CursorDraw(152, 40, 0);
            }
            break;
        case 4:
            if (!(g_SpawnedActors[g_SceneActorSlot].header.flags & 1)) {
                SCENARIO_MESSAGE_WAIT(MSG_SCENA15_019, 5);
            }
            break;
        case 5:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Scene_SpawnActor(0x13, g_AreaCameraAngle.vx, g_AreaCameraAngle.vy, ANGLE_90, 0x20, 0);
                g_ScenarioState.sub_step = 6;
            } else {
                UI_CursorDraw(152, 56, 0);
            }
            break;
        case 6:
            if (!(g_SpawnedActors[g_SceneActorSlot].header.flags & 1)) {
                SCENARIO_MESSAGE_WAIT(MSG_SCENA15_020, 7);
            }
            break;
        case 7:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                u8* flags;

                Game_ClearScriptActive();
                SYS_ClearFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], DESERT_FLAG_INTRO);
                Game_RequestAreaChange(AREA_ID_DESERT_ENTRANCE_CAMP, 0x1A8000, 0x1C0000,
                                       AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                flags                    = &g_ScenarioState.flags_01;
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                *flags &= ~1;
            } else {
                UI_CursorDraw(152, 16, 0);
            }
            break;
        case 20:
        case 25:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                if (g_ScenarioState.sub_step == 20) {
                    SYS_ClearFlag(g_SaveData.scene_event_flags, 0x77);
                    g_SaveData.return_point.pending = 0;
                    Game_RequestAreaChange(AREA_ID_DESERT_ENTRANCE_CAMP, 0x1A8000, 0x1C0000,
                                           AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                } else {
                    SYS_SetFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 2);
                    SYS_SetFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 3);
                    Game_RequestAreaChange(AREA_ID_DESERT_ENTRANCE_CAMP, 0x1A8000, 0x1C0000,
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
                    g_GameEntryMode = GAME_NONE;
                }
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x8A);
                g_GameRequestType        = 0xFF;
                g_GamePrevSelection      = GAME_NONE;
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.flags_01 &= ~1;
            }
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 21:
        case 22:
        case 23:
        case 24:
            break;
    }
}

/* func_801FADFC */
MATCH void Scene_RunSampleFight(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_PadStates[0].held != 0) {
                g_ScriptVars[0]          = 2;
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 3) {
                g_SpawnedActors[g_SceneActorSlot].header.mode = 2;
                g_ScenarioState.sub_step                      = 2;
            }
            break;
        case 2:
            break;
        case 3:
            Game_BattleStartScripted(g_SampleEncounters[g_SpawnedActors[g_SceneActorSlot].link * 10 + 9]);
            g_ScenarioState.timer    = 120;
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            break;
        case 5:
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, g_SampleEncounters[g_SpawnedActors[g_SceneActorSlot].link * 10 + 8]);
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* func_801FAFA8 */
MATCH void Scene_RunStationVisions(void) {
    u8* vars;
    s32 i;
    s32 r;

    switch (g_ScenarioState.sub_step) {
        case 0:
            EMI_ArchiveLoad(EMI_SLOT_SCE15EF0);
            Scene_SetupParty(4);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 0xB) {
                if ((u8)Scene_SpawnActor(0x13, -0x32A, g_AreaCameraAngle.vy, 0x80, 0x70, 0)) {
                    g_ScenarioState.sub_step = 2;
                }
            }
            break;
        case 2:
            if (EMI_IsReady()) {
                if (g_ScriptVars[0] == 0xC) {
                    g_SceneActorSlot = Actor_FindFreeSpawned();
                    if (g_SceneActorSlot != GAME_NONE) {
                        g_SpawnedActors[g_SceneActorSlot].header.flags = ACTOR_FLAG_IN_USE;
                        g_SpawnedActors[g_SceneActorSlot].type         = 0x9C;
                        g_ScenarioState.timer                          = 240;
                        g_ScenarioState.sub_step                       = 3;
                    }
                }
            }
            break;
        case 3:
            if (--g_ScenarioState.timer == 0) {
                g_AreaSceneMode          = 2;
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x81)) {
                if ((u8)Scene_SpawnActor(0x13, -0x2AA, g_AreaCameraAngle.vy, ANGLE_45, 0x3C, 0)) {
                    g_ScenarioState.sub_step = 5;
                }
            }
            break;
        case 5:
            if (!(g_SpawnedActors[g_SceneActorSlot].header.flags & 1)) {
                i = 5;
                do {
                    r = Scene_SetupParty((u8)i);
                    i++;
                    if ((u8)r == 0) {
                        break;
                    }
                } while ((u8)i < 9);
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 0xE) {
                Scene_BandSpawn(0x2E8000, 0x6D0000, 0, 0x13, 0);
                g_ScenarioState.timer    = 10;
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (--g_ScenarioState.timer == 0) {
                g_ScenarioState.sub_step = 8;
                g_ScriptVars[0]++;
            }
            break;
        case 8:
            if (g_ScriptVars[0] == 0x13) {
                g_ScenarioState.timer    = 10;
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (--g_ScenarioState.timer == 0) {
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                g_ScriptVars[0]++;
            }
            break;
        case 15:
            Game_ClearScriptActive();
            g_AreaSceneMode = 2;
            SYS_SetFlag(g_SceneFlags, 1);
            Scene_SetupParty(9);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 20:
            Scene_BandSpawn(0x440000, 0x20000, 4, 0xFF, 0);
            g_ScriptVars[0] = 1;
            Scene_SetupParty(1);
            g_ScenarioState.sub_step = 0x15;
            break;
        case 21:
            if (g_ScriptVars[0] == 3) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = 0x16;
            }
            break;
        case 22:
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaDrawFlags = 0;
                SCENARIO_MESSAGE_WAIT(MSG_SCENA15_003, 0x17);
            }
            break;
        case 23:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScenarioState.sub_step = 0x18;
            }
            break;
        case 24:
            SYS_SetFlag(g_SceneFlags, 2);
            Game_RequestAreaChange(AREA_ID_URKAN_TAPA_WORLD_MAP, 0x3E0000, 0x210000,
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_GameEntryMode          = GAME_NONE;
            g_GameRequestType        = 0xFF;
            g_GamePrevSelection      = 0x8E;
            g_ScenarioState.sub_step = 0x19;
            break;
        case 25:
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_AreaCameraOffsetZ      = 0x5DC;
                g_AreaCameraRefreshCount = 2;
                g_ScenarioState.sub_step = 0x1A;
            }
            break;
        case 26:
            if (g_ScriptVars[0] == 5) {
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_MYRIA_ROOM, 0x440000, 0x38000,
                                       AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                g_GameEntryMode          = 0;
                g_ScenarioState.sub_step = 0x1B;
            }
            break;
        case 27:
            vars = g_ScriptVars;
            if (*vars == 6) {
                SYS_SetFlag(g_SceneFlags, 3);
                *vars                    = 0;
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 30:
            Scene_BandSpawn(0x520000, 0x2F0000, 5, 2, 0);
            Scene_SetupParty(3);
            g_ScenarioState.sub_step = 0x1F;
            break;
        case 31:
            vars = g_ScriptVars;
            if (*vars == 2) {
                SYS_SetFlag(g_SceneFlags, 4);
                *vars                    = 0;
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 40:
            g_ScriptVars[0] = 0xA;
            Scene_SetupParty(4);
            g_ScenarioState.sub_step = 0x29;
            break;
        case 41:
            if (g_ScriptVars[0] == 0xC) {
                SYS_SetFlag(g_SceneFlags, 5);
                Game_RequestAreaChange(AREA_ID_JUNK_TOWN, 0x140000, 0x10000, AREA_ENTRY_MAP_LOADING | FACING_UP);
                g_ScenarioState.sub_step = 0x2A;
                g_GamePrevSelection      = g_SaveData.snd_bgm_id;
            }
            break;
        case 42:
            if (g_ScriptVars[0] == 0xE) {
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_MYRIA_ROOM, 0x250000, 0x3A0000,
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN);
                g_ScenarioState.sub_step = 0x2B;
            }
            break;
        case 43:
            if (g_ScriptVars[0] == 0) {
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneFlags, 6);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 50:
            SYS_SetFlag(g_SceneFlags, 7);
            Game_RequestAreaChange(AREA_ID_DAUNA_MINE_WORKER, 0x1A0000, 0x170000, AREA_ENTRY_MAP_LOADING | FACING_LEFT);
            g_GameRequestType        = 0xFF;
            g_GamePrevSelection      = 0x8E;
            g_ScenarioState.sub_step = 0x33;
            break;
        case 51:
            if (g_ScriptVars[0] == 1) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_ScenarioState.sub_step = 0x34;
            }
            break;
        case 52:
            if (g_ScriptVars[0] == 2) {
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneFlags, 8);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_MYRIA_ROOM, 0xA0000, 0x78000,
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 16:
        case 17:
        case 18:
        case 19:
        case 28:
        case 29:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 49:
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6D58[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* D_801FE57C */
PORT(const)
Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] = {
    Scene_InitTaskArea, Scene_LightPillarGrow, Scene_LightPillarHold, Scene_LightPillarFade, Scene_LightPillarEnd};

/* D_801FE590 */
PORT(const)
Callback g_SceneActorModeHandlers[SCENE_ACTOR_MODE_HANDLER_COUNT] = {Scene_DarkenStart, Scene_DarkenRun,
                                                                     Scene_TintFadeOutStep, Scene_DarkenIdle};
/* D_801FE5A0 */
PORT(const)
Callback g_GlowModeHandlers[SCENA15_GLOW_MODE_HANDLERS_COUNT] = {Scene_GlowStart, Scene_GlowFollow, Scene_GlowFadeIn,
                                                                 Scene_GlowFadeOut};
/* D_801FE5B0 */
PORT(const)
Callback g_PartyDarkenHandlers[SCENA15_PARTY_DARKEN_HANDLERS_COUNT] = {Scene_PartySetup, Scene_TintFadeInStep,
                                                                       Scene_DarkenPartyRun, Scene_DarkenPartyEnd};
/* D_801FE5C0 */
PORT(const)
Callback g_MyriaDarkenHandlers[SCENA15_MYRIA_DARKEN_HANDLERS_COUNT] = {Scene_MyriaDarkenStart, Scene_MyriaDarkenGrow,
                                                                       Scene_MyriaDarkenHold};
/* D_801FE5CC */
PORT(const)
Callback g_BandModeHandlers[SCENA15_BAND_MODE_HANDLERS_COUNT] = {Scene_BandStart, Scene_BandGrow,  Scene_BandFlash,
                                                                 Scene_BandHold,  Scene_BandClose, Scene_BandShrink,
                                                                 Scene_ClearActor};
