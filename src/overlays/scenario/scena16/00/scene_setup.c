/* scena16: one source file; the bytes show no boundary inside this image. */
#include "scena16_00.h"
#include "menu/save_data.h"

static void Scene_RestorePalette(void);

/* func_801F6F30 */
static void Scene_EnterMineWorker(void);
/* func_801F6EB0 */
static void Scene_EnterMineIntro(void);
/* func_801F6E30 */
static void Scene_EnterTitleIntro(void);
static void GFX_PaletteCopyCapped(u32 intensity);

typedef void (*SceneEventCallback)(void* record, u32* flags);

/* Declared here for the handlers below; defined at their addresses after them. */
static PORT(const) Callback s_SceneFrameHandlers[SCENA16_FRAME_HANDLERS_COUNT];
static PORT(const) Callback s_SceneStateHandlers[SCENA16_STATE_HANDLERS_COUNT];
static SceneEventCallback s_SceneEventHandlers[SCENA16_EVENT_HANDLERS_COUNT];

/* func_801F6C90 */
MATCH void Scene_RunFrame(void) {
    s8 mode;

    mode = g_ScenarioMode;
    s_SceneFrameHandlers[mode]();
}

/* func_801F6CCC */
MATCH static void Scene_ModeStart(void) {
    u16 flags;

    Scene_RunScenario(0u);
    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
    Game_RequestAreaChange(AREA_ID_DAUNA_MINE_INTRO, TO_COORD(26), TO_COORD(8) + COORD_HALF, FACING_DOWN);
    g_SaveAreaId      = 4u;
    g_SaveEntryX      = 0x1A0000u;
    flags             = g_GameFlags;
    g_SaveEntryY      = 0x88000u;
    g_SaveEntryFacing = FACING_DOWN;
    g_Game.flags      = (flags | GAME_FLAG_MENU_LOCK | 0x200u);
    SND_BGMRequest(6u);

    while (!EMI_IsReady()) {
        SYS_ThreadWait(1u);
    }

    g_ScriptVarsReq.word = 0u;
    g_ScenarioMode       = 1;
}

/* Current area id (u16) and the frontend popup word cell, both fixed by the shipped image layout. */

/* func_801F6D90 */
MATCH static void Scene_ModeEnterArea(void) {
    u16 area_id;

    area_id = g_GameArea.area_id;

    switch (area_id) {
        case AREA_ID_DAUNA_MINE_WORKER:
            Scene_EnterMineWorker();
            LOBU(g_SysThreads[1].tail.title_screen.popup.request) = 1u;
            break;

        case AREA_ID_DAUNA_MINE_INTRO:
            Scene_EnterMineIntro();
            LOBU(g_SysThreads[1].tail.title_screen.popup.request) = 1u;
            break;

        case AREA_ID_TITLE_INTRO:
            Scene_EnterTitleIntro();
            LOBU(g_SysThreads[1].tail.title_screen.popup.request) = 0u;
            break;
    }

    g_ScenarioMode = 2;
}

/* func_801F6E30 */
MATCH static void Scene_EnterTitleIntro(void) {
    u32* state;

    g_AreaCameraAngle.vx = 256;
    g_AreaCameraAngle.vz = 0;
    g_AreaCameraAngle.vy = 0;
    g_AreaCameraOffsetZ  = 0x100;
    Party_BattlersHide();

    if (SYS_TestFlag(g_SceneFlags, 1) == 0) {
        state           = g_SceneFlags;
        g_AreaDrawFlags = 0u;
        SYS_SetFlag(state, 1);
        g_ScenarioState.step = 3;
    }
}

/* Flag byte at 0x80143F03, read through the plain u8 view: the volatile g_GameArea.cell_type declaration would add a masking instruction here. */

/* func_801F6EB0 */
MATCH static void Scene_EnterMineIntro(void) {
    if (SYS_TestFlag(g_SceneFlags, 0) == 0) {
        g_AreaDrawFlags = 0u;
        SYS_SetFlag(g_SceneFlags, 0);
        Game_SetScriptActive();
        g_ScenarioState.step = 2;
    }

    if (g_GameArea.cell_type == 2u) {
        g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
        Party_BattlersHide();
    }
}

