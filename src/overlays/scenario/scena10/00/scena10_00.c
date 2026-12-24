#include "scena10_00.h"
#include "menu/save_data.h"

/* scena10: one source file; the bytes show no boundary inside this image. */

/* D_801F6C00 */
const u32 g_SceneOverlayHeader = 0X010F;

/* D_801F6C04 */
const char g_FormatString[SCENA10_FORMAT_STRING_BYTES] = "%s";

/* D_801F6C08 */
const char g_SceneCountFormat[SCENA10_COUNT_FORMAT_BYTES] = "%02d";

/* D_801F6C10 */
const char g_ScenePartCountFormat[SCENA10_PART_COUNT_FORMAT_BYTES] = {42, 37, 50, 100, 0, -53, 65, -66};

#include "overlays/scenario/shared/Scene_DispatchEntity.inc.c"

static void Scene_PartsBoardDrawFrame(u16 x, u16 y, u16 width, u16 height);
static void Scene_PartsBoardDrawCorner(u16 x, u16 y);
static u8   Scene_FirstPartCount(void);
static s32  Scene_HasEnoughParts(void);
static u16  Scene_GetAnglerMessage(void);
/* func_801FE2B0 */
static u8   Scene_HasGarr(void);
static u16  Scene_GetDeisMessage(void);
static u16  Scene_GetDockMessage(void);

/* func_801F6FAC */
MATCH void Scene_PartsWindowsStart(void) {
    Actor* work;

    Area_SceneSelectRecord(0x1EA);
    work                      = SELF(Actor);
    work->scale_flag          = 0;
    COORD_INT(work->pos.z)    = 0x64;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    SELF(Actor)->timer        = 0;
    SELF(Actor)->counter      = 0x1E;
    SELF(Actor)->draw_layer   = 1;
    Script_Select((u8)(SELF(Actor)->vars[3] - 0x4E));
    SELF(Actor)->header.mode = 1;
}

/* Grows the three window outlines with the actor timer; mode 2 once all six sides are full. */
/* func_801F7068 */
MATCH void Scene_PartsWindowsGrow(void) {
    u8  i;
    u8  count;
    u32 limit;
    u16 width;
    u16 height;

    i     = 0;
    count = 0;
    while (i < 3) {
        limit = SELF(Actor)->timer << 4;
        if (limit < g_ItemWindowBoxes[i].box.w) {
            width = limit;
        } else {
            width = g_ItemWindowBoxes[i].box.w;
            count++;
        }
        if (limit < g_ItemWindowBoxes[i].box.h) {
            height = limit;
        } else {
            height = g_ItemWindowBoxes[i].box.h;
            count++;
        }
        if ((SELF(Actor)->option_flags & BIT(i)) == 0) {
            UI_WindowDrawBoxOutline(g_ItemWindowBoxes[i].signed_box.x, g_ItemWindowBoxes[i].signed_box.y, (u8)width,
                                    (u8)height);
        }
        i++;
    }
    SELF(Actor)->timer++;
    if (count == 6) {
        SELF(Actor)->header.mode = 2;
    }
}

/* func_801F719C */
MATCH void Scene_PartsWindowsShow(void) {
    u8 i;

    i = 0;
    do {
        if (((SELF(Actor)->option_flags >> i) & 1) == 0) {
            UI_WindowDrawPanelBox(g_ItemWindowBoxes[i].signed_box.x, g_ItemWindowBoxes[i].signed_box.y,
                                  (u8)g_ItemWindowBoxes[i].signed_box.w, (u8)g_ItemWindowBoxes[i].signed_box.h);
        }
        i++;
    } while (i < 3);
    if ((SELF(Actor)->option_flags & 1) == 0) {
        SELF(Actor)->screen_x = (u16)g_ItemWindowBoxes[0].signed_box.x + g_ScenePartSpriteOffset[0];
        SELF(Actor)->screen_y = (u16)g_ItemWindowBoxes[0].signed_box.y + g_ScenePartSpriteOffset[1];
        Script_AnimStepLoop();
        Area_AddActor();
    }
    if (((SELF(Actor)->option_flags >> 1) & 1) == 0) {
        TEXT_Format(g_UITextFormatBuffer, g_FormatString, Item_GetRecord(ITEM_CATEGORY_ITEM, SELF(Actor)->vars[3]));
        UI_TextDraw((s16)((u16)g_ItemWindowBoxes[1].signed_box.x + 4),
                    (s16)((u16)g_ItemWindowBoxes[1].signed_box.y + 2), UI_TEXT_NORMAL, 8, g_UITextFormatBuffer);
        TEXT_Format(g_UITextFormatBuffer, g_SceneCountFormat,
                    (u16)Item_Count(ITEM_CATEGORY_ITEM, SELF(Actor)->vars[3], 0));
        UI_TextDraw((s16)((u16)g_ItemWindowBoxes[1].signed_box.x + 72),
                    (s16)((u16)g_ItemWindowBoxes[1].signed_box.y + 2), UI_TEXT_NORMAL, 2, g_UITextFormatBuffer);
    }
    Scene_PartsBoardDrawFrame((u16)g_ItemWindowBoxes[2].signed_box.x + 1, (u16)g_ItemWindowBoxes[2].signed_box.y + 1,
                              0x80, 0x68);
    if (SELF(Actor)->counter != 0) {
        SELF(Actor)->counter--;
    } else if (g_PadStates[0].held != 0) {
        SELF(Actor)->header.mode = 3;
    }
}

/* func_801F73EC */
MATCH void Scene_PartsWindowsShrink(void) {
    s32 width;
    s32 height;
    s32 limit;
    u8  i;

    i = 0;
    do {
        limit = SELF(Actor)->timer << 4;
        if ((u16)limit < g_ItemWindowBoxes[i].box.w) {
            width = limit;
        } else {
            width = g_ItemWindowBoxes[i].box.w;
        }
        if ((u16)limit < g_ItemWindowBoxes[i].box.h) {
            height = limit;
        } else {
            height = g_ItemWindowBoxes[i].box.h;
        }
        if (((SELF(Actor)->option_flags >> i) & 1) == 0) {
            UI_WindowDrawBoxOutline(g_ItemWindowBoxes[i].signed_box.x, g_ItemWindowBoxes[i].signed_box.y, (u8)width,
                                    (u8)height);
        }
        i++;
    } while (i < 3);
    SELF(Actor)->timer--;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.mode = 4;
    }
}

/* func_801F74F8 */
MATCH void Scene_ClearActor(void) {
    Actor_Clear();
}

/* func_801F7518 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_UpdateActorMode.inc.c"

static void Scene_PartsBoardDrawWindow(void);
static void Scene_SetupGarrFlashback(void);
static void Scene_SpawnDockActor(void);
static void Scene_ShakeCameraY(void);

/* func_801F755C */
MATCH void Scene_PartsBoardStart(void) {
    SELF(Actor)->vars[3] = 0x4E;
    Scene_PartsWindowsStart();
    SELF(Actor)->header.step = 0;
}

/* Item panel step: move the cursor, switch panel, or move one of the selected item into the stock at D_80144908. */
/* func_801F7590 */
MATCH void Scene_PartsBoardSelect(void) {
    Scene_PartsBoardDrawWindow();
    if (g_PadStates[0].pressed & (PADLup | PADLdown)) {
        if (g_PadStates[0].pressed & PADLup) {
            SELF(Actor)->header.step--;
        } else {
            SELF(Actor)->header.step++;
        }
        SELF(Actor)->header.step &= 7;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
        SELF(Actor)->vars[3] = (SELF(Actor)->header.step & 7) + 0x4E;
        Script_Select(SELF(Actor)->vars[3] - 0x4E);
    }
    if (g_PadStates[0].pressed & PADRleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
        SELF(Actor)->counter     = 20;
        SELF(Actor)->header.mode = 2;
    } else if (g_PadStates[0].pressed & PADRup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 12));
        SELF(Actor)->header.mode = 3;
    } else if (g_PadStates[0].pressed & PADRdown) {
        if (Item_Count(ITEM_CATEGORY_ITEM, SELF(Actor)->vars[3], 0) & HALF_MASK) {
            if (SCENE_PART_STOCK(SELF(Actor)->header.step) < 100) {
                SCENE_PART_STOCK(SELF(Actor)->header.step)++;
            }
            Item_Remove(ITEM_CATEGORY_ITEM, SELF(Actor)->vars[3], 1, 0);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 10));
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 13));
        }
    }
}

/* func_801F7758 */
MATCH void Scene_PartsBoardShow(void) {
    RectU16* rect;

    rect = &g_ItemWindowBoxes[2];
    UI_WindowDrawPanelBox(rect->signed_box.x, rect->signed_box.y, (u8)rect->signed_box.w, (u8)rect->signed_box.h);
    Scene_PartsBoardDrawFrame((u16)rect->signed_box.x + 1, (u16)rect->signed_box.y + 1, 128, 104);
    if (SELF(Actor)->counter != 0) {
        SELF(Actor)->counter--;
    } else if (g_PadStates[0].pressed != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 12));
        SELF(Actor)->header.mode = 1;
    }
}

/* Draw the item panel background at (x, y) and, on each of the eight rows, the glyph for each owned item up to three. */
/* func_801F781C */
MATCH static void Scene_PartsBoardDrawFrame(u16 x, u16 y, u16 width, u16 height) {
    POLY_FT4* prim;
    u8        i;
    u8        j;
    u8        count;
    u8        glyph;

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 704, 256);
    setClut(prim, 64, 483);
    PSX_SET_NEUTRAL_RGB(prim);
    setXY4(prim, x, y, x + width, y, x, y + height, x + width, y + height);
    setUV4(prim, 0, 0x98, 0x80, 0x98, 0, 0xFF, 0x80, 0xFF);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
    i = 0;
    do {
        count = SCENE_PART_STOCK(i);
        if (count > SCENE_PART_STOCK_MAX) {
            count = SCENE_PART_STOCK_MAX;
        }
        for (j = 0; j < count; j++) {
            glyph = g_ScenePartSlotGlyphs[i][j];
            if (glyph != SCENE_PART_GLYPH_EMPTY) {
                Scene_PartsBoardDrawCorner(g_ScenePartGlyphPos[glyph].vx + x, g_ScenePartGlyphPos[glyph].vy + y);
            }
        }
        i++;
    } while (i < SCENE_PART_SLOT_COUNT);
}

/* func_801F79E8 */
MATCH static void Scene_PartsBoardDrawCorner(u16 x, u16 y) {
    POLY_FT4* prim;

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 704, 256);
    setClut(prim, 48, 483);
    PSX_SET_NEUTRAL_RGB(prim);
    setXY4(prim, x, y, x + 16, y, x, y + 16, x + 16, y + 16);
    setUV4(prim, 0xB0, 0x50, 0xC0, 0x50, 0xB0, 0x60, 0xC0, 0x60);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* func_801F7AD4 */
