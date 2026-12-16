/* area048: one source file; the bytes show no boundary inside this image. */
#include "area048_13.h"
#include "hooks/viewport.h"

static void Area_BeamBarrierDrawBeam(s32* first, s32* second, Actor* task);
static void Area_BeamBarrierHurtParty(void);
static void Area_BeamBarrierDrawSides(s16 x1, s16 y1, s16 radius1, u16 angle1, s16 x2, s16 y2, s16 radius2, u16 angle2);
static void Area_DoorPairDrawLeaf(u16 angle, s32 pos, s32 variant);
static void Area_LightColumnDrawGlow(s32 mode);

/* func_801F2C04 */
#include "overlays/area/shared/Area_RunMode.inc.c"

/* func_801F2C48 */
MATCH void Area_BeamBarrierStart(void) {
    Actor* work;
    u8     step;

    if (!SYS_TestFlag(g_SaveData.scene_event_flags, 13)) {
        work = SELF(Actor);
        step = 2;
    } else {
        work = SELF(Actor);
        step = 1;
    }
    work->header.mode = step;
    work              = SELF(Actor);
    work->pos.z.fixed = TO_COORD(256);
}

/* func_801F2CA4 */
MATCH void Area_BeamBarrierOneBeam(void) {
    s32 beam_z;

    SELF(Actor)->vars[3] = 1;
    SELF(Actor)->vel.x   = 6324224;
    SELF(Actor)->args[0] = 0x6B8000;
    SELF(Actor)->args[1] = 0x118000;
    SELF(Actor)->vel.y   = 1146880;
    beam_z               = (Area_HeightSample(SELF(Actor)->vel.x, 0x118000) << 0x10) + 0x01000000;
    SELF(Actor)->gravity = beam_z;
    SELF(Actor)->vel.z   = beam_z;
    Area_BeamBarrierDrawBeam(&SELF(Actor)->vel.x, &SELF(Actor)->args[0], SELF(Actor));
    Area_BeamBarrierHurtParty();
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 13) == 0) {
        SELF(Actor)->header.mode = 2;
    }
}

/* func_801F2D64 */
MATCH void Area_BeamBarrierTwoBeams(void) {
    s32 top;

    SELF(Actor)->vars[3] = 0;
    SELF(Actor)->vel.x   = TO_COORD_HALF(96);
    SELF(Actor)->args[0] = TO_COORD_HALF(107);
    SELF(Actor)->args[1] = TO_COORD_HALF(13);
    SELF(Actor)->vel.y   = TO_COORD_HALF(13);
    top                  = TO_COORD(Area_HeightSample(SELF(Actor)->vel.x, TO_COORD_HALF(13)) + 0x100);
    SELF(Actor)->gravity = top;
    SELF(Actor)->vel.z   = top;
    Area_BeamBarrierDrawBeam(&SELF(Actor)->vel.x, &SELF(Actor)->args[0], SELF(Actor));
    Area_BeamBarrierHurtParty();

    SELF(Actor)->vars[3] = 2;
    SELF(Actor)->vel.x   = TO_COORD_HALF(96);
    SELF(Actor)->args[0] = TO_COORD_HALF(107);
    SELF(Actor)->args[1] = TO_COORD_HALF(21);
    SELF(Actor)->vel.y   = TO_COORD_HALF(21);
    top                  = TO_COORD(Area_HeightSample(SELF(Actor)->vel.x, TO_COORD_HALF(21)) + 0x100);
    SELF(Actor)->gravity = top;
    SELF(Actor)->vel.z   = top;
    Area_BeamBarrierDrawBeam(&SELF(Actor)->vel.x, &SELF(Actor)->args[0], SELF(Actor));
    Area_BeamBarrierHurtParty();

    if (SYS_TestFlag(g_SaveData.scene_event_flags, 13) != 0) {
        SELF(Actor)->header.mode = 1;
    }
}

/* func_801F2EA0 */
MATCH void Area_ClearActor(void) {
    Actor_Clear();
}