/* func_801F6F30 */
MATCH static void Scene_EnterMineWorker(void) {
    u8   object_index;
    u16* base;

    if (SYS_TestFlag(g_SceneFlags, 2) == 0) {
        g_ScriptVarsReq.word = 0u;
        Area_ScrollAdvance(768u);
        Area_ScrollStartRoute(0u);
        /* The cell is advanced through an unsigned view and read back signed for x: the two views of g_AreaCameraAngle.vx are not interchangeable. */
        base                        = (u16*)&g_AreaCameraAngle.vx;
        base[0]                     = (base[0] + 0xAAu);
        object_index                = Actor_FindFreeSpawned();
        g_ScratchPad.cells.bytes[0] = object_index;

        if (object_index != GAME_NONE) {
            g_SpawnedActors[object_index].header.flags                  = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13u;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = ((s16)*base - 170);
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x40u;
        }

        Party_BattlersHide();
        g_Game.members[0].pos.x.fixed = 0x330000;
        g_Game.members[0].pos.y.fixed = 0x400000;
        SYS_SetFlag(g_SceneFlags, 2);
    } else if (SYS_TestFlag(g_SceneFlags, 10) == 0) {
        SYS_SetFlag(g_SceneFlags, 10);
        Scene_SetupParty(0u);
        g_AreaCamera.scroll_x.fixed = 0x260000;
        g_AreaCamera.scroll_y.fixed = 0x1B8000;
    }
}

/* func_801F7144 */
MATCH void Scene_ModeRun(void) {
    s8 state;

    state = g_ScenarioState.step;
    s_SceneStateHandlers[state]();
}

/* func_801F7180 */
MATCH static void Scene_ModeIdle(void) {
}

/* func_801F7188 */
MATCH static void Scene_ExitTitleIntro(void) {
    u8* sel_ptr;
    u32 selection;
    u32 selection_offset;

    if (WINDOW_EFFECT_IDLE()) {
        g_SysThreads[1].tail.title_screen.popup.bytes.pending = 0u;
        g_AreaDrawFlags                                       = 0u;
        Scene_RestorePalette();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 19));
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 20));
        sel_ptr   = &g_SaveData.snd_bgm_id;
        selection = *sel_ptr;

        if (selection != 0xFFu) {
            selection_offset = selection * BGM_TRACK_SIZE;
            /* The const byte view: dropping the cast moves this call's loads. */
            SND_SeqStop(((const u8*)(g_SelectionSepSlots))[selection_offset],
                        ((const u8*)(g_SelectionSepSlots))[selection_offset + 1u]);
            *sel_ptr = 0xFFu;
        }

        SsSetMVol(0x7F, 0x7F);
        SYS_ThreadExit();
    }
}