MATCH static void Scene_PartsBoardDrawCounts(void) {
    RectU16* rect;
    u8*      record;
    u8       count;
    u8       color;
    s16      x;
    s16      y;
    u8       i;

    rect = &g_ItemWindowBoxes[4];
    UI_WindowDraw(rect->box.x, rect->box.y, rect->box.w, rect->box.h, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    x = rect->box.x + 8;
    y = rect->box.y + 4;
    i = 0;
    do {
        record = Item_GetRecord(ITEM_CATEGORY_ITEM, (u8)(i + ITEM_PART_A));
        count  = (u8)Item_Count(ITEM_CATEGORY_ITEM, (u8)(i + ITEM_PART_A), 0);
        color  = -(count == 0) & 7;
        UI_TextDraw(x, y, color, (u8)Game_ReadCommand(record), record);
        TEXT_Format(g_UITextFormatBuffer, g_ScenePartCountFormat, count);
        UI_TextDrawGlyphString(x + 90, y + 3, color, g_UITextFormatBuffer);
        i++;
        y += 0xF;
    } while (i < 8);
}

/* Draw rectangle 6: a styled window with the rectangle as one textured quad. */
/* func_801F7C34 */
MATCH static void Scene_PartsBoardDrawLegend(void) {
    POLY_FT4* prim;
    RectU16*  rect;

    rect = &g_ItemWindowBoxes[6];
    UI_WindowDraw((u16)rect->box.x, (u16)rect->box.y, rect->box.w, rect->box.h, UI_WINDOW_STYLE_PLAIN,
                  g_SaveData.window_style);
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 704, 256);
    setClut(prim, 32, 483);
    PSX_SET_NEUTRAL_RGB(prim);
    setXY4(prim, (u16)rect->box.x, (u16)rect->box.y, (u16)rect->box.x + (rect->box.w - 1), (u16)rect->box.y,
           (u16)rect->box.x, (u16)rect->box.y + rect->box.h, (u16)rect->box.x + (rect->box.w - 1),
           (u16)rect->box.y + rect->box.h);
    setUV4(prim, 0xC0, 0x50, (u8)rect->box.w + 0xBF, 0x50, 0xC0, (u8)rect->box.h + 0x50, (u8)rect->box.w + 0xBF,
           (u8)rect->box.h + 0x50);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* Draw the "Choose parts" window with its item list and cursor, then place and step the cursor actor. */
/* func_801F7DDC */
MATCH static void Scene_PartsBoardDrawWindow(void) {
    UI_WindowDraw(g_ItemWindowBoxes[3].box.x, g_ItemWindowBoxes[3].box.y, g_ItemWindowBoxes[3].box.w,
                  g_ItemWindowBoxes[3].box.h, UI_WINDOW_STYLE_TRANSLUCENT, g_SaveData.window_style);
    TEXT_Format(g_UITextFormatBuffer, g_FormatString, g_ScenePartsTitle);
    UI_TextDraw((u16)g_ItemWindowBoxes[3].box.x + 8, g_ItemWindowBoxes[3].box.y + 2, UI_TEXT_NORMAL, ITEM_NAME_LENGTH,
                g_UITextFormatBuffer);
    Scene_PartsBoardDrawCounts();
    UI_CursorDraw(g_ScenePartCursorPos[0], (u16)(g_ScenePartCursorPos[1] + (SELF(Actor)->header.step & 7) * 15), 0);
    Scene_PartsBoardDrawLegend();
    SELF(Actor)->screen_x = g_ItemWindowBoxes[5].signed_box.x + g_ScenePartSpriteOffset[0];
    SELF(Actor)->screen_y = g_ItemWindowBoxes[5].signed_box.y + g_ScenePartSpriteOffset[1];
    UI_WindowDrawPanelBox(g_ItemWindowBoxes[5].signed_box.x, g_ItemWindowBoxes[5].signed_box.y,
                          (u8)g_ItemWindowBoxes[5].signed_box.w, (u8)g_ItemWindowBoxes[5].signed_box.h);
    Script_AnimStepLoop();
    Area_AddActor();
}

/* func_801F7F50 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RunFrame.inc.c"

/* func_801F7F8C */
MATCH void Scene_ModeStart(void) {
    g_ScenarioMode = 1;
}

/* func_801F7FA0 */
MATCH void Scene_ModeEnterArea(void) {
    s32 actor_index;
    u16 updated_flags;
    u8  slot;

    if (g_GameAreaId == AREA_ID_ANGEL_TOWER_OUTSIDE) {
        if ((g_GameCellType == 0) && (SYS_TestFlag(g_SceneFlags, 4) == 0)) {
            SYS_ClearFlag(g_SceneFlags, 0x33);
        }
        if ((g_GameCellType == 1) && (SYS_TestFlag(g_SceneFlags, 0x3D) != 0) && (SYS_TestFlag(g_SceneFlags, 4) == 0)) {
            Scene_SetupGarrFlashback();
        }
    }
    if (g_GameAreaId == AREA_ID_RHAPALA_DOCK) {
        if ((SYS_TestFlag(g_SceneFlags, 0x17) == 0) && (SYS_TestFlag(g_SceneFlags, 0x16) != 0)) {
            g_AreaDrawFlags = 0;
            SYS_SetFlag(g_SceneFlags, 0x17);
        }
        if (SYS_TestFlag(g_SceneFlags, 0x12) == 0) {
            Area_CellSetCode(0x31, 0x1A, 0);
            Area_CellSetCode(0x32, 0x1A, 0);
        }
    }
    if ((g_GameAreaId == AREA_ID_DEIS_ROOM) && (g_GameCellType == 0) && (SYS_TestFlag(g_SceneFlags, 4) != 0) &&
        (SYS_TestFlag(g_SceneFlags, 8) == 0)) {
        Scene_RunScenario(0);
        Scene_SetupParty(1);
    }
    if (g_GameAreaId == AREA_ID_TIDAL_CAVES_OUTSIDE) {
        if ((g_GameCellType == 0) && (SYS_TestFlag(g_SceneFlags, 0x35) == 0)) {
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x4F);
        }
        if (g_GameCellType == 1) {
            SYS_SetFlag(g_SceneFlags, 0x36);
        }
    }
    if ((g_GameAreaId == AREA_ID_CLIFF_GAIST) && (SYS_TestFlag(g_SceneFlags, 0x3D) == 0)) {
        if (SYS_TestFlag(g_SceneFlags, 0x39) != 0) {
            if (SYS_TestFlag(g_SceneFlags, 0x3A) == 0) {
                Scene_SetupParty(2);
            } else if (SYS_TestFlag(g_SceneFlags, 0x3B) == 0) {
                if (g_GameCellType == 5) {
                    Scene_SetupParty(7);
                    updated_flags = g_GameFlags | 0x10;
                } else {
                    updated_flags = g_GameFlags & 0xFFEF;
                }
                g_GameFlags = updated_flags;
            }
        }
        if (SYS_TestFlag(g_SceneFlags, 0x3C) != 0) {
            Scene_RunScenario(5);
            Scene_SetupParty(6);
            g_GameFlags &= 0xFFEF;
        }
    }
    if (g_GameAreaId == AREA_ID_STEEL_BEACH_MAP) {
        if ((SYS_TestFlag(g_SceneFlags, 0x16) == 0) && (SYS_TestFlag(g_SceneFlags, 0x15) != 0)) {
            g_AreaCameraAngle.vx = -0x2EC;
            g_AreaCameraAngle.vz = 0x360;
            g_AreaCameraOffsetZ  = 0x5DC;
            Area_ScrollStartRoute(0);
        }
        g_Game.members[0].param.vars = 0;
    }
    if ((g_GameAreaId == AREA_ID_MACHINE_GUILD_DOCK) && (g_GameCellType == 3) &&
        (SYS_TestFlag(g_SceneFlags, 0x12) == 0) && (SYS_TestFlag(g_SceneFlags, 0xB) != 0)) {
        SYS_SetFlag(g_SceneFlags, 0xC);
    }
    if (g_GameAreaId == AREA_ID_ZIG_BOAT) {
        if (SYS_TestFlag(g_SceneFlags, 0x12) != 0) {
            if (g_GameCellType != 0) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
                g_SceneCameraShaking = 1;
            } else {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
                g_SceneCameraShaking = 0;
            }
        }
    }
    if ((g_GameAreaId == AREA_ID_BOAT_FROM_JUNK_TOWN) && (g_GameCellType == 1) &&
        (SYS_TestFlag(g_SceneFlags, 0x14) == 0)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
        g_SceneCameraShaking   = 1;
        g_AreaCameraAngle.vz   = 0x302;
        slot                   = Actor_FindFreeSpawned();
        actor_index            = slot & BYTE_MASK;
        g_SceneCameraActorSlot = slot;
        if (actor_index != 0xFF) {
            g_SpawnedActors[actor_index].header.flags    = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_SceneCameraActorSlot].type = 0x13;
            {
                u8  spawn_slot = g_SceneCameraActorSlot;
                s32 yaw;

                g_SpawnedActors[spawn_slot].camera_angle.x = -0x2AA;
                yaw                                        = g_AreaCameraAngle.vy;
                g_SpawnedActors[spawn_slot].camera_angle.z = ANGLE_45;
                g_SpawnedActors[spawn_slot].layer          = 0x40;
                g_SpawnedActors[spawn_slot].camera_angle.y = yaw;
            }
        }
    }
    g_ScenarioMode = 2;
}

/* func_801F8550 */
MATCH static void Scene_SetupGarrFlashback(void) {
    Game_SetScriptActive();
    Scene_SetupParty(0);
    g_AreaScrollTargetX = 0x490000;
    g_AreaScrollTargetY = 0x560000;
    Area_InitMapRenderer();
    g_AreaCameraAngle.vx   = -0x23C;
    g_SceneCameraActorSlot = Actor_FindFreeSpawned();
    if (g_SceneCameraActorSlot != GAME_NONE) {
        g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
        g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = -0x2EC;
        g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
        g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = 0x31E;
        g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x80;
    }
    SND_BGMRequest(0x7A);
    g_ScenarioState.step     = 1;
    g_ScenarioState.sub_step = 0;
}

/* func_801F8694 */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801F86D0 */
MATCH void Scene_ModeIdle(void) {
}

