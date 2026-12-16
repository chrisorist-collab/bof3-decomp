/* scena13: scenario triggers. */
#include "scena13_00.h"
#include "menu/save_data.h"

static void Scene_ShowCaption(s32 message, u8 frames);
static void Scene_RestorePalette(void);

static void GFX_PaletteCopyCapped(u32 intensity);

/* func_801FA844 */
MATCH void Scene_RunElderFight(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScriptVars[0] != 0xB) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            SND_SeqStop(0, 0);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SND_BGMPlay(0x6F, BGM_CUE_LEVEL_DEFAULT, 0x10);
            g_ScenarioState.timer    = 150;
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            Scene_ShowCaption(6, 5);
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_ScenarioState.sub_step = 3;
            g_ScriptVars[0]++;
            break;
        case 3:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            UI_ModeSet(UI_MODE_LAYER_FADE_IN);
            g_AreaDrawFlags      = AREA_DRAW_ALL_FLAGS;
            g_AreaCameraAngle.vx = -0x386;
            g_AreaCameraAngle.vz = 0x3B8;
            g_AreaCameraOffsetZ  = -0xDFC;
            g_SceneActorSlot     = Actor_FindFreeSpawned();
            if (g_SceneActorSlot != GAME_NONE) {
                g_SpawnedActors[g_SceneActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneActorSlot].type           = 0x31;
                g_SpawnedActors[g_SceneActorSlot].camera_angle.x = -0x2EC;
                g_SpawnedActors[g_SceneActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_SceneActorSlot].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_SceneActorSlot].vx             = 0;
                g_SpawnedActors[g_SceneActorSlot].layer          = 0x3C;
            }
            g_ScenarioState.timer    = 150;
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            Scene_ShowCaption(7, 5);
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_ScenarioState.timer    = 60;
            g_ScenarioState.sub_step = 5;
            g_ScriptVars[0]++;
            break;
        case 5:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_ScenarioState.timer    = 300;
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            Scene_ShowCaption(8, 0xA);
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            if (g_ScriptVars[0] != 0xE) {
                break;
            }
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_ScenarioState.timer    = 150;
            g_ScenarioState.sub_step = 9;
            UI_ModeSet(UI_MODE_LAYER_FADE_OUT);
            break;
        case 9:
            Scene_ShowCaption(9, 5);
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
            } else {
                g_AreaCameraAngle.vx = -0x2AA;
                g_AreaCameraAngle.vz = ANGLE_45;
                g_ScriptVars[0]++;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 0xA;
            }
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaDrawFlags = 0;
            }
            break;
        case 10:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x17);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 20:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            SND_StartDecrescendo(0, 0, BGM_CUE_LEVEL_DEFAULT, 0x10);
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 0x15;
            break;
        case 21:
            g_AreaCameraOffsetZ += 0x50;
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            SND_SeqStop(0, 0);
            slot = Actor_FindFreeSpawned();
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[slot].type         = 0x87;
            }
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 0x16;
            break;
        case 22:
            if (g_ScenarioState.timer != 0) {
                break;
            }
            g_ScenarioState.sub_step = 0x17;
            g_ScriptVars[0]++;
            break;
        case 23:
            if (g_ScriptVars[0] != 0xB) {
                break;
            }
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 0x18;
            break;
        case 24:
            g_AreaCameraOffsetZ -= 0x50;
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_ScriptVars[0]          = 0x32;
            g_ScenarioState.sub_step = 0x19;
            break;
        case 25:
            if (g_ScriptVars[0] != 0x34) {
                break;
            }
            g_AreaScrollTargetX = TO_COORD(36);
            g_AreaScrollTargetY = TO_COORD(28) + COORD_HALF;
            Area_InitMapRenderer();
            Game_BattleStartEncounter(TO_COORD(40) + COORD_HALF, TO_COORD(29) + COORD_HALF, 0x25);
            g_ScenarioState.sub_step = 0x1A;
            g_ScriptVars[0]++;
            break;
        case 26:
            if (g_ScriptVars[0] != 0x37) {
                break;
            }
            Game_BattleStartScripted(BATTLE_ENC_ELDER);
            g_ScenarioState.sub_step = 0x1B;
            break;
        case 28:
            g_ScriptVars[0]++;
            Scene_SetupParty(7);
            g_SceneActorSlot = Actor_FindFreeSpawned();
            if (g_SceneActorSlot != GAME_NONE) {
                g_SpawnedActors[g_SceneActorSlot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneActorSlot].type         = 0x86;
            }
            g_ScenarioState.sub_step = 0x1D;
            break;
        case 29:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, 0x1A);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* Draws the area message and fades the palette in over its first 0x20 frames and out over its last 0x20. */