/* Boundary: the reviewed range stops at 0x801F743C, but this routine runs to the shared epilogue at 0x801F777C (0x801F7230..0x801F7790). */
/* func_801F7230 */
MATCH static void Scene_RunMineIntro(void) {
    switch (g_ScenarioState.sub_step) {
        case 0: {
            u8* next;
            u8  step;
            u16 flags;

            if (WINDOW_EFFECT_IDLE()) {
                UI_ModeSet(UI_MODE_FADE_IN);
                SsSetMVol(0, 0);
                SND_BGMPlay(6u, 0x50, BGM_CUE_SHAPE_DEFAULT);
                next  = &g_ScenarioState.sub_step;
                step  = *next;
                flags = g_GameFlags;
                step++;
                g_GameFlags = flags | 0x80u;
                *next       = step;
            }
            break;
        }

        case 1:
            UI_TextDraw(122, 100, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                        MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[16]));
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.timer    = 0u;
                g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
            }
            break;

        case 2: {
            u16* timer = &g_ScenarioState.timer;

            *timer = (*timer + 1u);
            SsSetMVol((s16)*timer, (s16)*timer);
            UI_TextDraw(122, 100, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                        MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[16]));
            if (*timer == 127u) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                *timer                   = 0u;
                g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
            }
            break;
        }

        case 3:
            if (WINDOW_EFFECT_BUSY()) {
                UI_TextDraw(122, 100, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                            MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[16]));
                break;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Game_SetScriptActive();
            Party_BattlersHide();
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScriptVars[3]          = 1u;
            g_ScenarioState.timer    = 0u;
            g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
            break;

        case 4: {
            u8* next;

            if (g_ScriptVars[3] == 0x54u) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                next  = &g_ScenarioState.sub_step;
                *next = (*next + 1u);
            }
            break;
        }

        case 5: {
            u8* next;

            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = 0u;
                UI_ModeSet(UI_MODE_FADE_IN);
                next  = &g_ScenarioState.sub_step;
                *next = (*next + 1u);
            }
            break;
        }

        case 6:
            UI_TextDraw(80, 80, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                        MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[17]));
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.timer    = 127u;
                g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
            }
            break;

        case 7: {
            u16* timer = &g_ScenarioState.timer;

            UI_TextDraw(80, 80, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                        MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[17]));
            *timer = (*timer - 1u);
            if (*timer == 0u) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
            }
            break;
        }

        case 8: {
            u8* next;

            if (WINDOW_EFFECT_BUSY()) {
                UI_TextDraw(80, 80, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                            MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[17]));
                break;
            }
            Game_RequestAreaChange(AREA_ID_DAUNA_MINE_INTRO, TO_COORD(68), TO_COORD(8), FACING_DOWN);
            next  = &g_ScenarioState.sub_step;
            *next = (*next + 1u);
            break;
        }

        case 9: {
            u8* next;
            u8  step;

            if (g_GameArea.cell_type == 2u) {
                next            = &g_ScenarioState.sub_step;
                step            = *next;
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                *next           = (step + 1u);
            }
            break;
        }

        case 10: {
            u8* next;
            u8  object_index;

            if (g_ScriptVars[2] != 0x23u) {
                break;
            }

            object_index                = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = object_index;

            if (object_index != GAME_NONE) {
                g_SpawnedActors[object_index].header.flags                  = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13u;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = (g_AreaCameraAngle.vx + 384);
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x60u;
            }

            next  = &g_ScenarioState.sub_step;
            *next = (*next + 1u);
            break;
        }

        case 11:
            if (g_ScriptVars[3] == 0x60u) {
                Game_RequestAreaChange(AREA_ID_TITLE_INTRO, TO_COORD(7), TO_COORD(20), FACING_UP_LEFT);
                g_GameArea.request_type = 0xFFu;
                SND_BGMFadeOut(6u, 0x50, 0x40);
                g_ScriptVars[2]          = 0u;
                g_ScenarioState.step     = 3;
                g_ScenarioState.sub_step = 0u;
            }
            break;
    }
}

/* func_801F7790 */
MATCH static void Scene_RunTitleIntro(void) {
    u8* state;
    u8  object_index;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (WINDOW_EFFECT_IDLE()) {
                UI_ModeSet(UI_MODE_FADE_IN);
                state  = &g_ScenarioState.sub_step;
                *state = (*state + 1u);
            }
            break;

        case 1:
            UI_TextDraw(80, 80, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                        MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[2]));
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.timer    = 127u;
                g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
            }
            break;

        case 2: {
            u16* timer;
            UI_TextDraw(80, 80, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                        MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[2]));
            timer = &g_ScenarioState.timer;
            if (--*timer == 0u) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
            }
            break;
        }

        case 3:
            if (WINDOW_EFFECT_BUSY()) {
                UI_TextDraw(80, 80, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                            MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[2]));
                break;
            }

            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScriptVars[2]             = 0x30u;
            g_AreaDrawFlags             = AREA_DRAW_ALL_FLAGS;
            object_index                = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = object_index;

            if (object_index != GAME_NONE) {
                g_SpawnedActors[object_index].header.flags                  = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13u;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = (g_AreaCameraAngle.vx + 448);
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0xFFu;
            }

            state  = &g_ScenarioState.sub_step;
            *state = (*state + 1u);
            break;

        case 4:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.timer    = 0u;
                g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
            }
            break;

        case 5: {
            u16* timer;
            UI_TextDraw(72, 80, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                        MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[3]));
            timer = &g_ScenarioState.timer;
            if (++*timer == 32u) {
                Scene_RestorePalette();
                *timer                   = 127u;
                g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
                break;
            }
            GFX_PaletteCopyCapped(((u8)*timer));
            break;
        }

        case 6: {
            u16* timer;
            UI_TextDraw(72, 80, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                        MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[3]));
            timer = &g_ScenarioState.timer;
            if (--*timer == 0u) {
                g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
                *timer                   = 32u;
            }
            break;
        }

        case 7: {
            u16* timer;
            timer = &g_ScenarioState.timer;
            if (--*timer != 0u) {
                UI_TextDraw(72, 80, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                            MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[3]));
                GFX_PaletteCopyCapped((u8)*timer);
                break;
            }
            Scene_RestorePalette();
            *timer                   = 30u;
            g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
            break;
        }

        case 8: {
            u16* timer;
            timer = &g_ScenarioState.timer;
            if (--*timer == 0u) {
                g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
            }
            break;
        }

        case 9:
            SND_BGMPlay(2u, BGM_CUE_LEVEL_DEFAULT, 0x20);
            Game_RequestAreaChange(AREA_ID_DAUNA_MINE_WORKER, TO_COORD(52), TO_COORD(67), FACING_RIGHT);
            g_ScenarioState.step     = 4;
            g_ScenarioState.sub_step = 0u;
            break;
    }

    if (g_AreaCameraY == 0x4400u) {
        s32* pos;
        s32* other;
        s32* plane;
        /* FAKE: the mode constant ties with the pointer at v0/v1. */
        FAKE_REG(u32, mode, "v1");
        mode              = 0x6200u;
        g_AreaCameraY     = mode;
        pos               = &g_AreaScrollTargetY;
        other             = &g_AreaFocus.y.fixed;
        plane             = &g_ScrollActor.base.pos.y.fixed;
        g_AreaTileOriginY = (g_AreaTileOriginY - 0x1Eu);
        *pos += -0x1E0000;
        *other += -0x1E0000;
        *plane += -0x1E0000;
        Area_CellRefreshGrid();
    }
}