/* Runs one step of a scena10 scene script, picked by g_ScenarioState.step: spawns its actors, greys the palette and moves the camera. */
/* func_801F86D8 */
MATCH void Scene_RunGarrFlashback(void) {
    u32           row;
    u32           col;
    uptr          row_base;
    u16*          cell;
    u32           color;
    u32           red;
    u32           rgb;
    u32           average;
    u32           packed;
    SpawnedActor* actor;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_SpawnedActors[g_SceneCameraActorSlot].header.flags & 1) {
                break;
            }
            g_ScriptVars[0]          = 1;
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] != 5) {
                break;
            }
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] != 6) {
                break;
            }
            g_SceneCameraActorSlot = Actor_FindFreeSpawned();
            if (g_SceneCameraActorSlot != GAME_NONE) {
                g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = -0x2AA;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = ANGLE_45;
                g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x78;
            }
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (g_ScriptVars[0] != 7) {
                break;
            }
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (g_ScriptVars[0] != 9 || !EMI_IsReady()) {
                break;
            }
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (g_ScriptVars[0] != 0x19) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_SysThreads[2].state) {
                break;
            }
            g_AreaDrawFlags = 0;
            Game_RequestAreaChange(AREA_ID_GARR_DEIS_SCENE, 0x190000, 0x120000, AREA_ENTRY_MAP_LOADING);
            g_GamePrevSelection      = GAME_NONE;
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            if (g_SysThreads[2].state) {
                break;
            }
            row = 0;
            do {
                col      = 0;
                row_base = (uptr)g_AreaPaletteCopy[row & BYTE_MASK];
                do {
                    cell    = (u16*)((col & HALF_MASK) * 2 + row_base);
                    color   = *cell;
                    red     = PSX_COLOR_R(color);
                    rgb     = color & HALF_MASK;
                    average = (red + PSX_COLOR_G(rgb) + ((rgb >> 10) & 0x1F)) / 3;
                    packed  = color & 0x8000;
                    packed |= average << 10;
                    packed |= average << 5;
                    *cell = average | packed;
                    col++;
                } while ((col & HALF_MASK) < AREA_PALETTE_COLORS);
                row++;
            } while ((row & BYTE_MASK) < AREA_PALETTE_ROWS);
            g_GfxPalettePending      = 1;
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScenarioState.sub_step = 9;
            break;
        case 9:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            g_AreaScrollTargetX      = 0x160000;
            g_AreaScrollTargetY      = 0x150000;
            g_AreaCameraSpeed        = 0x20;
            g_ScenarioState.sub_step = 10;
            break;
        case 10:
            if (g_ScriptVars[0] != 0xB) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 5);
            Game_RequestAreaChange(AREA_ID_ANGEL_TOWER_OUTSIDE, 0x480000, 0x580000, AREA_ENTRY_MAP_LOADING | FACING_UP);
            g_GamePrevSelection      = GAME_NONE;
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
            if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                actor               = &g_SpawnedActors[g_ScratchPad.cells.bytes[0]];
                actor->header.flags = ACTOR_FLAG_IN_USE;
                actor->type         = 0x20;
                actor->pos.x.fixed  = g_Actors[0].pos.x.fixed;
                actor->pos.y.fixed  = g_Actors[0].pos.y.fixed;
                actor->pos.z.fixed  = TO_COORD(Area_HeightSample(actor->pos.x.fixed, actor->pos.y.fixed)) + 0x800000;
            }
            g_ScenarioState.sub_step = 12;
            break;
        case 12:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, 6);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* Step script: the cutscene actors, timers and music cues that end with scene flag 8. */
/* func_801F8C00 */
MATCH void Scene_RunDeisMeeting(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            Scene_SetupParty(0);
            EMI_ArchiveLoad(0x290);
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (--g_ScenarioState.timer == 0) {
                UI_MessageStartArea((s16)Scene_GetDeisMessage());
                g_GameRequest            = GAME_REQUEST_MESSAGE;
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0]          = 1;
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 4 && EMI_IsReady()) {
                u8 slot;

                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    SpawnedActor* actor = &g_SpawnedActors[slot];

                    actor->header.flags = ACTOR_FLAG_IN_USE;
                    actor->type         = 0x68;
                    actor->header.mode  = 0;
                    actor->pos.x.fixed  = TO_COORD_HALF(5);
                    actor->pos.y.fixed  = TO_COORD_HALF(5);
                    COORD_SET_INT(actor->pos.z, 0x200);
                }
                g_ScenarioState.timer    = 90;
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (--g_ScenarioState.timer == 0) {
                g_ScenarioState.sub_step = 5;
                g_ScriptVars[0]++;
            }
            break;
        case 5:
            if (g_ScriptVars[0] == 8) {
                Game_RequestAreaChange(AREA_ID_DEIS_ROOM, TO_COORD(56), TO_COORD(36), FACING_UP);
                g_GamePrevSelection      = GAME_NONE;
                g_ScenarioState.timer    = 85;
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (WINDOW_EFFECT_IDLE()) {
                u8 slot;

                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    SpawnedActor* actor = &g_SpawnedActors[slot];

                    actor->header.flags = ACTOR_FLAG_IN_USE;
                    actor->type         = 0x61;
                    actor->area_slot    = 0;
                    actor->owner_slot   = 0;
                }
                g_ScenarioState.timer    = 85;
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (--g_ScenarioState.timer == 0) {
                SND_BGMPlay(0x7B, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_ScriptVars[0]          = 1;
                g_ScenarioState.sub_step = 8;
            }
            break;
        case 8:
            if (g_ScriptVars[0] == 0xA) {
                u8 slot;

                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    SpawnedActor* actor = &g_SpawnedActors[slot];

                    actor->header.flags = ACTOR_FLAG_IN_USE;
                    actor->type         = 0x61;
                    actor->area_slot    = 0;
                    actor->owner_slot   = 1;
                }
                g_ScenarioState.timer    = 85;
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (--g_ScenarioState.timer == 0) {
                g_ScriptVars[0]          = 0xB;
                g_ScenarioState.sub_step = 10;
            }
            break;
        case 10:
            if (g_ScriptVars[0] == 0x10) {
                u8 slot;

                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    SpawnedActor* actor = &g_SpawnedActors[slot];

                    actor->header.flags = ACTOR_FLAG_IN_USE;
                    actor->type         = 0x62;
                    COORD_SET_INT(actor->pos.x, 56);
                    COORD_SET_INT(actor->pos.y, 38);
                    COORD_SET_INT(actor->pos.z, 0x280);
                }
                g_ScenarioState.timer    = 200;
                g_ScenarioState.sub_step = 11;
                SND_StartDecrescendo(g_SelectionSepSlots[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE],
                                     g_SelectionSequences[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE],
                                     BGM_CUE_LEVEL_DEFAULT, 0xC8);
            }
            break;
        case 11:
            if (--g_ScenarioState.timer == 0) {
                SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, 1);
                g_ScenarioState.sub_step = 12;
                g_ScriptVars[0]++;
            }
            break;
        case 12:
            if (g_ScriptVars[0] == 0x13) {
                u8 slot;

                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    SpawnedActor* actor = &g_SpawnedActors[slot];

                    actor->header.flags = ACTOR_FLAG_IN_USE;
                    actor->type         = 0x69;
                    actor->pos.x.fixed  = g_Game.members[0].pos.x.fixed;
                    actor->pos.y.fixed  = g_Game.members[0].pos.y.fixed;
                    actor->pos.z.fixed  = TO_COORD(Area_HeightSample(actor->pos.x.fixed, actor->pos.y.fixed));
                }
                g_ScenarioState.timer    = 30;
                g_ScenarioState.sub_step = 13;
            }
            break;
        case 13:
            if (--g_ScenarioState.timer == 0) {
                UI_ModeSet(UI_MODE_WHITE_OUT);
                g_ScenarioState.sub_step = 14;
            }
            break;
        case 14:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.timer    = 60;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 15;
            }
            break;
        case 15:
            if (--g_ScenarioState.timer == 0) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = 16;
            }
            break;
        case 16:
            if (WINDOW_EFFECT_IDLE()) {
                SCENARIO_MESSAGE_WAIT(MSG_SCENA10_019, 17);
            }
            break;
        case 17:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_ScenarioState.sub_step = 18;
            }
            break;
        case 18:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.sub_step = 19;
                g_ScriptVars[0]++;
            }
            break;
        case 19:
            if (g_ScriptVars[0] == 0x16) {
                u8 slot;

                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    SpawnedActor* actor = &g_SpawnedActors[slot];

                    actor->header.flags = ACTOR_FLAG_IN_USE;
                    actor->type         = 0x64;
                    actor->pos.x.fixed = actor->camera_angle.x = g_Game.members[0].pos.x.fixed;
                    actor->pos.y.fixed = actor->camera_angle.y = g_Game.members[0].pos.y.fixed;
                    actor->pos.z.fixed                         = actor->camera_angle.z =
                        TO_COORD(Area_HeightSample(actor->pos.x.fixed, actor->pos.y.fixed)) + TO_COORD(0x80);
                }
                g_ScenarioState.sub_step = 20;
            }
            break;
        case 20:
            if (g_ScriptVars[0] == 0x20) {
                u8 slot;

                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    SpawnedActor* actor = &g_SpawnedActors[slot];

                    actor->header.flags = ACTOR_FLAG_IN_USE;
                    actor->type         = 0x61;
                    actor->area_slot    = 1;
                    actor->owner_slot   = 0;
                }
                g_ScenarioState.timer    = 30;
                g_ScenarioState.sub_step = 21;
            }
            break;
        case 21:
            if (--g_ScenarioState.timer == 0) {
                g_ScenarioState.sub_step = 22;
                g_ScriptVars[0]++;
            }
            break;
        case 22:
            if (g_ScriptVars[0] == 0x22) {
                u8 slot;

                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    SpawnedActor* actor = &g_SpawnedActors[slot];

                    actor->header.flags = ACTOR_FLAG_IN_USE;
                    actor->type         = 0x61;
                    actor->area_slot    = 1;
                    actor->owner_slot   = 1;
                }
                g_ScenarioState.timer    = 30;
                g_ScenarioState.sub_step = 23;
            }
            break;
        case 23:
            if (--g_ScenarioState.timer == 0) {
                g_ScenarioState.sub_step = 24;
                g_ScriptVars[0]++;
            }
            break;
        case 24:
            if (g_GameRequest != GAME_REQUEST_MESSAGE && g_ScriptVars[0] == 0x25) {
                Game_RequestAreaChange(AREA_ID_DEIS_ROOM, TO_COORD_HALF(6), TO_COORD(7),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                g_ScenarioState.sub_step = 25;
            }
            break;
        case 25:
            if (g_ScriptVars[0] == 8) {
                SYS_SetFlag(g_SceneFlags, 8);
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
}

/* Step script: camera-actor cuts, the scene messages and the stream that end with scene flags 0xA and 0xB. */
/* func_801F95B8 */
MATCH void Scene_RunGuildDock(void) {
    s16 message;

    switch (g_ScenarioState.sub_step) {
        case 0:
            g_SceneCameraActorSlot = Actor_FindFreeSpawned();
            if (g_SceneCameraActorSlot != 0xFF) {
                g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = g_AreaCameraAngle.vx;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = 0x160;
                g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x28;
            }
            Scene_SetupParty(0);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 0xB) {
                message = Scene_GetDockMessage();
                if ((u16)message != 0xFFFF) {
                    SCENARIO_MESSAGE_WAIT(message, 2);
                } else {
                    g_ScenarioState.timer    = 15;
                    g_ScenarioState.sub_step = 3;
                }
            }
            break;
        case 2:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScenarioState.sub_step = 4;
                g_ScriptVars[0]++;
            }
            break;
        case 3:
            if (--g_ScenarioState.timer == 0) {
                g_ScenarioState.sub_step = 4;
                g_ScriptVars[0]++;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0) {
                g_SceneCameraActorSlot = Actor_FindFreeSpawned();
                if (g_SceneCameraActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x14;
                    g_ScenarioState.sub_step                               = 5;
                }
            }
            break;
        case 5:
            if (g_SpawnedActors[g_SceneCameraActorSlot].header.flags == 0) {
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneFlags, 0xA);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 10:
            Scene_SetupParty(1);
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (g_ScriptVars[0] == 0xE) {
                g_ScenarioState.timer    = 30;
                g_ScenarioState.sub_step = 12;
            }
            break;
        case 12:
            if (--g_ScenarioState.timer == 0) {
                Game_RequestAreaChange(AREA_ID_MACHINE_GUILD_DOCK, TO_COORD(81), TO_COORD(9),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                g_GamePrevSelection      = 0x3F;
                g_ScenarioState.sub_step = 13;
            }
            break;
        case 13:
            if (g_ScriptVars[0] == 4) {
                g_SceneCameraActorSlot = Actor_FindFreeSpawned();
                if (g_SceneCameraActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = 0xF8;
                    g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x18;
                    g_ScenarioState.sub_step                               = 14;
                }
            }
            break;
        case 14:
            if (g_ScriptVars[0] == 5) {
                g_SceneCameraActorSlot = Actor_FindFreeSpawned();
                if (g_SceneCameraActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x18;
                    g_ScenarioState.sub_step                               = 15;
                }
            }
            break;
        case 15:
            if (g_ScriptVars[0] == 9) {
                g_SceneCameraActorSlot = Actor_FindFreeSpawned();
                if (g_SceneCameraActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = -0x1B8;
                    g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = g_AreaCameraAngle.vz;
                    g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x18;
                    g_ScenarioState.sub_step                               = 16;
                }
            }
            break;
        case 16:
            if (g_ScriptVars[0] == 0xB) {
                g_SceneCameraActorSlot = Actor_FindFreeSpawned();
                if (g_SceneCameraActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = g_AreaCameraAngle.vz;
                    g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x18;
                    g_ScenarioState.sub_step                               = 17;
                }
            }
            break;
        case 17:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Item_VitalAdd(VITAL_ITEM_MEMO);
                SND_BGMPause(0x3F);
                SND_XAStartStream(2, 1);
                SCENE_PART_STOCK(0)      = 0;
                SCENE_PART_STOCK(4)      = 0;
                g_ScenarioState.sub_step = 18;
            }
            break;
        case 18:
            if ((u8)SND_XAIsIdle()) {
                SND_BGMResume(0x3F);
                g_SceneCameraActorSlot = Actor_FindFreeSpawned();
                if (g_SceneCameraActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneCameraActorSlot].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneCameraActorSlot].type         = 0x5D;
                    g_SpawnedActors[g_SceneCameraActorSlot].area_slot    = 0x4E;
                    g_SpawnedActors[g_SceneCameraActorSlot].owner_slot   = 3;
                }
                g_ScenarioState.sub_step = 19;
            }
            break;
        case 19:
            if (g_SpawnedActors[g_SceneCameraActorSlot].header.flags == 0) {
                g_ScenarioState.sub_step = 20;
            }
            break;
        case 20:
            g_ScenarioState.sub_step = 21;
            g_ScriptVars[0]++;
            break;
        case 21:
            if (g_ScriptVars[0] == 0) {
                Game_ClearScriptActive();
                Game_ScenarioDispatch(0);
                Scene_SpawnDockActor();
                SYS_SetFlag(g_SceneFlags, 0xB);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
}

