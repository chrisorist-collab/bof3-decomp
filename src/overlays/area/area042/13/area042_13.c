/* area042: one source file; the bytes show no boundary inside this image. */
#include "area042_13.h"

static void Area_BeamBarrierDrawLine(s32* first, s32* second);
static void Area_BeamBarrierHurtParty(void);
static void Area_BeamBarrierDrawSides(s16 x1, s16 y1, s16 radius1, u16 angle1, s16 x2, s16 y2, s16 radius2, u16 angle2);
static void Area_TowerDrawBridgeQuads(s32 depth, s32 color);
static s32  Area_EventBegin(void);
static void UI_WindowDrawPanel(s16 x, s16 y, s16 width, s16 height, u8 mode);

/* func_801F2C40 */
#include "overlays/area/shared/Area_RunMode.inc.c"

/* func_801F2C84 */
MATCH static void Area_BeamBarrierStart(void) {
    Coord x = {SELF(Actor)->vel.x};
    Coord y = {SELF(Actor)->vel.y};
    s16   height;
    s32   beam_z;

    height                        = Area_HeightSample(x.fixed, y.fixed);
    beam_z                        = (height << 0x10) + TO_COORD(0x100);
    SELF(Actor)->vel.z            = beam_z;
    SELF(Actor)->gravity          = beam_z;
    COORD_INT(SELF(Actor)->pos.z) = height;
    SELF(Actor)->voice_flags.raw  = 0;
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0xB) == 0) {
        SELF(Actor)->header.mode = 1;
    } else {
        SELF(Actor)->header.mode = 2;
    }
}

/* func_801F2D08 */
MATCH static void Area_BeamBarrierWaitFlag(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 11) != 0) {
        SELF(Actor)->header.mode = 0;
    }
}

/* func_801F2D48 */
MATCH static void Area_BeamBarrierRun(void) {
    Area_BeamBarrierDrawLine(&SELF(Actor)->vel.x, &SELF(Actor)->args[0]);
    Area_BeamBarrierHurtParty();
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 11) == 0) {
        SELF(Actor)->header.mode = 0;
    }
}

/* func_801F2DA4 */
MATCH static void Area_ClearActor(void) {
    Actor_Clear();
}

/* func_801F2DC4 */
MATCH static void Area_BeamBarrierHurtParty(void) {
    u8 code;
    u8 i;

    for (i = 0; i < 8; i++) {
        SELF(Actor)->pos.x.fixed = TO_COORD(g_AreaMomoTowerOutsideBarrierXs[i]);
        SELF(Actor)->pos.y.fixed = TO_COORD(16);
        code                     = Game_FindPartyMemberAt(SELF(Actor)->pos.x.fixed, TO_COORD(16), 0);
        if (code != 0xFF && (g_Game.walk_flags & (AREA_WALK_TRANSITION | AREA_WALK_LEADER_SWITCH_ACTIVE)) == 0 &&
            g_GameRequest == GAME_REQUEST_IDLE) {
            Actor_StartMemberFloorDamage(code, 2);
        }
    }
}

#include "overlays/area/shared/Area_DrawBeamBarrier.inc.c"

/* func_801F2E78 */
MATCH static void Area_BeamBarrierDrawLine(s32* first, s32* second) {
    AREA_DRAW_BEAM_BARRIER_RGB(g_AreaMomoTowerOutsideBeamColors);
}

/* func_801F30C0 */
MATCH void Area_BeamBarrierDrawEnd(s32 x, s32 y, s16 radius, u16 angle) {
    POLY_G3* prim;
    u8       i;

    AREA_DRAW_TRIANGLE_FAN_RGB(x, y, radius, angle, g_AreaMomoTowerOutsideBeamColors);
}

