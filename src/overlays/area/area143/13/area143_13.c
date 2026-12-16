/* area143: one source file; the bytes show no boundary inside this image. */
#include "area143_13.h"

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(143);

static void Area_SparkEmittersSeed(void);
static s32  Area_SparksStep(void);
static void Area_DragnierSurfaceDrawRing(s32 height, s32 y, s32 flag);
static void Area_DrawLightPillar(s32* pos);

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C04 */
#include "overlays/area/shared/Area_RunMode.inc.c"

static void Area_SparksInit(void);

/* func_801F2C48 */
MATCH void Area_SparksStart(void) {
    Actor* work;

    work              = SELF(Actor);
    work->pos.x.fixed = g_Game.members[0].pos.x.fixed;
    work->pos.y.fixed = g_Game.members[0].pos.y.fixed;
    work->pos.z.fixed = g_Game.members[0].pos.z.fixed;
    Area_SparksInit();
    Area_SparkEmittersSeed();
    work = SELF(Actor);
    work->header.mode++;
}

/* func_801F2CB4 */
MATCH void Area_SparksPour(void) {
    if (g_ScriptVars[0] == 0xC) {
        SELF(Actor)->header.mode++;
    }
    Area_StepSparkEmitters();
    Area_SparksStep();
}

/* func_801F2D08 */
MATCH void Area_SparksEnd(void) {
    if (!(Area_SparksStep() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* func_801F2D3C */
MATCH static void Area_SparksInit(void) {
    AREA_SPRITE_SPARKS_CLEAR();
}

/* Shared code, placed here for link order. */
#include "shared/Area_FindFreeSpriteRow.inc.c"

/* func_801F2DB8 */
MATCH static void Area_SparkDraw(SpriteSpark* spark) {
    TILE_1* tile1;
    TILE*   tile;

    if (spark->blink != 0) {
        tile1 = GFX_CURSOR(TILE_1);
        SetTile1(tile1);
        Camera_ProjectPoint(&spark->pos.vx, (DVECTOR*)&tile1->x0);
        tile1->b0 = 0;
        tile1->g0 = 0;
        tile1->r0 = 0;
        {
            Coord cell_x = {spark->pos.vx};
            Coord cell_y = {spark->pos.vy};

            Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(TILE_1));
        }

        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y),
                    NULL);
        {
            Coord cell_x = {spark->pos.vx};
            Coord cell_y = {spark->pos.vy};

            Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(DR_MODE));
        }

        tile = GFX_CURSOR(TILE);
        SetTile(tile);
        PSX_SET_SEMI_TRANSPARENT(tile);
        Camera_ProjectPoint(&spark->pos.vx, (DVECTOR*)&tile->x0);
        setWH(tile, 3, 3);
        tile->b0 = 8;
        tile->g0 = 8;
        tile->r0 = 8;
        tile->x0 -= 1;
        tile->y0 -= 1;
        {
            Coord cell_x = {spark->pos.vx};
            Coord cell_y = {spark->pos.vy};

            Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(TILE));
        }
    }
}

/* func_801F2EF0 */
MATCH static s32 Area_SparksStep(void) {
    SpriteSpark* spark;
    MATRIX       camera;
    s32          active;
    s32          step;
    u16          i;
    u8           life;

    active                          = 0;
    g_AreaDragnierSurfaceSparkCount = 0;
    Camera_SetMatrix(&camera);
    spark = AREA_SPRITE_SPARKS;
    i     = 0;
    do {
        if (spark->active != 0) {
            g_AreaDragnierSurfaceSparkCount++;
            step           = spark->z_delta + 0x20000;
            spark->z_delta = step;
            spark->pos.vz += step;
            spark->blink ^= 1;
            Area_SparkDraw(spark);
            life        = spark->life - 1;
            spark->life = life;
            active      = 1;
            if (life == 0) {
                spark->active = 0;
                spark->unk_01 = 0;
            }
        }
        spark++;
        i++;
    } while (i < SPRITE_SPARK_COUNT);
    return active;
}

/* Shared code, placed here for link order. */
#include "shared/Area_SeedSparkEmitters.inc.c"