/* func_801F9FC4 */
MATCH static void Scene_SpawnDockActor(void) {
    g_ScratchPad.cells.halves[0] = Actor_FindFreeField();
    if (g_ScratchPad.cells.halves[0] != 255) {
        Actor_SpawnFromRecord(g_SceneDockNpcSpawn);
    }
}

/* The scene's opening message handshake, its spawned actors and the map transition. */
/* func_801FA010 */
MATCH void Scene_RunShipParts(void) {
    u8 i;
    u8 message_index;
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScriptVars[0]          = 10;
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 11) {
                if (SYS_TestFlag(g_SceneFlags, 15) != 0) {
                    if (Scene_FirstPartCount() != 0) {
                        message_index            = 0x28;
                        g_ScenarioState.sub_step = 3;
                    } else {
                        message_index            = 0x27;
                        g_ScenarioState.sub_step = 2;
                    }
                } else {
                    message_index            = 0x26;
                    g_ScenarioState.sub_step = 2;
                }
                UI_MessageStartArea(message_index);
                g_GameRequest = GAME_REQUEST_MESSAGE;
            }
            break;
        case 2:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 0;
                goto clear_script;
            }
            break;
        case 3:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                slot                   = Actor_FindFreeSpawned();
                g_SceneCameraActorSlot = slot;
                if (slot != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags           = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneCameraActorSlot].type = 0x5E;
                    g_ScenarioState.sub_step                     = 4;
                }
            }
            break;
        case 4:
            if ((g_SpawnedActors[g_SceneCameraActorSlot].header.flags & 1) == 0) {
                if ((Scene_HasEnoughParts() & BYTE_MASK) != 0) {
                    for (i = 0; i < 8; i++) {
                        SCENE_PART_STOCK(i) = 0;
                    }
                    Scene_SetupParty(4);
                    SYS_SetFlag(g_SceneFlags, 17);
                    g_ScenarioState.sub_step = 6;
                } else {
                    g_ScriptVars[0]          = 20;
                    g_ScenarioState.sub_step = 5;
                }
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 0) {
                g_ScenarioState.step = 6;
                goto step_zero;
            }
            break;
        case 8:
            if (g_ScriptVars[0] == 21) {
                slot                   = Actor_FindFreeSpawned();
                g_SceneCameraActorSlot = slot;
                if (slot != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                 = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneCameraActorSlot].type       = 0x5D;
                    g_SpawnedActors[g_SceneCameraActorSlot].area_slot  = 0x4E;
                    g_SpawnedActors[g_SceneCameraActorSlot].owner_slot = 3;
                }
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (g_SpawnedActors[g_SceneCameraActorSlot].header.flags == 0) {
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 10:
            Scene_SetupParty(3);
            SYS_SetFlag(g_SceneFlags, 13);
        clear_script:
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            Game_ClearScriptActive();
            break;
        case 20:
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = 0;
                SYS_ThreadWait(1);
                Scene_RunScenario(0);
                g_GameRequest            = GAME_REQUEST_SHOP;
                g_ScenarioState.sub_step = 22;
            }
            break;
        case 22:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                Game_RequestAreaChange(AREA_ID_URKAN_TAPA_WORLD_MAP, 0x280000, 0x220000, FACING_UP);
                g_GameRequestType        = GAME_NONE;
                g_GameEntryMode          = GAME_NONE;
                g_ScenarioState.sub_step = 23;
            }
            break;
        case 23:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_ZOOM_IN);
                g_ScenarioState.sub_step = 24;
            }
            break;
        case 24:
            if (WINDOW_EFFECT_IDLE()) {
                SYS_SetFlag(g_SceneFlags, 14);
                Game_ClearScriptActive();
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                goto state_zero;
            }
            break;
        case 30:
            if (SYS_TestFlag(g_SceneFlags, 15) == 0) {
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                Scene_SetupParty(7);
            } else {
                Scene_SetupParty(8);
                g_ScenarioState.sub_step = 31;
            }
            break;
        case 31:
            if (g_ScriptVars[0] == 14) {
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneFlags, 16);
                Game_RequestAreaChange(AREA_ID_STEEL_BEACH, 0x380000, 0x2C8000, FACING_LEFT);
                g_ScriptVars[0] = 0;
                goto state_zero;
            }
            break;
    }
    return;

state_zero:
    g_ScenarioState.step = 0;
step_zero:
    g_ScenarioState.sub_step = 0;
}

/* func_801FA5EC */
MATCH static u8 Scene_FirstPartCount(void) {
    u8 i;
    u8 count;

    for (i = 0; i < 8; i += 1) {
        count = Item_Count(ITEM_CATEGORY_ITEM, i + ITEM_PART_A, 0);
        if (count != 0) {
            return count;
        }
    }
    return 0;
}

/* func_801FA644 */
MATCH static s32 Scene_HasEnoughParts(void) {
    if (((SCENE_PART_STOCK(0) >= 2) && (SCENE_PART_STOCK(2) >= 3) && (SCENE_PART_STOCK(3) >= 2) &&
         (SCENE_PART_STOCK(5) != 0)) &&
        (SCENE_PART_STOCK(7) >= 2)) {
        return 1;
    }
    return 0;
}

