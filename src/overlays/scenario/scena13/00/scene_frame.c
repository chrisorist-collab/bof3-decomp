/* scena13: scene modes. */
/* FAKE: retail re-reads each scroll target right after storing it. */
#define FAKE_DECL_AREA_SCROLL_TARGET_VOLATILE
#define FAKE_DECL_AREA_SCROLL_TARGET_Y_VOLATILE
#include "scena13_00.h"
#include "menu/save_data.h"

#include "overlays/scenario/shared/Scene_DispatchEntity.inc.c"

/* func_801F70DC */
static void Scene_DarkenDrawActors(void);
/* func_801F7568 */
static void Scene_MonologueDrawPair(void);

/* func_801F6EE8 */
MATCH static void Scene_DarkenInit(void) {
    Actor* first;
    Actor* second;
    Actor* third;

    first             = SELF(Actor);
    first->tint.rgb.b = 0;
    first->tint.rgb.g = 0;
    first->tint.rgb.r = 0;

    second        = SELF(Actor);
    second->timer = 15;

    third              = SELF(Actor);
    third->header.mode = 1;
}

/* func_801F6F24 */
MATCH static void Scene_DarkenFade(void) {
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer != 0) {
        SELF(Actor)->tint.rgb.r += 7;
        SELF(Actor)->tint.rgb.g += 7;
        SELF(Actor)->tint.rgb.b += 7;
    } else {
        SELF(Actor)->header.mode = 2;
    }
    Area_DrawScreenTint();
    Scene_DarkenDrawActors();
}

/* func_801F6FD0 */
MATCH static void Scene_DarkenHold(void) {
    Area_DrawScreenTint();
    Scene_DarkenDrawActors();
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawScreenTint.inc.c"

/* func_801F6FF8 */
MATCH void Area_DrawScreenTint(void) {
    GFX_DrawTintLayer(GFX_LAYER_SCENE_BACK,
                      (GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK));
}

/* func_801F70DC */
MATCH static void Scene_DarkenDrawActors(void) {
    Actor* actor;
    Actor* actor2;
    s32    i;

    actor = SELF(Actor);
    i     = 0;
    do {
        actor2 = &g_Actors[i & BYTE_MASK];
        SELF_SET(actor2);
        if ((actor2->header.flags & 0x1) && (actor2->vars[3] == 6)) {
            actor2->draw_layer = 5;
            Area_AddGridActor();
        }
        i += 1;
    } while ((i & BYTE_MASK) < 0x1EU);
    SELF_SET(actor);
}

/* func_801F7198 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_UpdateActorMode.inc.c"

static void Scene_DrawScreenTint(void);
/* func_801F8C1C */
static void Scene_SpawnCampPair(void);
/* func_801F8D0C */
static void Scene_SpawnNightPair(void);

/* func_801F71DC */
MATCH static void Scene_MonologueInit(void) {
    Actor* work;

    work                     = SELF(Actor);
    work->tint.rgb.b         = 0;
    work->tint.rgb.g         = 0;
    work->tint.rgb.r         = 0;
    SELF(Actor)->param.value = 0x33;
    MESSAGE_START_WAIT(SELF(Actor)->param.value);
    SELF(Actor)->header.mode = 1;
}

/* func_801F7248 */
MATCH static void Scene_MonologueWait(void) {
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        SELF(Actor)->timer       = 30;
        SELF(Actor)->header.mode = 2;
    }
    Scene_DrawScreenTint();
    Scene_MonologueDrawPair();
}

/* func_801F72A0 */
MATCH void Scene_MonologueFade(void) {
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer != 0) {
        SELF(Actor)->tint.rgb.r += 2;
        SELF(Actor)->tint.rgb.g += 2;
        SELF(Actor)->tint.rgb.b += 2;
    } else {
        SELF(Actor)->timer       = 30;
        SELF(Actor)->header.mode = 3;
    }
    Scene_DrawScreenTint();
    Scene_MonologueDrawPair();
}