/* Draws the two-quad ring segment between two circles in the task colour row. */
/* func_801F3280 */
MATCH static void Area_BeamBarrierDrawSides(s16 x1, s16 y1, s16 radius1, u16 angle1, s16 x2, s16 y2, s16 radius2,
                                            u16 angle2) {
    POLY_G4* prim;

    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, x1, y1, x2, y2, x1 + FIXED_MUL(radius1, rcos(angle1)), y1 + FIXED_MUL(radius1, rsin(angle1)),
           x2 + FIXED_MUL(radius2, rcos(angle2 + ANGLE_180)), y2 + FIXED_MUL(radius2, rsin(angle2 + ANGLE_180)));
    setRGB0(prim, g_AreaMomoTowerOutsideBeamColors[SELF(Actor)->vars[3]].r,
            g_AreaMomoTowerOutsideBeamColors[SELF(Actor)->vars[3]].g,
            g_AreaMomoTowerOutsideBeamColors[SELF(Actor)->vars[3]].b);
    setRGB1(prim, g_AreaMomoTowerOutsideBeamColors[SELF(Actor)->vars[3]].r,
            g_AreaMomoTowerOutsideBeamColors[SELF(Actor)->vars[3]].g,
            g_AreaMomoTowerOutsideBeamColors[SELF(Actor)->vars[3]].b);
    setRGB2(prim, 0, 0, 0);
    setRGB3(prim, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_G4));

    prim += 1;
    prim[0]  = prim[-1];
    prim->x2 = x1 + FIXED_MUL(radius1, rcos(angle1 + ANGLE_180));
    prim->y2 = y1 + FIXED_MUL(radius1, rsin(angle1 + ANGLE_180));
    prim->x3 = x2 + FIXED_MUL(radius2, rcos(angle2));
    prim->y3 = y2 + FIXED_MUL(radius2, rsin(angle2));
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_G4));
}

/* func_801F35FC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

/* func_801F3640 */
MATCH static void Area_TowerBridgeWaitFlag(void) {
    Actor* actor;

    if (SYS_TestFlag(g_SaveData.scene_event_flags, 17)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
        actor              = SELF(Actor);
        actor->param.value = 0x80;
        actor->pos.z.fixed = -0x180;
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
        Area_TowerDrawBridgeQuads(-0x180, 0x800000);
    }
}

/* func_801F36BC */
MATCH static void Area_TowerBridgeRise(void) {
    Actor* work;

    Area_TowerDrawBridgeQuads(SELF(Actor)->pos.z.fixed, 0x800000);
    work = SELF(Actor);
    work->pos.z.fixed += 4;
    if (work->pos.z.fixed >= -0xFF) {
        work->header.step++;
    }
}

/* func_801F3720 */
MATCH static void Area_TowerBridgeFadeOut(void) {
    Actor* work;

    Area_TowerDrawBridgeQuads(SELF(Actor)->pos.z.fixed, (SELF(Actor)->param.value & 0xF8) << 0x10);
    work = SELF(Actor);
    work->param.value -= 4;
    work->pos.z.fixed += 4;
    if (SELF(Actor)->pos.z.fixed >= -0x7F) {
        g_SaveData.scene_event.step = 4;
        Actor_Clear();
    }
}

/* func_801F37A8 */
MATCH static void Area_TowerDrawBridgeQuads(s32 depth, s32 color) {
    SVECTOR*  vectors;
    POLY_FT4* prim;
    s32       p;
    s32       flag;
    s32       i;

    i       = 0;
    vectors = g_ScratchPadVectors;
    do {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        /* Cell coordinates into area view space: 128 units per cell (<<7), the grid origin at
         * AREA_CELL_ORIGIN and each quad edge AREA_CELL_HALF out; 0x40C0 is that origin plus the
         * three-half-cell inset, which has no name in the tree. */
        vectors[0].vx = vectors[2].vx = (g_AreaMomoTowerOutsideQuadCells[i].x << 7) - 0x40C0;
        vectors[0].vy = vectors[1].vy = (g_AreaMomoTowerOutsideQuadCells[i].y << 7) - 0x40C0;
        vectors[1].vx = vectors[3].vx = ((g_AreaMomoTowerOutsideQuadCells[i].x - 0x80) << 7) | AREA_CELL_HALF;
        vectors[2].vy = vectors[3].vy = ((g_AreaMomoTowerOutsideQuadCells[i].y - 0x80) << 7) | AREA_CELL_HALF;
        vectors[0].vz = vectors[1].vz = vectors[2].vz = vectors[3].vz = depth;
        RotTransPers4(&vectors[0], &vectors[1], &vectors[2], &vectors[3], (s32*)&prim->x0, (s32*)&prim->x1,
                      (s32*)&prim->x2, (s32*)&prim->x3, &p, &flag);
        Area_ApplyTileToQuad(AREA_QUAD_PART_WORD | color, prim, 1);
        Area_CellAddPrim(TO_COORD(g_AreaMomoTowerOutsideQuadCells[i].x), TO_COORD(g_AreaMomoTowerOutsideQuadCells[i].y),
                         g_AreaMomoTowerOutsideQuadCells[i].z, sizeof(POLY_FT4));
        i++;
    } while (i < AREA_PAYLOAD_QUAD_COUNT);
}