/* Probe ten cells at the row's height and turn the member standing in one toward the probe. */
/* func_801F2EC0 */
MATCH static void Area_BeamBarrierHurtParty(void) {
    u8 i;
    u8 index;

    for (i = 0; i < 10u; i++) {
        SELF(Actor)->pos.x.fixed = TO_COORD(i + 97) | COORD_HALF;
        SELF(Actor)->pos.y.fixed = TO_COORD(g_AreaMomoTowerBeamHazards[SELF(Actor)->vars[3]].cell_y);
        index                    = Game_FindPartyMemberAt(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0);
        if (index == GAME_NONE) {
            continue;
        }
        if ((g_Game.walk_flags & (AREA_WALK_TRANSITION | AREA_WALK_LEADER_SWITCH_ACTIVE)) != 0) {
            continue;
        }
        if (g_GameRequest != GAME_REQUEST_IDLE) {
            continue;
        }
        if (SELF(Actor)->pos.y.fixed - g_Game.members[index].pos.y.fixed <= 0) {
            g_Game.members[index].facing = FACING_UP;
        } else {
            g_Game.members[index].facing = FACING_DOWN;
        }
        if (g_Game.members[index].header.mode == 1) {
            Actor_StartMemberFloorDamage(index, g_AreaMomoTowerBeamHazards[SELF(Actor)->vars[3]].damage);
        }
    }
}

#include "overlays/area/shared/Area_DrawBeamBarrier.inc.c"

/* func_801F302C */
MATCH static void Area_BeamBarrierDrawBeam(s32* first, s32* second, Actor* task) {
    AREA_DRAW_BEAM_BARRIER_RGB(g_AreaMomoTowerBeamColors);
}

/* func_801F3274 */
MATCH void Area_BeamBarrierDrawEnd(s32 x, s32 y, s16 radius, u16 angle) {
    POLY_G3* prim;
    u8       i;

    AREA_DRAW_TRIANGLE_FAN_RGB(x, y, radius, angle, g_AreaMomoTowerBeamColors);
}

/* Draws the two-quad ring segment between two circles in the task colour row. */
/* func_801F3434 */
MATCH static void Area_BeamBarrierDrawSides(s16 x1, s16 y1, s16 radius1, u16 angle1, s16 x2, s16 y2, s16 radius2,
                                            u16 angle2) {
    POLY_G4* prim;

    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, x1, y1, x2, y2, x1 + FIXED_MUL(radius1, rcos(angle1)), y1 + FIXED_MUL(radius1, rsin(angle1)),
           x2 + FIXED_MUL(radius2, rcos(angle2 + ANGLE_180)), y2 + FIXED_MUL(radius2, rsin(angle2 + ANGLE_180)));
    setRGB0(prim, g_AreaMomoTowerBeamColors[SELF(Actor)->vars[3]].r, g_AreaMomoTowerBeamColors[SELF(Actor)->vars[3]].g,
            g_AreaMomoTowerBeamColors[SELF(Actor)->vars[3]].b);
    setRGB1(prim, g_AreaMomoTowerBeamColors[SELF(Actor)->vars[3]].r, g_AreaMomoTowerBeamColors[SELF(Actor)->vars[3]].g,
            g_AreaMomoTowerBeamColors[SELF(Actor)->vars[3]].b);
    setRGB2(prim, 0, 0, 0);
    setRGB3(prim, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_G4));
    prim++;
    memcpy(prim, prim - 1, sizeof(POLY_G4));
    prim->x2 = x1 + FIXED_MUL(radius1, rcos(angle1 + ANGLE_180));
    prim->y2 = y1 + FIXED_MUL(radius1, rsin(angle1 + ANGLE_180));
    prim->x3 = x2 + FIXED_MUL(radius2, rcos(angle2));
    prim->y3 = y2 + FIXED_MUL(radius2, rsin(angle2));
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_G4));
}

