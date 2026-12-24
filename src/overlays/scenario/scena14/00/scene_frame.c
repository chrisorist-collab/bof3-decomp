/* scena14: scene modes. */
#include "scena14_00.h"
#include "engine/game/00/game_00.h"

/* func_801F6FD8 */
MATCH void Scene_RunFrame(void) {
    SYS_DISPATCH_BYTE(g_SceneFrameHandlers, SCENARIO_MODE);
}

/* func_801F7014 */
MATCH void Scene_ModeStart(void) {
    g_ScenarioMode = 1;
}

/* Sets up each area of the chapter on entry from the scene flags: party placement, camera, actors and pending steps. */
/* func_801F7028 */
MATCH void Scene_ModeEnterArea(void) {
    SpawnedActor* actor;
    s32           slot;

    if (g_GameAreaId == AREA_ID_CEDAR_WOODS_HOUSE_BALIO_SUNDER && SYS_TestFlag(g_SceneFlags, 0x13) &&
        !SYS_TestFlag(g_SceneFlags, 0x14)) {
        g_AreaDrawFlags = 0;
        Scene_RunScenario(3);
        Scene_SetupParty(5);
        g_AreaCameraAngle.vx = -0x462;
        g_AreaCameraAngle.vz = 0x3B8;
        Scene_GrayscalePalettes();
    }
    if (g_GameAreaId == AREA_ID_MIKBA_CHECKPOINT) {
        if (SYS_TestFlag(g_SceneFlags, 0x13) && !SYS_TestFlag(g_SceneFlags, 0x14)) {
            Scene_RunScenario(4);
            Scene_SetupParty(5);
            Game_BattleStartEncounter(0x150000, 0x190000, 0x22);
        }
    }
    if (g_GameAreaId == AREA_ID_MOUNT_ZUBLO_GISSHAN && SYS_TestFlag(g_SceneFlags, 0x13) &&
        !SYS_TestFlag(g_SceneFlags, 0x14)) {
        Scene_RunScenario(5);
        Scene_SetupParty(1);
        Game_BattleStartEncounter(0x4A0000, 0x220000, 0x1E);
    }
    if (g_GameAreaId == AREA_ID_CLIFF_GAIST) {
        if (SYS_TestFlag(g_SceneFlags, 0x13) && !SYS_TestFlag(g_SceneFlags, 0x14)) {
            Scene_RunScenario(6);
            Scene_SetupParty(8);
        }
    }
    if (g_GameAreaId == AREA_ID_RYU_DREAM_FIRST) {
        if (!SYS_TestFlag(g_SceneFlags, 0x14)) {
            g_AreaCameraOffsetZ = 0x7F00;
            Scene_RunScenario(9);
            Scene_SetupParty(0);
            Scene_SpawnActor(0x31, g_AreaCameraAngle.vx, g_AreaCameraAngle.vy, g_AreaCameraAngle.vz, 0xF0, 0);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
        }
        if (g_GameCellType == 1 && !SYS_TestFlag(g_SceneFlags, 0x18)) {
            SYS_SetFlag(g_SceneFlags, 0x18);
            Scene_SetupParty(4);
            Area_SpawnPair();
        }
    }
    if (g_GameAreaId == AREA_ID_RYU_DREAM_LAST) {
        if (!SYS_TestFlag(g_SceneFlags, 0x1B)) {
            SYS_SetFlag(g_SceneFlags, 0x1B);
            Scene_RunScenario(0xA);
        }
        if (g_GameCellType == 2 && !SYS_TestFlag(g_SceneFlags, 0x1D)) {
            SYS_SetFlag(g_SceneFlags, 0x1D);
            Scene_SetupParty(1);
        }
        if (g_GameCellType == 3 && !SYS_TestFlag(g_SceneFlags, 0x1E)) {
            SYS_SetFlag(g_SceneFlags, 0x1E);
            Scene_SetupParty(2);
            g_ScenarioState.step     = 7;
            g_ScenarioState.sub_step = 6;
        }
    }
    if (g_GameAreaId == AREA_ID_DRAGNIER_ELDER_FIGHT && SYS_TestFlag(g_SceneFlags, 0x13) &&
        !SYS_TestFlag(g_SceneFlags, 0x14)) {
        Scene_RunScenario(7);
        Scene_SetupParty(9);
        Game_BattleStartEncounter(0x288000, 0x1D8000, 0x25);
    }
    if (g_GameAreaId == AREA_ID_CAER_XHAN_HONEY_ROOM) {
        if (!SYS_TestFlag(g_SceneFlags, 0x35)) {
            SYS_SetFlag(g_SceneFlags, 0x35);
        }
    }
    if (g_GameAreaId == AREA_ID_OASIS) {
        if (!SYS_TestFlag(g_SceneFlags, 0xA)) {
            if (g_GameCellType == 0) {
                Scene_RunScenario(1);
                Scene_SetupParty(0);
            }
            g_GameCellType  = 3;
            g_AreaSceneMode = 1;
        } else if (!SYS_TestFlag(g_SceneFlags, 0xB) && g_GameCellType == 0) {
            Scene_RunScenario(2);
            Scene_SetupParty(2);
            g_AreaDrawFlags       = 0;
            g_ScenarioState.timer = 60;
        }
    }
    if (g_GameAreaId == AREA_ID_EDEN_TEEPO_FIGHT && g_GameCellType == 0) {
        if (!SYS_TestFlag(g_SceneFlags, 0x12)) {
            g_AreaCameraAngle.vx = -0x2AA;
            g_AreaCameraAngle.vz = 6;
            g_AreaCameraOffsetZ  = 0x900;
            Scene_SpawnActor(0x13, -0x2AA, g_AreaCameraAngle.vy, 0x3A2, 0xE7, 0);
        } else if (SYS_TestFlag(g_SceneFlags, 0x13)) {
            if (!SYS_TestFlag(g_SceneFlags, 0x14)) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                Scene_RunScenario(8);
                Scene_SetupParty(8);
            } else if (!SYS_TestFlag(g_SceneFlags, 0x1F)) {
                g_AreaCameraOffsetZ = 0x200;
            } else if (!SYS_TestFlag(g_SceneFlags, 0x30)) {
                Scene_RunScenario(0xC);
                Scene_SetupParty(0xB);
                SYS_SetFlag(g_SceneFlags, 0x30);
                slot = Actor_FindFreeSpawned() & BYTE_MASK;
                if (slot != 0xFF) {
                    actor               = &g_SpawnedActors[slot];
                    actor->pos.x.fixed  = 0x1C8000;
                    actor->header.flags = ACTOR_FLAG_IN_USE;
                    actor->type         = 0x98;
                    actor->pos.y.fixed  = 0x268000;
                    actor->pos.z.fixed  = TO_COORD(Area_HeightSample(actor->pos.x.fixed, 0x268000)) + 0x800000;
                }
            }
        }
    }
    if (g_GameAreaId == AREA_ID_DESERT_OF_DEATH_MAP && SYS_TestFlag(g_SceneFlags, 1)) {
        g_SpawnedActors[0].header.flags |= ACTOR_FLAG_HIDDEN;
    }
    if (g_GameAreaId == AREA_ID_DESERT_CAMP_FIRST) {
        if (g_GameCellType == 0 && SYS_TestFlag(g_SceneFlags, 5)) {
            if (!SYS_TestFlag(g_SceneFlags, 6)) {
                g_AreaCameraOffsetZ = 0x600;
                Scene_SpawnActor(0x31, g_AreaCameraAngle.vx, g_AreaCameraAngle.vy, g_AreaCameraAngle.vz, 0xE8, 0);
                Game_ScenarioDispatch(0);
                Scene_SetupParty(0);
            } else if (!SYS_TestFlag(g_SceneFlags, 7)) {
                SYS_SetFlag(g_SceneFlags, 7);
                Scene_SetupParty(2);
            }
        }
        if (g_GameCellType == 1 && SYS_TestFlag(g_SceneFlags, 5) && SYS_TestFlag(g_SceneFlags, 8)) {
            SYS_SetFlag(g_SceneFlags, 9);
            SYS_ClearFlag(g_SceneFlags, 5);
            Scene_SetupParty(5);
            g_AreaScrollTargetX = 0x468000;
            g_AreaScrollTargetY = 0xD8000;
            Area_InitMapRenderer();
            g_ScenarioState.step     = 2;
            g_ScenarioState.sub_step = 0x1E;
        }
    }
    if (g_GameAreaId == AREA_ID_DESERT_ENTRANCE_CAMP && !SYS_TestFlag(g_SceneFlags, 0)) {
        SYS_SetFlag(g_SceneFlags, 0);
        Scene_RunScenario(0);
        Scene_SetupParty(0);
    }
    if (g_GameAreaId == AREA_ID_MYRIA_STATION_CHIMERA) {
        if (!SYS_TestFlag(g_SceneFlags, 0xD)) {
            SYS_SetFlag(g_SceneFlags, 0xD);
            Scene_SetupParty(1);
            g_ScenarioState.step     = 5;
            g_ScenarioState.sub_step = 0;
        }
        if (LOBU(g_GameLastCellType) == 5 && !SYS_TestFlag(g_SceneFlags, 0xF)) {
            Scene_SetupParty(2);
            g_ScenarioState.step     = 5;
            g_ScenarioState.sub_step = 0xA;
        }
    }
    g_ScenarioMode = 2;
}