/* func_801F3944 */
MATCH static void Area_UpdateStep2(void) {
    SYS_DISPATCH_BYTE(g_AreaMomoTowerOutsideColumnStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3988 */
MATCH static void Area_LightColumnStart(void) {
    SELF(Actor)->timer = 0;
    if (SYS_TestFlag(g_SaveData.scene_event_flags, g_AreaMomoTowerOutsideColumnFlags[COORD_INT(SELF(Actor)->pos.x)])) {
        Area_LightColumnCopyFrame(3);
        SELF(Actor)->header.step = 3;
    } else {
        Area_LightColumnCopyFrame(0);
        SELF(Actor)->header.step = 1;
    }
}

/* func_801F3A0C */
MATCH static void Area_LightColumnWaitLit(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, g_AreaMomoTowerOutsideColumnFlags[COORD_INT(SELF(Actor)->pos.x)]) !=
        0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F3A88 */
MATCH static void Area_LightColumnLightUp(void) {
    Area_LightColumnCopyFrame(g_AreaMomoTowerOutsideLightUpFrames[SELF(Actor)->timer >> 1]);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 5U) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F3B24 */
MATCH static void Area_LightColumnLit(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, g_AreaMomoTowerOutsideColumnFlags[COORD_INT(SELF(Actor)->pos.x)]) ==
        0) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 65U) {
        SELF(Actor)->timer = 0;
        if ((RANDOM_MASK(1)) != 0) {
            SELF(Actor)->header.step = 5;
        }
    }
}

/* func_801F3BF8 */
MATCH static void Area_LightColumnDimOut(void) {
    Area_LightColumnCopyFrame(g_AreaMomoTowerOutsideDimOutFrames[(u8)(SELF(Actor)->timer / 3)]);
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 4) {
        SELF(Actor)->header.step = 1;
    }
}

/* func_801F3C88 */
MATCH static void Area_LightColumnFlicker(void) {
    Area_LightColumnCopyFrame(g_AreaMomoTowerOutsideFlickerFrames[SELF(Actor)->timer >> 1]);
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 7) {
        SELF(Actor)->timer       = 0;
        SELF(Actor)->header.step = 3;
    }
}

/* func_801F3D18 */
MATCH void Area_LightColumnCopyFrame(s32 column) {
    RECT rect;

    setRECT(&rect, (column * 8) + 0x1C8, 352, 8, 0x78);
    SetDrawMove(GFX_CURSOR(DR_MOVE), &rect,
                g_AreaMomoTowerOutsideColumnCopyOffsets[COORD_INT(SELF(Actor)->pos.x)] + 0x1C0, 0x160);
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(DR_MOVE));
}

/* func_801F3D90 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageAnswerSetFromAnswerMessages.inc.c"

/* func_801F3DBC */
MATCH static void Area_StartTimer(void) {
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    if ((g_CharSlot[g_Game.members[0].chr.character_id] == 1) &&
        (SYS_TestFlag(g_SaveData.scene_event_flags, 11) == 0) &&
        (SYS_TestFlag(g_SaveData.scene_event_flags, 17) == 0)) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 11U);
        g_SaveData.scene_event.mode  = 7;
        g_SaveData.scene_event.step  = 0xA;
        g_SaveData.scene_event_timer = 900;
        g_Game.flags |= 0x20;
    }
}

/* func_801F3E80 */
MATCH static void Area_ClearMemberFlag(void) {
    SYS_ClearFlag(g_SaveData.scene_event_flags, (g_CurrentActor->action_index + 0x10) & BYTE_MASK);
}