/* func_801F37B0 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaMomoTowerDoorStepHandlers, SELF(Actor)->header.step);
}

/* func_801F37F4 */
MATCH void Area_DoorPairShut(void) {
    Area_DoorPairDrawLeaf(0, 0x858000, 0);
    Area_DoorPairDrawLeaf(0x800, 0x878000, 1);
    if (g_AreaSceneMode != 0) {
        SELF(Actor)->header.step++;
        SELF(Actor)->timer = 0;
    }
}

/* func_801F3874 */
MATCH void Area_DoorPairSwing(void) {
    u8 timer;

    timer = SELF(Actor)->timer;
    Area_DoorPairDrawLeaf(timer << 4, 0x858000, (timer >= 49U) << 4);
    timer = SELF(Actor)->timer;
    Area_DoorPairDrawLeaf((timer + 128) * 16, 0x878000, timer >= 49U ? 0x11 : 1);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 65U) {
        SELF(Actor)->header.step += 1;
        SELF(Actor)->timer = 0;
    }
}

/* func_801F3944 */
MATCH void Area_DoorPairHold(void) {
    Area_DoorPairDrawLeaf(0x400, 0x858000, 0x10);
    Area_DoorPairDrawLeaf(0xC00, 0x878000, 0x11);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 5U) {
        SELF(Actor)->header.step += 1;
        SELF(Actor)->timer = 0;
    }
}

/* func_801F39E0 */
MATCH void Area_DoorPairSlide(void) {
    Area_DoorPairDrawLeaf(0x400, 0x858000 - (SELF(Actor)->timer << 12), 0x10);
    Area_DoorPairDrawLeaf(0xC00, (SELF(Actor)->timer << 12) + 0x878000, 0x11);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 17U) {
        SELF(Actor)->header.step += 1;
        SELF(Actor)->timer = 0;
    }
}

/* func_801F3AA4 */
MATCH void Area_DoorPairOpen(void) {
    Area_DoorPairDrawLeaf(0x400, 0x848000, 0x10);
    Area_DoorPairDrawLeaf(0xC00, 0x888000, 0x11);
}

/* Draws the eight corner quads of the table turned by angle at pos; bit 0 of variant picks each quad's tile. */
/* func_801F3AE4 */
MATCH static void Area_DoorPairDrawLeaf(u16 angle, s32 pos, s32 variant) {
    SVECTOR   trans;
    SVECTOR   rot;
    MATRIX    matrix;
    s32       flag;
    s32       depth;
    POLY_FT4* prim;
    u32       word;
    s32       i;
    s32       j;

    trans.vx = (pos >> 9) - AREA_CELL_ORIGIN;
    trans.vy = -0x3A40;
    rot.vx = rot.vy = 0;
    rot.vz          = angle;
    trans.vz        = -0x80;
    PushMatrix();
    RotTransMatrix(&trans, matrix, &flag);
    Camera_SetModelMatrix(&rot, &matrix);
    for (i = 0; i < 8; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        if (g_AreaMomoTowerDoorQuadTiles[i].variants[variant & 1] != 0) {
            for (j = 0; j < 4; j++) {
                g_ScratchPadVectors[j].vx = g_AreaMomoTowerDoorQuadCorners[i][j][0] * 128;
                g_ScratchPadVectors[j].vy = g_AreaMomoTowerDoorQuadCorners[i][j][1] * 128;
                g_ScratchPadVectors[j].vz = -(g_AreaMomoTowerDoorQuadCorners[i][j][2] * 320);
            }
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);
            word = g_AreaMomoTowerDoorQuadTiles[i].variants[variant & 1];
            if ((word & 0xF80000) == 0) {
                word |= (((angle >> 5) & 0x38) + 0x50) << 16;
            }
            Area_ApplyTileToQuad(word, prim, 1);
            Area_CellAddPrim(pos, 0xB8000, g_AreaMomoTowerDoorQuadLayers[i][variant & 1][variant >> 4],
                             sizeof(POLY_FT4));
        }
    }
    PopMatrix();
}

