#include "area041_13.h"
#include "hooks/mods.h"

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(41);

void        Area_SlideDraw(void);
static void Area_SlideDrawTop(void);
static void Area_ToppleDrawTilted(s32 angle);
static void Area_TintUp(void);

/* func_801F2C04 */
MATCH static void Area_RunSlideStep(void) {
    SYS_DISPATCH_BYTE(g_AreaWyndiaBasementSlideStepHandlers, SELF(Actor)->header.step);
}

/* Area_SlideStart */
/* Area_SlideStart */
/* func_801F2C48 */
MATCH void Area_SlideStart(void) {
    u8 index;

    SELF(Actor)->param.value = COORD_INT(SELF(Actor)->pos.x);
    index                    = SELF(Actor)->param.value;
    if (SYS_TestFlag(g_SaveData.scene_flag_rows[g_AreaWyndiaBasementSlideFlagRows[index]],
                     g_AreaWyndiaBasementSlideFlags[index])) {
        SELF(Actor)->header.step = 3;
        SELF(Actor)->pos.y.fixed = g_AreaWyndiaBasementSlideCellsY[SELF(Actor)->param.value] + 2;
    } else {
        SELF(Actor)->header.step++;
        SELF(Actor)->pos.y.fixed = g_AreaWyndiaBasementSlideCellsY[SELF(Actor)->param.value];
        Area_CellSetCode(0x29, g_AreaWyndiaBasementSlideCellsY[SELF(Actor)->param.value], 0x50);
        Area_CellSetCode(0x29, g_AreaWyndiaBasementSlideCellsY[SELF(Actor)->param.value] + 1, 0x50);
    }
    SELF(Actor)->pos.x.fixed = -0x2B80;
    SELF(Actor)->pos.y.fixed = (SELF(Actor)->pos.y.fixed << 7) - 0x4040;
    Area_SlideDraw();
    Area_SlideDrawTop();
}

/* Area_SlideWait */
/* Area_SlideWait */
/* func_801F2DA8 */
MATCH void Area_SlideWait(void) {
    if (SYS_TestFlag(g_SaveData.scene_flag_rows[g_AreaWyndiaBasementSlideFlagRows[SELF(Actor)->param.value]],
                     g_AreaWyndiaBasementSlideFlags[SELF(Actor)->param.value])) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step++;
    }
    Area_SlideDraw();
    Area_SlideDrawTop();
}

/* Area_SlideDown */
/* Area_SlideDown */
/* func_801F2E3C */
MATCH void Area_SlideDown(void) {
    SELF(Actor)->timer++;
    SELF(Actor)->pos.y.fixed += 8;
    if (SELF(Actor)->timer >= 32) {
        SELF(Actor)->header.step++;
        Area_CellSetCode(41, g_AreaWyndiaBasementSlideCellsY[SELF(Actor)->param.value], 0);
        Area_CellSetCode(41, g_AreaWyndiaBasementSlideCellsY[SELF(Actor)->param.value] + 1, 0);
    }
    Area_SlideDraw();
}