/* func_801F735C */
MATCH void Scene_MonologueNext(void) {
    Actor* work;
    s16    message_id;

    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->param.value += 1;
        work       = SELF(Actor);
        message_id = work->param.value;
        if ((u8)message_id == 0x37) {
            work->tint.delta.b       = -1;
            work->tint.delta.g       = -1;
            work->tint.delta.r       = -1;
            SELF(Actor)->header.mode = 4;
            g_ScriptVars[0] += 1;
        } else {
            MESSAGE_START_WAIT(message_id);
            SELF(Actor)->header.mode = 1;
        }
    }
    Scene_DrawScreenTint();
    Scene_MonologueDrawPair();
}

/* func_801F7444 */
MATCH static void Scene_MonologueHold(void) {
    if (g_ScriptVars[0] == 0x35) {
        Actor_Clear();
    }
    Scene_DrawScreenTint();
    Scene_MonologueDrawPair();
}

/* func_801F7484 */
MATCH static void Scene_DrawScreenTint(void) {
    GFX_DrawTintLayer(GFX_LAYER_SCENE_BACK,
                      (GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK));
}

/* func_801F7568 */
MATCH static void Scene_MonologueDrawPair(void) {
    Actor* work;
    Actor* actor;

    work  = SELF(Actor);
    actor = &g_Actors[work->vars[3]];
    SELF_SET(actor);
    actor->draw_layer = 2;
    Area_AddGridActor();
    SELF_SET(g_Game.members);
    g_Game.members[0].draw_layer = 2;
    Area_AddGridActor();
    SELF_SET(work);
}

/* func_801F75F8 */
MATCH static void Scene_UpdateSpiritMode(void) {
    SYS_DISPATCH_TASK(g_SceneSpiritModeHandlers, mode, g_Self);
}

/* func_801F763C */
MATCH static void Scene_SpiritSpawn(void) {
    u8*    work;
    u8*    data;
    Actor* cell;
    u8     cell4;
    u32    cell3;
    s16*   scratch;

    SELF(Actor)->vars[0] = Actor_FindFreeField();
    if (SELF(Actor)->vars[0] == GAME_NONE) {
        return;
    }

    g_Actors[SELF(Actor)->vars[0]].header.flags = ACTOR_FLAG_IN_USE;
    SELF(Actor)->vars[1]                        = Actor_FindFreeField();
    if (SELF(Actor)->vars[1] == GAME_NONE) {
        g_Actors[SELF(Actor)->vars[0]].header.flags = 0;
        return;
    }

    scratch                                     = (s16*)g_ScratchPad.cells.bytes;
    data                                        = (u8*)g_SceneSpiritSpawn;
    g_Actors[SELF(Actor)->vars[1]].header.flags = ACTOR_FLAG_IN_USE;
    work                                        = SELF(u8);
    *scratch                                    = work[3];
    Actor_SpawnFromRecord(data);
    *scratch = work[4];
    Actor_SpawnFromRecord(data);
    SELF_SET(work);

    g_Actors[work[3]].pos.y.fixed -= TO_COORD(1);
    g_Actors[work[4]].pos.y.fixed += TO_COORD(1);
    g_Actors[work[3]].header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    g_Actors[SELF(Actor)->vars[1]].header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    cell                              = SELF(Actor);
    cell4                             = cell->vars[1];
    cell3                             = cell->vars[0];
    D_801468E4[cell4 * sizeof(Actor)] = 1;
    D_801468E4[cell3 * sizeof(Actor)] = 1;
    GFX_PaletteAllocFade(&g_Actors[work[3]], 15, 0, 0, 1);
    GFX_PaletteAllocFade(&g_Actors[work[4]], 0, 0, 15, 1);
    SELF(Actor)->timer       = 32;
    SELF(Actor)->header.mode = 1;
}