#define AREA_PRESS_SWITCH(flag_bit)                                      \
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;     \
    if ((g_CharSlot[g_Game.members[0].chr.character_id] == 1) &&         \
        (SYS_TestFlag(g_SaveData.scene_event_flags, (flag_bit)) == 0)) { \
        SYS_SetFlag(g_SaveData.scene_event_flags, (u32)(flag_bit));      \
        Area_EventBegin();                                               \
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 11) == 0) {       \
            g_CurrentActor->script_cursor += 1;                          \
        }                                                                \
    }

/* func_801F3EB8 */
MATCH static void Area_PressSwitch18(void){AREA_PRESS_SWITCH(18)}

/* func_801F3F6C */
MATCH static void Area_PressSwitch19(void){AREA_PRESS_SWITCH(19)}

/* func_801F4020 */
MATCH static void Area_PressSwitch20(void){AREA_PRESS_SWITCH(20)}

/* func_801F40D4 */
MATCH static void Area_PressSwitch21(void){AREA_PRESS_SWITCH(21)}
#undef AREA_PRESS_SWITCH

/* func_801F4188 */
MATCH static s32 Area_EventBegin(void) {
    u8 i;
    u8 phase;

    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x12) && SYS_TestFlag(g_SaveData.scene_event_flags, 0x13) &&
        SYS_TestFlag(g_SaveData.scene_event_flags, 0x14) && SYS_TestFlag(g_SaveData.scene_event_flags, 0x15) &&
        !SYS_TestFlag(g_SaveData.scene_event_flags, 0x11)) {
        Game_SetScriptActive();
        g_SaveData.scene_event.step      = 0;
        g_SaveData.scene_event.mode      = 7;
        g_SaveData.scene_event.selection = 0x3C;
        phase                            = g_SaveData.scene_event_timer / 30;
        if (phase >= 6) {
            g_SearchSpotPhase = 2;
        } else if (phase == 5) {
            g_SearchSpotPhase = 1;
        } else {
            g_SearchSpotPhase = 0;
        }
        for (i = 0; i < ACTOR_COUNT; i++) {
            if ((g_Actors[i].header.flags & ACTOR_FLAG_IN_USE) && g_Actors[i].vars[3] == 9 &&
                (u8)(g_Actors[i].vars[2] - 0x5C) < 3 && SYS_TestFlag(D_80144FC4, g_SearchSpotPhase + 0x5C)) {
                SELF_SET(&g_Actors[i]);
                Script_Select(1);
                SELF_SET(g_CurrentActor);
                break;
            }
        }
        return 1;
    }
    return 0;
}