/* Draw the actor's two-row sprite quad and queue each row's cell. */
/* Area_SlideDraw */
/* Area_SlideDraw */
/* func_801F2EFC */
MATCH void Area_SlideDraw(void) {
    POLY_FT4* prim;
    SVECTOR*  quad;
    s32       i;
    s32       depth;
    s32       flag;

    i    = 0;
    quad = g_ScratchPadVectors;
    do {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        quad[0].vx = quad[1].vx = quad[2].vx = quad[3].vx = SELF(Actor)->pos.x.fixed;
        quad[0].vy = quad[2].vy = SELF(Actor)->pos.y.fixed + ((i + 1) << 7);
        quad[1].vy = quad[3].vy = SELF(Actor)->pos.y.fixed + (i << 7);
        quad[0].vz = quad[1].vz = -0x200;
        quad[2].vz = quad[3].vz = -0x80;

        RotTransPers4(&quad[0], &quad[1], &quad[2], &quad[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2,
                      (s32*)&prim->x3, &depth, &flag);
        Area_ApplyTileToQuad(g_AreaWyndiaBasementPillarTiles[i], prim, 1);
        Area_CellAddPrim((SELF(Actor)->pos.x.fixed + AREA_CELL_ORIGIN) << 9,
                         (SELF(Actor)->pos.y.fixed + (i << 7) + (AREA_CELL_ORIGIN + AREA_CELL_HALF)) << 9, 1,
                         sizeof(POLY_FT4));
        i++;
    } while (i < 2);
}

/* Draw the actor's sprite quad from its four projected corners and queue its cell. */
/* Area_SlideDrawTop */
/* Area_SlideDrawTop */
/* func_801F3064 */
MATCH static void Area_SlideDrawTop(void) {
    POLY_FT4* prim;
    SVECTOR*  quad;
    SVECTOR*  corner1;
    SVECTOR*  corner2;
    SVECTOR*  corner3;
    s32       depth;
    s32       flag;

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);

    quad     = g_ScratchPadVectors;
    corner1  = quad + 1;
    corner2  = quad + 2;
    corner3  = quad + 3;
    quad->vx = corner1->vx = SELF(Actor)->pos.x.fixed + 0x10;
    corner2->vx = corner3->vx = SELF(Actor)->pos.x.fixed + 0x10;
    quad->vy = corner2->vy = SELF(Actor)->pos.y.fixed + 0x100;
    corner1->vy = corner3->vy = SELF(Actor)->pos.y.fixed + 0x80;
    quad->vz = corner1->vz = -0x160;
    corner2->vz = corner3->vz = -0xE0;

    RotTransPers4(quad, corner1, corner2, corner3, (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                  &depth, &flag);
    Area_ApplyTileToQuad((0xBD50u << 16) | 0x00F9u, prim, 1);
    Area_CellAddPrim((SELF(Actor)->pos.x.fixed + AREA_CELL_ORIGIN) << 9, (SELF(Actor)->pos.y.fixed + 0x40C0) << 9, 1,
                     sizeof(POLY_FT4));
}

/* func_801F31AC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

/* Area_ToppleStart */
/* Area_ToppleStart */
/* func_801F31F0 */
MATCH void Area_ToppleStart(void) {
    if (SYS_TestFlag(g_Scenario3Flags, 6)) {
        SELF(Actor)->header.step = 6;
        SELF(Actor)->pos.x.fixed = -0x2940;
    } else {
        SELF(Actor)->header.step += 1;
        SELF(Actor)->pos.x.fixed = -0x2B80;
    }
    SELF(Actor)->pos.y.fixed      = -0x31C0;
    COORD_INT(SELF(Actor)->pos.z) = -0x80;
    Area_SlideDraw();
    Area_SlideDrawTop();
}

/* Area_ToppleWait */
/* Area_ToppleWait */
/* func_801F3290 */
MATCH void Area_ToppleWait(void) {
    if (SYS_TestFlag(g_Scenario3Flags, 5)) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
    Area_SlideDraw();
    Area_SlideDrawTop();
}

/* Area_ToppleShake */
/* Area_ToppleShake */
/* func_801F32FC */
MATCH void Area_ToppleShake(void) {
    SELF(Actor)->timer += 1;
    SELF(Actor)->pos.x.fixed = ((SELF(Actor)->timer & 0x1) * 8) - 0x2B80;
    if (SELF(Actor)->timer >= 8U) {
        SELF(Actor)->timer       = 0;
        SELF(Actor)->pos.x.fixed = -0x2B80;
        SELF(Actor)->header.step += 1;
    }
    Area_SlideDraw();
    Area_SlideDrawTop();
}

/* Area_ToppleWaitPush */
/* Area_ToppleWaitPush */
/* func_801F338C */
MATCH void Area_ToppleWaitPush(void) {
    if (SYS_TestFlag(g_Scenario3Flags, 6)) {
        Actor* a = SELF(Actor);
        s32    x = a->pos.x.fixed;

        a->timer       = 0;
        a->pos.x.fixed = x + 0x40;
        SELF(Actor)->header.step++;
    }
    Area_SlideDraw();
    Area_SlideDrawTop();
}

/* Area_ToppleFall */
/* Area_ToppleFall */
/* func_801F3400 */
MATCH void Area_ToppleFall(void) {
    Area_ToppleDrawTilted(g_AreaWyndiaBasementToppleAngles[SELF(Actor)->timer] << 4);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 41U) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x05));
        SELF(Actor)->timer            = 0;
        COORD_INT(SELF(Actor)->pos.z) = -0x88;
        SELF(Actor)->header.step += 1;
    }
}