/* func_801F7958 */
MATCH static void Scene_SpiritMerge(void) {
    if (SELF(Actor)->timer != 0) {
        g_Actors[SELF(Actor)->vars[0]].pos.y.fixed += 0x800;
        g_Actors[SELF(Actor)->vars[1]].pos.y.fixed -= 0x800;
        SELF(Actor)->timer -= 1;
    } else {
        SELF(Actor)->timer       = 15;
        SELF(Actor)->header.mode = 2;
    }
}

/* func_801F7A1C */
MATCH static void Scene_SpiritFlash(void) {
    if (SELF(Actor)->timer != 0) {
        g_Actors[SELF(Actor)->vars[0]].tint.rgb.r += 8;
        g_Actors[SELF(Actor)->vars[0]].tint.rgb.g += 8;
        g_Actors[SELF(Actor)->vars[0]].tint.rgb.b += 8;
        g_Actors[SELF(Actor)->vars[1]].tint.rgb.r += 8;
        g_Actors[SELF(Actor)->vars[1]].tint.rgb.g += 8;
        g_Actors[SELF(Actor)->vars[1]].tint.rgb.b += 8;
        SELF(Actor)->timer--;
    } else {
        g_ScriptVars[0]++;
        SELF(Actor)->header.mode = 3;
    }
}

/* func_801F7C24 */
MATCH static void Scene_ReleaseActors(void) {
    g_Actors[SELF(Actor)->vars[0]].header.flags = 0;
    g_Actors[SELF(Actor)->vars[1]].header.flags = 0;
    GFX_PaletteFreeFadeTarget(&g_Actors[SELF(Actor)->vars[0]]);
    GFX_PaletteFreeFadeTarget(&g_Actors[SELF(Actor)->vars[1]]);
    Actor_Clear();
}

/* func_801F7D14 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RunFrame.inc.c"

/* func_801F7D50 */
MATCH void Scene_ModeStart(void) {
    Game_SetScriptActive();
    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
    Char_RebuildPartyStats();
    Scene_RunScenario(0);
    SYS_SetFlag(g_SaveData.scene_event_flags, 67);
    SYS_ClearFlag(g_SaveData.scene_event_flags, 66);
    g_ScenarioMode = 1;
}

