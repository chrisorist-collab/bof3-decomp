/* area171: one source file; the bytes show no boundary inside this image. */
#include "area171_13.h"
#include "overlays/area/shared/Area_FindTriggerBox.h"

static void Area_DrawEntryCellQuads(s32 sample_ground);

/* func_801F2C5C */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaPlantRoomDoorStepHandlers, SELF(Actor)->header.step);
}

/* func_801F2CA0 */
MATCH void Area_StartEntryCell(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    u16*   point;
    s32    entry;
    s32    pair;
    s32    height;
    s32    z;

    work                   = SELF(Actor);
    entry                  = COORD_INT(work->pos.x);
    pair                   = entry * 2;
    COORD_INT(work->pos.x) = AREA_PAYLOAD_FIELD(g_AreaPlantRoomDoorSpawns, u8, 0xC, pair);
    COORD_INT(work->pos.y) = AREA_PAYLOAD_FIELD(g_AreaPlantRoomDoorSpawns, u8, 0xD, pair);
    height                 = Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed);

    z                      = -height / 2;
    point                  = (u16*)&g_AreaPlantRoomDoorSpawns[pair];
    cell                   = SELF(Actor);
    COORD_INT(cell->pos.z) = z - *point;
    cell->sort_key         = *point;
    cell->vel.x            = (s32)(AREA_PAYLOAD_FIELD(g_AreaPlantRoomDoorSpawns, u8, 0x8, entry) << 24);
    cell->header.step += 1;
    cell->screen_y = 0;

    actor = SELF(Actor);
    if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD(COORD_INT(actor->pos.x) + 1) | COORD_HALF)) <= COORD_HALF) {
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(actor->pos.y))) <= TO_COORD(1) ||
            abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(actor->pos.y) + 1)) <= TO_COORD(1)) {
            actor->screen_y    = 0xC0;
            actor->header.step = 3;
        }
    }

    Area_DrawEntryCellQuads(1);
}

/* func_801F2E1C */
MATCH void Area_PlantDoorWait(void) {
    if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD((s32)COORD_INT(SELF(Actor)->pos.x) + 1) | COORD_HALF)) <=
        COORD_HALF) {
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y))) <= TO_COORD(1) ||
            abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y) + 1)) <= TO_COORD(1)) {
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
            }
            SELF(Actor)->header.step++;
        }
    }
    Area_DrawEntryCellQuads(1);
}

/* Draft matches; shared slide body needs typed origin and update. */
/* func_801F2F00 */
MATCH void Area_PlantDoorOpen(void) {
    u16 screen_y;

    screen_y              = SELF(Actor)->screen_y + 0x10;
    SELF(Actor)->screen_y = screen_y;
    if ((s16)screen_y >= 0xC0) {
        SELF(Actor)->header.step += 1;
    }
    Area_DrawEntryCellQuads(0);
}

/* func_801F2F5C */
MATCH void Area_PlantDoorWaitAway(void) {
    Actor* work;

    work = SELF(Actor);
    if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD((s32)COORD_INT(work->pos.x) + 1) | COORD_HALF)) > TO_COORD(2)) {
        goto advance;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(work->pos.y))) <= TO_COORD(2)) {
        return;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(work->pos.y) + 1)) <= TO_COORD(2)) {
        return;
    }
advance:
    work->header.step++;
}

/* func_801F3000 */
MATCH void Area_PlantDoorClose(void) {
    Actor* work;

    work = SELF(Actor);
    work->screen_y -= 0x10;
    if (work->screen_y <= 0) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        }
        SELF(Actor)->header.step = 1;
    }
    Area_DrawEntryCellQuads(0);
}