/* Area_ToppleCrash */
/* Area_ToppleCrash */
/* func_801F34AC */
MATCH void Area_ToppleCrash(void) {
    POLY_FT4* prim;
    SVECTOR*  quad;
    u16*      sxy;
    s32       p;
    s32       flag;
    s32       i;

    if (g_AreaWyndiaBasementCrashAngles[SELF(Actor)->timer] != 0) {
        Area_ToppleDrawTilted(g_AreaWyndiaBasementCrashAngles[SELF(Actor)->timer] << 4);
    } else {
        Area_ToppleDrawFallen();
    }

    quad = g_ScratchPadVectors;
    sxy  = (u16*)g_ScratchPad.screen;
    for (i = 0; i < 0xE; i += 2) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        setVector(quad,
                  SELF(Actor)->pos.x.fixed + g_AreaWyndiaBasementCrashOffsets[i] * 0x80 +
                      (s8)g_AreaWyndiaBasementCrashVelocities[i] * SELF(Actor)->timer * 8,
                  SELF(Actor)->pos.y.fixed + g_AreaWyndiaBasementCrashOffsets[i + 1] * 0x80 +
                      (s8)g_AreaWyndiaBasementCrashVelocities[i + 1] * SELF(Actor)->timer * 8,
                  COORD_INT(SELF(Actor)->pos.z));
        RotTransPers(quad, (s32*)sxy, &p, &flag);
        prim->x0 = prim->x2 = sxy[0] - SELF(Actor)->timer;
        prim->y0 = prim->y1 = SPAD(0)->screen[1] - SELF(Actor)->timer;
        prim->x1 = prim->x3 = sxy[0] + SELF(Actor)->timer;
        prim->y2 = prim->y3 = SPAD(0)->screen[1] + SELF(Actor)->timer;
        Area_ApplyTileToQuad(((0xD - SELF(Actor)->timer) << 19) + ((0xBA00u << 16) | 0x9124u), prim, 1);
        Area_CellAddPrim((SELF(Actor)->pos.x.fixed + AREA_CELL_ORIGIN) << 9,
                         (SELF(Actor)->pos.y.fixed + AREA_CELL_ORIGIN) << 9, 6, sizeof(POLY_FT4));
    }

    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 14) {
        SELF(Actor)->header.step += 1;
    }
}