/* func_801F7DBC */
MATCH void Scene_ModeEnterArea(void) {
    if (g_GameAreaId == AREA_ID_STEEL_BEACH_FREIGHTER) {
        if (g_GameCellType == 1 && g_GameLastAreaId == AREA_ID_RELAY_POINT_A_PORTAL &&
            SYS_TestFlag(g_SceneFlags, 0xC) != 0 && SYS_TestFlag(g_SceneFlags, 0xD) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.step     = 4;
            g_ScenarioState.sub_step = 0xA;
        }
        if (g_GameCellType == 0 && SYS_TestFlag(g_SceneFlags, 0xD) != 0 && SYS_TestFlag(g_SceneFlags, 0xE) == 0) {
            Scene_RunScenario(4);
            Scene_SetupParty(0);
        }
    }

    if (g_GameAreaId == AREA_ID_URKAN_TAPA_WORLD_MAP && g_GameLastAreaId == AREA_ID_COLONY_OUTSIDE &&
        SYS_TestFlag(g_SceneFlags, 0xB) == 0) {
        g_AreaCameraAngle.vx = -0x2D6;
        g_AreaCameraAngle.vz = 0x2F2;
        g_AreaCameraOffsetZ  = 0x5DC;
    }
    if (g_GameAreaId == AREA_ID_RELAY_POINT_A_PORTAL && g_GameCellType == 4 && SYS_TestFlag(g_SceneFlags, 0xC) == 0) {
        Scene_SetupParty(2);
        SYS_SetFlag(g_SceneFlags, 0xC);
    }
    if (g_GameAreaId == AREA_ID_KOMBINAT_ARRIVAL && SYS_TestFlag(g_SceneFlags, 0) == 0) {
        Scene_SetupParty(0);
        g_AreaCameraAngle.vx     = -0x386;
        g_AreaCameraAngle.vz     = 0x150;
        g_ScenarioState.step     = 1;
        g_ScenarioState.sub_step = 0;
    }

    if (g_GameAreaId == AREA_ID_DRAGNIER_SURFACE) {
        if (g_GameCellType == 0) {
            if (SYS_TestFlag(g_SceneFlags, 0x11) == 0) {
                g_AreaCameraAngle.vx = -0x2C0;
                g_AreaCameraAngle.vz = 0x10E;
                g_SceneActorSlot     = Actor_FindFreeSpawned();
                if (g_SceneActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActorSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.z = 0x2C6;
                    g_SpawnedActors[g_SceneActorSlot].layer          = 0xFF;
                }
            } else if (SYS_TestFlag(g_SceneFlags, 0x12) == 0) {
                Area_DragnierDimPalettes(1);
                g_AreaDrawFlags = 0;
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
            } else if (SYS_TestFlag(g_SceneFlags, 0x13) == 0) {
                Scene_RunScenario(6);
                Scene_SetupParty(6);
                SYS_SetFlag(g_SceneFlags, 0x13);
            }
        }
        if (g_GameCellType == 2) {
            if (SYS_TestFlag(g_SceneFlags, 0x11) == 0) {
                Scene_RunScenario(5);
                Scene_SetupParty(3);
            } else if (SYS_TestFlag(g_SceneFlags, 0x12) == 0) {
                Area_DragnierDimPalettes(0);
            }
        }
    }

    if (g_GameAreaId == AREA_ID_DRAGNIER_ELDER_FIGHT) {
        SYS_SetFlag(g_SceneFlags, 0x1F);
        if (g_GameCellType == 2 && SYS_TestFlag(g_SceneFlags, 0x17) == 0) {
            SND_StartDecrescendo(0, 0, BGM_CUE_LEVEL_DEFAULT, 0x10);
            Scene_SetupParty(0);
            g_ScenarioState.step     = 7;
            g_ScenarioState.sub_step = 0;
        }
    }

    if (g_GameAreaId == AREA_ID_COLONY_OUTSIDE) {
        if (g_GameCellType == 0 && SYS_TestFlag(g_SceneFlags, 7) == 0) {
            Scene_SetupParty(5);
            g_ScenarioState.step     = 3;
            g_ScenarioState.sub_step = 0;
        }
        if (g_GameCellType == 4 && SYS_TestFlag(g_SceneFlags, 8) == 0) {
            Scene_SetupParty(6);
            SYS_SetFlag(g_SceneFlags, 8);
        }
    }

    if (g_GameAreaId == AREA_ID_KOMBINAT_CAMP) {
        if (SYS_TestFlag(g_SceneFlags, 2) == 0) {
            Scene_RunScenario(1);
            Scene_SetupParty(0);
            Scene_SpawnCampPair();
            g_AreaCameraOffsetZ = -0xE00;
            g_SceneActorSlot    = Actor_FindFreeSpawned();
            if (g_SceneActorSlot != 0xFF) {
                g_SpawnedActors[g_SceneActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneActorSlot].type           = 0x31;
                g_SpawnedActors[g_SceneActorSlot].camera_angle.x = -0x2AA;
                g_SpawnedActors[g_SceneActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_SceneActorSlot].camera_angle.z = ANGLE_45;
                g_SpawnedActors[g_SceneActorSlot].vx             = 0;
                g_SpawnedActors[g_SceneActorSlot].layer          = 0x1E;
            }
        } else if (SYS_TestFlag(g_SceneFlags, 3) != 0 && SYS_TestFlag(g_SceneFlags, 4) == 0) {
            Scene_RunScenario(2);
            Scene_SetupParty(2);
            Scene_SpawnNightPair();
        }
    }
    g_ScenarioState.mode = 2;
}

/* func_801F8474 */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801F84B0 */
MATCH void Scene_ModeIdle(void) {
}