/* func_801FAFA0 */
MATCH static void Scene_ShowCaption(s32 message, u8 frames) {
    u16  elapsed;
    u16  limit;
    s32  total;
    u16* cell;

    cell                         = (u16*)g_ScratchPad.cells.bytes + 1;
    total                        = frames * 30 - 1;
    *cell                        = total;
    g_UIMessageState.request     = message;
    g_ScratchPad.cells.halves[0] = total - g_ScenarioState.timer;
    elapsed                      = total - g_ScenarioState.timer;
    limit                        = total;
    if (elapsed < limit) {
        UI_TextDraw(80, 60, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                    (MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, (u16)message) + 2));
        limit   = g_ScratchPad.cells.halves[0];
        elapsed = limit;
        if (elapsed < 0x20) {
            GFX_PaletteCopyCapped(limit & BYTE_MASK);
        } else if (elapsed == 0x20) {
            Scene_RestorePalette();
        } else if (*cell - 0x20 < elapsed) {
            GFX_PaletteCopyCapped((u8)(0x20 - (limit - (*cell - 0x20))));
        }
    } else if (elapsed == limit) {
        Scene_RestorePalette();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/GFX_PaletteCopyCapped.inc.c"

/* func_801FB164 */
MATCH static void Scene_RestorePalette(void) {
    s32 i;

    i = 0;
    do {
        g_GraphicsPaletteDest[i] = g_AreaPaletteArena[0][i];
        i++;
    } while (i < 16);
    g_GfxPalettePending = (g_GfxPalettePending + 1u);
}

/* func_801FB1B4 */
MATCH void Scene_RunDragnierExit(void) {
    u8* progress;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_Game.members[1].u.field.mode.unsigned_value != 0) {
                break;
            }
            if (g_Game.members[2].u.field.mode.unsigned_value != 0) {
                break;
            }
            Scene_SetupParty(0xA);
            SYS_SetFlag(g_SceneFlags, 0x1D);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 4:
            UI_MessageStartArea(MSG_SCENA13_001);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 6;
            break;
        case 5:
            UI_MessageStartArea(MSG_SCENA13_078);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 8:
            progress = &g_ScriptVars[0];
            if (*progress == 0x28) {
                *progress                = 0;
                g_ScenarioState.sub_step = 0xA;
            }
            break;
        case 10:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_RequestAreaChange(AREA_ID_KOMBINAT_WORLD_MAP, 0x360000, 0x1D0000, FACING_RIGHT);
                g_ScenarioState.sub_step = 0xB;
            }
            break;
        case 11:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                SYS_SetFlag(g_SceneFlags, 0x1E);
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                Scene_RequestChapterAdvance();
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

/* func_801FB390 */
MATCH void Scene_AdvanceActor(Actor* entity) {
    entity->script_cursor = (entity->script_cursor + 1);
}

/* func_801FB3A4 */
MATCH void Scene_BeginColonyTalk(void) {
    Game_SetScriptActive();
    g_ScenarioState.step     = 3;
    g_ScenarioState.sub_step = 5;
}

/* func_801FB3DC */
MATCH void Scene_BeginDragnierReunion(void) {
    Game_SetScriptActive();
    g_ScenarioState.step     = 6;
    g_ScenarioState.sub_step = 0x19;
}

/* func_801FB414 */
MATCH void Scene_BeginElderEvent(void) {
    SYS_SetFlag(g_SceneFlags, 28);
    Scene_StartEvent(44, 0);
    g_SaveData.scene_event.selection = 17;
}

