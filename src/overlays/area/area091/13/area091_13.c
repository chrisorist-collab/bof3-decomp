/* area091: one source file; the bytes show no boundary inside this image. */
#include "area091_13.h"

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(91);

/* func_801F2C04 */
MATCH void Area_AnswerMasterFlowerJewel(void) {
    if (MENU_SELECTION_IDLE()) {
        if (Item_Count(ITEM_CATEGORY_ITEM, ITEM_FLOWER_JEWEL, 0) != 0) {
            Item_Remove(ITEM_CATEGORY_ITEM, ITEM_FLOWER_JEWEL, 1, 0);
            g_UIMessageState.request = MSG_AREA091_MASTER_ACCEPT_APPRENTICE;
            return;
        }
        g_UIMessageState.request = MSG_AREA091_MASTER_NO_ITEM;
    } else {
        g_UIMessageState.request = MSG_AREA091_MASTER_FAREWELL;
    }
    g_MenuMasterStep = MASTER_STEP_APPLY_MODE;
}

/* Area_AnswerMasterSubStep3 */
/* func_801F2C84 */
MATCH void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_AnswerMasterSubStep5 */
/* func_801F2CB4 */
MATCH void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F2CE4 */
MATCH void Area_AnswerMasterFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA091_MASTER_FAREWELL);
}

/* func_801F2D28 */
MATCH void Area_AnswerMeryleepFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA091_MASTER_FAREWELL);
}

/* func_801F2D6C */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunSubStep.inc.c"

/* func_801F2DB0 */
MATCH void Area_ShrineCheckLeaderAndTiara(void) {
    if (*g_SaveData.party.order[PARTY_ORDER_FIELD] != CHAR_ID_PECO &&
        *g_SaveData.party.order[PARTY_ORDER_FIELD] != CHAR_ID_TEEPO) {
        g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
        return;
    }
    if (Item_Count(ITEM_CATEGORY_ITEM, ITEM_FAERIE_TIARA, 0) == 0) {
        g_AreaSceneMode = 1;
        g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
        return;
    }
    Game_SetScriptActive();
    SELF(Actor)->vars[1] += 1;
}

/* func_801F2E6C */
MATCH void Area_ShrineWaitLeaderStop(void) {
    if (g_Game.members[0].u.field.mode.unsigned_value == 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
        SELF(Actor)->counter     = 0;
        SELF(Actor)->param.value = 0;
        SELF(Actor)->vars[1] += 1;
    }
}

/* func_801F2ED4 */
MATCH static void Area_ShrineDrawYellowDisc(u16 radius, u16 color) {
    SVECTOR  pos;
    SVECTOR  rot;
    MATRIX   matrix;
    POLY_G3* prim;
    s32      flag;
    s32      p;
    s32      otz;
    s32      cell_x;
    s32      cell_y;
    s32      angle;
    s32      i;

    PushMatrix();
    setVector(&rot, 0, 0, 0);
    setVector(&pos, -0x3040, -0x3300, 0x80);
    RotTrans(&pos, (VECTOR*)matrix.t, &flag);
    RotMatrix(&rot, &matrix);
    MulMatrix2(&g_CameraMatrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    cell_x = TO_COORD(31) + COORD_HALF;
    cell_y = TO_COORD(26);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 896, 256), NULL);
    Area_CellAddPrim(cell_x, cell_y, 2, sizeof(DR_MODE));

    i = 0;
    do {
        angle = i << 7;
        /* FAKE: the counter's spare refs keep it in s1; the plain loop leaves the
         * scratch-vector pointer there and the two swap (19 rows). */
        FAKE(i++; i--);
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[0].vz = 0;
        setVector(&g_ScratchPadVectors[1], (s16)FIXED_MUL(radius, rcos(angle)), (s16)FIXED_MUL(radius, rsin(angle)), 0);
        i++;
        angle = i << 7;
        setVector(&g_ScratchPadVectors[2], (s16)FIXED_MUL(radius, rcos(angle)), (s16)FIXED_MUL(radius, rsin(angle)), 0);
        prim = GFX_CURSOR(POLY_G3);
        setPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &p, &otz);
        setRGB0(prim, color, color, 0);
        setRGB1(prim, 0, 0, 0);
        setRGB2(prim, 0, 0, 0);
        Area_CellAddPrim(cell_x, cell_y, 2, sizeof(POLY_G3));
    } while (i < 32);
    PopMatrix();
}