/* Draws the entry cell's two quads along the floor. */
/* func_801F3070 */
MATCH static void Area_DrawEntryCellQuads(s32 sample_ground) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    void*     xy0;
    void*     xy1;
    void*     xy2;
    void*     xy3;
    s32       i;
    s32       x;
    s32       y;
    s32       far_y;
    s32       far_row;
    s32       tpage;
    s32       row_offset;

    x                         = ((COORD_INT(SELF(Actor)->pos.x) - 0x80) << 7) + 0x40;
    g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx = x;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, tpage);

    for (i = 0; i < 2; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        /* FAKE: keeps the step load unsigned until the multiply (26 rows with plain C). */
        row_offset = (u16)SELF(Actor)->screen_y * (s8)FAKE_VOLATILE(u8, g_AreaPlantRoomDoorSigns[i]) + 0x40;
        y          = ((COORD_INT(SELF(Actor)->pos.y) - 0x7F) << 7) + row_offset;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = y;

        /* FAKE: keeps the second step load unsigned until the multiply (26 rows with plain C). */
        row_offset = (u16)SELF(Actor)->screen_y * (s8)FAKE_VOLATILE(u8, g_AreaPlantRoomDoorSigns[i]) - 0x40;
        far_y      = ((COORD_INT(SELF(Actor)->pos.y) - 0x80) << 7) + row_offset;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = far_y;

        if (sample_ground != 0) {
            x = g_ScratchPadVectors[0].vx;
            x += 0x4000;
            x <<= 9;
            y <<= 16;
            y >>= 16;
            y += 0x4000;
            y <<= 9;
            g_ScratchPadVectors[0].vz = -Area_HeightSample(x, y) / 2 - COORD_INT(SELF(Actor)->pos.z) - 0x180;
            g_ScratchPadVectors[2].vz = -Area_HeightSample(x, y) / 2 - COORD_INT(SELF(Actor)->pos.z);
            y                         = g_ScratchPadVectors[1].vx;
            y += 0x4000;
            y <<= 9;
            far_row = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[1].vz =
                -Area_HeightSample(y, (far_row + 0x4000) << 9) / 2 - COORD_INT(SELF(Actor)->pos.z) - 0x180;
            g_ScratchPadVectors[3].vz =
                -Area_HeightSample(y, (far_row + 0x4000) << 9) / 2 - COORD_INT(SELF(Actor)->pos.z);
        } else {
            g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = SELF(Actor)->sort_key - 0x180;
            g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = SELF(Actor)->sort_key;
        }
        xy0 = &prim->x0;
        xy1 = &prim->x1;
        xy2 = &prim->x2;
        xy3 = &prim->x3;
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], xy0, xy1, xy2, xy3, &depth, &flag);
        Area_ApplyTileToQuad((SELF(Actor)->vel.x | (0x169 << 16)) | (0x130 - i), prim, 1);
        GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(POLY_FT4));
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_PlantPulseDraw.inc.c"

/* func_801F34F8 */
MATCH void Area_AnswerStartInn(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(SCENE_EVENT_INN, 5);
        g_SaveData.scene_event.selection = 0xFF;
    }
}

/* func_801F3558 */
MATCH void Area_PlantRoomCheckMomoOrRyu(void) {
    u8* state;

    g_CurrentActor->interaction_flags &= 0xFE;

    if (g_Game.members[0].chr.character_id == CHAR_ID_MOMO) {
        state = &g_SaveData.characters[5].equip.weapon;
        if (*state != 0x4B) {
            return;
        }
        SYS_SetFlag(state + 0x27E, 115);
        Area_CellSetCode(2, 33, 0xC0);
        Area_CellSetCode(2, 34, 0xC0);
        Area_CellSetCode(3, 33, 0);
        Area_CellSetCode(3, 34, 0);
        g_CurrentActor->script_cursor += 1;
    }

    if (g_Game.members[0].chr.character_id == CHAR_ID_RYU_ADULT) {
        Scene_StartEvent(0x30, 0xA);
    }
}

/* func_801F3650 */
MATCH void Area_PlantRoomSpawnBarrier(void) {
    s32 index;

    index = Actor_FindFreeSpawned() & BYTE_MASK;
    if (index != 0xFF) {
        g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[index].type         = 0x92;
        g_SpawnedActors[index].screen_y     = -30;
        g_SpawnedActors[index].draw_layer   = 6;
        g_SpawnedActors[index].screen_x     = 0;
        g_SpawnedActors[index].link         = g_CurrentActor - g_Actors;
    }
    Area_CellSetCode(2, 0x21, 0x89);
    Area_CellSetCode(2, 0x22, 0x89);
    Area_CellSetCode(3, 0x21, 0x89);
    Area_CellSetCode(3, 0x22, 0x89);
}