/* func_801FB464 */
MATCH s8 Scene_Scenario13TestStepTrigger(s32 x, s32 y) {
    if (g_GameAreaId == AREA_ID_STEEL_BEACH_FREIGHTER && g_GameCellType == 1 && SYS_TestFlag(g_SceneFlags, 14) == 0 &&
        x == TO_COORD(66) + COORD_HALF && (u32)(FIX_INT(y) - 58) < 2U) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 4;
        g_ScenarioState.sub_step = 20;
        return 1;
    }
    if (g_GameAreaId == AREA_ID_RELAY_POINT_A_PORTAL && g_GameCellType == 4 && SYS_TestFlag(g_SceneFlags, 15) == 0 &&
        (u32)(FIX_INT(x) - 54) < 3U && (u32)(FIX_INT(y) - 50) < 4U && g_Game.members[0].facing != FACING_UP_LEFT &&
        (u32)(g_Game.members[0].facing - 6) >= 2U) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 4;
        g_ScenarioState.sub_step = 0;
        return 1;
    }
    if (g_GameAreaId == AREA_ID_STEEL_GRAVE && g_GameCellType == 0 && x == TO_COORD(3) + COORD_HALF &&
        (u32)(FIX_INT(y) - 6) < 3U) {
        SYS_SetFlag(g_SceneFlags, 6);
    }
    if (g_GameAreaId == AREA_ID_DRAGNIER_SURFACE) {
        if (g_GameCellType == 0) {
            if (SYS_TestFlag(g_SceneFlags, 20) == 0 && x == TO_COORD(59) + COORD_HALF && (u32)(FIX_INT(y) - 31) < 4U) {
                Game_SetScriptActive();
                g_ScenarioState.step     = 6;
                g_ScenarioState.sub_step = 20;
                return 1;
            }
            if (SYS_TestFlag(g_SceneFlags, 29) != 0 && SYS_TestFlag(g_SceneFlags, 30) == 0 &&
                x == TO_COORD(59) + COORD_HALF && (u32)(FIX_INT(y) - 31) < 4U) {
                Game_SetScriptActive();
                g_ScenarioState.step     = 8;
                g_ScenarioState.sub_step = 5;
                return 1;
            }
        }
        if (g_GameCellType == 1 && SYS_TestFlag(g_SceneFlags, 17) == 0 && x == TO_COORD(66) + COORD_HALF &&
            (u32)(FIX_INT(y) - 100) < 3U) {
            Game_SetScriptActive();
            g_ScenarioState.step     = 6;
            g_ScenarioState.sub_step = 0;
            return 1;
        }
    }
    if (g_GameAreaId == AREA_ID_DRAGNIER_ELDER_FIGHT) {
        if (g_GameCellType == 2 && FIX_INT(x) == 0x25 && (u32)(FIX_INT(y) - 0x1D) < 2U) {
            g_ScratchPad.cells.bytes[0] = g_Game.members[0].facing;
            if (((u8)(g_Game.members[0].facing - 6) < 2U) || (g_Game.members[0].facing == 0)) {
                if (SYS_TestFlag(g_SceneFlags, 0x1B) == 0) {
                    Game_SetScriptActive();
                    if (SYS_TestFlag(g_SceneFlags, 0x18) == 0) {
                        if (g_Game.members[0].chr.character_id == 2) {
                            Scene_SetupParty(1);
                        }
                    } else if (SYS_TestFlag(g_SceneFlags, 0x19) == 0) {
                        if (g_Game.members[0].chr.character_id == 8) {
                            Scene_SetupParty(4);
                        } else if (g_Game.members[0].chr.character_id == 5) {
                            Scene_SetupParty(3);
                        } else {
                            Scene_SetupParty(2);
                        }
                    } else if (SYS_TestFlag(g_SceneFlags, 0x1A) == 0) {
                        if (g_Game.members[0].chr.character_id != 7) {
                            Scene_SetupParty(5);
                        }
                    } else {
                        if (g_Game.members[0].chr.character_id == 7) {
                            Scene_SetupParty(8);
                        }
                    }
                    g_ScriptVars[0] = 1;
                    return 1;
                }
            }
        }
    }
    if (g_GameAreaId == AREA_ID_COLONY_OUTSIDE && SYS_TestFlag(g_SaveData.scene_event_flags, 45) != 0 &&
        SYS_TestFlag(g_SceneFlags, 11) == 0 && (u32)(FIX_INT(x) - 10) < 2U && (u32)(FIX_INT(y) - 98) < 3U &&
        (g_Game.members[0].facing == FACING_UP_LEFT || (u32)(g_Game.members[0].facing - 6) < 2U)) {
        g_ScriptVars[0] = 0;
        Scene_SetupParty(9);
        g_ScenarioState.step     = 3;
        g_ScenarioState.sub_step = 20;
        return 1;
    }
    if (g_GameAreaId == AREA_ID_KOMBINAT_WORLD_MAP && x == TO_COORD(20) + COORD_HALF && (u32)(FIX_INT(y) - 18) < 9U) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 8;
        g_ScenarioState.sub_step = 4;
        return 1;
    }
    if (g_GameAreaId == AREA_ID_KOMBINAT && g_GameCellType == 0 && SYS_TestFlag(g_SceneFlags, 2) == 0 &&
        x == TO_COORD(2) + COORD_HALF && (u32)(FIX_INT(y) - 48) < 2U) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 2;
        g_ScenarioState.sub_step = 0;
        return 1;
    }
    return 0;
}