/* func_801FA6BC */
MATCH void Scene_RunAnglerFight(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScriptVars[0] == 0x1F) {
                SND_StartDecrescendo(g_BGMTracks[g_SaveData.snd_bgm_id].sep_slot,
                                     g_BGMTracks[g_SaveData.snd_bgm_id].sequence, BGM_CUE_LEVEL_DEFAULT, 0x20);
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            g_AreaCameraOffsetZ -= 5;
            if (g_AreaCameraOffsetZ == -0x280) {
                SND_SeqStop(g_BGMTracks[g_SaveData.snd_bgm_id].sep_slot, g_BGMTracks[g_SaveData.snd_bgm_id].sequence);
                g_AreaDrawMode           = GFX_LAYER_BATTLE_SCENE;
                g_AreaBattleSortX        = 0;
                g_AreaCameraRefreshCount = 2;
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 0x20) {
                Game_BattleStartEncounter(0x220000, 0x1A8000, 0x24);
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 0x21) {
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            g_AreaCameraOffsetZ += 10;
            if (g_AreaCameraOffsetZ == 0) {
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (g_ScriptVars[0] == 0x23) {
                UI_MessageStartArea((s16)Scene_GetAnglerMessage());
                g_GameRequest            = GAME_REQUEST_MESSAGE;
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 0x24) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 7));
                Game_BattleStartScripted(BATTLE_ENC_ANGLER);
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            break;
        case 8:
            SYS_SetFlag(g_SceneFlags, 2);
            Game_RequestAreaChange(AREA_ID_STEEL_BEACH, 0x198000, 0x188000, AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
            g_ScriptVars[0]          = 0x28;
            g_ScenarioState.sub_step = 9;
            break;
        case 9:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.sub_step = 10;
            }
            break;
        case 10:
            if (g_ScriptVars[0] == 0) {
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
}

/* Scene 10's step script: one case per g_ScenarioState.step. */
/* func_801FA98C */
MATCH void Scene_RunSeaVoyage(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            g_SceneCameraShaking = 0;
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            Scene_RunScenario(1);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            Game_RequestAreaChange(AREA_ID_MACHINE_GUILD_DOCK, 0x580000, 0x390000,
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            g_GameRequestType        = GAME_NONE;
            g_GameEntryMode          = GAME_NONE;
            g_GamePrevSelection      = 0x88;
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScriptVars[0]          = 1;
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (g_ScriptVars[0] != 6) {
                break;
            }
            SND_BGMFadeOut(0x88, BGM_CUE_LEVEL_DEFAULT, 4);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            g_SceneCameraShaking     = 1;
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_SceneCameraShaking = 0;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaScrollTargetX = 0x1F0000;
            g_AreaScrollTargetY = 0x360000;
            Area_InitMapRenderer();
            g_ScriptVars[0]++;
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_ScriptVars[0] != 8) {
                break;
            }
            g_ScenarioState.sub_step = 9;
            break;
        case 9:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            slot                   = Actor_FindFreeSpawned();
            g_SceneCameraActorSlot = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = -0x2D6;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = 0x29A;
                g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x80;
            }
            Area_ScrollStartRoute(1);
            g_ScenarioState.sub_step = 0xA;
            break;
        case 10:
            if (g_ScriptVars[0] != 0xA) {
                break;
            }
            if (g_SpawnedActors[g_SceneCameraActorSlot].header.flags & 1) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_SceneCameraShaking = 1;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaScrollTargetX = 0x510000;
            g_PartyPos.x.fixed  = 0x510000;
            g_AreaScrollTargetY = 0x80000;
            g_PartyPos.y.fixed  = 0x80000;
            Area_InitMapRenderer();
            COORD_INT(g_PartyPos.z) = -0x560;
            Area_ScrollAdvance(-0x560);
            g_ScenarioState.sub_step = 0xC;
            break;
        case 12:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.sub_step = 0xD;
            g_ScriptVars[0]++;
            break;
            break;
        case 13:
            if (g_ScriptVars[0] != 0xD) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            SND_BGMPlay(0x86, BGM_CUE_LEVEL_DEFAULT, 0x10);
            g_ScenarioState.sub_step = 0xE;
            break;
        case 14:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaScrollTargetX = 0x580000;
            g_PartyPos.x.fixed  = 0x580000;
            g_AreaScrollTargetY = 0x390000;
            g_PartyPos.y.fixed  = 0x390000;
            Area_InitMapRenderer();
            slot                   = Actor_FindFreeSpawned();
            g_SceneCameraActorSlot = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[g_SceneCameraActorSlot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneCameraActorSlot].type         = 0x18;
                g_SpawnedActors[g_SceneCameraActorSlot].header.mode  = 0x63;
            }
            COORD_INT(g_PartyPos.z) = -0x9C0;
            Area_ScrollAdvance(-0x9C0);
            g_ScenarioState.sub_step = 0xF;
            break;
        case 15:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.sub_step = 0x10;
            g_ScriptVars[0]++;
            break;
            break;
        case 16:
            if (g_ScriptVars[0] != 0x13) {
                break;
            }
            slot                   = Actor_FindFreeSpawned();
            g_SceneCameraActorSlot = slot;
            if ((slot & BYTE_MASK) == GAME_NONE) {
                break;
            }
            g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = -0x210;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = 0xE2;
            g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x5A;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
            g_ScenarioState.sub_step = 0x11;
            break;
        case 17:
            if (g_SpawnedActors[g_SceneCameraActorSlot].header.flags & 1) {
                break;
            }
            g_SceneCameraShaking = 0;
            g_GameFlags |= 0x80;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
            Game_RequestAreaChange(AREA_ID_STEEL_BEACH_MAP, 0x2A0000, 0x180000, AREA_ENTRY_MAP_LOADING);
            g_GameRequestType        = 1;
            g_ScenarioState.sub_step = 0x12;
            break;
        case 18:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            if (g_ScriptVars[0] != 1) {
                break;
            }
            Game_ScenarioDispatch(1);
            Game_RequestAreaChange(AREA_ID_BOAT_FROM_JUNK_TOWN, 0x50000, 0x460000, AREA_ENTRY_MAP_LOADING);
            g_GameEntryMode          = 0;
            g_ScenarioState.sub_step = 0x13;
            break;
        case 19:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            if (g_ScriptVars[0] != 5) {
                break;
            }
            Game_ClearScriptActive();
            g_ScriptVars[0] = 0;
            SYS_SetFlag(g_SceneFlags, 0x14);
            g_ScenarioState.sub_step = 0x14;
            break;
        case 20:
            if (g_GameCellType == 0) {
                g_SceneCameraShaking = 0;
                break;
            }
            g_SceneCameraShaking = 1;
            break;
        case 21:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            g_AreaDrawFlags = 0;
            Scene_RunScenario(2);
            Game_RequestAreaChange(AREA_ID_BOAT_FROM_JUNK_TOWN, 0x50000, 0x460000,
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_GameRequestType        = GAME_NONE;
            g_GameEntryMode          = GAME_NONE;
            g_ScenarioState.timer    = 4;
            g_ScenarioState.sub_step = 0x16;
            break;
        case 22:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_SceneCameraShaking     = 1;
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0x17;
            break;
        case 23:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            g_AreaScrollTargetX  = 0x240000;
            g_PartyPos.x.fixed   = 0x240000;
            g_AreaDrawFlags      = 0;
            g_SceneCameraShaking = 0;
            g_AreaScrollTargetY  = 0x2E0000;
            g_PartyPos.y.fixed   = 0x2E0000;
            Area_InitMapRenderer();
            COORD_INT(g_PartyPos.z)  = Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
            g_ScenarioState.timer    = 4;
            g_ScenarioState.sub_step = 0x18;
            break;
        case 24:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0x19;
            g_ScriptVars[0]++;
            break;
        case 25:
            if (g_ScriptVars[0] != 6) {
                break;
            }
            g_SceneCameraShaking = 1;
            g_AreaScrollTargetX  = 0x50000;
            g_PartyPos.x.fixed   = 0x50000;
            g_AreaDrawFlags      = 0;
            g_AreaScrollTargetY  = 0x460000;
            g_PartyPos.y.fixed   = 0x460000;
            Area_InitMapRenderer();
            COORD_INT(g_PartyPos.z)  = Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
            g_ScenarioState.timer    = 4;
            g_ScenarioState.sub_step = 0x1A;
            break;
        case 26:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0x1B;
            g_ScriptVars[0]++;
            break;
        case 27:
            if (g_ScriptVars[0] != 8) {
                break;
            }
            g_AreaScrollTargetX  = 0x240000;
            g_PartyPos.x.fixed   = 0x240000;
            g_AreaDrawFlags      = 0;
            g_SceneCameraShaking = 0;
            g_AreaScrollTargetY  = 0x2E0000;
            g_PartyPos.y.fixed   = 0x2E0000;
            Area_InitMapRenderer();
            COORD_INT(g_PartyPos.z)  = Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
            g_ScenarioState.timer    = 4;
            g_ScenarioState.sub_step = 0x1C;
            break;
        case 28:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0x1D;
            g_ScriptVars[0]++;
            break;
        case 29:
            if (g_ScriptVars[0] != 0xB) {
                break;
            }
            slot                   = Actor_FindFreeSpawned();
            g_SceneCameraActorSlot = slot;
            if ((slot & BYTE_MASK) == GAME_NONE) {
                break;
            }
            g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = g_AreaCameraAngle.vx;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = 0x10E;
            g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x40;
            g_ScenarioState.sub_step                               = 0x1E;
            break;
        case 30:
            if (g_SpawnedActors[g_SceneCameraActorSlot].header.flags & 1) {
                break;
            }
            g_ScenarioState.sub_step = 0x1F;
            g_ScriptVars[0]++;
            break;
        case 31:
            if (g_ScriptVars[0] != 0xD) {
                break;
            }
            g_SceneCameraShaking = 1;
            g_AreaScrollTargetX  = 0x50000;
            g_PartyPos.x.fixed   = 0x50000;
            g_AreaDrawFlags      = 0;
            g_AreaScrollTargetY  = 0x460000;
            g_PartyPos.y.fixed   = 0x460000;
            Area_InitMapRenderer();
            COORD_INT(g_PartyPos.z)  = Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
            g_ScenarioState.timer    = 4;
            g_ScenarioState.sub_step = 0x20;
            break;
        case 32:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0x21;
            g_ScriptVars[0]++;
            break;
        case 33:
            if (g_ScriptVars[0] != 0xF) {
                break;
            }
            g_AreaScrollTargetX  = 0x1A0000;
            g_PartyPos.x.fixed   = 0x1A0000;
            g_AreaDrawFlags      = 0;
            g_SceneCameraShaking = 0;
            g_AreaScrollTargetY  = 0x110000;
            g_PartyPos.y.fixed   = 0x110000;
            Area_InitMapRenderer();
            COORD_INT(g_PartyPos.z) = 0x320;
            Area_ScrollAdvance(0x320);
            g_AreaCameraAngle.vx     = -0x32E;
            g_AreaCameraAngle.vz     = 0x74;
            g_ScenarioState.timer    = 4;
            g_ScenarioState.sub_step = 0x22;
            break;
        case 34:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            g_ScriptVars[0]++;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
            SND_StartDecrescendo(0, 0, BGM_CUE_LEVEL_DEFAULT, 8);
            slot                   = Actor_FindFreeSpawned();
            g_SceneCameraActorSlot = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[g_SceneCameraActorSlot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneCameraActorSlot].type         = 0x18;
                g_SpawnedActors[g_SceneCameraActorSlot].header.mode  = 0x5F;
            }
            g_AreaSceneMode          = 0x23;
            g_ScenarioState.sub_step = 0x23;
            break;
        case 35:
            slot                   = Actor_FindFreeSpawned();
            g_SceneCameraActorSlot = slot;
            if ((slot & BYTE_MASK) == GAME_NONE) {
                break;
            }
            g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = -0x3C8;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = g_AreaCameraAngle.vz;
            g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x40;
            g_ScenarioState.sub_step                               = 0x24;
            break;
        case 36:
            if (g_SpawnedActors[g_SceneCameraActorSlot].header.flags & 1) {
                break;
            }
            g_ScenarioState.sub_step = 0x25;
        case 37:
            slot                   = Actor_FindFreeSpawned();
            g_SceneCameraActorSlot = slot;
            if ((slot & BYTE_MASK) == GAME_NONE) {
                break;
            }
            g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = g_AreaCameraAngle.vx;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = 0x17C;
            g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x50;
            g_ScenarioState.sub_step                               = 0x26;
            break;
        case 38:
            if (g_SpawnedActors[g_SceneCameraActorSlot].header.flags & 1) {
                break;
            }
            g_ScenarioState.sub_step = 0x27;
        case 39:
            slot                   = Actor_FindFreeSpawned();
            g_SceneCameraActorSlot = slot;
            if ((slot & BYTE_MASK) == GAME_NONE) {
                break;
            }
            g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x31;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = -0x3F4;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = 0x2B0;
            g_SpawnedActors[g_SceneCameraActorSlot].vx             = 0x100;
            g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0xFF;
            g_ScenarioState.timer                                  = 80;
            g_ScenarioState.sub_step                               = 0x28;
            break;
        case 40:
            if (g_SpawnedActors[g_SceneCameraActorSlot].header.flags & 1) {
                break;
            }
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 0x29;
            break;
        case 41:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaScrollTargetX = 0x240000;
            g_PartyPos.x.fixed  = 0x240000;
            g_AreaScrollTargetY = 0x2F0000;
            g_PartyPos.y.fixed  = 0x2F0000;
            Area_InitMapRenderer();
            g_AreaCameraAngle.vx   = -0x2AA;
            g_AreaCameraAngle.vz   = 0x74;
            slot                   = Actor_FindFreeSpawned();
            g_SceneCameraActorSlot = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = -0x32E;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = 0x334;
                g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x40;
                g_ScenarioState.sub_step                               = 0x2A;
            }
            g_ScriptVars[0]++;
            SND_SeqPlay(0, 0, 0, 0);
            SND_SeqFadeIn(0, 0, 0x64, 8);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            break;
        case 42:
            g_AreaSceneMode = 0x23;
            if (g_ScriptVars[0] != 0x13) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 0x2B;
            break;
        case 43:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_SceneCameraShaking = 1;
            g_AreaScrollTargetX  = 0x50000;
            g_PartyPos.x.fixed   = 0x50000;
            g_AreaDrawFlags      = 0;
            g_AreaScrollTargetY  = 0x460000;
            g_PartyPos.y.fixed   = 0x460000;
            Area_InitMapRenderer();
            g_ScenarioState.timer    = 4;
            g_ScenarioState.sub_step = 0x2C;
            break;
        case 44:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0x2D;
            g_ScriptVars[0]++;
            break;
        case 45:
            if (g_ScriptVars[0] != 0x17) {
                break;
            }
            g_SceneCameraShaking = 0;
            Scene_RunScenario(3);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
            Game_RequestAreaChange(AREA_ID_STEEL_BEACH_MAP, 0x2C0000, 0x370000, AREA_ENTRY_MAP_LOADING);
            g_GameRequestType        = 1;
            g_ScenarioState.sub_step = 0x2E;
            break;
        case 46:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            slot                   = Actor_FindFreeSpawned();
            g_SceneCameraActorSlot = slot;
            if ((slot & BYTE_MASK) == GAME_NONE) {
                break;
            }
            g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = g_AreaCameraAngle.vx;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = 0xA0;
            g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0xCC;
            g_ScenarioState.sub_step                               = 0x2F;
            break;
        case 47:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x16);
            g_GameFlags &= ~0x80;
            Game_RequestAreaChange(AREA_ID_RHAPALA_DOCK, 0x320000, 0x210000, 0x8D);
            g_GameRequestType        = GAME_NONE;
            g_GameEntryMode          = UI_MODE_FADE_OUT;
            g_ScenarioState.sub_step = 0x30;
            break;
        case 48:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            UI_MessageStartArea(0x96);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x31;
            break;
        case 49:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScriptVars[0]++;
            g_ScenarioState.sub_step = 0x32;
            break;
        case 50:
            if (g_ScriptVars[0] != 0x15) {
                break;
            }
            Game_ClearScriptActive();
            g_ScriptVars[0] = 0;
            SYS_SetFlag(g_SceneFlags, 0x17);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
    Scene_ShakeCameraY();
}