/* local: this consumer reads the cell as u8; the shared declaration is u32. */

/* func_801F7CC4 */
MATCH static void Scene_RunMineDiscovery(void) {
    u8* state;
    u8  object_index;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (WINDOW_EFFECT_BUSY()) {
                return;
            }
            UI_MessageStartArea(MSG_SCENA16_001);
            {
                /* Case-local pointer: keeps this increment in its own register pair, so cases 0 and 2 cross-jump into one shared tail. */
                u8* next_state;

                next_state  = &g_ScenarioState.sub_step;
                *next_state = (*next_state + 1u);
            }
            g_GameRequest = GAME_REQUEST_MESSAGE;
            break;

        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                return;
            }
            state  = &g_ScenarioState.sub_step;
            *state = (*state + 1u);
            break;

        case 2:
            if (g_ScriptVars[0] != 3u) {
                return;
            }
            UI_MessageStartArea(MSG_SCENA16_002);
            {
                /* Same case-local shape as case 0; the shared tail follows. */
                u8* next_state;

                next_state  = &g_ScenarioState.sub_step;
                *next_state = (*next_state + 1u);
            }
            g_GameRequest = GAME_REQUEST_MESSAGE;
            break;

        case 3:
            if (g_GameRequest != GAME_REQUEST_MESSAGE && g_ScriptVars[0] == 4u) {
                g_ScenarioState.timer    = 304u;
                g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
            }
            break;

        case 4: {
            u16* progress;
            u16* timer;

            progress  = (u16*)g_ScratchPad.cells.bytes;
            *progress = (0x130u - g_ScenarioState.timer);
            if (*progress < 191u) {
                UI_TextDraw(72, 80, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                            MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[3]));
                if (*progress < 32u) {
                    GFX_PaletteCopyCapped((*progress & BYTE_MASK));
                } else if (*progress == 32u) {
                    Scene_RestorePalette();
                } else if (*progress > 159u) {
                    u16 inverted;

                    inverted = (0xBFu - *progress);
                    GFX_PaletteCopyCapped((inverted & BYTE_MASK));
                }
            } else if (*progress == 191u) {
                Scene_RestorePalette();
            }

            timer = &g_ScenarioState.timer;
            if (*timer == 0u) {
                g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
                break;
            }

            *timer              = (*timer - 1u);
            g_AreaCameraOffsetZ = ((((0x130u - *timer)) * 0x57943u) >> 16);
            return;
        }

        case 5:
            if (g_ScriptVars[0] != 5u) {
                return;
            }
            object_index                = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = object_index;
            if (object_index != GAME_NONE) {
                g_SpawnedActors[object_index].header.flags                  = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13u;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -842;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x60u;
            }
            state  = &g_ScenarioState.sub_step;
            *state = (*state + 1u);
            break;

        case 6:
            if (g_ScriptVars[0] != 8u) {
                break;
            }
            object_index                = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = object_index;
            if (object_index != GAME_NONE) {
                g_SpawnedActors[object_index].header.flags                  = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13u;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -684;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x20u;
            }
            g_ScenarioState.timer    = 512u;
            g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
            break;

        case 7: {
            u16* timer;

            timer = &g_ScenarioState.timer;
            if (*timer == 0u) {
                g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
                break;
            }

            g_AreaCameraOffsetZ = ((*timer * 13u) >> 2);
            (*timer)--;
            return;
        }

        case 8:
            if (g_ScriptVars[0] == 0x0Bu) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.timer    = 0u;
                g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
            }
            break;

        case 9:
            if (WINDOW_EFFECT_BUSY()) {
                return;
            }
            g_AreaDrawFlags = 0u;
            UI_ModeSet(UI_MODE_FADE_IN);
            SND_BGMFadeOut(2u, 0x6E, 0x20);
            state  = &g_ScenarioState.sub_step;
            *state = (*state + 1u);
            break;

        case 10:
            UI_TextDraw(70, 100, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                        MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[4]));
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.timer    = 127u;
                g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
            }
            break;

        case 11: {
            u16* timer;

            UI_TextDraw(70, 100, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                        MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[4]));
            timer  = &g_ScenarioState.timer;
            *timer = (*timer - 1u);
            if (*timer != 0u) {
                return;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = (g_ScenarioState.sub_step + 1u);
            break;
        }

        case 12:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.step     = 1;
                g_ScenarioState.sub_step = 0u;
            } else {
                UI_TextDraw(70, 100, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                            MEM_PTR(u8, SCENA16_VRAM_BASE + g_TextArenaOffsets[4]));
            }
            break;
    }
}