/* func_801FBA34 */
MATCH s8 Scene_Scenario13TestArriveTrigger(s32 x, s32 y) {
    if (g_GameAreaId == AREA_ID_DRAGNIER_SURFACE && g_GameCellType == 0 && SYS_TestFlag(g_SceneFlags, 0x1C) != 0 &&
        SYS_TestFlag(g_SceneFlags, 0x1D) == 0 && FIX_INT(x) == 0x2E && (u32)(FIX_INT(y) - 0x1F) < 4U) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 8;
        g_ScenarioState.sub_step = 0;
        return 1;
    }
    if (g_GameAreaId != AREA_ID_COLONY_OUTSIDE) {
        return 0;
    }
    if (g_GameCellType != 5) {
        return 0;
    }
    if (SYS_TestFlag(g_SceneFlags, 0xA) != 0) {
        return 0;
    }
    if ((u32)(FIX_INT(x) - 0x40) >= 2U) {
        return 0;
    }
    if (FIX_INT(y) != 0x6A) {
        return 0;
    }
    SYS_SetFlag(g_SceneFlags, 0xA);
    Area_CellSetPalette(0x40, 0x6B);
    return 0;
}

/* func_801FBB78 */
MATCH void Scene_JoinPartyRyuAdultPecoMomo(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_MOMO, CHAR_ID_PECO, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
    Party_MemberJoin(CHAR_ID_PECO);
    Party_MemberJoin(CHAR_ID_MOMO);
}

/* func_801FBBC4 */
MATCH void Party_SwapToRyuReiNina(void) {
    u8 slot;

    for (slot = 0; slot < PARTY_SLOT_COUNT; slot++) {
        g_StashedPartyIds[slot]  = g_SaveData.party.order[PARTY_ORDER_FIELD][slot];
        g_StashedBattleIds[slot] = g_SaveData.party.order[PARTY_ORDER_BATTLE][slot];
    }
    for (slot = 0; slot < 3; slot++) {
        Party_MemberRemove(g_StashedPartyIds[slot]);
    }
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_REI, CHAR_ID_NINA_ADULT, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
    Party_LoadPalettes();
}

/* func_801FBC88 */
MATCH void Scene_LoadPartyRyuAdult(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_MOMO, CHAR_ID_NINA_ADULT, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
}

/* func_801FBCC4 */
MATCH void Party_RestoreSavedParty(void) {
    u8 ids[PARTY_SLOT_COUNT];
    u8 slot;

    for (slot = 0; slot < 3; slot++) {
        ids[slot] = g_StashedPartyIds[slot];
    }
    EMI_PartyLoadArchives(ids[0], ids[1], ids[2], EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(ids[0]);
    Party_MemberJoin(ids[1]);
    Party_MemberJoin(ids[2]);
    for (slot = 3; slot < 6; slot++) {
        PARTY_RESTORE_BATTLE_SLOT(slot);
    }
}

/* func_801FBD84 */
MATCH void Scene_SetPartyRyuAdultMomoNinaAdult(void) {
    SCENE_SET_PARTY(CHAR_ID_RYU_ADULT, CHAR_ID_MOMO, CHAR_ID_NINA_ADULT);
}

/* func_801FBDD8 */
MATCH void Party_ReplaceWithRyuReiGarr(void) {
    u8 ids[PARTY_SLOT_COUNT];
    u8 slot;

    for (slot = 0; slot < PARTY_SLOT_COUNT; slot++) {
        ids[slot] = g_Game.members[slot].chr.character_id;
    }
    for (slot = 0; slot < 3; slot++) {
        Party_MemberRemove(ids[slot]);
    }
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_REI, CHAR_ID_GARR, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
    Party_LoadPalettes();
}

/* func_801FBE98 */
MATCH void Scene_JoinRei(void) {
    Party_MemberJoin(CHAR_ID_REI);
    Party_LoadPalettes();
}

/* func_801FBEC0 */
MATCH void Scene_JoinGarr(void) {
    Party_MemberJoin(CHAR_ID_GARR);
    Party_LoadPalettes();
}

/* func_801FBEE8 */
MATCH void Scene_DispatchIdle(void) {
}
