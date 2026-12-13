/* area075: one source file; the bytes show no boundary inside this image. */
#include "area075_13.h"

static void func_801F2E64(s32 phase, s32 semi_trans);
static void Area_ContestReset(void);
static void Area_ContestRunPhase(void);
static void Area_ContestDrawCounters(void);
static void UI_WindowDrawPanel(s16 x, s16 y, s16 width, s16 height, u8 mode);

/* func_801F2CA0 */
#include "overlays/area/shared/Area_RunMode.inc.c"

MATCH void func_801F2CE4(void) {
    D_801F58CE[SELF(Actor)->param.value] = SELF(SpawnedActor) - g_SpawnedActors;
    SELF(Actor)->counter                 = 0x80;
    SELF(Actor)->vel.x                   = 0;
    SELF(Actor)->vars[3]                 = 0x1E;
    SELF(Actor)->tint.delta.r            = -0x80;
    SELF(Actor)->header.mode += 1;
}

MATCH static void func_801F2D88(void) {
    SELF(Actor)->counter = SELF(Actor)->counter + SELF(Actor)->vel.x;
    SELF(Actor)->vel.x   = 0;
    func_801F2E64(SELF(Actor)->vars[3], 0);
}

MATCH static void func_801F2DD8(void) {
    u8 tint;

    tint                    = SELF(Actor)->tint.rgb.r - 2;
    SELF(Actor)->tint.rgb.r = tint;
    /* FAKE: the shift preserves the retail zero test. */
    if ((tint << 24) == 0) {
        Actor_Clear();
    }
    if (!(SELF(Actor)->tint.rgb.r & 0x1F)) {
        SELF(Actor)->vars[3] += 1;
    }
    func_801F2E64(SELF(Actor)->vars[3], 1);
}

/* The target cell's projected quad and the texture window it is cut from. */
MATCH static void func_801F2E64(s32 phase, s32 semi_trans) {
    POLY_FT4* prim;
    s16*      rect;
    s16*      next;
    s32       corner[3];
    s32       origin;
    s32       height;

    rect            = GFX_CURSOR(s16);
    rect[0]         = 0xD0;
    rect[1]         = 0x40;
    next            = rect + 4;
    g_GfxPrimCursor = (u8*)next;
    rect[2]         = 0x10;
    rect[3]         = 0x10;
    SetTexWindow((DR_TWIN*)next, (RECT*)rect);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_TWIN));

    origin = (u16)phase << 15;
    height = TO_COORD(Area_HeightSample(SELF(Actor)->pos.x.fixed - origin, SELF(Actor)->pos.y.fixed));

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);

    corner[0] = SELF(Actor)->pos.x.fixed - origin;
    corner[1] = SELF(Actor)->pos.y.fixed - COORD_HALF;
    corner[2] = height + 0xE00000;
    Camera_ProjectPoint(corner, (DVECTOR*)&prim->x0);

    corner[0] = SELF(Actor)->pos.x.fixed;
    corner[1] = SELF(Actor)->pos.y.fixed - COORD_HALF;
    corner[2] = SELF(Actor)->pos.z.fixed + 0xE00000;
    Camera_ProjectPoint(corner, (DVECTOR*)&prim->x1);

    corner[0] = SELF(Actor)->pos.x.fixed - origin;
    corner[1] = SELF(Actor)->pos.y.fixed + COORD_HALF;
    corner[2] = height + 0xE00000;
    Camera_ProjectPoint(corner, (DVECTOR*)&prim->x2);

    corner[0] = SELF(Actor)->pos.x.fixed;
    corner[1] = SELF(Actor)->pos.y.fixed + COORD_HALF;
    corner[2] = SELF(Actor)->pos.z.fixed + 0xE00000;
    Camera_ProjectPoint(corner, (DVECTOR*)&prim->x3);

    setClut(prim, 0xD0, 0x1E3);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);

    setUVWH(prim, SELF(Actor)->counter & 0x7, 0, 0x80, 0x10);
    setRGB0(prim, SELF(Actor)->tint.rgb.r, SELF(Actor)->tint.rgb.r, SELF(Actor)->tint.rgb.r);
    SetSemiTrans(prim, semi_trans & BYTE_MASK);
    SetShadeTex(prim, 0);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_FT4));

    rect            = GFX_CURSOR(s16);
    next            = rect + 4;
    g_GfxPrimCursor = (u8*)next;
    rect[0]         = 0;
    rect[1]         = 0;
    rect[2]         = 0x100;
    rect[3]         = 0x100;
    SetTexWindow((DR_TWIN*)next, (RECT*)rect);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_TWIN));
}