/* func_801F312C */
MATCH void Area_ShrineExpandLightAndPan(void) {
    Actor* actor;
    u32    value;

    SELF(Actor)->counter += 1;
    if (SELF(Actor)->counter == 0x1E) {
        actor = SELF(Actor);
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 107) == 0) {
            SYS_SetFlag(g_SaveData.scene_event_flags, 107U);
            value = 0;
        } else {
            value = 1;
        }
        Scene_SetupParty(value);
        g_AreaCamera.scroll_x.fixed = TO_COORD(31) + COORD_HALF;
        g_AreaCamera.scroll_y.fixed = TO_COORD(26);
        SELF_SET(actor);
        g_AreaCameraSpeed = 0x20;
        actor->vars[1] += 1;
    }
    Area_ShrineDrawYellowDisc(SELF(Actor)->counter * 10, 0xFF);
}

/* func_801F3228 */
MATCH void Area_ShrineClearPaletteAndReveal(void) {
    Actor* task;
    s32    i;
    u8     cell;
    u32    row;
    u32    col;
    uptr   palette;
    u16*   colors;

    if (g_AreaCameraMoving == 0) {
        task                   = SELF(Actor);
        task->pos.x.fixed      = TO_COORD_HALF(31);
        task->voice_flags.raw  = 0;
        task->pos.y.fixed      = TO_COORD(26);
        COORD_INT(task->pos.z) = -0x100;
        task->header.flags &= ~ACTOR_FLAG_HIDDEN;
        SELF(Actor)->vars[1]++;
        i = 0;
        do {
            cell      = SELF(Actor)->clut_select;
            row       = (cell >> 3) * AREA_PALETTE_ROW;
            palette   = (uptr)g_AreaPaletteCopy + row;
            col       = (cell & 7) * AREA_PALETTE_UNIT;
            colors    = (u16*)(col + palette);
            colors[i] = 0;
            i++;
        } while (i < 32);
        g_GfxPalettePending++;
        SELF(Actor)->param.value = 0;
        SELF(Actor)->counter     = 2;
    }
    Area_ShrineDrawYellowDisc(300, 0xFF);
}

/* Keeps the store's palette address terms materialising in retail's order. */
static inline uptr Area_PaletteAddr(uptr base, uptr offset) {
    return base + offset;
}

/* func_801F3318 */
MATCH void Area_ShrineFadeInPalette(void) {
    u16* colors;
    u16* entry;
    u16  color_a;
    u16  color_b;
    u8   index;
    uptr work;
    s32  mirror;
    u8   cell;
    u32  row;
    u32  col;
    uptr palette;
    uptr srow;
    u16* faded;
    uptr rowbase;
    u32  coloff;

    SELF(Actor)->counter--;
    if (SELF(Actor)->counter != 0) {
        cell    = SELF(Actor)->clut_select;
        row     = (cell >> 3) * AREA_PALETTE_ROW;
        palette = (uptr)g_AreaPaletteArena + row;
        col     = (cell & 7) * AREA_PALETTE_UNIT;
        colors  = (u16*)(col + palette);
        index   = SELF(Actor)->param.value;
        color_a = (colors[index] & 0x7BDE) >> 1;
        color_b = (colors[31 - index] & 0x7BDE) >> 1;
    } else {
        rowbase = (uptr)g_AreaPaletteArena + ((SELF(Actor)->clut_select >> 3) * AREA_PALETTE_ROW);
        coloff  = (SELF(Actor)->clut_select & 7) * AREA_PALETTE_UNIT;
        faded   = (u16*)(coloff + rowbase);
        index   = SELF(Actor)->param.value;
        color_a = faded[index];
        mirror  = 31 - index;
        color_b = faded[mirror];
    }
    work                            = (uptr)g_AreaPaletteCopy;
    srow                            = Area_PaletteAddr(work, (SELF(Actor)->clut_select >> 3) * AREA_PALETTE_ROW);
    entry                           = (u16*)Area_PaletteAddr((SELF(Actor)->clut_select & 7) * AREA_PALETTE_UNIT, srow);
    entry[SELF(Actor)->param.value] = color_a;

    palette = Area_PaletteAddr(work, (SELF(Actor)->clut_select >> 3) * AREA_PALETTE_ROW);
    entry   = (u16*)Area_PaletteAddr((SELF(Actor)->clut_select & 7) * AREA_PALETTE_UNIT, palette);
    entry[31 - SELF(Actor)->param.value] = color_b;
    if (SELF(Actor)->counter == 0) {
        SELF(Actor)->counter = 2;
        SELF(Actor)->param.value++;
        if (SELF(Actor)->param.value == 0x10) {
            SELF(Actor)->counter = 0x1E;
            SELF(Actor)->vars[1]++;
        }
    }
    g_GfxPalettePending++;
    Area_ShrineDrawYellowDisc(300, 0xFF);
}