/* func_801F84B8 */
MATCH void Scene_RunKombinatArrival(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_SceneActorSlot = Actor_FindFreeSpawned();
            if (g_SceneActorSlot != 0xFF) {
                g_SpawnedActors[g_SceneActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneActorSlot].type           = 0x13;
                g_SpawnedActors[g_SceneActorSlot].camera_angle.x = -0x2AA;
                g_SpawnedActors[g_SceneActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_SceneActorSlot].camera_angle.z = ANGLE_45;
                g_SpawnedActors[g_SceneActorSlot].layer          = 0x80;
                g_ScenarioState.sub_step                         = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 8) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = 0;
                SYS_ThreadWait(1);
                g_GameRequest            = GAME_REQUEST_SHOP;
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_ScriptVars[0] = 0;
                SYS_SetFlag(g_SceneFlags, 0);
                Game_RequestAreaChange(AREA_ID_KOMBINAT_ARRIVAL, 0x4E0000, 0x2C8000, FACING_UP);
                g_GameRequestType        = GAME_NONE;
                g_GameEntryMode          = GAME_NONE;
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (WINDOW_EFFECT_IDLE()) {
                g_GameFlags &= ~GAME_FLAG_SCROLL_LOCK;
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
}

/* func_801F873C */
MATCH void Scene_RunKombinatCamp(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            Game_RequestAreaChange(AREA_ID_KOMBINAT_CAMP, TO_COORD(19), TO_COORD(25), FACING_UP);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 3) {
                g_SceneActorSlot = Actor_FindFreeSpawned();
                if (g_SceneActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneActorSlot].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActorSlot].type         = 0x75;
                }
                SND_BGMFadeOut(0x71, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 0) {
                SYS_SetFlag(g_SceneFlags, 2);
                Game_RequestAreaChange(AREA_ID_KOMBINAT_CAMP, TO_COORD(60) + COORD_HALF, TO_COORD(11),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
                g_GameEntryMode          = GAME_NONE;
                g_GamePrevSelection      = GAME_NONE;
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 2) {
                g_SceneActorSlot = Actor_FindFreeSpawned();
                if (g_SceneActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneActorSlot].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActorSlot].type         = 0x75;
                }
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0) {
                SYS_SetFlag(g_SceneFlags, 3);
                Game_RequestAreaChange(AREA_ID_KOMBINAT_CAMP, TO_COORD(19), TO_COORD(19), FACING_RIGHT);
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (g_ScriptVars[0] == 5) {
                g_SceneActorSlot = Actor_FindFreeSpawned();
                if (g_SceneActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneActorSlot].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActorSlot].type         = 0x75;
                }
                SND_BGMFadeOut(0x71, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 0) {
                SYS_SetFlag(g_SceneFlags, 4);
                Game_RequestAreaChange(AREA_ID_KOMBINAT_CAMP, TO_COORD(60) + COORD_HALF, TO_COORD(11),
                                       AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                g_GamePrevSelection      = GAME_NONE;
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (g_ScriptVars[0] == 1) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 8;
            }
            break;
        case 8:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.timer    = 120;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (--g_ScenarioState.timer == 0) {
                Scene_RunScenario(3);
                SND_XAStartStream(0, 1);
                SYS_SetFlag(g_SceneFlags, 5);
                g_ScenarioState.sub_step = 10;
            }
            break;
        case 10:
            if ((u8)SND_XAIsIdle() != 0) {
                Char_RebuildPartyStats();
                Game_RequestAreaChange(AREA_ID_KOMBINAT_WORLD_MAP, TO_COORD(51), TO_COORD(55), FACING_UP);
                g_GameRequestType        = GAME_NONE;
                g_GameEntryMode          = GAME_NONE;
                g_ScenarioState.sub_step = 11;
            }
            break;
        case 11:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_ZOOM_IN);
                g_GameFlags &= ~GAME_FLAG_SCROLL_LOCK;
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
}

/* func_801F8C1C */
MATCH static void Scene_SpawnCampPair(void) {
    SCENE_START_SCRIPT_PAIR(g_SceneCampIntroSpawns);
}