MATCH void func_801F317C(void) {
    Scene_SetupParty(0);
}

/* func_801F319C */
MATCH void Area_StartEvent30(void) {
    Scene_StartEvent(0x1E, 0);
}

/* func_801F31D0 */
MATCH void Area_MarkActorSlot(void) {
    D_801F58D1 = g_CurrentActor - g_Actors;
}

/* func_801F321C */
MATCH void Area_MarkActorSlot_801F321C(void) {
    D_801F58D0 = g_CurrentActor - g_Actors;
}

/* func_801F3268 */
MATCH void Area_ShowSlotEffects(void) {
    g_SpawnedActors[D_801F58CE[0]].header.mode = 2;
    g_SpawnedActors[D_801F58CE[1]].header.mode = 2;
}

MATCH void func_801F32C8(void) {
    g_Actors[5].script_index  = 7;
    g_Actors[5].move_mode     = 2;
    g_Actors[5].script_cursor = 0;
    g_Actors[5].header.mode   = 4;
}

/* func_801F32FC */
MATCH void Area_SpawnFiveActors(void) {
    Actor* actor;
    Actor* saved;
    Actor* work;
    s16    slot;
    u8     i;

    actor = SELF(Actor);
    saved = g_CurrentActor;
    for (i = 0; i < 5; i++) {
        slot = g_ScratchPad.cells.halves[0] = Actor_FindFreeField();
        if (slot != 0xFF) {
            Actor_SpawnFromRecord(D_801F57B0[i]);
            work              = SELF(Actor);
            work->pos.x.fixed = actor->pos.x.fixed + TO_COORD(3);
            work->pos.y.fixed = actor->pos.y.fixed;
            work->pos.z.fixed = actor->pos.z.fixed;
            work->param.value = i;
        }
    }
    SELF_SET(actor);
    g_CurrentActor = saved;
}

/* func_801F33D0 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunSubStep.inc.c"

static void Area_ContestPartnerPress(void);
static void Area_ContestPlayerPress(void);
static void func_801F47BC(void);

MATCH void func_801F3414(void) {
    SELF(Actor)->vel.z    = D_801F5810[SELF(Actor)->param.value];
    SELF(Actor)->rotation = 3;
    SELF(Actor)->vars[1]  = 1;
    g_ScriptState->cursor -= 2;
}

MATCH void func_801F346C(void) {
    s8 blue;

    blue = SELF(Actor)->tint.delta.r;
    if (blue != -0x80) {
        SELF(Actor)->tint.rgb.r = blue - 8;
        SELF(Actor)->tint.rgb.g -= 8;
        SELF(Actor)->tint.rgb.b -= 8;
        SELF(Actor)->pos.x.fixed += SELF(Actor)->vel.x;
        SELF(Actor)->pos.y.fixed += SELF(Actor)->vel.y;
        COORD_INT(SELF(Actor)->pos.z) += SELF(Actor)->vel.z;
        g_ScriptState->cursor -= 2;
    } else {
        SELF(Actor)->header.flags = 0;
    }
}

MATCH void func_801F3530(void) {
    s32 step = !(g_FrameCount & 0x3);

    g_SpawnedActors[D_801F58CE[0]].vx -= step;
    g_SpawnedActors[D_801F58CE[1]].vx -= step;
    if (g_ScriptVars[0] < 0x20) {
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F35F4 */
MATCH void Area_RunSubStep_801F35F4(void) {
    SYS_DISPATCH_BYTE(D_801F5818, SELF(Actor)->vars[1]);
}

MATCH void func_801F3638(void) {
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 0));
    g_ScriptState->cursor -= 2;
    SELF(Actor)->vars[1] = 1;
}