/* func_801F2FE0 */
MATCH static void Area_SparkEmittersSeed(void){AREA_SEED_SPARK_EMITTERS(g_AreaDragnierSurfaceSparkEmitterOffsets)}
/* func_801F30A0 */
/* Shared code, placed here for link order. */
#include "shared/Area_StepSparkEmitters.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F31EC */
#include "overlays/area/shared/Area_RunStep.inc.c"

/* func_801F3230 */
MATCH void Area_DragnierRingWait(void) {
    if (g_AreaSceneMode != 1) {
        return;
    }
    SELF(Actor)->param.value = 0;
    SELF(Actor)->pos.z.fixed = 0;
    SELF(Actor)->header.step += 1;
}

/* func_801F3278 */
MATCH void Area_DragnierRingSweep(void) {
    s32 z;
    s32 height;
    s32 top;
    s32 bottom;

    z                        = SELF(Actor)->pos.z.fixed;
    height                   = z + 8;
    SELF(Actor)->pos.z.fixed = height;
    if (height < 0x100) {
        top = height;
    } else {
        top = 0x100;
    }

    bottom = z - 0x18;
    CLAMP_MIN(bottom, 0);

    Area_DragnierSurfaceDrawRing(top, bottom, 1);

    if (bottom >= 0x100) {
        SELF(Actor)->pos.z.fixed = 0;
        SELF(Actor)->header.step++;
    }
}

/* func_801F3304 */
MATCH void Area_DragnierRingExpand(void) {
    s32 current;
    s32 height;
    s32 top;
    s32 value;
    s32 point1;
    s32 point2;
    s32 point3;
    s32 point4;
    s32 point5;
    s32 point6;
    s32 point7;
    s32 point8;

    current                  = SELF(Actor)->pos.z.fixed;
    height                   = current + 8;
    SELF(Actor)->pos.z.fixed = height;
    if (height < 0x100) {
        top = height;
    } else {
        top = 0x100;
    }

    point1 = current - 0x18;
    if (point1 < 0) {
        point1 = 0;
    }
    value = 0x100;
    if (point1 < 0x100) {
        value = point1;
    }
    point1 = value;
    point2 = current - 0x38;
    if (point2 < 0) {
        point2 = 0;
    }
    value = 0x100;
    if (point2 < 0x100) {
        value = point2;
    }
    point2 = value;
    point3 = current - 0x58;
    if (point3 < 0) {
        point3 = 0;
    }
    value = 0x100;
    if (point3 < 0x100) {
        value = point3;
    }
    point3 = value;
    point4 = current - 0x78;
    if (point4 < 0) {
        point4 = 0;
    }
    value = 0x100;
    if (point4 < 0x100) {
        value = point4;
    }
    point4 = value;
    point5 = current - 0x98;
    CLAMP_MIN(point5, 0);
    value = 0x100;
    if (point5 < 0x100) {
        value = point5;
    }
    point5 = value;
    point6 = SELF(Actor)->pos.z.fixed - 0xC0;
    CLAMP_MIN(point6, 0);
    value = 0x100;
    if (point6 < 0x100) {
        value = point6;
    }
    point6 = value;
    point7 = SELF(Actor)->pos.z.fixed - 0xE0;
    CLAMP_MIN(point7, 0);
    value = 0x100;
    if (point7 < 0x100) {
        value = point7;
    }
    point7 = value;
    point8 = SELF(Actor)->pos.z.fixed - 0x100;
    CLAMP_MIN(point8, 0);
    value = 0x100;
    if (point8 < 0x100) {
        value = point8;
    }
    point8 = value;

    Area_DragnierSurfaceDrawRing(top, point1, 1);
    Area_DragnierSurfaceDrawRing(point1, point2, 0);
    Area_DragnierSurfaceDrawRing(point2, point3, 1);
    Area_DragnierSurfaceDrawRing(point3, point4, 0);
    Area_DragnierSurfaceDrawRing(point4, point5, 1);
    Area_DragnierSurfaceDrawRing(point5, point6, 0);
    Area_DragnierSurfaceDrawRing(point6, point7, 1);
    Area_DragnierSurfaceDrawRing(point7, point8, 0);

    if (top >= 0x100 && SELF(Actor)->param.value == 0) {
        Area_CellSetPalette(0xB, 0x22);
        SELF(Actor)->param.value = 1;
    }
    if (point8 >= 0x100) {
        g_AreaSceneMode = 2;
        Actor_Clear();
    }
}