/* func_801F4378 */
MATCH void Area_TimerEvent(void) {
    u32 timer;
    u16 thirtieths;
    u16 seconds;
    u16 hundredths;

    switch (g_SaveData.scene_event.step) {
        case 0: {
            u8* selection = &g_SaveData.scene_event.selection;

            if (*selection != 0) {
                timer      = g_SaveData.scene_event_timer;
                seconds    = timer / GAME_CLOCK_THIRTIETHS_PER_SECOND;
                thirtieths = timer % GAME_CLOCK_THIRTIETHS_PER_SECOND;
                hundredths = thirtieths * 10 / 3;
                UI_WindowDrawPanel(124, 46, 72, 17, 0);
                TEXT_Format(g_UITextFormatBuffer, g_AreaMomoTowerOutsideTimerFormat, seconds, hundredths);
                g_UITextFormatBuffer[2] = 0x8F;
                UI_TextDraw(140, 48, (seconds < 10) * 2, 5, g_UITextFormatBuffer);
                (*selection)--;
                break;
            }
        }
        /* fallthrough */
        case 1:
            g_AreaScrollTargetX         = TO_COORD(21);
            g_AreaScrollTargetY         = TO_COORD(25);
            g_AreaCameraSpeed           = 0x40;
            g_SaveData.scene_event.step = 2;
            break;

        case 2:
            if (g_AreaCameraMoving == 0) {
                g_AreaCameraSpeed                = 0;
                g_SaveData.scene_event.selection = Actor_FindFreeSpawned();
                if (g_SaveData.scene_event.selection != 0xFF) {
                    g_SpawnedActors[g_SaveData.scene_event.selection].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SaveData.scene_event.selection].type           = 0x13;
                    g_SpawnedActors[g_SaveData.scene_event.selection].camera_angle.x = -0x302;
                    g_SpawnedActors[g_SaveData.scene_event.selection].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SaveData.scene_event.selection].camera_angle.z = g_AreaCameraAngle.vz;
                    g_SpawnedActors[g_SaveData.scene_event.selection].layer          = 0x10;
                }
                g_SaveData.scene_event.step = 3;
            }
            break;

        case 3:
            if ((g_SpawnedActors[g_SaveData.scene_event.selection].header.flags & ACTOR_FLAG_IN_USE) == 0) {
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x11);
                g_SaveData.scene_event.step = 9;
            }
            break;

        case 4:
            g_SaveData.scene_event.selection = Actor_FindFreeSpawned();
            if (g_SaveData.scene_event.selection != 0xFF) {
                g_SpawnedActors[g_SaveData.scene_event.selection].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SaveData.scene_event.selection].type           = 0x13;
                g_SpawnedActors[g_SaveData.scene_event.selection].camera_angle.x = -0x2AA;
                g_SpawnedActors[g_SaveData.scene_event.selection].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_SaveData.scene_event.selection].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_SaveData.scene_event.selection].layer          = 0x10;
            }
            g_SaveData.scene_event.step = 5;
            break;

        case 5:
            if ((g_SpawnedActors[g_SaveData.scene_event.selection].header.flags & ACTOR_FLAG_IN_USE) == 0) {
                g_AreaCameraSpeed           = 0x40;
                g_SaveData.scene_event.step = 6;
                g_AreaScrollTargetX         = g_Game.members[0].pos.x.fixed;
                g_AreaScrollTargetY         = g_Game.members[0].pos.y.fixed;
            }
            break;

        case 6:
            if (g_AreaCameraMoving == 0) {
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x0B);
                Game_ClearScriptActive();
                g_AreaCameraSpeed            = 0;
                g_SaveData.scene_event.mode  = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step  = 0;
                g_SaveData.scene_event_timer = 0;
                g_GameFlags &= 0xFFDF;
            }
            break;

        case 10:
            timer      = g_SaveData.scene_event_timer;
            seconds    = timer / GAME_CLOCK_THIRTIETHS_PER_SECOND;
            thirtieths = timer % GAME_CLOCK_THIRTIETHS_PER_SECOND;
            hundredths = thirtieths * 10 / 3;
            UI_WindowDrawPanel(124, 46, 72, 17, 0);
            TEXT_Format(g_UITextFormatBuffer, g_AreaMomoTowerOutsideTimerFormat, seconds, hundredths + RANDOM_MASK(3));
            g_UITextFormatBuffer[2] = 0x8F;
            UI_TextDraw(140, 48, (seconds < 10) ? ((g_SaveData.scene_event_timer >> 1) & 2) : 0, 5,
                        g_UITextFormatBuffer);
            if (g_SaveData.scene_event_timer != 0) {
                g_SaveData.scene_event_timer--;
                break;
            }
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x0B);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x12);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x13);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x14);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x15);
            g_SaveData.scene_event.mode  = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step  = 0;
            g_SaveData.scene_event_timer = 0;
            g_GameFlags &= 0xFFDF;
            break;
    }
}