/* func_801F8D0C */
MATCH static void Scene_SpawnNightPair(void) {
    SCENE_START_SCRIPT_PAIR(g_SceneCampNightSpawns);
}

/* func_801F8DFC */
MATCH void Scene_RunColonyPortal(void) {
    u8* state;
    u8  slot;
    s32 x;
    s32 y;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScriptVars[0] == 2) {
                g_SceneActorSlot = Actor_FindFreeSpawned();
                if (g_SceneActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActorSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.x = -0x370;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.z = 0x299;
                    g_SpawnedActors[g_SceneActorSlot].layer          = 0xFF;
                    g_AreaTileRemainderY -= 0x800;
                    g_ScenarioState.timer    = 128;
                    g_ScenarioState.sub_step = 1;
                }
            }
            break;
        case 1:
            if (--g_ScenarioState.timer == 0) {
                g_AreaSceneMode          = 1;
                g_ScenarioState.sub_step = 2;
                g_AreaTileRemainderY -= 0x800;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 3) {
                g_SceneActorSlot = Actor_FindFreeSpawned();
                if (g_SceneActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActorSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_SceneActorSlot].layer          = 0x40;
                    g_ScenarioState.timer                            = 32;
                    g_ScenarioState.sub_step                         = 3;
                }
            }
            break;
        case 3:
            if (--g_ScenarioState.timer == 0) {
                g_AreaSceneMode          = 0;
                g_ScenarioState.sub_step = 4;
                g_AreaTileRemainderY += 0x800;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0) {
                g_AreaTileRemainderY += 0x800;
                SYS_SetFlag(g_SceneFlags, 7);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 5:
            Game_ClearScriptActive();
            Scene_SetupParty(7);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 10:
            Item_VitalRemove(0xB);
            Area_ScrollStartRoute(2);
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (g_ScriptVars[0] == 0x12) {
                g_AreaDrawFlags = 0;
                SCENARIO_MESSAGE_WAIT(MSG_SCENA13_024, 12);
            }
            break;
        case 12:
            state = &g_GameRequest;
            if (*state != GAME_REQUEST_MESSAGE) {
                g_AreaScrollTargetX     = TO_COORD(10);
                x                       = g_AreaScrollTargetX;
                g_AreaScrollTargetY     = TO_COORD(98);
                y                       = g_AreaScrollTargetY;
                g_PartyPos.x.fixed      = TO_COORD(10);
                g_PartyPos.y.fixed      = TO_COORD(98);
                COORD_INT(g_PartyPos.z) = Area_HeightSample(x, y);
                Area_InitMapRenderer();
                UI_MessageStartArea(MSG_SCENA13_025);
                *state = GAME_REQUEST_MESSAGE;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_AreaDrawFlags      = AREA_DRAW_ALL_FLAGS;
                g_AreaCameraAngle.vx = -0x344;
                g_AreaCameraAngle.vz = 0x3A2;
                g_SceneActorSlot     = Actor_FindFreeSpawned();
                if (g_SceneActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActorSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_SceneActorSlot].layer          = 0x64;
                    g_ScenarioState.sub_step                         = 13;
                }
            }
            break;
        case 13:
            if (!(g_SpawnedActors[g_SceneActorSlot].header.flags & 1) && g_GameRequest != GAME_REQUEST_MESSAGE) {
                SYS_SetFlag(g_SceneFlags, 9);
                Game_RequestAreaChange(AREA_ID_COLONY_OUTSIDE, TO_COORD_HALF(63), TO_COORD(94), 0x88);
                g_SaveData.snd_bgm_id    = 0x5C;
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 20:
            if (g_ScriptVars[0] == 1) {
                Game_SetScriptActive();
                Game_RequestAreaChange(AREA_ID_URKAN_TAPA_WORLD_MAP, TO_COORD(19), TO_COORD(37),
                                       AREA_ENTRY_MAP_LOADING);
                g_GameRequestType        = 1;
                g_ScenarioState.sub_step = 21;
            }
            break;
        case 21:
            if (g_UIWindowEffectBusy == 0) {
                g_ScenarioState.timer    = 60;
                g_ScenarioState.sub_step = 22;
            }
            break;
        case 22:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
            } else {
                slot = Actor_FindFreeSpawned();
                if (slot != 0xFF) {
                    g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[slot].type         = 0x80;
                }
                g_ScenarioState.timer    = 70;
                g_ScenarioState.sub_step = 23;
            }
            break;
        case 23:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
            } else {
                Game_RequestAreaChange(AREA_ID_RELAY_POINT_A_PORTAL, TO_COORD_HALF(12), TO_COORD(88),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
                g_GameEntryMode          = 0;
                g_ScenarioState.sub_step = 24;
            }
            break;
        case 24:
            if (g_UIWindowEffectBusy == 0) {
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneFlags, 0xB);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
}