/* func_801F3504 */
MATCH void Area_ShrineShrinkLightAndEnd(void) {
    SELF(Actor)->counter -= 1;
    if (SELF(Actor)->counter == 0) {
        g_ScriptVars[3]      = 1;
        SELF(Actor)->vars[1] = 0;
        g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
        g_CurrentActor->script_cursor += 1;
        Game_ClearScriptActive();
    }
    Area_ShrineDrawYellowDisc(SELF(Actor)->counter * 10, 0xFF);
}

/* func_801F35BC */
MATCH static s32 Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.mode      = SCENE_EVENT_MASTER;
    g_SaveData.scene_event.selection = 0x10;
    return 0;
}

/* Three rings of fading lines and tiles around the task; the scene mode clears once the last has faded. */
/* func_801F35F4 */
MATCH void Area_ShrineDrawRippleRings(void) {
    LINE_F2* line;
    TILE_1*  tile;
    s32      depth;
    s32      flag;
    s32      ring;
    s32      i;
    s32      radius;
    s32      shade;
    s32      timer;

    if (g_AreaSceneMode == 0) {
        return;
    }
    g_ScratchPadVectors[0].vx = (SELF(Actor)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN;
    g_ScratchPadVector0Y      = (SELF(Actor)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN;
    g_ScratchPadVector0Z      = 0x80;
    RotTransPers(g_ScratchPadVectors, (s32*)g_ScratchPad.screen, &depth, &flag);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 2, sizeof(DR_MODE));
    SELF(Actor)->timer += 4;
    for (ring = 0; ring < 3; ring++) {
        timer  = SELF(Actor)->timer;
        radius = timer - (ring << 5);
        radius = MAX(0, radius);
        shade  = 0xC8 - (timer - (ring << 4));
        shade  = MIN(0xFF, shade);
        shade  = MAX(0, shade);
        for (i = 0; i < 0x40; i++) {
            line = GFX_CURSOR(LINE_F2);
            SetLineF2(line);
            PSX_SET_SEMI_TRANSPARENT(line);
            setRGB0(line, shade / 2, shade / 2, shade);
            setXY0(line, g_ScratchPad.screen[0] + ((rsin(i << 6) * radius) >> 14),
                   g_ScratchPad.screen[1] + ((rcos(i << 6) * radius) >> 15));
            line->x1 = g_ScratchPad.screen[0] + ((rsin((i + 1) << 6) * radius) >> 14);
            line->y1 = g_ScratchPad.screen[1] + ((rcos((i + 1) << 6) * radius) >> 15);
            Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 2, sizeof(LINE_F2));
        }
        for (i = 0; i < 0x10; i++) {
            tile = GFX_CURSOR(TILE_1);
            SetTile1(tile);
            PSX_SET_SEMI_TRANSPARENT(tile);
            setRGB0(tile, shade, shade, shade);
            setXY0(
                tile,
                g_ScratchPad.screen[0] +
                    ((rsin((i << 8) + ((g_FrameCount << 4) & BYTE_MASK) * g_AreaScramasaxShrineRingDirections[ring]) *
                      radius) >>
                     13),
                g_ScratchPad.screen[1] +
                    ((rcos((i << 8) + ((g_FrameCount << 4) & BYTE_MASK) * g_AreaScramasaxShrineRingDirections[ring]) *
                      radius) >>
                     14) -
                    radius / 2);
            Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 2, sizeof(TILE_1));
        }
    }
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 2, sizeof(DR_MODE));
    if (shade == 0) {
        g_AreaSceneMode = 0;
    }
}