/* FAKE: retail reads the mode cell through its symbol base; the record member materializes the address. */
/* func_801F4A18 */
MATCH static s32 Area_TestArriveResetFlags(s32 entry_x, s32 entry_y) {
    if (((entry_y == TO_COORD(48) + COORD_HALF) && (((entry_x >> 0x10) - 123) < 2U)) ||
        ((entry_y == TO_COORD(54) + COORD_HALF) && (((entry_x >> 0x10) - 29) < 3U))) {
        SYS_ClearFlag(g_SaveData.scene_event_flags, 17U);
        SYS_ClearFlag(g_SaveData.scene_event_flags, 11U);
        SYS_ClearFlag(g_SaveData.scene_event_flags, 18U);
        SYS_ClearFlag(g_SaveData.scene_event_flags, 19U);
        SYS_ClearFlag(g_SaveData.scene_event_flags, 20U);
        SYS_ClearFlag(g_SaveData.scene_event_flags, 21U);
        g_GameFlags &= 0xFFDF;
        if (g_SaveData.scene_event.mode == 7) {
            g_SaveData.scene_event.mode  = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step  = 0;
            g_SaveData.scene_event_timer = 0;
        }
    }
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_WindowDrawPanel.inc.c"

/* func_801F5088 */
MATCH static void Area_TowerInit(void) {
    u8  i;
    u8  slot;
    s16 field;

    if (g_GameArea.cell_type == 0) {
        if (!SYS_TestFlag(g_SaveData.scene_event_flags, 0x11)) {
            for (i = 0; i < 3; i++) {
                if (!SYS_TestFlag(D_80144FC4, i + 0x5C)) {
                    g_SearchSpotPhase = i;
                    break;
                }
            }
            if (i == 3) {
                g_SearchSpotPhase = 2;
            }
        }
        field                        = Actor_FindFreeField();
        g_ScratchPad.cells.halves[0] = field;
        if (field != GAME_NONE) {
            Actor_SpawnSearchSpot(&g_SearchSpotRecords[g_SearchSpotPhase * SEARCH_SPOT_RECORD_SIZE]);
        }
    }
    if (g_GameArea.cell_type == 1) {
        slot                        = Actor_FindFreeSpawned();
        g_ScratchPad.cells.bytes[0] = slot;
        if (slot != GAME_NONE) {
            g_SpawnedActors[slot].header.flags                      = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type       = 0x28;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].area_slot  = 2;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].vx         = 0x418000;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].selection  = 0x108000;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].counter_18 = 0x4D8000;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].counter_1C = 0x108000;
        }
    }
}

RGBU8 g_AreaMomoTowerOutsideBeamColors[AREA042_BEAM_COLOR_COUNT] = {
    {0,   0, 128},
    {128, 0, 128},
    {128, 0, 0  },
    {0,   0, 0  }
};

/* D_801F52D0 */
Callback g_AreaModeHandlers[AREA042_MODE_HANDLERS_COUNT] = {Area_BeamBarrierStart, Area_BeamBarrierWaitFlag,
                                                            Area_BeamBarrierRun, Area_ClearActor};

/* D_801F52E0 */
u8 g_AreaMomoTowerOutsideBarrierXs[AREA042_BARRIER_XS_COUNT] = {66, 67, 68, 69, 74, 75, 76, 77};

/* D_801F52E8 */
Callback g_AreaStepHandlers[AREA042_STEP_HANDLERS_COUNT] = {Area_TowerBridgeWaitFlag, Area_TowerBridgeRise,
                                                            Area_TowerBridgeFadeOut};

/* D_801F52F4 */
AreaQuadCell g_AreaMomoTowerOutsideQuadCells[AREA_PAYLOAD_QUAD_COUNT] = {
    {21, 18, 0},
    {23, 18, 0},
    {21, 20, 0},
    {23, 20, 0},
    {21, 22, 0},
    {23, 22, 0},
    {19, 24, 3},
    {21, 24, 3},
    {23, 24, 3},
    {25, 24, 0},
    {19, 26, 2},
    {21, 26, 2},
    {23, 26, 2},
    {25, 26, 0},
    {19, 28, 0},
    {21, 28, 0},
    {23, 28, 0},
    {25, 28, 0},
};

/* D_801F532C */
u8 g_AreaMomoTowerOutsideColumnFlags[AREA042_COLUMN_FLAGS_COUNT] = {18, 19, 20, 21, 11, 0, 0, 0};

/* D_801F5334 */
Callback g_AreaMomoTowerOutsideColumnStepHandlers[AREA042_COLUMN_STEP_HANDLERS_COUNT] = {
    Area_LightColumnStart, Area_LightColumnWaitLit, Area_LightColumnLightUp,
    Area_LightColumnLit,   Area_LightColumnDimOut,  Area_LightColumnFlicker};

/* D_801F534C */
u8 g_AreaMomoTowerOutsideLightUpFrames[AREA042_LIGHT_FRAME_COUNT] ALIGNED(4)             = {1, 2, 3, 0};
/* D_801F5350 */
u8 g_AreaMomoTowerOutsideDimOutFrames[AREA042_LIGHT_FRAME_COUNT] ALIGNED(4)              = {1, 0, 0, 0};
/* D_801F5354 */
u8 g_AreaMomoTowerOutsideFlickerFrames[AREA042_LIGHT_FRAME_COUNT] ALIGNED(4)             = {4, 5, 6, 3};
/* D_801F5358 */
u8 g_AreaMomoTowerOutsideColumnCopyOffsets[AREA042_COLUMN_COPY_OFFSETS_COUNT] ALIGNED(4) = {0,  64, 72, 80,
                                                                                            88, 96, 11, 67};