MATCH void func_801F3680(void) {
    if (g_GameRequest != GAME_REQUEST_IDLE) {
        SELF(Actor)->pos.y.fixed = g_AreaScrollTargetY;
        g_ScriptState->cursor -= 2;
    } else {
        SELF(Actor)->vars[1] = 0;
    }
}

MATCH void func_801F36DC(void) {
    if (g_GameRequest == GAME_REQUEST_AREA_CHANGE) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x07));
    } else {
        SELF(Actor)->pos.y.fixed = g_AreaScrollTargetY;
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F3740 */
MATCH void Area_AnswerForemanStartTest(void) {
    s8 sel;

    sel = g_UIMessageChoice;
    if (sel == 0) {
        g_UIMessageState.request    = MSG_AREA075_FOREMAN_START_TEST;
        g_SaveData.scene_event.step = 0x14;
        g_ScriptVars[0]             = 0x15;
    } else {
        g_UIMessageState.request = MSG_AREA075_FOREMAN_ASK_REPEAT;
    }
}

/* func_801F3790 */
MATCH void Area_AnswerForemanReady(void) {
    s8 sel;

    sel = g_UIMessageChoice;
    if (sel == 0) {
        MESSAGE_REQUEST_CLEAR();
        g_SaveData.scene_event.step  = 0xF;
        g_SaveData.scene_event_timer = 0x1E;
        g_ScriptVars[0]              = 0x14;
    } else {
        g_UIMessageState.request = MSG_AREA075_FOREMAN_ASK_READY;
    }
}

/* The area's scene event: the cutscene steps that arm the window effect and the
 * music, hand the script request to the two actors and give the field back. */
/* func_801F37EC */
MATCH void Area_PressesEvent(void) {
    switch (g_SaveData.scene_event.step) {
        case 0:
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_SaveData.scene_event.step = 1;
            break;
        case 1:
            if (!g_SysThreads[2].state) {
                g_AreaDrawFlags             = 0;
                g_SaveData.scene_event.step = 2;
            }
            break;
        case 2:
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x41);
            Game_RequestAreaChange(AREA_ID_STEEL_BEACH, 0x170000, 0x190000, AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_GamePrevSelection = 0x58;
            /* The area's event flag word sits 0x50 bytes before g_SceneEventFlags. */
            if (SYS_TestFlag(g_SaveData.scene_event_flags - 0x50, 1) != 0) {
                g_ScriptVars[0] = 0x13;
            } else {
                g_ScriptVars[0] = 0;
            }
            g_SaveData.scene_event.step = 3;
            break;
        case 3:
            if (!g_SysThreads[2].state) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_SaveData.scene_event.step = 4;
            }
            break;
        case 4:
            if (!g_SysThreads[2].state) {
                g_ScriptVars[0]             = 1;
                g_SaveData.scene_event.step = 5;
            }
            break;
        case 5:
            if (g_ScriptVars[0] == 3) {
                u8* flags = &D_801F58C6;

                Area_ContestReset();
                D_801F58C0 = 2;
                D_801F58C3 = 0;
                D_801F58C9 = 0;
                *flags |= 8;
                SELF_SET(&g_Actors[D_801F58D0]);
                Script_Request(2);
                SELF(Actor)->mirror         = 1;
                g_SaveData.scene_event.step = 6;
            }
            break;
        case 6:
            if (D_801F58CC < 0x579) {
                D_801F58C0                  = 0;
                g_SaveData.scene_event.step = 7;
                g_ScriptVars[0]++;
            }
            break;
        case 7:
            if (g_ScriptVars[0] == 6) {
                D_801F58C0                  = 2;
                D_801F58C3                  = 1;
                g_SaveData.scene_event.step = 8;
            }
            break;
        case 8:
            if (D_801F58CA < 0x579) {
                D_801F58C0                  = 0;
                g_SaveData.scene_event.step = 9;
                g_ScriptVars[0]++;
            }
            break;
        case 9:
            if (g_ScriptVars[0] == 9) {
                u8* flags = &D_801F58C6;

                UI_MessageStartArea(0x17);
                g_GameRequest = GAME_REQUEST_MESSAGE;
                *flags |= 4;
                g_SaveData.scene_event.step = 0xA;
            }
            break;
        case 10:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                D_801F58C0 = 2;
                D_801F58C3 = 0;
                D_801F58C9 = 0;
                SELF_SET(&g_Actors[D_801F58D0]);
                Script_Request(2);
                SELF(Actor)->mirror         = 1;
                g_SaveData.scene_event.step = 0xB;
            }
            break;
        case 11:
            if (abs(D_801F58CA - D_801F58CC) >= 0x97) {
                g_SaveData.scene_event.step = 0xC;
                g_ScriptVars[0]++;
            }
            break;
        case 12:
            if (D_801F58CC < 0x47F) {
                D_801F58C0                  = 0;
                g_SaveData.scene_event.step = 0xD;
                g_ScriptVars[0]++;
            }
            break;
        case 13:
            if (g_ScriptVars[0] == 0xC) {
                Area_ContestReset();
                g_SaveData.scene_event.step = 0xE;
            }
            break;
        case 15: {
            u16* timer = &g_SaveData.scene_event_timer;

            if (TIMER_EXPIRED(*timer)) {
                g_SaveData.scene_event.step = 4;
            }
        } break;
        case 20:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Area_ContestReset();
                D_801F58C0 = 2;
                D_801F58C3 = 0;
                D_801F58C4 = 0x78;
                SELF_SET(&g_Actors[D_801F58D0]);
                Script_Request(2);
                SELF(Actor)->mirror = 1;
                SELF_SET(&g_Actors[D_801F58D1]);
                Script_Request(2);
                SELF(Actor)->mirror = 0;
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                g_SaveData.scene_event.step = 0x15;
            }
            break;
        case 21:
            Area_ContestRunPhase();
            break;
        case 30:
            g_Actors[D_801F58D0].script_cursor += 1;
            g_Game.members[0].u.field.slide_counter += 1;
            g_SaveData.scene_event.step = 0x1F;
            break;
        case 31:
            if (g_ScriptVars[0] == 0x1A) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                SND_StartDecrescendo(g_SelectionSepSlots[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE],
                                     g_SelectionSequences[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE],
                                     BGM_CUE_LEVEL_DEFAULT, 0x20);
                g_SaveData.scene_event.step = 0x20;
            }
            break;
        case 32:
            if (!g_SysThreads[2].state) {
                g_AreaDrawFlags = 0;
                SND_SeqStop(g_SelectionSepSlots[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE],
                            g_SelectionSequences[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE]);
                SND_XAStartStream(6, 1);
                UI_MessageStartArea(0x1B);
                g_GameRequest               = GAME_REQUEST_MESSAGE;
                g_SaveData.scene_event.step = 0x21;
            }
            break;
        case 33:
            if (g_GameRequest != GAME_REQUEST_MESSAGE && (SND_XAIsIdle() & BYTE_MASK) != 0) {
                g_SaveData.scene_event.step = 0x22;
            }
            break;
        case 34:
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x41);
            Game_RequestAreaChange(AREA_ID_STEEL_BEACH, 0x198000, 0x1B8000, AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            g_SaveData.scene_event.step = 0x23;
            break;
        case 35:
            if (!g_SysThreads[2].state) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_ScriptVars[0] = 1;
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
        default:
            break;
    }
    if ((u8)(g_SaveData.scene_event.step - 6) < 9) {
        Area_ContestRunPhase();
    }
}

