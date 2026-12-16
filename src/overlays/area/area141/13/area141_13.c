/* area141: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area141_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2CE8 */
MATCH static void Area_RyuDreamTilesUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaRyuDreamTilesStepHandlers, SELF(Actor)->header.step);
}

/* func_801F2D2C */
MATCH void Area_RyuDreamTilesPlace(void) {
    u32* entry;
    s32  row;
    s32  col;
    s32  id;
    u32  value;

    SELF(Actor)->timer = 0;
    for (row = g_AreaRyuDreamTileSpans[COORD_INT(SELF(Actor)->pos.x)].y0;
         row <= g_AreaRyuDreamTileSpans[COORD_INT(SELF(Actor)->pos.x)].y_end; row++) {
        for (col = g_AreaRyuDreamTileSpans[COORD_INT(SELF(Actor)->pos.x)].x0;
             col <= g_AreaRyuDreamTileSpans[COORD_INT(SELF(Actor)->pos.x)].x_end; col++) {
            entry  = &AREA_MAP_TILES[AREA_MAP_GRID_ROW(row)[col]];
            value  = *entry;
            *entry = value & CELL_UPLOAD_MASK;
            id     = Area_CellGetId(col, row);
            if (id != 0) {
                Area_ApplyTileToQuad(*entry, &g_AreaCellPrims[id][0], 2);
            }
        }
    }
    SELF(Actor)->header.step++;
}

/* func_801F2F14 */
MATCH void Area_RyuDreamTilesWaitFlag(void) {
    switch (COORD_INT(SELF(Actor)->pos.x)) {
        case 0:
            if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 20)) {
                SELF(Actor)->header.step++;
            }
            break;
        case 1:
            if (g_AreaSceneMode == 1) {
                SELF(Actor)->header.step++;
            }
            break;
        case 2:
            if (SYS_TestFlag(g_SaveData.scene_event_flags, 122)) {
                SELF(Actor)->header.step++;
            }
            break;
        case 3:
            if (SYS_TestFlag(g_SaveData.scene_event_flags, 123)) {
                SELF(Actor)->header.step++;
            }
            break;
        case 4:
            if (SYS_TestFlag(g_SaveData.scene_event_flags, 124)) {
                SELF(Actor)->header.step++;
            }
            break;
    }
}

/* func_801F2FE4 */
MATCH void Area_RyuDreamTilesFade(void) {
    u32* entry;
    s32  row;
    s32  col;
    s32  id;
    u32  fade;
    u32  value;

    SELF(Actor)->timer += 1;
    fade = SELF(Actor)->timer <= CELL_FADE_MAX ? SELF(Actor)->timer : CELL_FADE_MAX;
    for (row = g_AreaRyuDreamTileSpans[COORD_INT(SELF(Actor)->pos.x)].y0;
         row <= g_AreaRyuDreamTileSpans[COORD_INT(SELF(Actor)->pos.x)].y_end; row++) {
        for (col = g_AreaRyuDreamTileSpans[COORD_INT(SELF(Actor)->pos.x)].x0;
             col <= g_AreaRyuDreamTileSpans[COORD_INT(SELF(Actor)->pos.x)].x_end; col++) {
            entry  = &AREA_MAP_TILES[AREA_MAP_GRID_ROW(row)[col]];
            value  = *entry;
            *entry = (value & CELL_UPLOAD_MASK) | (fade << CELL_FADE_SHIFT);
            id     = Area_CellGetId(col, row);
            if (id != 0) {
                Area_ApplyTileToQuad(*entry, &g_AreaCellPrims[id][g_GfxBufferIndex], 1);
            }
        }
    }
    if (SELF(Actor)->timer >= CELL_FADE_MAX + 2) {
        Actor_Clear();
    }
}

/* func_801F3234 */
MATCH void Area_RyuDreamDrawSparkRing(void) {
    TILE_1* tile;
    s32     depth;
    s32     flag;
    s32     shade;
    s32     i;
    s32     j;

    if (SELF(Actor)->header.step == 0) {
        SELF(Actor)->pos.z.fixed = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
        SELF(Actor)->header.step++;
    }

    if (abs(COORD_INT(g_AreaCamera.scroll_x) - COORD_INT(SELF(Actor)->pos.x)) +
            abs(COORD_INT(g_AreaCamera.scroll_y) - COORD_INT(SELF(Actor)->pos.y)) >=
        0x15) {
        return;
    }

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));

    SELF(Actor)->timer += 2;

    for (i = 0; i < 16; i++) {
        shade = ~(SELF(Actor)->timer - i * 16) & BYTE_MASK;
        for (j = 0; j < 16; j++) {
            tile = GFX_CURSOR(TILE_1);
            SetTile1(tile);
            PSX_SET_SEMI_TRANSPARENT(tile);
            setRGB0(tile, shade, shade, shade);
            g_ScratchPadVectors[0].vx =
                (SELF(Actor)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN +
                (rsin((j << 8) + (u8)(g_FrameCount << 4) * g_AreaRyuDreamSetupStream[i & 1]) >> 6) * 3;
            g_ScratchPadVectors[0].vy =
                (SELF(Actor)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN +
                (rcos((j << 8) + (u8)(g_FrameCount << 4) * g_AreaRyuDreamSetupStream[i & 1]) >> 6) * 3;
            g_ScratchPadVectors[0].vz = -SELF(Actor)->pos.z.fixed / 2 - (u8)(SELF(Actor)->timer - i * 16) * 2;
            RotTransPers(&g_ScratchPadVectors[0], (s32*)&tile->x0, &depth, &flag);
            Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(TILE_1));
        }
    }

    GFX_SET_DRAW_MODE(getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256));
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
}

