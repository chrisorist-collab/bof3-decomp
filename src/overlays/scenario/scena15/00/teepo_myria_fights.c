/* scena15: teepo myria fights. */
#include "scena15_00.h"

/* func_801FCA3C */
static void Scene_FadeToGrayscale(u32 mode);

/* func_801FC1D8 */
MATCH void Scene_TeepoMyriaFightsRun(void) {
    u8* state;
    u8* mode;
    u8  slot;
    u8  i;

    switch (g_ScenarioState.sub_step) {
        case 0:
            Game_ClearScriptActive();
            Scene_SetupParty(0xF);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 5:
            Scene_SetupParty(0x10);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            g_SceneActorSlot = Actor_FindFreeSpawned();
            if (g_SceneActorSlot == GAME_NONE) {
                break;
            }
            g_SpawnedActors[g_SceneActorSlot].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_SceneActorSlot].type         = 0xA4;
            g_ScenarioState.sub_step                       = 7;
            break;
        case 8:
            g_ScenarioState.sub_step = 9;
            g_AreaDrawFlags          = g_AreaDrawFlags & ~AREA_DRAW_CELL_LAYERS;
            g_ScriptVars[0]          = g_ScriptVars[0] + 1;
            break;
        case 10:
            SND_BGMRequest(0x82);
            Scene_SetupParty(0x11);
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            if (g_ScriptVars[0] != 0x15) {
                break;
            }
            if (!EMI_IsReady()) {
                break;
            }
            slot = Actor_FindFreeSpawned();
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].pos.x.fixed  = 0x2F8000;
                g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[slot].type         = 0x1D;
                g_SpawnedActors[slot].pos.y.fixed  = 0x278000;
                g_SpawnedActors[slot].pos.z.fixed =
                    TO_COORD(Area_HeightSample(g_SpawnedActors[slot].pos.x.fixed, 0x278000));
            }
            SND_BGMPlay(0x82, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.timer    = 60;
            g_ScenarioState.sub_step = 0xC;
            break;
        case 12:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_ScenarioState.sub_step = 0xD;
            g_ScriptVars[0]++;
            break;
        case 13:
            if (g_ScriptVars[0] != 0x1F) {
                break;
            }
            g_ScenarioState.timer    = 60;
            g_ScenarioState.sub_step = 0xE;
            break;
        case 14:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x12);
            Game_RequestAreaChange(AREA_ID_EDEN_TEEPO_FIGHT, TO_COORD(23) + COORD_HALF, TO_COORD(33), 0x8C);
            g_GameRequestType        = GAME_NONE;
            g_ScenarioState.sub_step = 0xF;
            break;
        case 15:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            SCENARIO_MESSAGE_WAIT(MSG_SCENA15_043, 0x10);
            break;
        case 16:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScenarioState.sub_step = 0x11;
            g_ScriptVars[0]++;
            break;
        case 17:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            if (g_ScenarioState.timer < 32) {
                Scene_FadeToGrayscale(0);
                g_ScenarioState.timer++;
                break;
            }
            Scene_FadeToGrayscale(1);
            SND_StartDecrescendo(0, 0, BGM_CUE_LEVEL_DEFAULT, 8);
            g_ScenarioState.timer    = 0;
            g_ScenarioState.sub_step = 0x12;
            break;
        case 18:
            if (g_ScriptVars[0] != 4) {
                break;
            }
            SND_SeqStop(0, 0);
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            g_ScenarioState.sub_step = 0x13;
            break;
        case 19:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.timer    = 60;
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0x14;
            break;
        case 20:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            SCENARIO_MESSAGE_WAIT(MSG_SCENA15_045, 0x15);
            break;
        case 21:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.timer    = 60;
            g_ScenarioState.sub_step = 0x16;
            break;
        case 22:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_SceneActorSlot = Actor_FindFreeSpawned();
            if (g_SceneActorSlot != GAME_NONE) {
                g_SpawnedActors[g_SceneActorSlot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneActorSlot].type         = 0xA5;
            }
            g_ScenarioState.sub_step = 0x17;
            break;
        case 24:
            if (!(g_PadStates[0].held & PADstart)) {
                break;
            }
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            g_ScenarioState.sub_step = 0x19;
            break;
        case 25:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            SND_Exit();
            SYS_ThreadReplace(SYS_StartFrontend);
            break;
        case 30:
            Scene_SetupParty(0x12);
            SND_BGMRequest(0xA2);
            g_ScenarioState.sub_step = 0x1F;
            break;
        case 31:
            if (g_ScriptVars[0] != 0x2A) {
                break;
            }
            for (i = 0; i < ACTOR_COUNT; i++) {
                if (Area_GetSceneActorDefId(g_Actors[i].script_section) == 0x308) {
                    g_Actors[i].script_index  = 0x24;
                    g_Actors[i].script_cursor = 0;
                    break;
                }
            }
            SYS_SetFlag(g_SceneFlags, 0x11);
            g_ScenarioState.sub_step = 0x20;
            break;
        case 32:
            if (g_ScriptVars[0] != 0x31) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 0x21;
            break;
        case 33:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA15_101, 0x22);
            break;
        case 34:
            state = &g_GameRequest;
            if (*state == GAME_REQUEST_MESSAGE) {
                break;
            }
            Scene_RunScenario(1);
            *state                   = GAME_REQUEST_SHOP;
            g_ScenarioState.sub_step = 0x23;
            break;
        case 35:
            mode = &g_GameRequest;
            if (*mode != GAME_REQUEST_IDLE) {
                break;
            }
            *mode                    = GAME_REQUEST_MENU;
            g_MenuDirectFormation    = 1;
            g_ScenarioState.sub_step = 0x24;
            break;
        case 36:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            Game_RequestAreaChange(AREA_ID_MYRIA_STATION_MYRIA_FIGHT, TO_COORD(22), TO_COORD(18),
                                   AREA_ENTRY_MAP_LOADING);
            g_GameEntryMode          = GAME_NONE;
            g_GameRequestType        = GAME_NONE;
            g_GamePrevSelection      = GAME_NONE;
            g_SceneShakeActive       = 0;
            g_ScenarioState.step     = 6;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* func_801FCA3C */
MATCH static void Scene_FadeToGrayscale(u32 mode) {
    u8   row;
    u16  col;
    u16* row_base;
    uptr palette;
    u16  color;
    u16  red;
    u16  green;
    u16  blue;
    u16  average;
    u16  flag;

    row     = 0;
    palette = (uptr)g_AreaPaletteCopy;
    do {
        if (row != 11) {
            col      = 0;
            row_base = (u16*)(row * AREA_PALETTE_ROW + palette);
            do {
                color   = row_base[col];
                red     = PSX_COLOR_R(color);
                green   = PSX_COLOR_G(color);
                blue    = PSX_COLOR_B(color);
                flag    = color & 0x8000;
                average = (red + green + blue) / 3;
                if ((u8)mode != 0) {
                    row_base[col] = flag | (average << 10) | (average << 5) | average;
                } else {
                    if (red != average) {
                        red += (average - red >= 0) ? 1 : -1;
                    }
                    if (green != average) {
                        green += (average - green >= 0) ? 1 : -1;
                    }
                    if (blue != average) {
                        blue += (average - blue >= 0) ? 1 : -1;
                    }
                    row_base[col] = flag | (blue << 10) | (green << 5) | red;
                }
                col++;
            } while (col < AREA_PALETTE_COLORS);
        }
        row++;
    } while (row < AREA_PALETTE_ROWS);
    g_GfxPalettePending = 1;
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6E58[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