/* func_801F3D60 */
MATCH static void Area_RunLightColumn(void) {
    SYS_DISPATCH_BYTE(g_AreaMomoTowerLightColumnStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3DA4 */
MATCH void Area_LightColumnStart(void) {
    SELF(Actor)->timer = 0;
    if (COORD_INT(SELF(Actor)->pos.x) == 0 && SYS_TestFlag(g_SaveData.scene_event_flags, 13) != 0) {
        Area_LightColumnCopyFrame(0, 3);
        SELF(Actor)->header.step = 3;
    } else {
        Area_LightColumnCopyFrame(COORD_INT(SELF(Actor)->pos.x), 0);
        SELF(Actor)->header.step = 1;
    }
}

/* func_801F3E38 */
MATCH void Area_LightColumnWaitLit(void) {
    if (((COORD_INT(SELF(Actor)->pos.x) == 0) && (SYS_TestFlag(g_SaveData.scene_event_flags, 13) != 0)) ||
        ((COORD_INT(SELF(Actor)->pos.x) != 0) && (g_AreaTowerLightCount != 0))) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x0D));
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F3EE4 */
MATCH void Area_LightColumnLightUp(void) {
    Area_LightColumnCopyFrame(COORD_INT(SELF(Actor)->pos.x), g_AreaMomoTowerLightUpFrames[SELF(Actor)->timer >> 1]);
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 5) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step++;
    }
    Area_LightColumnDrawGlow(COORD_INT(SELF(Actor)->pos.x));
}

/* func_801F3F98 */
MATCH void Area_LightColumnLit(void) {
    if (((COORD_INT(SELF(Actor)->pos.x) == 0) && (SYS_TestFlag(g_SaveData.scene_event_flags, 13) == 0)) ||
        ((COORD_INT(SELF(Actor)->pos.x) != 0) && (g_AreaTowerLightCount == 0))) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 65U) {
        SELF(Actor)->timer = 0;
        if (RANDOM_MASK(1)) {
            SELF(Actor)->header.step = 5;
        }
    }
    Area_LightColumnDrawGlow(COORD_INT(SELF(Actor)->pos.x));
}

/* func_801F40B4 */
MATCH void Area_LightColumnDimOut(void) {
    Area_LightColumnCopyFrame(COORD_INT(SELF(Actor)->pos.x), g_AreaMomoTowerDimOutFrames[(u8)(SELF(Actor)->timer / 3)]);
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 4) {
        SELF(Actor)->header.step = 1;
    }
}

/* func_801F4148 */
MATCH void Area_LightColumnFlicker(void) {
    Area_LightColumnCopyFrame(COORD_INT(SELF(Actor)->pos.x), g_AreaMomoTowerFlickerFrames[SELF(Actor)->timer >> 1]);
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 7) {
        SELF(Actor)->timer       = 0;
        SELF(Actor)->header.step = 3;
    }
    Area_LightColumnDrawGlow(COORD_INT(SELF(Actor)->pos.x));
}

/* func_801F41F0 */
MATCH void Area_LightColumnCopyFrame(s32 page, s32 column) {
    RECT rect;
    s32  base;

    rect.x = (column + 1) * 8;
    base   = (page << 6) + 0x240;
    rect.x += base;
    rect.y = 352;
    setWH(&rect, 8, 0x78);
    SetDrawMove(GFX_CURSOR(DR_MOVE), &rect, base, 0x160);
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(DR_MOVE));
}

/* Draws the ground patch at one cell as four Gouraud triangles: the projected centre is the shared
 * vertex and the rim is a diamond whose extent follows the mode's radius byte and the camera angle. */