u8 g_AreaExits[AREA042_EXITS_BYTES] = {
    29,  55, 65, 0, 0,   47, 0,   38, 0, 3, 4, 0, 16,  16, 42, 0, 128, 67,  0,   32, 0, 2, 1, 0,
    67,  33, 42, 0, 128, 16, 0,   17, 0, 2, 5, 0, 21,  16, 42, 0, 128, 71,  0,   32, 0, 2, 1, 0,
    71,  33, 42, 0, 128, 21, 0,   17, 0, 2, 5, 0, 26,  16, 42, 0, 128, 75,  0,   32, 0, 2, 1, 0,
    75,  33, 42, 0, 128, 26, 0,   17, 0, 2, 5, 0, 20,  4,  42, 0, 128, 109, 0,   57, 0, 2, 1, 0,
    108, 58, 42, 0, 128, 20, 0,   5,  0, 4, 5, 0, 97,  49, 42, 0, 0,   64,  128, 2,  1, 2, 3, 0,
    63,  2,  42, 0, 0,   96, 128, 49, 1, 2, 7, 0, 78,  4,  42, 0, 0,   65,  128, 54, 1, 2, 3, 0,
    64,  54, 42, 0, 0,   77, 128, 4,  1, 2, 7, 0, 123, 48, 40, 0, 0,   32,  0,   36, 0, 2, 1, 0};

u8 g_AreaUnk2C[AREA042_TILE_RUNS_BYTES] = {21, 30, 1, 2, 8, 128, 1, 0, 109, 50, 1, 1, 9, 128, 1, 0};

u8 g_AreaSetupStream[AREA042_SETUP_STREAM_BYTES] = {
    240, 0,  4,  240, 2,   3,   241, 2,   4,   16,  0,   33,  0,   3,   3,   0,   30,  0,  36,  6,   0,   0,   24,  0,
    0,   0,  1,  40,  0,   3,   3,   0,   31,  0,   40,  4,   2,   0,   72,  0,   0,   1,  17,  1,   39,  0,   3,   3,
    0,   30, 0,  38,  6,   0,   0,   72,  0,   0,   253, 80,  0,   33,  3,   3,   0,   30, 0,   36,  6,   0,   0,   24,
    128, 0,  0,  0,   8,   19,  1,   155, 0,   3,   3,   0,   14,  0,   20,  3,   0,   0,  0,   0,   7,   254, 253, 80,
    0,   33, 3,  3,   0,   30,  0,   36,  6,   0,   0,   24,  128, 0,   0,   0,   8,   19, 1,   155, 0,   3,   3,   0,
    14,  0,  20, 3,   0,   0,   0,   0,   7,   254, 253, 80,  0,   33,  3,   3,   0,   30, 0,   36,  6,   0,   0,   24,
    0,   4,  0,  0,   8,   254, 244, 8,   246, 0,   241, 12,  17,  224, 24,  0,   0,   0,  0,   11,  254, 7,   0,   2,
    0,   3,  3,  0,   26,  0,   29,  4,   2,   0,   1,   255, 255, 2,   7,   0,   2,   0,  3,   3,   0,   17,  0,   29,
    4,   2,  0,  1,   255, 255, 3,   7,   0,   2,   0,   3,   3,   0,   26,  0,   22,  4,  2,   0,   1,   255, 255, 4,
    7,   0,  2,  0,   3,   3,   0,   17,  0,   22,  4,   2,   0,   1,   255, 255, 5,   16, 0,   208, 0,   3,   3,   5,
    8,   0,  4,  6,   0,   0,   24,  0,   10,  224, 24,  0,   0,   0,   0,   12,  224, 24, 0,   1,   0,   0,   12,  224,
    24,  0,  2,  0,   0,   12,  224, 24,  0,   3,   0,   0,   12,  224, 23,  0,   16,  0,  23,  74,  224, 23,  0,   15,
    0,   28, 74, 224, 23,  0,   29,  0,   32,  74,  248, 246, 1,   128, 0,   250, 0,   0,  65,  1,   16,  6,   0,   0,
    24,  71, 0,  2,   0,   3,   3,   0,   72,  0,   7,   6,   0,   0,   1,   255, 255, 0,  71,  0,   2,   0,   3,   3,
    0,   71, 0,  7,   6,   0,   0,   1,   255, 255, 0,   224, 24,  0,   4,   0,   0,   12, 248, 245, 144, 0,   79,  0,
    0,   34, 0,  12,  168, 5,   1,   0,   1,   255, 0,   0};