/* Draw the six-row sprite quad from the row table's cell pairs and sprite words. */
/* Area_ToppleDrawFallen */
/* Area_ToppleDrawFallen */
/* func_801F3704 */
MATCH void Area_ToppleDrawFallen(void) {
    POLY_FT4* prim;
    SVECTOR*  quad;
    u8*       cell_y;
    u8*       cell_x;
    s16       vz;
    s32       i;
    s32       depth;
    s32       flag;

    i      = 0;
    quad   = g_ScratchPadVectors;
    vz     = -0x88;
    cell_y = g_AreaWyndiaBasementFallenCells + 1;
    cell_x = cell_y - 1;
    for (; i < 6; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        quad[0].vx = quad[1].vx = (*cell_x << 7) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);
        quad[2].vx = quad[3].vx = (*cell_x << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
        quad[0].vy = quad[2].vy = (*cell_y << 7) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);
        quad[1].vy = quad[3].vy = (*cell_y << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
        quad[0].vz = quad[1].vz = quad[2].vz = quad[3].vz = vz;

        RotTransPers4(&quad[0], &quad[1], &quad[2], &quad[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2,
                      (s32*)&prim->x3, &depth, &flag);
        Area_ApplyTileToQuad((0xBD50u << 16) | g_AreaWyndiaBasementFallenTiles[i], prim, 1);
        Area_CellAddPrim(*cell_x << 16, *cell_y << 16, 0, sizeof(POLY_FT4));
        cell_y += 2;
        cell_x += 2;
    }
}

/* Area_ToppleDrawTilted */
/* Area_ToppleDrawTilted */
/* func_801F387C */
MATCH static void Area_ToppleDrawTilted(s32 angle) {
    SVECTOR   pos;
    SVECTOR   rot;
    MATRIX    matrix;
    s32       flag;
    s32       depth;
    POLY_FT4* prim;
    s32       i;

    rot.vy = -angle;
    rot.vz = 0;
    rot.vx = 0;
    setVector(&pos, SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, COORD_INT(SELF(Actor)->pos.z));

    PushMatrix();
    RotTransMatrix(&pos, matrix, &flag);
    RotMatrix(&rot, &matrix);
    MulMatrix2(&g_CameraMatrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    for (i = 0; i < 2; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx =
            0;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = (i + 1) << 7;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = i << 7;
        g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = -0x180;
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = 0;
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad(g_AreaWyndiaBasementPillarTiles[i], prim, 1);
        Area_CellAddPrim((SELF(Actor)->pos.x.fixed + AREA_CELL_ORIGIN) << 9,
                         (SELF(Actor)->pos.y.fixed + (i << 7) + (AREA_CELL_ORIGIN + AREA_CELL_HALF)) << 9, 2,
                         sizeof(POLY_FT4));
    }
    PopMatrix();
}

/* func_801F3A48 */
MATCH void Area_AnswerSetupParty(void) {
    s32 sel;
    u8  step;

    sel = g_UIMessageChoice;
    MESSAGE_REQUEST_CLEAR();
    if (sel == 0) {
        Scene_SetupParty(1);
        step = 0xA;
    } else {
        Scene_SetupParty(2);
        step = 0x14;
    }
    g_ScriptVars[1] = step;
}

/* func_801F3AA0 */
MATCH void Area_AnswerPartyAlt(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 0) {
        Scene_SetupParty(3U);
        g_ScriptVars[1] = 0x1E;
    } else {
        Scene_SetupParty(4U);
        g_ScriptActor->header.flags = 0;
        g_ScriptVars[1]             = 0x28;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClearRequest.inc.c"

/* func_801F3B48 */
MATCH void Area_AnswerGiveCheese(void) {
    s32 choice;

    choice                   = g_UIMessageChoice;
    g_UIMessageState.request = g_AreaWyndiaBasementCheeseMessages[choice];
    if (choice == 0) {
        if (SYS_TestFlag(g_SceneFlags, 6) == 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            Item_Add(ITEM_CATEGORY_ITEM, ITEM_CHEESE,
                     HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_EVENT, ITEM_CATEGORY_ITEM, ITEM_CHEESE), 0);
            SYS_SetFlag(g_SceneFlags, 6);
        }
    }
}

/* Area_AnswerTradeItems */
/* Area_AnswerTradeItems */
/* func_801F3BCC */
MATCH void Area_AnswerTradeItems(void) {
    u16 value;

    if (g_UIMessageChoice == 0) {
        if ((Item_Count(ITEM_CATEGORY_ITEM, ITEM_ANGLER, 0) & HALF_MASK) &&
            (Item_Count(ITEM_CATEGORY_ITEM, ITEM_MARTIAN_SQUID, 0) & HALF_MASK) &&
            (Item_Count(ITEM_CATEGORY_ITEM, ITEM_BEEF_JERKY, 0) & HALF_MASK) &&
            (Item_Count(ITEM_CATEGORY_ITEM, ITEM_SWALLOW_EYE, 0) & HALF_MASK)) {
            Item_Remove(ITEM_CATEGORY_ITEM, ITEM_ANGLER, 1, 0);
            Item_Remove(ITEM_CATEGORY_ITEM, ITEM_MARTIAN_SQUID, 1, 0);
            Item_Remove(ITEM_CATEGORY_ITEM, ITEM_BEEF_JERKY, 1, 0);
            Item_Remove(ITEM_CATEGORY_ITEM, ITEM_SWALLOW_EYE, 1, 0);
            g_UIMessageState.request = MSG_AREA041_MASTER_ACCEPT_APPRENTICE;
            return;
        }
        value = 0x63;
    } else {
        value = 0x64;
    }
    g_UIMessageState.request = value;
    g_MenuMasterStep         = MASTER_STEP_APPLY_MODE;
}

/* Area_RingSlotsStart */
/* func_801F3CD4 */
MATCH void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_StepSceneModes */
/* func_801F3D04 */
MATCH void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F3D34 */
MATCH void Area_AnswerComeAgain(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA041_COME_AGAIN);
}

/* func_801F3D78 */
MATCH void Area_AnswerComeAgainAlt(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA041_COME_AGAIN);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClear.inc.c"

#include "overlays/area/shared/Area_SetCameraZOffset.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetZ.inc.c"

/* func_801F3E3C */
#include "overlays/area/shared/Area_RunSubStep.inc.c"

/* Area_TintStart */
/* Area_TintStart */
/* func_801F3E80 */
MATCH void Area_TintStart(void) {
    SELF(Actor)->vel.x = 16384;
    Area_TintUp();
    SELF(Actor)->counter = 7;
    SELF(Actor)->vars[1] = 1;
    g_Game.current->u.field.slide_counter -= 2;
}

/* Area_TintRise */
/* Area_TintRise */
/* func_801F3EE4 */
MATCH void Area_TintRise(void) {
    Area_TintUp();
    SELF(Actor)->counter -= 1;
    if (SELF(Actor)->counter == 0) {
        SELF(Actor)->counter = 8;
        SELF(Actor)->vars[1] = 2;
    }
    g_Game.current->u.field.slide_counter -= 2;
}

/* func_801F3F68 */
MATCH void Area_TintSlide(void) {
    Actor* actor;
    s32    speed;

    actor = SELF(Actor);
    speed = actor->vel.x;
    actor->counter -= 1;
    actor->pos.x.fixed += speed;
    if (SELF(Actor)->counter == 0) {
        SELF(Actor)->counter = 8;
        SELF(Actor)->vars[1] = 3;
    }
    g_Game.current->u.field.slide_counter -= 2;
}

/* Area_TintDown */
/* Area_TintDown */
/* func_801F3FDC */
MATCH void Area_TintDown(void) {
    PartyMember* cur;

    cur = g_Game.current;
    SELF(Actor)->pos.x.fixed += SELF(Actor)->vel.x;
    g_PaletteFades[cur->palette_fade].offset.r -= 2;
    g_PaletteFades[g_Game.current->palette_fade].offset.g -= 2;
    g_PaletteFades[g_Game.current->palette_fade].offset.b -= 2;
    SELF(Actor)->counter--;
    if (SELF(Actor)->counter == 0) {
        SELF(Actor)->vars[1] = 0;
    } else {
        g_Game.current->u.field.slide_counter -= 2;
    }
}

/* Area_TintUp */
/* Area_TintUp */
/* func_801F4118 */
MATCH static void Area_TintUp(void) {
    PartyMember* cur;

    cur = g_Game.current;
    SELF(Actor)->pos.x.fixed += SELF(Actor)->vel.x;
    g_PaletteFades[cur->palette_fade].offset.r += 2;
    g_PaletteFades[g_Game.current->palette_fade].offset.g += 2;
    g_PaletteFades[g_Game.current->palette_fade].offset.b += 2;
}

/* func_801F41F8 */
MATCH void Area_ClearCellCodes(void) {
    Area_CellSetCode(64, 40, 0);
    Area_CellSetCode(64, 39, 0);
}

/* func_801F4230 */
MATCH void Area_StartScrollRoute(void) {
    Area_ScrollStartRoute(8);
}

/* func_801F4250 */
MATCH static s32 Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.mode      = 4;
    g_SaveData.scene_event.selection = 10;
    return 0;
}

/* Area_SetTriggerFlag */
/* Area_SetTriggerFlag */
/* func_801F4288 */
MATCH static void Area_SetTriggerFlag(u8* actor) {
    SYS_SetFlag(g_SaveData.scene_event_flags, g_AreaWyndiaBasementTriggerFlags[((Actor*)actor)->callback_index - 0x3B]);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
}