/* Draws the light beam's ring band: thirty-two textured quads between the rim at radius height and
 * the rim at radius y. */
/* func_801F3584 */
MATCH static void Area_DragnierSurfaceDrawRing(s32 height, s32 y, s32 flag) {
    POLY_FT4* prim;
    s32       i;
    s32       j;
    s32       angle;
    s32       p;
    s32       otz;

    g_ScratchPad.screen[0] = -0x3A40;
    g_ScratchPad.screen[1] = -0x2F40;
    g_ScratchPad.screen[2] = -0x3C0;

    for (i = 0; i < 0x20; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);

        /* The rim at height. */
        for (j = 0; j < 2; j++) {
            angle = i + j;
            angle <<= 7;
            g_ScratchPadVectors[j].vx = g_ScratchPad.screen[0];
            g_ScratchPadVectors[j].vy = g_ScratchPad.screen[1] - ((rsin(angle) * height) >> 13);
            g_ScratchPadVectors[j].vz = g_ScratchPad.screen[2] + ((rcos(angle) * height) >> 13);
        }

        /* The rim at y. */
        for (j = 0; j < 2; j++) {
            angle = i + j;
            angle <<= 7;
            g_ScratchPadVectors[j + 2].vx = g_ScratchPad.screen[0];
            g_ScratchPadVectors[j + 2].vy = g_ScratchPad.screen[1] - ((rsin(angle) * y) >> 13);
            g_ScratchPadVectors[j + 2].vz = g_ScratchPad.screen[2] + ((rcos(angle) * y) >> 13);
        }

        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &otz);

        SetSemiTrans(prim, 0);
        /* The chained store writes b0 first, as retail does. */
        prim->r0 = prim->g0 = prim->b0 = 0x50;
        prim->clut                     = getClut(0, 485);
        prim->tpage                    = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, (flag << 7) + 0x140, 256);
        setUV4(prim, g_AreaDragnierSurfaceRingTexOrigins[flag].x + ((rsin(i << 7) * height) >> 16),
               g_AreaDragnierSurfaceRingTexOrigins[flag].y + ((rcos(i << 7) * height) >> 16),
               g_AreaDragnierSurfaceRingTexOrigins[flag].x + ((rsin((i + 1) << 7) * height) >> 16),
               g_AreaDragnierSurfaceRingTexOrigins[flag].y + ((rcos((i + 1) << 7) * height) >> 16),
               g_AreaDragnierSurfaceRingTexOrigins[flag].x + ((rsin(i << 7) * y) >> 16),
               g_AreaDragnierSurfaceRingTexOrigins[flag].y + ((rcos(i << 7) * y) >> 16),
               g_AreaDragnierSurfaceRingTexOrigins[flag].x + ((rsin((i + 1) << 7) * y) >> 16),
               g_AreaDragnierSurfaceRingTexOrigins[flag].y + ((rcos((i + 1) << 7) * y) >> 16));

        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0, sizeof(POLY_FT4));
    }
}

/* func_801F3988 */
MATCH void Area_AnswerMasterTeachReady(void) {
    s32 message;

    if (g_UIMessageChoice != 0) {
        message = 0x54;
    } else if (g_SaveData.found_genes != 0x3FFFF) {
        message = 0x53;
    } else {
        g_UIMessageRequest = MSG_AREA143_MASTER_TEACH_READY;
        return;
    }
    g_UIMessageRequest = message;
    g_MenuMasterStep   = MASTER_STEP_APPLY_MODE;
}

/* Area_AnswerMasterSubStep3 */
/* func_801F39E4 */
MATCH void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_AnswerMasterSubStep5 */
/* func_801F3A14 */
MATCH void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F3A44 */
MATCH void Area_AnswerMasterFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA143_MASTER_FAREWELL);
}