/* D_801FBEF0 */
Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] = {Scene_DarkenInit, Scene_DarkenFade, Scene_DarkenHold};

/* D_801FBEFC */
Callback g_SceneActorModeHandlers[SCENE_ACTOR_MODE_HANDLER_COUNT] = {
    Scene_MonologueInit, Scene_MonologueWait, Scene_MonologueFade, Scene_MonologueNext, Scene_MonologueHold};
/* D_801FBF10 */
Callback g_SceneSpiritModeHandlers[SCENA13_SPIRIT_MODE_HANDLERS_COUNT] = {Scene_SpiritSpawn, Scene_SpiritMerge,
                                                                          Scene_SpiritFlash, Scene_ReleaseActors};

/* D_801FBF20 */
u8 g_SceneSpiritSpawn[SCENA13_SPIRIT_SPAWN_COUNT] = {0x00, 0x02, 0xA7, 0x00, 0x03, 0x03, 0x05, 0x21, 0x05, 0x1D,
                                                     0x06, 0x02, 0x00, 0x48, 0xFF, 0xFF, 0x00, 0x74, 0x00, 0x00};

/* D_801FBF34 */
ScenarioHandlers g_Scenario13Handlers = {
    Scene_RunFrame, Scene_DispatchActor, Scene_Scenario13TestStepTrigger, Scene_Scenario13TestArriveTrigger, NULL,
};

/* D_801FBF48 */
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_ModeStart, Scene_ModeEnterArea, Scene_ModeRun};

/* D_801FBF54 */
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] = {
    Scene_ModeIdle,           Scene_RunKombinatArrival,  Scene_RunKombinatCamp,
    Scene_RunColonyPortal,    Scene_RunFreighterArrival, Scene_RunRadioTuning,
    Scene_DragnierSurfaceRun, Scene_RunElderFight,       Scene_RunDragnierExit};

/* D_801FBF78 */
u8 g_SceneCampIntroSpawns[SCENA13_CAMP_INTRO_SPAWNS_COUNT] = {
    0x65, 0x04, 0x01, 0x01, 0x00, 0x12, 0x00, 0x14, 0x04, 0x02, 0x00, 0x80, 0xFF, 0xFF, 0x03, 0x01,
    0x65, 0x04, 0x01, 0x01, 0x00, 0x12, 0x00, 0x14, 0x04, 0x02, 0x00, 0x81, 0xFF, 0xFF, 0x04, 0x02};
/* D_801FBF98 */
u8 g_SceneCampNightSpawns[SCENA13_CAMP_NIGHT_SPAWNS_COUNT] = {
    0x63, 0x05, 0x01, 0x01, 0x05, 0x16, 0x05, 0x17, 0x04, 0x02, 0x00, 0x80, 0xFF, 0xFF, 0x09, 0x01,
    0x63, 0x05, 0x01, 0x01, 0x05, 0x16, 0x05, 0x17, 0x04, 0x02, 0x00, 0x81, 0xFF, 0xFF, 0x0A, 0x02};