/* func_801F4258 */
MATCH static void Area_LightColumnDrawGlow(s32 mode) {
    POLY_G3* prim;
    s16*     screen;
    s16*     screen_loop;
    s32      p;
    s32      flag;
    s32      depth;
    s32      cell_x;
    s32      cell_y;
    s32      offset;
    s32      radius;
    s32      sway;
    s32      i;

    g_ScratchPadVectors[0].vx = (g_AreaMomoTowerLightGlowCellsX[mode] - 0x80) << 7;
    g_ScratchPadVectors[0].vy = (g_AreaMomoTowerLightGlowCellsY[mode] - 0x80) << 7;
    g_ScratchPadVectors[0].vz = -(g_AreaMomoTowerLightGlowHeights[mode] << 3);
    cell_x                    = g_AreaMomoTowerLightGlowCellsX[mode] << 16;
    cell_y                    = g_AreaMomoTowerLightGlowCellsY[mode] << 16;
    depth                     = RotTransPers(g_ScratchPadVectors, (s32*)g_ScratchPad.screen, &p, &flag);
    if (DECOMP_WS_SCENE_CULL_X((u16)g_ScratchPad.screen[0])) {
        return;
    }
    if (((u32)((u16)g_ScratchPad.screen[1] + 0x96) & HALF_MASK) >= 0x1C3) {
        return;
    }
    if (depth == 0) {
        return;
    }
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(cell_x, cell_y, 1, sizeof(DR_MODE));
    screen                    = g_ScratchPad.screen;
    g_ScratchPadVectors[2].vx = screen[0];
    g_ScratchPadVectors[0].vx = screen[0];
    offset                    = 1125 * g_AreaMomoTowerLightGlowRadii[mode] / depth;
    g_ScratchPadVectors[1].vx = screen[0] + offset;
    offset                    = 1125 * g_AreaMomoTowerLightGlowRadii[mode] / depth;
    g_ScratchPadVectors[3].vx = screen[0] - offset;
    g_ScratchPadVectors[3].vy = screen[1];
    g_ScratchPadVectors[1].vy = screen[1];
    sway                      = (g_AreaMomoTowerLightGlowRadii[mode] * rsin(g_AreaCameraAngle.vx)) >> 13;
    radius                    = g_AreaMomoTowerLightGlowRadii[mode] + ABS(sway);
    offset                    = 1125 * radius / depth;
    g_ScratchPadVectors[2].vy = screen[1] + offset;
    sway                      = (g_AreaMomoTowerLightGlowRadii[mode] * rsin(g_AreaCameraAngle.vx)) >> 13;
    radius                    = g_AreaMomoTowerLightGlowRadii[mode] + ABS(sway);
    offset                    = 1125 * radius / depth;
    g_ScratchPadVectors[0].vy = screen[1] - offset;
    screen_loop               = screen;
    for (i = 0; i < 4; i++) {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, screen_loop[0], screen_loop[1]);
        prim->x1 = g_ScratchPadVectors[i].vx;
        prim->y1 = g_ScratchPadVectors[i].vy;
        prim->x2 = g_ScratchPadVectors[(i + 1) & 3].vx;
        /* FAKE: Keep the second corner y store before the color fields. */
        do {
            prim->y2 = g_ScratchPadVectors[(i + 1) & 3].vy;
            ;
        } while (0);
        prim->r0 = (((g_AreaTowerLightCount << 4) + 0x10) * mode) | (mode == 0 ? 0x50 : 0);
        prim->g0 = ((g_AreaTowerLightCount << 4) + 0x10) * mode;
        prim->b0 = (mode == 0 ? 0x50 : 0);
        /* Retail clears each remaining G3 color triplet from b to r. */
        prim->b2 = 0;
        prim->g2 = 0;
        prim->r2 = 0;
        prim->b1 = 0;
        prim->g1 = 0;
        prim->r1 = 0;
        Area_CellAddPrim(cell_x, cell_y, 1, sizeof(POLY_G3));
    }
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(cell_x, cell_y, 1, sizeof(DR_MODE));
}