/* Averages each working palette colour's red, green and blue channels into a grey level and keeps the mask bit, then marks the palette for upload. */
/* func_801F7960 */
MATCH void Scene_GrayscalePalettes(void) {
    u16* cell;
    u32  row;
    u32  col;
    uptr row_base;
    u32  color;
    u32  red;
    u32  rgb;
    u32  average;
    u32  packed;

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
    g_GfxPalettePending = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_SpawnActor.inc.c"

/* func_801F7A18 */
MATCH bool Scene_SpawnActor(u8 type, s16 angle_x, s16 angle_y, s16 angle_z, u8 layer,
                            s32 vx){SCENE_SPAWN_ACTOR(g_SceneActorSlot)}

/* func_801F7B5C */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801F7B98 */
MATCH void Scene_ModeIdle(void) {
}

/* func_801F7BA0 */
MATCH static void Scene_RunDesertGuide(void) {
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

                SYS_SetFlag(g_SceneFlags, 1);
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
                SCENARIO_MESSAGE_WAIT(MSG_SCENA14_018, 3);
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
                SCENARIO_MESSAGE_WAIT(MSG_SCENA14_019, 5);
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
                SCENARIO_MESSAGE_WAIT(MSG_SCENA14_020, 7);
            }
            break;
        case 7:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                u8* flags;

                Game_ClearScriptActive();
                SYS_ClearFlag(g_SceneFlags, 1);
                Game_RequestAreaChange(AREA_ID_DESERT_ENTRANCE_CAMP, TO_COORD_HALF(26), TO_COORD(28),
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
                    Game_RequestAreaChange(AREA_ID_DESERT_ENTRANCE_CAMP, TO_COORD_HALF(26), TO_COORD(28),
                                           AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                } else {
                    SYS_SetFlag(g_SceneFlags, 2);
                    SYS_SetFlag(g_SceneFlags, 3);
                    Game_RequestAreaChange(AREA_ID_DESERT_ENTRANCE_CAMP, TO_COORD_HALF(26), TO_COORD(28),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
                    g_GameEntryMode = GAME_NONE;
                }
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x8A);
                g_GameRequestType        = GAME_NONE;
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

/* func_801F7FB8 */
MATCH static void Scene_RunManmoFight(void) {
    u8* char_slots;
    u8* flags;
    u8* exit_flags;
    u8  bits;
    u8  slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            g_Game.members[2].scale_flag = 1;
            g_Game.members[1].scale_flag = 1;
            g_Game.members[0].scale_flag = 1;
            g_ScenarioState.timer        = 240;
            g_ScenarioState.sub_step     = 1;
            break;
        case 1:
            if (--g_ScenarioState.timer != 0) {
                g_AreaCameraOffsetZ = (0xF0 - g_ScenarioState.timer) * 0x76C / 0xF0;
            } else {
                g_AreaCameraOffsetZ = 0x76C;
                Game_BattleStartEncounter(TO_COORD_HALF(36), TO_COORD_HALF(22), 0x25);
                g_Game.members[2].scale_flag = 1;
                g_Game.members[1].scale_flag = 1;
                g_Game.members[0].scale_flag = 1;
                g_ScenarioState.sub_step     = 2;
            }
            g_AreaCameraRefreshCount = 2;
            break;
        case 2:
            if (g_ScriptVars[0] != 4) {
                break;
            }
            g_AreaSceneMode = 1;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (g_ScenarioState.timer == 0) {
                g_ScenarioState.sub_step = 4;
                g_ScriptVars[0]++;
            } else {
                g_ScenarioState.timer--;
                Scene_ShakeCameraY(4);
            }
            break;
        case 4:
            if (g_ScriptVars[0] != 6) {
                break;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
            g_ScenarioState.timer    = 60;
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                Scene_ShakeCameraY(4);
            } else {
                g_AreaSceneMode          = 2;
                g_ScenarioState.sub_step = 6;
                g_ScriptVars[0]++;
            }
            break;
        case 6:
            if (g_ScriptVars[0] != 8) {
                break;
            }
            g_AreaSceneMode = 3;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
            g_ScenarioState.timer    = 210;
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                Scene_ShakeCameraY(4);
                if (g_ScenarioState.timer != 180 && g_ScenarioState.timer < 180) {
                    g_AreaCameraOffsetZ = g_ScenarioState.timer * 1900 / 0xB4;
                }
            } else {
                g_AreaCameraOffsetZ      = 0;
                g_ScenarioState.sub_step = 8;
                g_ScriptVars[0]++;
            }
            g_AreaCameraRefreshCount = 2;
            break;
        case 8:
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
            Game_BattleStartEncounter(TO_COORD_HALF(24), TO_COORD_HALF(22), 0x31);
            Game_BattleStartScripted(BATTLE_ENC_MANMO);
            g_ScenarioState.sub_step = 9;
            break;
        case 10:
            Game_RequestAreaChange(AREA_ID_DESERT_CAMP_FIRST, TO_COORD_HALF(30), TO_COORD_HALF(34), FACING_UP);
            SYS_SetFlag(g_SceneFlags, 4);
            SYS_SetFlag(g_SceneFlags, 5);
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.sub_step = 12;
            break;
        case 12:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 13;
            break;
        case 13:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_112, 14);
            break;
        case 14:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 15;
            break;
        case 15:
            Game_RequestAreaChange(AREA_ID_DESERT_CAMP_FIRST, TO_COORD(73), TO_COORD(13),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP);
            g_GameEntryMode          = GAME_NONE;
            g_GameRequestType        = GAME_NONE;
            g_ScenarioState.sub_step = 16;
            break;
        case 16:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScenarioState.sub_step = 17;
            break;
        case 17:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            /* FAKE: retail reads the const g_CharSlot row through a pointer. */
            char_slots                                 = (u8*)&g_CharSlot[CHAR_ID_NINA_ADULT];
            g_SaveData.characters[*char_slots].fatigue = 9;
            g_SaveData.characters[*char_slots].hp      = 1;
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, 6);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 20:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_125, 21);
            break;
        case 21:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_ClearScriptActive();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 25:
            if ((u8)g_Game.members[0].u.field.mode.value != 0) {
                break;
            }
            Game_ClearScriptActive();
            Scene_SetupParty(3);
            SYS_SetFlag(g_SceneFlags, 8);
            Item_Add(ITEM_CATEGORY_ITEM, ITEM_RAKDA_MEAT, 1, 0);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 29:
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, 9);
            Scene_SetupParty(4);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 30:
            if (g_ScriptVars[0] != 5) {
                break;
            }
            slot             = Actor_FindFreeSpawned();
            g_SceneActorSlot = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags     = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneActorSlot].type = 0x91;
            }
            g_ScenarioState.sub_step = 31;
            break;
        case 32:
            Game_RequestAreaChange(AREA_ID_DESERT_OF_DEATH_MAP, TO_COORD(0x1800), TO_COORD(0xC00), FACING_UP_RIGHT);
            flags                          = &g_ScenarioState.flags_01;
            g_SaveData.return_point.facing = FACING_UP_RIGHT;
            g_SaveData.desert.clock        = 0;
            *flags |= 1;
            g_ScenarioState.sub_step = 33;
            break;
        case 33:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.sub_step = 34;
            break;
        case 34:
            if (TIMER_EXPIRED(g_ScenarioState.timer)) {
                SCENARIO_MESSAGE_WAIT(MSG_SCENA14_004, 35);
            }
            g_Game.members[0].arg.count++;
            break;
        case 35:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScenarioState.sub_step = 36;
            }
            g_Game.members[0].arg.count++;
            break;
        case 36:
            Game_RequestAreaChange(AREA_ID_OASIS, TO_COORD_HALF(28), TO_COORD_HALF(20), FACING_DOWN);
            exit_flags               = &g_ScenarioState.flags_01;
            g_GameEntryMode          = UI_MODE_FADE_OUT;
            bits                     = *exit_flags;
            g_ScenarioState.step     = 3;
            g_ScenarioState.sub_step = 0;
            *exit_flags              = bits & ~1;
            break;
    }
}