/* func_801F3F68 */
MATCH static s32 Area_TestStepTrigger(s32 entry_x, s32 entry_y) {
    if (!SYS_TestFlag(&D_80144ED8, 2) && entry_x <= TO_COORD(27) && FIX_INT(entry_y) >= 56 && FIX_INT(entry_y) <= 59) {
        Game_SetScriptActive();
        g_ScriptVars[3] = 10;
        return 1;
    }
    return 0;
}

/* func_801F3FF4 */
MATCH static void Area_StartGeneFoundEvent(void) {
    Scene_StartEvent(0x2C, 0);
    g_SaveData.scene_event.selection = 0xC;
}

/* func_801F4034 */
MATCH static void Area_ContestReset(void) {
    D_801F58C0 = 0;
    D_801F58C6 = 0;
    D_801F58C7 = 0;
    D_801F58C8 = 0;
    D_801F58D2 = 0;
    D_801F58D3 = 0;
    D_801F58CC = 0x5DC;
    D_801F58CA = 0x5DC;
}

/* func_801F4080 */
MATCH static void Area_ContestRunPhase(void) {
    D_801F5820[D_801F58C0]();
    Area_ContestDrawCounters();
}

/* func_801F40C4 */
MATCH void Area_DoNothing(void) {
}

/* func_801F40CC */
MATCH void Area_DealPhase(void) {
    u8* state;
    u8  index;
    u8  step;
    u8  seq;
    u8  count;
    s32 result;

    state = &D_801F58C3;
    index = state[0];
    if (D_801F58CA < 0x1F5) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        if (D_801F5890[index][2] != 0) {
            SELF_SET(&g_Actors[D_801F58D1]);
            Script_Request(D_801F5890[index][2]);
            SELF(Actor)->mirror = 0;
        }
        result = 4;
    } else {
        D_801F58C7 = 0;
        D_801F58C8 = 0;
        D_801F58C9 = D_801F5870[RANDOM_MASK(0xF)];
        /* FAKE: cse folds the constant base into absolute symbol loads. */
        FAKE_OPAQUE(state);
        state[0x10] += 1;
        if (state[0x10] >= D_801F5858[state[0xF]].count) {
            state[0xF]  = D_801F5880[RANDOM_MASK(0xF)];
            state[0x10] = 0;
        }
        seq        = state[0xF];
        count      = state[0x10];
        step       = D_801F5858[seq].steps[count * 2] - 1;
        state[0]   = step;
        D_801F58C4 = D_801F5858[seq].steps[count * 2 + 1];
        if (D_801F5890[index][step] != 0) {
            SELF_SET(&g_Actors[D_801F58D1]);
            Script_Request(D_801F5890[index][step]);
            SELF(Actor)->mirror = 0;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        result = 2;
    }
    D_801F58C0 = result;
}