/* func_801FC220 */
MATCH static void Scene_ShakeCameraY(void) {
    if (g_SceneCameraShaking != 0) {
        s8 step                  = g_SceneShakeOffsets[g_FrameCount & 0x3];
        g_AreaCameraRefreshCount = 2;
        g_AreaCameraOffsetY += step * 4;
    }
}

/* func_801FC280 */
MATCH void Scene_RunZigVoyage(void) {
    u8 i;

    switch (g_ScenarioState.sub_step) {
        case 0:
            for (i = 0; i < g_Game.party_size; i++) {
                if ((u8)g_Game.members[i].u.field.mode.value == 3) {
                    break;
                }
            }
            if (i == g_Game.party_size) {
                g_SceneCameraShaking = 0;
                Scene_SetupParty(0);
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 2) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                for (i = 0; i < g_PartySize; i++) {
                    g_StashedPartyIds[i] = g_Game.members[i].chr.character_id;
                }
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = 0;
                Game_ScenarioDispatch(2);
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            SYS_SetFlag(g_SceneFlags, 0x12);
            Game_RequestAreaChange(AREA_ID_STEEL_BEACH_MAP, TO_COORD(43), TO_COORD(57), AREA_ENTRY_MAP_LOADING);
            g_GameRequestType        = GAME_NONE;
            g_GameEntryMode          = GAME_NONE;
            g_GamePrevSelection      = 0x86;
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaSceneMode = 2;
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_AreaCameraAngle.vx = -0x3B2;
                g_AreaCameraAngle.vz = ANGLE_45;
                g_AreaCameraOffsetZ  = 0x55C;
                Scene_SetupParty(0);
                Area_ScrollStartRoute(1);
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (g_ScriptVars[0] == 2) {
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            g_SceneCameraActorSlot = Actor_FindFreeSpawned();
            if (g_SceneCameraActorSlot != 0xFF) {
                g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x31;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = -0x1A2;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_SceneCameraActorSlot].vx             = -0x2A4;
                g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x3E;
                Game_RequestAreaChange(AREA_ID_ZIG_BOAT, TO_COORD(7), TO_COORD(92), AREA_ENTRY_MAP_LOADING | FACING_UP);
                g_GameEntryMode          = 0xD;
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (WINDOW_EFFECT_IDLE() && g_ScriptVars[0] == 3) {
                Game_ClearScriptActive();
                g_ScriptVars[0] = 0;
                SYS_SetFlag(g_SceneFlags, 0x18);
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 10:
            Scene_SetupParty(2);
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (g_ScriptVars[0] == 2) {
                g_ScenarioState.sub_step = 12;
            }
            break;
        case 12:
            if (EMI_IsReady()) {
                g_ScenarioState.sub_step = 13;
                g_ScriptVars[0]++;
            }
            break;
        case 13:
            if (g_ScriptVars[0] == 5) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = 14;
            }
            break;
        case 14:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = 0;
                Scene_RunScenario(4);
                g_ScenarioState.sub_step = 15;
            }
            break;
        case 15:
            g_ScriptVars[0] = 0;
            SYS_SetFlag(g_SceneFlags, 0x12);
            Game_RequestAreaChange(AREA_ID_STEEL_BEACH_MAP, TO_COORD(39), TO_COORD(55), FACING_LEFT);
            g_GameEntryMode = GAME_NONE;
            Game_ClearScriptActive();
            if (SYS_TestFlag(g_SceneFlags, 0x1A)) {
                SYS_SetFlag(g_MastersApprenticed, 9);
            }
            Scene_RequestChapterAdvance();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 20:
            if (WINDOW_EFFECT_IDLE()) {
                Game_ClearScriptActive();
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_ZOOM_IN);
                Scene_RequestChapterAdvance();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
    if (g_ScenarioState.sub_step >= 7) {
        Scene_ShakeCameraY();
    }
}

/* func_801FC830 */
MATCH void Scene_RunCaveTrigger(void) {
    if (g_ScenarioState.sub_step == 1) {
        if (g_GameRequest != GAME_REQUEST_MESSAGE) {
            Scene_SetupParty(2);
            SYS_SetFlag(g_SceneFlags, 52);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
        }
    }
}

/* func_801FC8A0 */
MATCH void Scene_RunTowerEntry(void) {
    if (g_ScenarioState.sub_step == 0x23) {
        Game_ClearScriptActive();
        Scene_SetupParty(4);
        *g_ScriptVars            = 0x20;
        g_ScenarioState.step     = 0;
        g_ScenarioState.sub_step = 0;
    }
}

/* func_801FC900 */
MATCH void Scene_RunTidalCaves(void) {
    u16* timer;

    switch (g_ScenarioState.sub_step) {
        case 0:
            UI_MessageStartArea(MSG_SCENA10_002);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 1;
            break;

        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE && g_PadStates[0].held != 0) {
                Scene_SetupParty(0);
                g_ScenarioState.timer    = 30;
                g_ScenarioState.sub_step = 2;
                g_SceneCameraShaking     = 1;
            }
            break;

        case 2:
            Scene_ShakeCameraY();
            timer = &g_ScenarioState.timer;
            if (--*timer == 0) {
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x4F);
                HIH(g_AreaScrollTargetY) += 7;
                g_AreaSceneMode   = 1;
                g_AreaCameraSpeed = D_80181BD7 << 3;
                SCENA10_SPAWN_ANGLED_ACTOR(-0x3B4, 0x2A6);
                g_SceneCameraShaking     = 0;
                g_ScenarioState.sub_step = 3;
            }
            break;

        case 3:
            if (g_AreaCameraMoving == 0) {
                g_AreaSceneMode          = 2;
                g_ScenarioState.timer    = 30;
                g_ScenarioState.sub_step = 4;
            }
            break;

        case 4:
            timer = &g_ScenarioState.timer;
            if (--*timer == 0) {
                HIH(g_AreaScrollTargetY) -= 7;
                g_AreaCameraSpeed = D_80181BD7 << 3;
                SCENA10_SPAWN_ANGLED_ACTOR(-0x2AA, ANGLE_45);
                g_ScenarioState.sub_step = 5;
            }
            break;

        case 5:
            if (g_AreaCameraMoving == 0) {
                g_AreaSceneMode = 0;
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneFlags, 0x35);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
}

/* func_801FCD80 */
MATCH void Scene_RunGaistDuel(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScriptVars[0] == 4) {
                SYS_SetFlag(g_SceneFlags, 0x38);
                Game_RequestAreaChange(AREA_ID_CLIFF_GAIST, TO_COORD(32) + COORD_HALF, TO_COORD(115) + COORD_HALF,
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
                g_GamePrevSelection      = 0x7B;
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 0) {
                SYS_SetFlag(g_SceneFlags, 0x39);
                g_GameFlags |= 0x10;
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 5:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneFlags, 0x3A);
                g_GameFlags &= ~0x10;
                Scene_SetupParty(3);
                g_ScriptVars[0]          = 0;
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 8:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_SetScriptActive();
                SYS_SetFlag(g_SceneFlags, 0x3B);
                g_GameFlags &= ~0x10;
                Game_ScenarioDispatch(3);
                Scene_SetupParty(4);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 10:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA10_058, 11);
            break;
        case 11:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 15:
            g_ScriptVars[0] = 10;
            Scene_SetupParty(5);
            g_ScenarioState.sub_step = 16;
            break;
        case 16:
            if (g_ScriptVars[0] == 0xE) {
                slot = Actor_FindFreeSpawned();
                if (slot != 0xFF) {
                    g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[slot].type         = 0x43;
                }
                g_ScenarioState.timer    = 180;
                g_ScenarioState.sub_step = 17;
            }
            break;
        case 17:
            if (--g_ScenarioState.timer == 0) {
                g_ScenarioState.timer    = 1;
                g_ScenarioState.sub_step = 18;
                g_ScriptVars[0]++;
            }
            break;
        case 18:
            if (--g_ScenarioState.timer == 0) {
                g_AreaDrawMode           = GFX_LAYER_BATTLE_SCENE;
                g_AreaBattleSortX        = 0;
                g_AreaCameraRefreshCount = 2;
                g_ScenarioState.sub_step = 19;
                g_ScriptVars[0]++;
            }
            break;
        case 19:
            if (g_ScriptVars[0] == 0x13) {
                Game_BattleStartEncounter(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed, 0x23);
                Game_BattleStartScripted(BATTLE_ENC_GAIST);
                g_ScenarioState.sub_step = 20;
            }
            break;
        case 21:
            SYS_SetFlag(g_SceneFlags, 0x3C);
            Game_RequestAreaChange(AREA_ID_CLIFF_GAIST, TO_COORD(31) + COORD_HALF, TO_COORD(116) + COORD_HALF,
                                   FACING_LEFT);
            g_GameRequestType        = GAME_NONE;
            g_GameEntryMode          = GAME_NONE;
            g_GamePrevSelection      = 0x49;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.sub_step = 22;
            break;
        case 22:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_ScenarioState.sub_step = 23;
            }
            break;
        case 23:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.sub_step = 24;
            }
            break;
        case 24:
            if (g_ScriptVars[0] == 0xC) {
                slot = Actor_FindFreeSpawned();
                if (slot != 0xFF) {
                    g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[slot].type         = 0x6B;
                }
                g_ScenarioState.sub_step = 25;
            }
            break;
        case 25:
            if (g_ScriptVars[0] == 0) {
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                SYS_SetFlag(g_SceneFlags, 0x3D);
            }
            break;
    }
}

/* func_801FD278 */
MATCH static u16 Scene_GetAnglerMessage(void) {
    SCENA10_PARTY_LOOKUP(4, g_SceneAnglerCharIds, g_SceneAnglerMessages, 0);
}