u8 g_AreaScript0[AREA042_SCRIPT0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA042_SCRIPT1_BYTES] = {12, 0,  218, 227, 5, 95, 95,  95,  95,  227,
                                           6,  95, 14,  1,   0, 0,  253, 162, 255, 0};

u8 g_AreaScript2[AREA042_SCRIPT2_BYTES] = {202, 2, 10, 0, 255, 95, 87, 3, 1, 1, 64, 0};

u8 g_AreaScript3[AREA042_SCRIPT3_BYTES] = {202, 3, 10, 0, 255, 95, 87, 3, 1, 1, 64, 0};

u8 g_AreaScript4[AREA042_SCRIPT4_BYTES] = {202, 4, 10, 0, 255, 95, 87, 3, 1, 1, 64, 0};

u8 g_AreaScript5[AREA042_SCRIPT5_BYTES] = {202, 5, 10, 0, 255, 95, 87, 3, 1, 1, 64, 0};

u8* g_AreaScripts[AREA042_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2,
                                            g_AreaScript3, g_AreaScript4, g_AreaScript5};

u8 g_AreaScript14_0[AREA042_SCRIPT14_0_BYTES] = {50, 1, 0, 0, 1, 0, 0, 0};

u8 g_AreaScript14_1[AREA042_SCRIPT14_1_BYTES] = {13,  0,   0,   0,   0,   24, 130, 13,  30, 0,   55,  128,
                                                 131, 162, 28,  162, 28,  31, 14,  21,  0,  0,   227, 1,
                                                 200, 5,   130, 95,  227, 2,  162, 161, 4,  160, 0,   216};

u8 g_AreaScript14_2[AREA042_SCRIPT14_2_BYTES] = {13, 0,   0,   0,  0,   24, 130, 161, 2,  13,  30,  0,
                                                 55, 128, 131, 29, 161, 3,  147, 0,   30, 159, 162, 239};

u8* g_AreaScripts14[AREA042_SCRIPTS14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2};

u8 g_AreaCameraScript0[AREA042_CAMERA_SCRIPT0_BYTES] = {13, 30, 0, 55, 128, 161, 1, 242, 1, 15, 239, 0};

u8* g_AreaCameraScripts[AREA042_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

u8 g_AreaSetupChain0[AREA042_SETUP_CHAIN0_COUNT] = {241, 2,   0,   208, 0, 0, 3,   208, 8, 128,
                                                    0,   253, 208, 0,   0, 4, 254, 255, 0, 0};

u8* g_AreaSetupLists[AREA042_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

Callback g_AreaAreaScripts[AREA042_AREA_SCRIPTS_COUNT] = {Area_StartTimer,    Area_ClearMemberFlag, Area_PressSwitch18,
                                                          Area_PressSwitch19, Area_PressSwitch20,   Area_PressSwitch21};

Callback g_AreaSteps[AREA042_STEPS_COUNT] = {UI_MessageAnswerSetFromAnswerMessages};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[1],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       13,
                       1,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       Area_TowerInit};

/* D_801F56C4 */
u16 g_AreaAnswerMessages[AREA042_ANSWER_MESSAGES_COUNT] = {11, 12, 13, 14, 15, 16};

/* D_801F56D0 */
u8 g_SearchSpotRecords[SEARCH_SPOT_PHASES * SEARCH_SPOT_RECORD_SIZE] = {144, 0, 75, 0, 1, 21, 0, 25, 92, 5,  0, 0, 0,
                                                                        144, 0, 75, 0, 1, 21, 0, 25, 93, 8,  0, 0, 0,
                                                                        144, 0, 75, 0, 1, 21, 0, 25, 94, 10, 3, 0, 0};

/* D_801F56F8 */
u8 g_SearchSpotPhase ALIGNED(4)     = 0;
static u8            s_gap_801F56F9 = 0;
static u16           s_gap_801F56FA = 0;