/* func_801F42F0 */
MATCH void Area_ContestPhasePlay(void) {
    u16* timer;

    switch (D_801F58C3) {
        case 2:
            Area_ContestPartnerPress();
        case 1:
            Area_ContestPlayerPress();
            break;

        case 0:
            Area_ContestPartnerPress();
        default:
            func_801F47BC();
            break;
    }

    timer = &D_801F58C4;
    *timer -= 1;
    if (*timer == 0) {
        if (!(D_801F58C6 & 0x8)) {
            D_801F58C0 = 1;
        } else {
            *timer = 10000;
        }
    }

    if (!(D_801F58C6 & 0x8)) {
        if (D_801F58C7 >= 4 || D_801F58C8 >= 0x1F || abs(D_801F58CA - D_801F58CC) >= 0xC9) {
            D_801F58C0 = 3;
        }
    }
}

/* func_801F443C */
MATCH void Area_ContestPhaseMissed(void) {
    SYS_SetFlag((u8*)&D_80144ED8, 1U);
    g_SaveData.scene_event.step = 0x1E;
}

/* Clears event flag 0x41 and, in scenario 10, starts the area's party transition. */
/* func_801F4470 */
MATCH void Area_ContestPhaseReached(void) {
    u8* actor_id;

    SYS_ClearFlag(g_SaveData.scene_event_flags, 0x41);
    if (g_ScenarioState.scenario_id == SCENARIO_JUNK_TOWN) {
        SYS_SetFlag(g_SaveData.scene_event_flags - 0x50, 0);
        actor_id                          = &D_801F58D1;
        g_Actors[*actor_id].script_index  = 4;
        g_Actors[*actor_id].script_cursor = 0;
        FAKE_BARRIER(); /* FAKE: keeps the second actor's id load below the first actor's halfword store. */
        g_Actors[D_801F58D0].script_index  = 5;
        g_Actors[D_801F58D0].script_cursor = 0;
        g_SaveData.scene_event.mode        = 0;
        g_SaveData.scene_event.step        = 0;
        g_ScenarioState.step               = 5;
        g_ScenarioState.sub_step           = 0;
        Scene_SetupParty(5);
        g_ScriptVars[0] = 30;
    }
}