/* func_801FD31C */
MATCH static u16 Scene_GetDeisMessage(void) {
    SCENA10_PARTY_LOOKUP(5, g_SceneDeisCharIds, g_SceneDeisMessages, 0);
}

/* func_801FD3C0 */
MATCH static u16 Scene_GetDockMessage(void) {
    SCENA10_PARTY_LOOKUP(3, g_SceneDockCharIds, g_SceneDockMessages, 0xFFFF);
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

/* func_801FD4A4 */
MATCH void Scene_SetupDockParty(void) {
    Game_SetScriptActive();
    Scene_SetupParty(1);
}

/* func_801FD4CC */
MATCH void Scene_SetupPartsParty(void) {
    Game_SetScriptActive();
    Scene_SetupParty(4);
}

/* func_801FD4F4 */
MATCH void Scene_BeginDeisMeeting(void) {
    Game_SetScriptActive();
    g_ScenarioState.step     = 2;
    g_ScenarioState.sub_step = 0;
}

/* func_801FD528 */
MATCH void Scene_BeginDockBriefing(void) {
    Game_SetScriptActive();
    g_ScenarioState.step     = 3;
    g_ScenarioState.sub_step = 0xA;
    g_ScriptVars[0]          = 0xA;
}

/* func_801FD568 */
MATCH void Scene_UnlockPartsHunt(Actor* actor) {
    SCENA10_ACTOR_START(0, 5, 0xF);
}

/* Pick up the item hidden at the actor's cell: add it to the inventory, mark its trigger and show the message. */
/* func_801FD5C0 */
MATCH void Scene_PickUpItem(Actor* actor) {
    u8 i;

    i = 0;
    do {
        if (g_ScenePartPickups[i].x == COORD_INT(SELF(Actor)->pos.x) &&
            g_ScenePartPickups[i].y == COORD_INT(SELF(Actor)->pos.y)) {
            SELF(Actor)->param.value = g_ScenePartPickups[i].script + ITEM_PART_A;
            strncpy(g_TextVariables[0], Item_GetRecord(ITEM_CATEGORY_ITEM, SELF(Actor)->param.value), 12);
            g_TextVariables[0][12] = 0;
            if (Item_Add(ITEM_CATEGORY_ITEM, SELF(Actor)->param.value, 1, 0)) {
                SYS_SetFlag(g_SceneFlags, SCENE_TRIGGER_FLAG_BASE + g_ScenePartPickups[i].flag);
                UI_MessageRequest(MSG_SYSTEM_FOUND_ITEM);
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                actor->script_cursor++;
                Game_SetScriptActive();
            } else {
                UI_MessageRequest(MSG_SYSTEM_FOUND_ITEM_NO_ROOM);
            }
            g_GameRequest = GAME_REQUEST_MESSAGE;
            return;
        }
        i++;
    } while (i < ARRAY_COUNT(g_ScenePartPickups));
}

/* func_801FD734 */
MATCH void Scene_SelectPickupScript(void) {
    u8 i;

    i = 0;
    do {
        if (g_ScenePartPickups[i].x == COORD_INT(SELF(Actor)->pos.x) &&
            g_ScenePartPickups[i].y == COORD_INT(SELF(Actor)->pos.y)) {
            if (SYS_TestFlag(g_SceneFlags, SCENE_TRIGGER_FLAG_BASE + g_ScenePartPickups[i].flag) == 0) {
                Script_Select(g_ScenePartPickups[i].script);
                SELF(Actor)->mirror = 0;
            } else {
                SELF(Actor)->header.flags = 0;
            }
            return;
        }
        i++;
    } while (i < ARRAY_COUNT(g_ScenePartPickups));
}

/* func_801FD814 */
MATCH void Scene_SpawnPartsWindows(void) {
    u8 saved_slot;

    saved_slot                    = SELF(Actor)->param.actor_slot;
    SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
    if (SELF(Actor)->param.actor_slot != GAME_NONE) {
        g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].type         = 0x5D;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].area_slot    = saved_slot;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].owner_slot   = 0;
    } else {
        SELF(Actor)->param.actor_slot = saved_slot;
        g_ScriptState->cursor -= 2;
    }
}

/* func_801FD95C */
MATCH void Scene_BeginShipLaunch(Actor* actor) {
    SCENA10_ACTOR_START(0xA, 0x1E, 0x13);
}

/* func_801FD9B4 */
MATCH void Scene_BeginShipReturn(Actor* actor) {
    SCENA10_ACTOR_START(0xB, 0x1F, 0x13);
}

/* func_801FDA0C */
MATCH void Scene_AdvanceVoyageStep(Actor* actor) {
    u8* state;

    Game_SetScriptActive();
    Scene_SetupParty(1);
    SYS_SetFlag(g_SceneFlags, 21);
    state = &g_ScenarioState.sub_step;
    *state += 1;
    actor->script_cursor += 1;
}

/* func_801FDA74 */
MATCH void Scene_MarkVoyageFlag(void) {
    SYS_SetFlag(g_SceneFlags, 25U);
}

/* func_801FDA9C */
MATCH void Scene_BeginCaveTrigger(void) {
    SCENE_START_STEP(0xA, 1);
}

/* func_801FDAD4 */
MATCH void Scene_BeginGaistTalk(void) {
    SCENE_CLEAR_ACTOR_START_STEP(0xD, 5);
}

/* Starts the scene script for the trigger cell at (x, y) in the current area; returns 1 when one starts. */
/* func_801FDB14 */
MATCH s8 Scene_Scenario10TestStepTrigger(s32 x, s32 y) {
    u8 i;

    if (g_GameAreaId == AREA_ID_STEEL_BEACH && g_GameCellType == 1 && !SYS_TestFlag(g_SceneFlags, 0x10) &&
        x <= TO_COORD(4) && (u32)(FIX_INT(y) - 0x6B) < 4) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 4;
        g_ScenarioState.sub_step = 0x1E;
        return 1;
    }
    if (g_GameAreaId == AREA_ID_ANGEL_TOWER_OUTSIDE && g_GameCellType == 0) {
        if ((u32)(FIX_INT(y) - 0x3C) < 5 && (u32)(FIX_INT(x) - 0x22) < 4) {
            g_ScratchPad.cells.bytes[0] = g_Game.members[0].facing;
            if (g_ScratchPad.cells.bytes[0] != 5 && g_ScratchPad.cells.bytes[0] != 6 &&
                g_ScratchPad.cells.bytes[0] != 4) {
                if (!Scene_HasGarr()) {
                    g_ScriptVars[0] = 0x10;
                    Game_SetScriptActive();
                    return 1;
                }
                if (!SYS_TestFlag(g_SceneFlags, 0x3D) && !SYS_TestFlag(g_SceneFlags, 0x33)) {
                    SYS_SetFlag(g_SceneFlags, 0x33);
                    Game_SetScriptActive();
                    g_ScenarioState.step     = 0xB;
                    g_ScenarioState.sub_step = 0x23;
                    return 1;
                }
            }
        }
        if (SYS_TestFlag(g_SceneFlags, 0x3D) && (u32)(FIX_INT(y) - 0x23) < 2 && x == 0x458000) {
            SYS_SetFlag(g_SceneFlags, 7);
        }
    }
    if (g_GameAreaId == AREA_ID_CLIFF_GAIST) {
        if (g_GameCellType == 0 && x == 0x58000 && (u32)(FIX_INT(y) - 0x11) < 4 && !SYS_TestFlag(g_SceneFlags, 0x37)) {
            for (i = 0; i < g_Game.party_size; i++) {
                if (g_Game.members[i].chr.character_id == CHAR_ID_GARR) {
                    break;
                }
            }
            if (i < g_Game.party_size) {
                Game_SetScriptActive();
                SYS_SetFlag(g_SceneFlags, 0x37);
                Game_RequestAreaChange(AREA_ID_CLIFF_GAIST, 0x260000, 0x710000, AREA_ENTRY_MAP_LOADING);
                g_GamePrevSelection      = GAME_NONE;
                g_ScenarioState.step     = 0xD;
                g_ScenarioState.sub_step = 0;
                return 1;
            }
        }
        if (g_GameCellType == 5 && SYS_TestFlag(g_SceneFlags, 0x3B) && !SYS_TestFlag(g_SceneFlags, 0x3C) &&
            x == 0x2B8000 && (u32)(FIX_INT(y) - 0x74) < 2) {
            Game_SetScriptActive();
            g_ScenarioState.step     = 0xD;
            g_ScenarioState.sub_step = 0xA;
            return 1;
        }
    }
    if (g_GameAreaId == AREA_ID_MACHINE_GUILD_DOCK) {
        if (g_GameCellType == 0 && SYS_TestFlag(g_SceneFlags, 0xB) && !SYS_TestFlag(g_SceneFlags, 0xE) &&
            y == 0x118000 && (u32)(FIX_INT(x) - 0x18) < 5) {
            g_ScratchPad.cells.bytes[0] = g_Game.members[0].facing;
            if (g_ScratchPad.cells.bytes[0] < 2 || g_ScratchPad.cells.bytes[0] == 2) {
                Game_SetScriptActive();
                g_ScenarioState.step     = 4;
                g_ScenarioState.sub_step = 0x14;
                return 1;
            }
        }
        if (g_GameCellType == 3 && SYS_TestFlag(g_SceneFlags, 0xC) && x == 0x520000 && (u32)(FIX_INT(y) - 7) < 3) {
            Game_SetScriptActive();
            g_ScenarioState.step     = 4;
            g_ScenarioState.sub_step = 0;
            SYS_ClearFlag(g_SceneFlags, 0xC);
            return 1;
        }
    }
    return 0;
}

/* func_801FE00C */
MATCH s8 Scene_Scenario10TestArriveTrigger(s32 x, s32 y) {
    if (g_GameAreaId == AREA_ID_JUNK_TOWN) {
        if (SYS_TestFlag(g_SceneFlags, 8) && SYS_TestFlag(g_SceneFlags, 9) == 0 && y >= TO_COORD(48) &&
            (u32)(FIX_INT(x) - 28) < 5) {
            Game_SetScriptActive();
            SYS_SetFlag(g_SceneFlags, 9);
            SYS_SetFlag(g_SaveData.scene_event_flags, 67);
            g_ScriptVars[0] = 10;
            return 1;
        }
    }
    if (g_GameAreaId == AREA_ID_TIDAL_CAVES_OUTSIDE && g_GameCellType == 0 && SYS_TestFlag(g_SceneFlags, 53) == 0 &&
        FIX_INT(y) >= 29) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 12;
        g_ScenarioState.sub_step = 0;
        return 1;
    }
    if (g_GameAreaId == AREA_ID_CLIFF_GAIST && g_GameCellType == 5 && SYS_TestFlag(g_SceneFlags, 59) &&
        SYS_TestFlag(g_SceneFlags, 60) == 0 && y == TO_COORD(116) + COORD_HALF && x == TO_COORD(37)) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 13;
        g_ScenarioState.sub_step = 15;
    }
    if (g_GameAreaId == AREA_ID_MACHINE_GUILD_DOCK) {
        if (SYS_TestFlag(g_SceneFlags, 10) == 0 && y > TO_COORD(42) - 1 && (u32)(FIX_INT(x) - 32) < 5) {
            Game_SetScriptActive();
            g_ScenarioState.step     = 3;
            g_ScenarioState.sub_step = 0;
            return 1;
        }
        if (SYS_TestFlag(g_SceneFlags, 11) && SYS_TestFlag(g_SceneFlags, 13) == 0 && y <= TO_COORD(55) &&
            (u32)(FIX_INT(x) - 31) < 2) {
            Game_SetScriptActive();
            g_ScenarioState.step     = 4;
            g_ScenarioState.sub_step = 10;
            return 1;
        }
    }
    return 0;
}