/* func_801F8800 */
MATCH void Scene_ShakeCameraY(u8 amount) {
    s32 step;

    step                     = g_SceneShakeOffsets[g_FrameCount & 0x3] * amount;
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY += step;
}

/* func_801F8850 */
MATCH void Scene_BeginManmoFight(void) {
    u8* flags;

    flags = &g_Game.members[1].active_flags;
    *flags &= 0xFE;
    g_Game.members[2].active_flags &= 0xFE;
    Game_RequestAreaChange(AREA_ID_DESERT_MANMO, TO_COORD(41) + COORD_HALF, TO_COORD(22) + COORD_HALF,
                           AREA_ENTRY_MAP_LOADING);
    Game_SetScriptActive();
    g_ScenarioState.step     = 2;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.flags_01 &= 0xFE;
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6D00[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* D_801FC418 */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_ModeStart, Scene_ModeEnterArea, Scene_ModeRun};

/* D_801FC424 */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] = {
    Scene_ModeIdle,        Scene_RunDesertGuide,   Scene_RunManmoFight, Scene_OasisRun, Scene_CaerXhanLiftRun,
    Scene_RunMyriaStation, Scene_RunEdenFlashback, Scene_RunTeepoFight, Scene_ModeIdle, Scene_ModeIdleSlot9};

/* D_801FC44C */
s8 g_SceneShakeOffsets[SCENE_SHAKE_OFFSET_COUNT] = {0, 1, 0, -1};

/* D_801FC450 */
u8 g_EdenIntroOrder[SCENA14_EDEN_INTRO_ORDER_COUNT] = {8, 2, 5, 4};

/* D_801FC454 */
u8 g_EdenReplyOrder[SCENA14_EDEN_REPLY_ORDER_COUNT] = {4, 5, 2, 8};

/* D_801FC458 */
u16 g_EdenIntroMessages[SCENA14_EDEN_INTRO_MESSAGES_COUNT] = {2, 3, 4, 5};

/* D_801FC460 */
u16 g_EdenReplyMessages[SCENA14_EDEN_REPLY_MESSAGES_COUNT] = {6, 7, 8, 9};