/* On a hit in the D_801F58A0 timing row: plays the sound, lowers the opponent gauge by 4 or 5 and steps its two actors. */
/* func_801F45A8 */
MATCH static void Area_ContestPartnerPress(void) {
    Actor* actor;

    if (D_801F58A0[D_801F58C9][D_801F58C4 % 15] != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        g_Area075OpponentGauge[0] = D_801F58CC - (RANDOM_MOD(2) + 4);
        g_SpawnedActors[D_801F58CE[0]].vx -= 1;
        actor = &g_Actors[D_801F58CE[2]];
        SELF_SET(actor);
        actor->anim_delay = 1;
        Script_AnimStepLoop();
    }
}

/* func_801F46D4 */
MATCH static void Area_ContestPlayerPress(void) {
    u16* timer;
    u8*  counter;

    if (g_PadStates[0].pressed & PADRdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        timer = &D_801F58CA;
        *timer -= RANDOM_MOD(2) + 4;
        g_SpawnedActors[D_801F58CE[1]].vx -= 1;
        SELF_SET(&g_Game);
        g_Game.members[0].anim_delay = 1;
        Script_AnimStepLoop();
        D_801F58C8 = 0;
    } else {
        counter = &D_801F58C8;
        *counter += 1;
    }
}

MATCH static void func_801F47BC(void) {
    if ((D_801F58C6 & 0x8) != 0) {
        return;
    }
    if ((g_PadStates[0].pressed & PADRdown) == 0) {
        return;
    }
    g_SpawnedActors[D_801F58CE[1]].vx -= 1;
    SELF_SET(&g_Game);
    g_Game.members[0].anim_delay = 1;
    Script_AnimStepLoop();
    D_801F58C7 += 1;
}

/* Draws the two counter panels, D_801F58CA and D_801F58CC as two-digit pairs, blinking while bit 2 of D_801F58C6 is set and skipped while bit 0 is. */
/* func_801F4874 */
MATCH static void Area_ContestDrawCounters(void) {
    u8  shown;
    u8  blink;
    u8* buffer;
    u8* separator;
    u8  tens;
    u8  ones;

    if (D_801F58C6 & 4) {
        shown = (g_FrameCount & 0xC) != 0;
    } else {
        shown = 1;
    }
    blink = (abs(D_801F58CA - D_801F58CC) >= 0x97) << 1;
    if ((D_801F58C6 & 1) == 0) {
        tens = D_801F58CA / 100;
        ones = D_801F58CA % 100;
        UI_WindowDrawPanel(0x18, 0x20, 0x54, 0x11, 0);
        buffer = g_UITextFormatBuffer;
        sprintf((char*)buffer, (char*)g_AreaContestDistanceFormat, (u8)tens, (u8)ones);
        separator  = &g_UITextFormatBuffer[2];
        *separator = 0x3E;
        if (shown) {
            UI_TextDraw(0x2A, 0x22, blink, 6, buffer);
        }
        tens = D_801F58CC / 100;
        ones = D_801F58CC % 100;
        UI_WindowDrawPanel(0x90, 0x20, 0x54, 0x11, 0);
        sprintf((char*)buffer, (char*)g_AreaContestDistanceFormat, (u8)tens, (u8)ones);
        separator  = &g_UITextFormatBuffer[2];
        *separator = 0x3E;
        if (shown) {
            UI_TextDraw(0xA2, 0x22, blink, 6, buffer);
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_WindowDrawPanel.inc.c"

/* func_801F4FCC */
MATCH void Area_DoNothing_801F4FCC(void) {
}

/* D_801F4FD4 */
Callback g_AreaModeHandlers[] = {
    func_801F2CE4,
    func_801F2D88,
    func_801F2DD8,
};

/* D_801F2C94 */
const u8 g_AreaContestDistanceFormat[12] = {
    0x25, 0x30, 0x32, 0x64, 0x2E, 0x25, 0x30, 0x32, 0x64, 0x4D, 0x00, 0xEF,
};