/* func_801F8358 */
MATCH static void Scene_DispatchIntroActor(Actor* record) {
    u8 callback_index;

    callback_index = ((Actor*)record)->callback_index;
    s_SceneEventHandlers[callback_index](record, g_SceneFlags);
}

/* func_801F8398 */
MATCH static s32 Scene_CheckNever(void) {
    return 0;
}

/* func_801F83A0 */
MATCH static s8 Scene_TestStepNone(s32 x, s32 y) {
    return 0;
}

/* func_801F83A8 */
MATCH static s8 Scene_TestArriveNone(s32 x, s32 y) {
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/GFX_PaletteCopyCapped.inc.c"

/* func_801F845C */
MATCH static void Scene_RestorePalette(void) {
    s32 i;

    i = 0;
    do {
        g_GraphicsPaletteDest[i] = SCENA16_PALETTE_SRC[i];
        i++;
    } while (i < 16);
    g_GfxPalettePending = (g_GfxPalettePending + 1u);
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_ClearParty.inc.c"

/* func_801F8530 */
MATCH static void Scene_DispatchIdle(void) {
}

/* Handler tables for scenario 16: frame, state, actor event, run, and dispatch callbacks. */
/* D_801F8538 */
ScenarioHandlers g_Scenario16Handlers = {
    Scene_RunFrame, Scene_DispatchIntroActor, Scene_TestStepNone, Scene_TestArriveNone, NULL,
};

/* D_801F854C */
static PORT(const) Callback s_SceneFrameHandlers[SCENA16_FRAME_HANDLERS_COUNT] = {
    Scene_ModeStart,
    Scene_ModeEnterArea,
    Scene_ModeRun,
};

/* D_801F8558 */
static PORT(const) Callback s_SceneStateHandlers[SCENA16_STATE_HANDLERS_COUNT] = {
    Scene_ModeIdle, Scene_ExitTitleIntro, Scene_RunMineIntro, Scene_RunTitleIntro, Scene_RunMineDiscovery,
};

/* D_801F856C */
static SceneEventCallback s_SceneEventHandlers[SCENA16_EVENT_HANDLERS_COUNT] = {
    (SceneEventCallback)(Callback)Scene_CheckNever,
};

/* D_801F8570 */
PORT(const)
Callback g_Scenario16RunHandlers[SCENARIO_16_RUN_HANDLER_COUNT] = {
    Scene_ClearParty,
};

/* D_801F8574 */
PORT(const)
Callback g_Scenario16DispatchHandlers[SCENARIO_16_DISPATCH_HANDLER_COUNT] = {
    Scene_DispatchIdle,
};