/* func_801FE2B0 */
MATCH static u8 Scene_HasGarr(void) {
    SCENE_PARTY_HAS_CHAR(CHAR_ID_GARR);
}

/* func_801FE314 */
MATCH void Scene_JoinPartyRyuAdultGarrNinaAdult(void) {
    SCENE_SET_PARTY_NO_RESTAGE(CHAR_ID_RYU_ADULT, CHAR_ID_GARR, CHAR_ID_NINA_ADULT);
}

/* func_801FE360 */
MATCH void Party_LoadRyuMomo(void) {
    u8 i;

    for (i = 0; i < g_Game.party_size; i++) {
        Party_MemberRemove(g_Game.members[i].chr.character_id);
    }
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_MOMO, CHAR_ID_NINA_ADULT, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
    Party_MemberJoin(CHAR_ID_MOMO);
}

/* func_801FE3F8 */
MATCH void Party_JoinNinaAdult(void) {
    Party_MemberJoin(CHAR_ID_NINA_ADULT);
}

/* func_801FE418 */
MATCH void Party_JoinMomo(void) {
    Party_MemberJoin(CHAR_ID_MOMO);
}

/* func_801FE438 */
MATCH void Party_RestoreSavedMembers(void) {
    u8 ids[PARTY_SLOT_COUNT];
    u8 slot;

    for (slot = 0; slot < PARTY_SLOT_COUNT; slot++) {
        ids[slot] = g_StashedPartyIds[slot];
    }
    EMI_PartyLoadArchives(ids[0], ids[1], ids[2], EMI_FAMILY_PL);
    for (slot = 0; slot < PARTY_SLOT_COUNT; slot++) {
        if (ids[slot] != CHAR_ID_RYU_ADULT) {
            Party_MemberJoin(ids[slot]);
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RebuildRyuGarrParty.inc.c"

/* func_801FE5B0 */
MATCH void Party_RemoveMomo(void) {
    g_SaveData.characters[g_CharSlot[5]].party_flags &= 254;
    Party_MemberRemove(CHAR_ID_MOMO);
    Party_LoadPalettes();
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RemoveMomo.inc.c"

/* func_801FE63C */
MATCH void Party_KeepOnlyRyuAdult(void) {
    u8 ids[PARTY_SLOT_COUNT];
    u8 slot;

    for (slot = 0; slot < PARTY_SLOT_COUNT; slot++) {
        ids[slot] = g_Game.members[slot].chr.character_id;
    }
    for (slot = 0; slot < PARTY_SLOT_COUNT; slot++) {
        if (ids[slot] != CHAR_ID_RYU_ADULT) {
            Party_MemberRemove(ids[slot]);
        }
    }
    Party_LoadPalettes();
}

#include "overlays/scenario/shared/Scene_StashPartyExceptRyuAdult.inc.c"

/* D_801FE7CC */
RectU16 g_ItemWindowBoxes[SCENA10_ITEM_WINDOW_BOXES_COUNT] ALIGNED(4) = {
    {80,  50,  32,  32 },
    {180, 50,  96,  16 },
    {100, 100, 129, 105},
    {108, 32,  112, 18 },
    {96,  96,  128, 128},
    {40,  80,  32,  32 },
    {232, 60,  64,  40 }
};
/* D_801FE804 */
u8 g_ScenePartSpriteOffset[SCENA10_PART_SPRITE_OFFSET_COUNT] ALIGNED(4) = {0x10, 0x12};
/* D_801FE808 */
u8 g_ScenePartCursorPos[SCENA10_PART_CURSOR_POS_COUNT] ALIGNED(4)       = {0x64, 0x64};

/* D_801FE80C */
PORT(const)
Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] = {Scene_PartsWindowsStart, Scene_PartsWindowsGrow,
                                                               Scene_PartsWindowsShow, Scene_PartsWindowsShrink,
                                                               Scene_ClearActor};

/* D_801FE820 */
PORT(const)
Callback g_SceneActorModeHandlers[SCENE_ACTOR_MODE_HANDLER_COUNT] = {Scene_PartsBoardStart, Scene_PartsBoardSelect,
                                                                     Scene_PartsBoardShow, Scene_ClearActor};

/* D_801FE830 */
u8 g_ScenePartSlotGlyphs[SCENE_PART_SLOT_COUNT][SCENE_PART_STOCK_MAX] ALIGNED(4) = {
    {0x00, 0x01, 0x0A},
    {0x0A, 0x0A, 0x0A},
    {0x02, 0x03, 0x04},
    {0x05, 0x06, 0x0A},
    {0x0A, 0x0A, 0x0A},
    {0x07, 0x0A, 0x0A},
    {0x0A, 0x0A, 0x0A},
    {0x08, 0x09, 0x0A}
};
/* D_801FE848 */
Pos2 g_ScenePartGlyphPos[SCENA10_PART_GLYPH_POS_COUNT] ALIGNED(4) = {
    {102, 26},
    {31,  64},
    {103, 4 },
    {103, 48},
    {15,  36},
    {68,  66},
    {68,  82},
    {15,  16},
    {100, 66},
    {12,  56},
    {0,   0 }
};
/* D_801FE874 */
u8 g_ScenePartsTitle[SCENA10_PARTS_TITLE_COUNT] ALIGNED(4) = {0x43, 0x68, 0x6F, 0x6F, 0x73, 0x65,
                                                              0xFF, 0x70, 0x61, 0x72, 0x74, 0x73};
/* D_801FE880 */
ScenarioHandlers g_Scenario10Handlers ALIGNED(4)           = {
    Scene_RunFrame, Scene_DispatchActor, Scene_Scenario10TestStepTrigger, Scene_Scenario10TestArriveTrigger, NULL,
};
/* D_801FE894 */
SceneTriggerRow g_ScenePartPickups[SCENA10_PART_PICKUPS_COUNT] ALIGNED(4) = {
    {0,  0, 20, 19},
    {1,  6, 41, 54},
    {2,  1, 34, 34},
    {3,  7, 42, 18},
    {4,  5, 23, 53},
    {5,  1, 22, 11},
    {6,  0, 52, 30},
    {7,  2, 55, 20},
    {8,  3, 41, 33},
    {9,  2, 31, 21},
    {10, 4, 17, 22},
    {11, 2, 22, 30},
    {12, 5, 25, 21},
    {13, 6, 29, 25},
    {14, 7, 38, 28},
    {15, 3, 46, 5 }
};

/* D_801FE8F4 */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_ModeStart, Scene_ModeEnterArea, Scene_ModeRun};

/* D_801FE900 */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] = {Scene_ModeIdle,
                                                            Scene_RunGarrFlashback,
                                                            Scene_RunDeisMeeting,
                                                            Scene_RunGuildDock,
                                                            Scene_RunShipParts,
                                                            Scene_RunAnglerFight,
                                                            Scene_RunSeaVoyage,
                                                            Scene_RunZigVoyage,
                                                            0,
                                                            0,
                                                            Scene_RunCaveTrigger,
                                                            Scene_RunTowerEntry,
                                                            Scene_RunTidalCaves,
                                                            Scene_RunGaistDuel};

/* D_801FE938 */
u8  g_SceneDockNpcSpawn[SCENA10_DOCK_NPC_SPAWN_COUNT]    = {0x01, 0x01, 0xEB, 0x00, 0x03, 0x03, 0x00, 0x55, 0x00, 0x08,
                                                            0x04, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00};
/* D_801FE94C */
s8  g_SceneShakeOffsets[SCENE_SHAKE_OFFSET_COUNT]        = {0, 1, 0, -1};
/* D_801FE950 */
u8  g_SceneAnglerCharIds[SCENA10_ANGLER_CHAR_IDS_COUNT]  = {0x04, 0x08, 0x05, 0x06};
/* D_801FE954 */
u16 g_SceneAnglerMessages[SCENA10_ANGLER_MESSAGES_COUNT] = {0x0022, 0x0024, 0x0023, 0x0025};
/* D_801FE95C */
u8  g_SceneDeisCharIds[SCENA10_DEIS_CHAR_IDS_COUNT]      = {0x02, 0x08, 0x04, 0x05, 0x06};
/* D_801FE964 */
u16 g_SceneDeisMessages[SCENA10_DEIS_MESSAGES_COUNT]     = {0x0003, 0x0004, 0x0005, 0x0006, 0x0007};
/* D_801FE970 */
u8  g_SceneDockCharIds[SCENA10_DOCK_CHAR_IDS_COUNT]      = {0x08, 0x05, 0x02};
/* D_801FE974 */
u16 g_SceneDockMessages[SCENA10_DOCK_MESSAGES_COUNT]     = {0x0010, 0x0011, 0x0012};

/* D_801FE97C */
SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4) = {
    (SceneActorCallback)(void (*)(void))Scene_SetupDockParty,
    (SceneActorCallback)(void (*)(void))Scene_SetupPartsParty,
    (SceneActorCallback)(void (*)(void))Scene_BeginDeisMeeting,
    (SceneActorCallback)(void (*)(void))Scene_BeginDockBriefing,
    (SceneActorCallback)(void (*)(void))Scene_UnlockPartsHunt,
    (SceneActorCallback)(void (*)(void))Scene_PickUpItem,
    (SceneActorCallback)(void (*)(void))Scene_BeginShipLaunch,
    (SceneActorCallback)(void (*)(void))Scene_BeginShipReturn,
    (SceneActorCallback)(void (*)(void))Scene_AdvanceVoyageStep,
    (SceneActorCallback)(void (*)(void))Scene_MarkVoyageFlag};
u8       D_801FE9A4[SCENE_RODATA_FILL_BYTES] ALIGNED(4)                           = {0x00, 0x00, 0x00, 0x00};
/* D_801FE9A8 */
Callback g_Scenario10TriggerHandlers[SCENARIO10_TRIGGER_HANDLER_COUNT] ALIGNED(4) = {
    (Callback)Scene_BeginCaveTrigger,
    (Callback)Scene_BeginGaistTalk,
};

/* D_801FE9B0 */
PORT(const)
Callback g_Scenario10RunHandlers[SCENARIO_10_RUN_HANDLER_COUNT] = {
    Scene_JoinPartyRyuAdultGarrNinaAdult,
    Party_LoadRyuMomo,
    Party_JoinNinaAdult,
    Party_JoinMomo,
    Party_RestoreSavedMembers,
    Scene_RebuildRyuGarrParty,
};

/* D_801FE9C8 */
PORT(const)
Callback g_Scenario10DispatchHandlers[SCENARIO_10_DISPATCH_HANDLER_COUNT] = {
    Party_RemoveMomo,
    Scene_RemoveMomo,
    Party_KeepOnlyRyuAdult,
    Scene_StashPartyExceptRyuAdult,
};
/* D_801FE9D8 */
u8 g_SceneCameraActorSlot ALIGNED(4) = 0x00;
/* D_801FE9DC */
u8 g_SceneCameraShaking   ALIGNED(4) = 0x00;