/* func_801F3588 */
MATCH void Area_RyuDreamShadeOff(void) {
    Actor* actor;

    SELF(Actor)->header.flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
    actor                 = SELF(Actor);
    actor->tint.rgb.b     = 0;
    actor->tint.rgb.g     = 0;
    actor->tint.rgb.r     = 0;
    actor->tint.rgb.flags = 0;
    GFX_PaletteFreeFadeTarget(g_Self);
}

/* func_801F35E4 */
MATCH void Area_WalkToColumn69(void) {
    s32 scale;

    scale = (SELF(Actor)->pos.x.fixed - 0x450000) >> 15;
    if (scale != 0) {
        g_ScriptState->steps   = ABS(scale);
        SELF(Actor)->direction = 7;
        if (SELF(ScrollActor) == &g_ScrollActor) {
            Area_SetFacingOffsetX(g_ScrollActor.base.direction);
        } else {
            Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
        }
    }
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3688 */
MATCH void Area_RyuDreamUpdateShadeDown(void) {
    SYS_DISPATCH_BYTE(g_AreaRyuDreamShadeDownHandlers, SELF(Actor)->vars[1]);
}

/* func_801F36CC */
MATCH void Area_RyuDreamShadeDownStart(void) {
    Actor* task;

    task = SELF(Actor);
    task->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    /* FAKE: retail reloads the work pointer between the flag update and the tint stores. */
    task                        = SELF(Actor);
    task->tint.delta.b          = -60;
    task->tint.delta.g          = -60;
    task->tint.delta.r          = -60;
    SELF(Actor)->tint.rgb.flags = 1;
    Area_RyuDreamShadeDownStep();
    SELF(Actor)->vars[1] = 1;
}

/* func_801F3740 */
MATCH void Area_RyuDreamShadeDownStep(void) {
    s8     tune_a;
    s8     tune_b;
    s8     tune_c;
    Actor* spad;
    Actor* spad2;

    spad = SELF(Actor);
    spad->pos.x.fixed += spad->vel.x;
    spad->pos.y.fixed += spad->vel.y;
    tune_a = spad->tint.delta.r;
    if (tune_a != -0x80) {
        spad->tint.delta.r = (tune_a - 2);
    }
    spad2  = SELF(Actor);
    tune_b = spad2->tint.delta.g;
    if (tune_b != -0x80) {
        spad2->tint.delta.g = (tune_b - 2);
        spad2               = SELF(Actor);
    }
    tune_c = spad2->tint.delta.b;
    if (tune_c != -0x80) {
        spad2->tint.delta.b = (tune_c - 2);
    }
    if ((SELF(Actor)->tint.raw & ~0xFF) == 0x80808000) {
        SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
        SELF(Actor)->vars[1] = 0;
    } else {
        g_ScriptState->cursor -= 2;
    }
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3838 */
MATCH void Area_RyuDreamUpdateShadeUp(void) {
    SYS_DISPATCH_BYTE(g_AreaRyuDreamShadeUpHandlers, SELF(Actor)->vars[1]);
}

/* func_801F387C */
MATCH void Area_RyuDreamShadeUpStart(void) {
    Actor* work;

    SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    SELF(Actor)->tint.rgb.flags = 1;
    work                        = SELF(Actor);
    work->tint.delta.b          = -0x80;
    work->tint.delta.g          = -0x80;
    work->tint.delta.r          = -0x80;
    Area_RyuDreamShadeUpStep();
    SELF(Actor)->vars[1] = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FadeActorTint.inc.c"

/* func_801F390C */
MATCH void Area_RyuDreamShadeUpStep(void) {
    AREA_FADE_ACTOR_TINT_BODY(4);
}

/* func_801F3A38 */
MATCH void Area_RyuDreamAnswerRoute(void) {
    SYS_SetFlag(g_SaveData.scene_event_flags, 125);
    if (g_UIMessageChoice == 0) {
        Game_SetScriptActive();
        Area_ScrollStartRoute(3);
        Area_CellSetRun(g_AreaRyuDreamBridgeCellRun, 0);
        g_SaveData.scene_event.mode = 0x34;
        g_SaveData.scene_event.step = 0x32;
        g_UIMessageState.request    = MSG_AREA141_005;
    } else {
        g_UIMessageState.request = MSG_AREA141_006;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClear.inc.c"

/* func_801F3B04 */
MATCH void Area_RyuDreamInitCells(void) {
    u8 i;

    if (g_GameCellType == 0) {
        Area_CellSetRun(g_AreaRyuDreamCellRuns[0], 1);
        Area_CellSetRun(g_AreaRyuDreamCellRuns[1], 1);
    }
    if (g_GameCellType == 1) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 122) == 0) {
            i = 2;
            do {
                Area_CellSetRun(g_AreaRyuDreamCellRuns[i], 1);
                i++;
            } while (i < 4);
        } else {
            i = 2;
            do {
                Area_CellSetRun(g_AreaRyuDreamCellRuns[i], 0);
                i++;
            } while (i < 4);
        }
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 123) == 0) {
            i = 4;
            do {
                Area_CellSetRun(g_AreaRyuDreamCellRuns[i], 1);
                i++;
            } while (i < 6);
        } else {
            i = 4;
            do {
                Area_CellSetRun(g_AreaRyuDreamCellRuns[i], 0);
                i++;
            } while (i < 6);
        }
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 124) == 0) {
            i = 6;
            do {
                Area_CellSetRun(g_AreaRyuDreamCellRuns[i], 1);
                i++;
            } while (i < 8);
        } else {
            i = 6;
            do {
                Area_CellSetRun(g_AreaRyuDreamCellRuns[i], 0);
                i++;
            } while (i < 8);
        }
    }
    if (g_GameCellType == 2) {
        Area_CellSetRun(g_AreaRyuDreamBridgeCellRun, 1);
    }
}