/* func_801F3A88 */
MATCH void Area_AnswerDragnierFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA143_MASTER_FAREWELL);
}

/* func_801F3ACC */
MATCH void UI_MessageAnswerSelect(void) {
    WORLD_SELECT_ANSWER_MESSAGE(0x4A, 0x49);
}

/* func_801F3AF4 */
MATCH void Area_AnswerDragnierPortal(void) {
    Actor* work;

    if (g_UIMessageChoice == 0) {
        Game_SetScriptActive();
        g_ScenarioState.step = 8;
        if (g_UIMessageRequest == 0x44) {
            work                     = g_ScriptActor;
            g_ScenarioState.sub_step = 8;
            g_UIMessageRequest       = MSG_AREA143_075;
            /* FAKE: retail keeps the count load after the request store. */
            FAKE_ORDER_FENCE();
            work->script_cursor++;
        } else {
            g_ScenarioState.sub_step = 0xA;
            g_UIMessageRequest       = MESSAGE_NONE;
        }
    } else {
        g_UIMessageRequest = MSG_AREA143_076;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClearRequest.inc.c"

#include "overlays/area/shared/UI_MessageClear.inc.c"

/* func_801F3C10 */
#include "overlays/area/shared/Area_EnterRelayPointPortal.inc.c"

#include "overlays/area/shared/Area_ActorRunAreaStep.inc.c"

/* func_801F3C74 */
#include "overlays/area/shared/UI_MessageShowPartySlot0.inc.c"

#include "overlays/area/shared/Area_SkipScriptIfAdultRyu.inc.c"

/* Script condition: g_GameCellType is 1, the high halves of x and y fall in
 * 0x37..0x39 and 0x64..0x66, and g_Game.members[0].facing is 0, 6 or 7; the match clears the
 * first script variable and calls Scene_SetupParty(0). */
/* func_801F3D78 */
MATCH s32 Area_DragnierStepHook(s32 x, s32 y) {
    if (g_GameArea.cell_type == 1 && (FIX_INT(x) - 55) < 3U) {
        if ((FIX_INT(y) - 100) < 3U &&
            (g_Game.members[0].facing == FACING_UP_LEFT || (g_Game.members[0].facing - 6) < 2U)) {
            *g_ScriptVars = 0;
            Scene_SetupParty(0);
            return 1;
        }
    }
    return 0;
}

/* func_801F3E00 */
MATCH s32 Area_DragnierStartMasterEvent(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.mode      = SCENE_EVENT_MASTER;
    g_SaveData.scene_event.selection = 0xF;
    if (g_AreaSceneMode == 0) {
        g_AreaSceneMode             = 1;
        g_SaveData.scene_event.step = 5;
    }
    return 0;
}

/* func_801F3E60 */
MATCH void Area_DragnierDimPalettes(s32 shift) {
    s32        block;
    s32        i;
    u16*       destination;
    const u16* source;
    u16*       out;
    const u16* in;
    u32        color;
    s32        red;
    s32        green;
    s32        blue;

    block       = 3;
    destination = g_AreaPaletteCopy[3];
    source      = g_AreaPaletteArena[3];

    do {
        i   = 0;
        out = destination;
        in  = source;

        do {
            color  = *in++;
            red    = (s32)(PSX_COLOR_R(color)) >> shift;
            green  = (s32)((color & 0xFFFFu) >> 5 & 0x1F) >> shift;
            blue   = (s32)((color & 0xFFFFu) >> 10 & 0x1F) >> shift;
            *out++ = (u16)((color & PSX_COLOR_STP_BIT) | (blue << 10) | (green << 5) | red);
            i++;
        } while (i < 0x100);

        destination += 0x100;
        block++;
        source += 0x100;
    } while (block < 0xE);

    g_GfxPalettePending = 1;
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3F04 */
MATCH static void Area_RunPillarMode(void) {
    SYS_DISPATCH_BYTE(g_AreaDragnierSurfacePillarModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Area_ActorSnapToGround.inc.c"

#include "overlays/area/shared/Area_DrawActorLightPillar.inc.c"

#include "overlays/area/shared/Area_DrawLightPillar.inc.c"