/* func_801F3764 */
MATCH void Area_ClearCellEventFlag(void) {
    if (g_GameArea.cell_type != 3) {
        SYS_ClearFlag(g_SaveData.scene_event_flags, 116);
    }
}

/* func_801F379C */
MATCH static u8 Area_FindTriggerBox(u8 member) {
    AREA_FIND_TRIGGER_BOX_FOR(member, g_AreaPlantRoomTriggerBoxes, 2);
}

#include "overlays/area/shared/Area_TriggerWalkSync.inc.c"

/* func_801F3868 */
MATCH void Area_TriggerWalkSync(void) {
    AREA_TRIGGER_WALK_SYNC_DIRECT(Area_FindTriggerBox, g_AreaPlantRoomTriggerBoxes);
}

/* func_801F3B4C */
MATCH void Area_PlantHealPartyEvent(void) {
    switch (g_SaveData.scene_event.step) {
        case 0:
            if (g_GameArea.cell_type == 3) {
                UI_ModeSet(UI_MODE_WHITE_OUT);
                g_SaveData.scene_event.step = 1;
            } else {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 1:
            if (!WINDOW_EFFECT_BUSY()) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
                Char_RebuildPartyStats();
                UI_ModeSet(UI_MODE_WHITE_IN);
                g_SaveData.scene_event.step = 2;
            }
            break;
        case 2:
            if (!WINDOW_EFFECT_BUSY()) {
                MESSAGE_START_WAIT(MSG_AREA171_PARTY_HEALED);
                g_SaveData.scene_event.step = 3;
            }
            break;
        case 3:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x74);
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 10:
            if (g_Game.members[0].u.field.mode.unsigned_value == 0) {
                Game_ClearScriptActive();
                Scene_SetupParty(0);
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 20:
            MESSAGE_START_WAIT(MSG_AREA171_PLANT_BLOCKS_ENTRANCE);
            g_SaveData.scene_event.step = 0x15;
            break;
        case 21:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
    }
}

/* func_801F3CF0 */
MATCH u8 Area_PlantRoomCheckBlockedCells(s32 x, s32 y) {
    s32 cx;
    s32 cy;

    if (g_GameArea.cell_type == 2) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 115) == 0) {
            g_ScratchPad.cells.bytes[0] = 0;
            cx                          = FIX_INT(x);
            cy                          = FIX_INT(y);
            if ((Area_CellGetCode(cx, cy) & BYTE_MASK) == 0x89) {
                g_ScratchPad.cells.bytes[0] += 1;
            }
            if ((x & HALF_MASK) != 0) {
                if ((Area_CellGetCode((s16)(cx + 1), cy) & BYTE_MASK) == 0x89) {
                    g_ScratchPad.cells.bytes[0] += 1;
                }
            }
            if ((y & HALF_MASK) != 0) {
                if ((Area_CellGetCode(FIX_INT(x), (s16)(FIX_INT(y) + 1)) & BYTE_MASK) == 0x89) {
                    g_ScratchPad.cells.bytes[0] += 1;
                }
            }
            if ((x & HALF_MASK) != 0 && (y & HALF_MASK) != 0) {
                if ((Area_CellGetCode((s16)(FIX_INT(x) + 1), (s16)(FIX_INT(y) + 1)) & BYTE_MASK) == 0x89) {
                    g_ScratchPad.cells.bytes[0] += 1;
                }
            }
            if (g_ScratchPad.cells.bytes[0] != 0) {
                Scene_StartEvent(0x30, 0x14);
            }
        }
    }
    return 0;
}

/* func_801F3EBC */
MATCH static s32 Area_TestCellEventTrigger(void) {
    if (g_GameArea.cell_type == 3) {
        if (!SYS_TestFlag(g_SaveData.scene_event_flags, 116)) {
            Scene_StartEvent(0x30, 0);
            return 1;
        }
    }
    return 0;
}

/* func_801F3F24 */
MATCH void Area_PlantRoomActivateConsole(void) {
    g_AreaSceneMode = 1;
    Area_CellSetPalette(28, 74);
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 9));
}