/* func_801F4790 */
MATCH void Area_TowerAnswerConsole(void) {
    MESSAGE_REQUEST_CLEAR();
    if (!(g_UIMessageChoice & 0x1)) {
        g_ScriptVars[0] = 0xB;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x05));
    } else {
        g_ScriptVars[0] = 1;
        Game_ClearScriptActive();
        g_ScenarioState.step     = 0;
        g_ScenarioState.sub_step = 0;
    }
}

/* func_801F4804 */
MATCH void Area_ToggleLightFlag(void) {
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    if (g_CharSlot[g_Game.members[0].chr.character_id] == 1) {
        SYS_ToggleFlag(g_SaveData.scene_event_flags, 13);
    }
}

/* func_801F4864 */
MATCH void Area_LightCountBump(void) {
    u8* counter;

    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    if (g_CharSlot[g_Game.members[0].chr.character_id] == 1) {
        counter = &g_AreaTowerLightCount;
        if (*counter < 8U) {
            *counter += 1;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x0D));
    }
}

/* func_801F48DC */
MATCH void Area_StartMoveDown(void) {
    Area_StartScriptedMove(FACING_DOWN);
}

/* func_801F49C8 */
MATCH void Area_StartMoveUp(void) {
    Area_StartScriptedMove(FACING_UP);
}

/* func_801F4AB4 */
MATCH void Area_PoseByLightCount(void) {
    switch (g_AreaTowerLightCount) {
        case 8:
            g_CurrentActor->script_index = 8;
            break;
        case 6:
            g_CurrentActor->script_index = 7;
            break;
        case 2:
            g_CurrentActor->script_index = 6;
            break;
        default:
            g_CurrentActor->script_index = 9;
            break;
    }
    g_CurrentActor->script_cursor = 0xFFFE;
}

/* func_801F4B40 */
MATCH void Area_LightCountReset(void) {
    u8* flags;
    u8  current;

    flags                 = &g_ActorTurnRamps[1].flags;
    current               = *flags;
    g_AreaTowerLightCount = 0;
    *flags                = current | 0x1;
}

/* func_801F4B60 */
MATCH void Area_TowerRunLightEvent(void) {
    u8* selector;
    u32 cue;

    selector = &g_SaveData.scene_event.selection;
    if (*selector == 1) {
        switch (g_AreaTowerLightCount) {
            case 8:
                cue = 1;
                break;
            case 6:
                cue = 7;
                break;
            case 2:
                cue = 6;
                break;
            default:
                cue = 8;
                break;
        }
        Scene_SetupParty(cue);
    } else {
        if (*selector == 0) {
            Scene_SetupParty(0);
        }
        if (*selector == 2) {
            Scene_SetupParty(2);
        }
    }
    Game_ClearScriptActive();
    g_SaveData.scene_event.mode      = 0;
    g_SaveData.scene_event.step      = 0;
    g_SaveData.scene_event.selection = 0;
}

/* func_801F4C28 */
MATCH static s32 Area_TestArriveTrigger(s32 x, s32 y) {
    if (FIX_INT(x) == 0x17 && (u32)(FIX_INT(y) - 0xD) < 2) {
        g_SaveData.scene_event.mode      = 3;
        g_SaveData.scene_event.selection = 0;
        Game_SetScriptActive();
    }

    if (FIX_INT(y) == 6 || y == 360448) {
        if ((u32)(FIX_INT(x) - 0xC) < 2) {
            g_SaveData.scene_event.mode      = 3;
            g_SaveData.scene_event.selection = 1;
            Game_SetScriptActive();
        }
    }

    if (FIX_INT(y) == 0xB || y == 688128) {
        if ((u32)(FIX_INT(x) - 0x13) < 2) {
            g_SaveData.scene_event.mode      = 3;
            g_SaveData.scene_event.selection = 2;
            Game_SetScriptActive();
        }
    }
    return 0;
}

/* func_801F4D2C */
MATCH void Area_PlayCellTypeSound(void) {
    if (g_GameArea.cell_type == 5) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 12));
    }
}
