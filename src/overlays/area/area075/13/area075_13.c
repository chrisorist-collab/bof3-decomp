#include "area075_13.h"

/* area075: one source file; the bytes show no boundary inside this image. */

static void Area_RopeEffectDraw(s32 phase, s32 semi_trans);
static void Area_ContestReset(void);
static void Area_ContestRunPhase(void);
static void Area_ContestDrawCounters(void);
static void UI_WindowDrawPanel(s16 x, s16 y, s16 width, s16 height, u8 mode);

/* func_801F2CA0 */
#include "overlays/area/shared/Area_RunMode.inc.c"

/* func_801F2CE4 */
MATCH void Area_RopeEffectInit(void) {
    g_Area075Contest.f.slots[SELF(Actor)->param.value] = SELF(SpawnedActor) - g_SpawnedActors;
    SELF(Actor)->counter                               = 0x80;
    SELF(Actor)->vel.x                                 = 0;
    SELF(Actor)->vars[3]                               = 0x1E;
    SELF(Actor)->tint.delta.r                          = -0x80;
    SELF(Actor)->header.mode += 1;
}

/* func_801F2D88 */
MATCH static void Area_RopeEffectUpdate(void) {
    SELF(Actor)->counter = SELF(Actor)->counter + SELF(Actor)->vel.x;
    SELF(Actor)->vel.x   = 0;
    Area_RopeEffectDraw(SELF(Actor)->vars[3], 0);
}

/* func_801F2DD8 */
MATCH static void Area_RopeEffectFadeOut(void) {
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
    Area_RopeEffectDraw(SELF(Actor)->vars[3], 1);
}

/* The target cell's projected quad and the texture window it is cut from. */
/* func_801F2E64 */
MATCH static void Area_RopeEffectDraw(s32 phase, s32 semi_trans) {
    POLY_FT4* prim;
    s16*      rect;
    s16*      next;
    s32       corner[AREA075_CORNER_AXES];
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

/* func_801F317C */
MATCH void Area_SetupPartyLeader(void) {
    Scene_SetupParty(0);
}

/* func_801F319C */
MATCH void Area_StartEvent30(void) {
    Scene_StartEvent(0x1E, 0);
}

/* func_801F31D0 */
MATCH void Area_MarkActorSlot(void) {
    g_Area075Contest.f.foreman_actor = g_CurrentActor - g_Actors;
}

/* func_801F321C */
MATCH void Area_MarkPartnerActor(void) {
    g_Area075Contest.f.partner_actor = g_CurrentActor - g_Actors;
}

/* func_801F3268 */
MATCH void Area_ShowSlotEffects(void) {
    g_SpawnedActors[g_Area075Contest.f.slots[0]].header.mode = 2;
    g_SpawnedActors[g_Area075Contest.f.slots[1]].header.mode = 2;
}

/* func_801F32C8 */
MATCH void Area_StartForemanCutscene(void) {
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
            Actor_SpawnFromRecord(g_SteelShoreScrapActorSpawns[i]);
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
static void Area_ContestCheckWrongPress(void);

/* func_801F3414 */
MATCH void Area_DebrisInitRise(void) {
    SELF(Actor)->vel.z    = g_SteelShoreScrapRiseSpeeds[SELF(Actor)->param.value];
    SELF(Actor)->rotation = 3;
    SELF(Actor)->vars[1]  = 1;
    g_ScriptState->cursor -= 2;
}

/* func_801F346C */
MATCH void Area_DebrisFadeAndMove(void) {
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

/* func_801F3530 */
MATCH void Area_ScrollBothRopes(void) {
    s32 step = !(g_FrameCount & 0x3);

    g_SpawnedActors[g_Area075Contest.f.slots[0]].vx -= step;
    g_SpawnedActors[g_Area075Contest.f.slots[1]].vx -= step;
    if (g_ScriptVars[0] < 0x20) {
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F35F4 */
MATCH void Area_RunContestPhase(void) {
    SYS_DISPATCH_BYTE(g_SteelShoreContestPhaseHandlers, SELF(Actor)->vars[1]);
}

/* func_801F3638 */
MATCH void Area_PlayAreaSE0AndHold(void) {
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 0));
    g_ScriptState->cursor -= 2;
    SELF(Actor)->vars[1] = 1;
}

/* func_801F3680 */
MATCH void Area_TrackScrollYWhileBusy(void) {
    if (g_GameRequest != GAME_REQUEST_IDLE) {
        SELF(Actor)->pos.y.fixed = g_AreaScrollTargetY;
        g_ScriptState->cursor -= 2;
    } else {
        SELF(Actor)->vars[1] = 0;
    }
}

/* func_801F36DC */
MATCH void Area_TrackScrollYUntilAreaChange(void) {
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
        g_SaveData.scene_event_timer = 30;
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
                u8* flags = &g_Area075Contest.f.flags;

                Area_ContestReset();
                g_Area075Contest.f.phase       = 2;
                g_Area075Contest.f.pose        = 0;
                g_Area075Contest.f.pattern_row = 0;
                *flags |= 8;
                SELF_SET(&g_Actors[g_Area075Contest.f.partner_actor]);
                Script_Request(2);
                SELF(Actor)->mirror         = 1;
                g_SaveData.scene_event.step = 6;
            }
            break;
        case 6:
            if (g_Area075Contest.f.opponent_dist[0] < 0x579) {
                g_Area075Contest.f.phase    = 0;
                g_SaveData.scene_event.step = 7;
                g_ScriptVars[0]++;
            }
            break;
        case 7:
            if (g_ScriptVars[0] == 6) {
                g_Area075Contest.f.phase    = 2;
                g_Area075Contest.f.pose     = 1;
                g_SaveData.scene_event.step = 8;
            }
            break;
        case 8:
            if (g_Area075Contest.f.player_dist < 0x579) {
                g_Area075Contest.f.phase    = 0;
                g_SaveData.scene_event.step = 9;
                g_ScriptVars[0]++;
            }
            break;
        case 9:
            if (g_ScriptVars[0] == 9) {
                u8* flags = &g_Area075Contest.f.flags;

                UI_MessageStartArea(0x17);
                g_GameRequest = GAME_REQUEST_MESSAGE;
                *flags |= 4;
                g_SaveData.scene_event.step = 0xA;
            }
            break;
        case 10:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_Area075Contest.f.phase       = 2;
                g_Area075Contest.f.pose        = 0;
                g_Area075Contest.f.pattern_row = 0;
                SELF_SET(&g_Actors[g_Area075Contest.f.partner_actor]);
                Script_Request(2);
                SELF(Actor)->mirror         = 1;
                g_SaveData.scene_event.step = 0xB;
            }
            break;
        case 11:
            if (abs(g_Area075Contest.f.player_dist - g_Area075Contest.f.opponent_dist[0]) >= 0x97) {
                g_SaveData.scene_event.step = 0xC;
                g_ScriptVars[0]++;
            }
            break;
        case 12:
            if (g_Area075Contest.f.opponent_dist[0] < 0x47F) {
                g_Area075Contest.f.phase    = 0;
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
                g_Area075Contest.f.phase = 2;
                g_Area075Contest.f.pose  = 0;
                g_Area075Contest.f.timer = 120;
                SELF_SET(&g_Actors[g_Area075Contest.f.partner_actor]);
                Script_Request(2);
                SELF(Actor)->mirror = 1;
                SELF_SET(&g_Actors[g_Area075Contest.f.foreman_actor]);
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
            g_Actors[g_Area075Contest.f.partner_actor].script_cursor += 1;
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
    if (!SYS_TestFlag(&g_Scenario10FlagsWord, 2) && entry_x <= TO_COORD(27) && FIX_INT(entry_y) >= 56 &&
        FIX_INT(entry_y) <= 59) {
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
    g_Area075Contest.f.phase            = 0;
    g_Area075Contest.f.flags            = 0;
    g_Area075Contest.f.miss_count       = 0;
    g_Area075Contest.f.idle_frames      = 0;
    g_Area075Contest.f.seq              = 0;
    g_Area075Contest.f.step_index       = 0;
    g_Area075Contest.f.opponent_dist[0] = 0x5DC;
    g_Area075Contest.f.player_dist      = 0x5DC;
}

/* func_801F4080 */
MATCH static void Area_ContestRunPhase(void) {
    g_SteelShoreContestPhaseHandlers[g_Area075Contest.f.phase + 2]();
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

    state = &g_Area075Contest.raw[3];
    index = state[0];
    if (g_Area075PlayerGauge < 0x1F5) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        if (g_SteelShoreContestPoseScripts[index][2] != 0) {
            SELF_SET(&g_Actors[g_Area075Contest.f.foreman_actor]);
            Script_Request(g_SteelShoreContestPoseScripts[index][2]);
            SELF(Actor)->mirror = 0;
        }
        result = 4;
    } else {
        /* FAKE: cse folds miss_count onto state and folds state into absolute symbol loads. */
        FAKE_OPAQUE(state);
        g_Area075Contest.f.miss_count  = 0;
        g_Area075Contest.f.idle_frames = 0;
        g_Area075Contest.f.pattern_row = g_SteelShoreContestPatternPicks[RANDOM_MASK(0xF)];
        state[0x10] += 1;
        if (state[0x10] >= g_AreaContestPoseSequences[state[0xF]].count) {
            state[0xF]  = g_SteelShoreContestSequencePicks[RANDOM_MASK(0xF)];
            state[0x10] = 0;
        }
        seq                      = state[0xF];
        count                    = state[0x10];
        step                     = g_AreaContestPoseSequences[seq].steps[count * 2] - 1;
        state[0]                 = step;
        g_Area075Contest.f.timer = g_AreaContestPoseSequences[seq].steps[count * 2 + 1];
        if (g_SteelShoreContestPoseScripts[index][step] != 0) {
            SELF_SET(&g_Actors[g_Area075Contest.f.foreman_actor]);
            Script_Request(g_SteelShoreContestPoseScripts[index][step]);
            SELF(Actor)->mirror = 0;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        result = 2;
    }
    g_Area075Contest.f.phase = result;
}

/* func_801F42F0 */
MATCH void Area_ContestPhasePlay(void) {
    u16* timer;

    switch (g_Area075Contest.f.pose) {
        case 2:
            Area_ContestPartnerPress();
        case 1:
            Area_ContestPlayerPress();
            break;

        case 0:
            Area_ContestPartnerPress();
        default:
            Area_ContestCheckWrongPress();
            break;
    }

    timer = &g_Area075Contest.f.timer;
    *timer -= 1;
    if (*timer == 0) {
        if (!(g_Area075Contest.f.flags & 0x8)) {
            g_Area075Contest.f.phase = 1;
        } else {
            *timer = 10000;
        }
    }

    if (!(g_Area075Contest.f.flags & 0x8)) {
        if (g_Area075Contest.f.miss_count >= 4 || g_Area075Contest.f.idle_frames >= 31 ||
            abs(g_Area075Contest.f.player_dist - g_Area075Contest.f.opponent_dist[0]) >= 0xC9) {
            g_Area075Contest.f.phase = 3;
        }
    }
}

/* func_801F443C */
MATCH void Area_ContestPhaseMissed(void) {
    SYS_SetFlag((u8*)&g_Scenario10FlagsWord, 1U);
    g_SaveData.scene_event.step = 0x1E;
}

/* Clears event flag 0x41 and, in scenario 10, starts the area's party transition. */
/* func_801F4470 */
MATCH void Area_ContestPhaseReached(void) {
    u8* actor_id;

    SYS_ClearFlag(g_SaveData.scene_event_flags, 0x41);
    if (g_ScenarioState.scenario_id == SCENARIO_JUNK_TOWN) {
        SYS_SetFlag(g_SaveData.scene_event_flags - 0x50, 0);
        actor_id                          = &g_Area075Contest.f.foreman_actor;
        g_Actors[*actor_id].script_index  = 4;
        g_Actors[*actor_id].script_cursor = 0;
        FAKE_BARRIER(); /* FAKE: keeps the second actor's id load below the first actor's halfword store. */
        g_Actors[g_Area075Contest.f.partner_actor].script_index  = 5;
        g_Actors[g_Area075Contest.f.partner_actor].script_cursor = 0;
        g_SaveData.scene_event.mode                              = 0;
        g_SaveData.scene_event.step                              = 0;
        g_ScenarioState.step                                     = 5;
        g_ScenarioState.sub_step                                 = 0;
        Scene_SetupParty(5);
        g_ScriptVars[0] = 30;
    }
}

/* On a hit in the g_AreaContestPressTimings timing row: plays the sound, lowers the opponent gauge by 4 or 5 and steps its two actors. */
/* func_801F45A8 */
MATCH static void Area_ContestPartnerPress(void) {
    Actor* actor;

    if (g_AreaContestPressTimings[g_Area075Contest.f.pattern_row][g_Area075Contest.f.timer % 15] != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        g_Area075Contest.f.opponent_dist[0] = g_Area075Contest.f.opponent_dist[0] - (RANDOM_MOD(2) + 4);
        g_SpawnedActors[g_Area075Contest.f.slots[0]].vx -= 1;
        actor = &g_Actors[g_Area075Contest.f.partner_actor];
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
        timer = &g_Area075Contest.f.player_dist;
        *timer -= RANDOM_MOD(2) + 4;
        g_SpawnedActors[g_Area075Contest.f.slots[1]].vx -= 1;
        SELF_SET(&g_Game);
        g_Game.members[0].anim_delay = 1;
        Script_AnimStepLoop();
        g_Area075Contest.f.idle_frames = 0;
    } else {
        counter = &g_Area075Contest.f.idle_frames;
        *counter += 1;
    }
}

/* func_801F47BC */
MATCH static void Area_ContestCheckWrongPress(void) {
    if ((g_Area075Contest.f.flags & 0x8) != 0) {
        return;
    }
    if ((g_PadStates[0].pressed & PADRdown) == 0) {
        return;
    }
    g_SpawnedActors[g_Area075Contest.f.slots[1]].vx -= 1;
    SELF_SET(&g_Game);
    g_Game.members[0].anim_delay = 1;
    Script_AnimStepLoop();
    g_Area075Contest.f.miss_count += 1;
}

/* Draws the two counter panels, player_dist and opponent_dist as two-digit pairs, blinking while bit 2 of flags is set and skipped while bit 0 is. */
/* func_801F4874 */
MATCH static void Area_ContestDrawCounters(void) {
    u8  shown;
    u8  blink;
    u8* buffer;
    u8* separator;
    u8  tens;
    u8  ones;

    if (g_Area075Contest.f.flags & 4) {
        shown = (g_FrameCount & 0xC) != 0;
    } else {
        shown = 1;
    }
    blink = (abs(g_Area075Contest.f.player_dist - g_Area075Contest.f.opponent_dist[0]) >= 0x97) << 1;
    if ((g_Area075Contest.f.flags & 1) == 0) {
        tens = g_Area075Contest.f.player_dist / 100;
        ones = g_Area075Contest.f.player_dist % 100;
        UI_WindowDrawPanel(24, 32, 84, 17, 0);
        buffer = g_UITextFormatBuffer;
        TEXT_Format(buffer, g_AreaContestDistanceFormat, (u8)tens, (u8)ones);
        separator  = &g_UITextFormatBuffer[2];
        *separator = 0x3E;
        if (shown) {
            UI_TextDraw(42, 34, blink, 6, buffer);
        }
        tens = g_Area075Contest.f.opponent_dist[0] / 100;
        ones = g_Area075Contest.f.opponent_dist[0] % 100;
        UI_WindowDrawPanel(144, 32, 84, 17, 0);
        TEXT_Format(buffer, g_AreaContestDistanceFormat, (u8)tens, (u8)ones);
        separator  = &g_UITextFormatBuffer[2];
        *separator = 0x3E;
        if (shown) {
            UI_TextDraw(162, 34, blink, 6, buffer);
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_WindowDrawPanel.inc.c"

/* func_801F4FCC */
MATCH void Area_ContestDoNothing(void) {
}

/* D_801F4FD4 */
PORT(const)
Callback g_AreaModeHandlers[AREA075_MODE_HANDLER_COUNT] = {
    Area_RopeEffectInit,
    Area_RopeEffectUpdate,
    Area_RopeEffectFadeOut,
};

/* D_801F2C94 */
const u8 g_AreaContestDistanceFormat[AREA075_DISTANCE_FORMAT_SIZE] = {
    0x25, 0x30, 0x32, 0x64, 0x2E, 0x25, 0x30, 0x32, 0x64, 0x4D, 0x00, 0xEF,
};

/* D_801F4FE0 */
static u8 s_SteelShoreExits[AREA075_EXIT_BYTES] ALIGNED(4) = {
    0x02, 0x6B, 0x4B, 0x00, 0x00, 0x38, 0x80, 0x2C, 0x01, 0x04, 0x07, 0x00, 0x39, 0x2B, 0x4B, 0x00,
    0x00, 0x03, 0x80, 0x6C, 0x01, 0x04, 0x03, 0x00, 0x1A, 0x38, 0x56, 0x00, 0x00, 0x41, 0x80, 0x03,
    0x01, 0x04, 0x07, 0x00, 0x1F, 0x6C, 0x58, 0x00, 0x00, 0x1D, 0x00, 0x1E, 0x01, 0x02, 0x04, 0x00};
/* D_801F5010 */
static u8 s_SteelShoreSetupStream[AREA075_SETUP_STREAM_BYTES] ALIGNED(4) = {
    0xF1, 0x0C, 0x41, 0xF4, 0x00, 0xF6, 0x0A, 0xF0, 0x08, 0x00, 0x10, 0x01, 0xDD, 0x00, 0x03, 0x03, 0x00, 0x26, 0x00,
    0x20, 0x06, 0x00, 0x00, 0x18, 0x00, 0x06, 0x10, 0x01, 0xDC, 0x00, 0x03, 0x03, 0x05, 0x1A, 0x00, 0x36, 0x06, 0x00,
    0x00, 0x18, 0x00, 0x07, 0x17, 0x00, 0x0E, 0x00, 0x03, 0x03, 0x00, 0x1D, 0x00, 0x14, 0x06, 0x00, 0x00, 0x18, 0x00,
    0x08, 0x17, 0x01, 0xDB, 0x00, 0x03, 0x03, 0x00, 0x20, 0x00, 0x2D, 0x03, 0x02, 0x00, 0x00, 0x80, 0x01, 0x10, 0x01,
    0xE4, 0x00, 0x03, 0x03, 0x00, 0x17, 0x00, 0x19, 0x06, 0x02, 0x00, 0x08, 0x80, 0x02, 0x10, 0x01, 0xF8, 0x00, 0x03,
    0x03, 0x05, 0x19, 0x05, 0x16, 0x06, 0x02, 0x00, 0x18, 0x80, 0x03, 0xF0, 0x02, 0x02, 0x00, 0x01, 0xEA, 0x00, 0x03,
    0x03, 0x00, 0x14, 0x00, 0x13, 0x04, 0x02, 0x00, 0x08, 0x80, 0x04, 0x0D, 0x00, 0x01, 0xEA, 0x00, 0x03, 0x03, 0x00,
    0x29, 0x00, 0x36, 0x04, 0x02, 0x00, 0x08, 0x80, 0x04, 0x0D, 0x00, 0x01, 0xEA, 0x00, 0x03, 0x03, 0x00, 0x22, 0x00,
    0x22, 0x04, 0x02, 0x00, 0x08, 0x80, 0x04, 0x0D, 0x00, 0x01, 0xEA, 0x00, 0x03, 0x03, 0x00, 0x2A, 0x00, 0x12, 0x04,
    0x02, 0x00, 0x08, 0x80, 0x04, 0x0D, 0x00, 0x01, 0xEA, 0x00, 0x03, 0x03, 0x00, 0x17, 0x00, 0x35, 0x04, 0x02, 0x00,
    0x08, 0x80, 0x04, 0x0D, 0xFE, 0xFE, 0xF0, 0x08, 0x01, 0xF1, 0x02, 0x10, 0xF1, 0x02, 0x0F, 0x05, 0x01, 0xDA, 0x00,
    0x03, 0x03, 0x00, 0x06, 0x00, 0x6A, 0x04, 0x02, 0x00, 0x00, 0x00, 0x02, 0x0B, 0xFD, 0x05, 0x01, 0xDA, 0x00, 0x03,
    0x03, 0x00, 0x06, 0x00, 0x6A, 0x04, 0x02, 0x00, 0x00, 0x00, 0x02, 0x0C, 0xFE, 0xFD, 0x15, 0x01, 0xDA, 0x00, 0x03,
    0x03, 0x00, 0x06, 0x00, 0x6A, 0x06, 0x00, 0x00, 0x00, 0x00, 0x02, 0xFE, 0xFE, 0xF8, 0xF6, 0x0B, 0xF6, 0x0C, 0xF6,
    0x0D, 0xF6, 0x0E, 0xF6, 0x0F, 0xF0, 0x08, 0x00, 0x10, 0x01, 0xDD, 0x00, 0x03, 0x03, 0x00, 0x26, 0x00, 0x20, 0x06,
    0x00, 0x00, 0x18, 0x00, 0x2E, 0x10, 0x01, 0xDC, 0x00, 0x03, 0x03, 0x05, 0x1A, 0x00, 0x36, 0x06, 0x00, 0x00, 0x18,
    0x00, 0x2F, 0x17, 0x00, 0x0E, 0x00, 0x03, 0x03, 0x00, 0x1D, 0x00, 0x14, 0x06, 0x00, 0x00, 0x18, 0x00, 0x30, 0x17,
    0x01, 0xDB, 0x00, 0x03, 0x03, 0x00, 0x20, 0x00, 0x2D, 0x03, 0x02, 0x00, 0x00, 0x00, 0x31, 0x10, 0x01, 0xE4, 0x00,
    0x03, 0x03, 0x00, 0x17, 0x00, 0x19, 0x06, 0x02, 0x00, 0x08, 0x00, 0x32, 0x10, 0x01, 0xF8, 0x00, 0x03, 0x03, 0x05,
    0x19, 0x05, 0x16, 0x06, 0x02, 0x00, 0x18, 0x00, 0x33, 0xFE, 0xF0, 0x08, 0x01, 0x15, 0x01, 0xDA, 0x00, 0x03, 0x03,
    0x00, 0x06, 0x00, 0x6A, 0x06, 0x00, 0x00, 0x00, 0x00, 0x02, 0xFE, 0xF8, 0xF5, 0xF0, 0x08, 0x00, 0x00, 0x01, 0x74,
    0x00, 0x03, 0x03, 0x00, 0x1B, 0x00, 0x38, 0x04, 0x02, 0x00, 0x08, 0x80, 0x00, 0x01, 0xFE, 0xF1, 0x10, 0x0C, 0x00,
    0x02, 0x79, 0x00, 0x03, 0x03, 0x00, 0x16, 0x00, 0x06, 0x04, 0x02, 0x00, 0x48, 0xC0, 0x05, 0x00, 0xFE, 0xFD, 0x00,
    0x01, 0xE4, 0x00, 0x03, 0x03, 0x00, 0x17, 0x00, 0x19, 0x04, 0x02, 0x00, 0x08, 0xFF, 0xFF, 0x02, 0x01, 0x01, 0xF8,
    0x00, 0x03, 0x03, 0x05, 0x19, 0x05, 0x16, 0x04, 0x02, 0x00, 0x38, 0xFF, 0xFF, 0x03, 0xE0, 0x5B, 0x05, 0x1A, 0x00,
    0x17, 0x00, 0xE0, 0x5B, 0x05, 0x1A, 0x00, 0x1C, 0x01, 0x70, 0x01, 0x5D, 0x01, 0x01, 0x05, 0x06, 0x05, 0x19, 0x04,
    0x02, 0x00, 0x88, 0xFF, 0xFF, 0x06, 0x00, 0xFE, 0xF0, 0x08, 0x00, 0x03, 0x01, 0xDA, 0x00, 0x03, 0x03, 0x00, 0x10,
    0x00, 0x26, 0x04, 0x02, 0x00, 0x81, 0x00, 0x00, 0x0E, 0xFE, 0xFF};
/* D_801F521C */
static u8 s_SteelShoreScriptStream[AREA075_SCRIPT_STREAM_BYTES] ALIGNED(4) = {
    0xFF, 0x00, 0x00, 0x00, 0xAC, 0x00, 0xAD, 0x0A, 0xDE, 0x00, 0x5A, 0x0E, 0x00, 0x01, 0x00, 0xAE, 0xAD, 0x00, 0x0E,
    0x00, 0x00, 0x00, 0x0B, 0x00, 0xDE, 0x02, 0x04, 0x13, 0x03, 0x40, 0x01, 0x40, 0x00, 0x0A, 0x00, 0xA1, 0x02, 0xB2,
    0x01, 0x0E, 0x02, 0x00, 0x00, 0xA1, 0x04, 0xB2, 0x01, 0x0E, 0x03, 0x00, 0x00, 0xA1, 0x05, 0xB2, 0x01, 0x0E, 0x06,
    0x00, 0x00, 0xA1, 0x07, 0xB2, 0x01, 0x0E, 0x07, 0x00, 0x00, 0x5F, 0x5F, 0xE3, 0x16, 0xA2, 0x0A, 0x01, 0x50, 0x06,
    0x14, 0x03, 0x40, 0x01, 0x40, 0x02, 0x0A, 0x02, 0x04, 0x14, 0x03, 0x40, 0x00, 0x40, 0x03, 0x0A, 0x03, 0xFF, 0x00,
    0x00, 0xDE, 0x03, 0x04, 0x13, 0x03, 0x40, 0x0A, 0x40, 0x00, 0x0A, 0x00, 0xA1, 0x04, 0x0E, 0x01, 0x01, 0x00, 0x5F,
    0xE3, 0x13, 0x5F, 0xA2, 0xA1, 0x0B, 0xB2, 0x03, 0x0E, 0x03, 0x01, 0x00, 0xFD, 0x5F, 0x5F, 0xEE, 0x0E, 0x01, 0x01,
    0x00, 0x5F, 0xA2, 0x0A, 0x0A, 0xDA, 0xE3, 0x18, 0x0A, 0x01, 0x50, 0x06, 0x14, 0x03, 0x40, 0x01, 0x40, 0x02, 0x0A,
    0x02, 0x04, 0x14, 0x03, 0x40, 0x00, 0x40, 0x03, 0x0A, 0x03, 0xFF, 0xB2, 0x03, 0x0E, 0x03, 0x01, 0x00, 0xFD, 0xA0,
    0x19, 0xFF, 0x00, 0x00, 0x00, 0xE3, 0x1F, 0x91, 0x00, 0x28, 0x9F, 0x0E, 0x0B, 0x00, 0x00, 0xA2, 0xDE, 0x04, 0xA1,
    0x20, 0xE6, 0x0A, 0x00, 0xB2, 0x02, 0x0E, 0x02, 0x01, 0x00, 0xFD, 0x06, 0x20, 0x03, 0x40, 0x00, 0x40, 0x01, 0x0A,
    0x01, 0xEB, 0xA1, 0x28, 0xE6, 0x00, 0x00, 0xC6, 0x9C, 0x9C, 0x9C, 0xA1, 0x1E, 0xDE, 0x0A, 0xB2, 0x04, 0x03, 0x06,
    0x29, 0x03, 0x06, 0x29, 0xB2, 0x04, 0xE3, 0x20, 0xB2, 0x04, 0x03, 0x06, 0x29, 0x03, 0x06, 0x29, 0xB2, 0x00, 0x5F,
    0x5F, 0xA2, 0xB2, 0x04, 0x03, 0x06, 0x29, 0x03, 0x06, 0x29, 0xE8, 0x03, 0xA1, 0x22, 0xB2, 0x04, 0x03, 0x06, 0x29,
    0x03, 0x06, 0x29, 0x03, 0x06, 0x29, 0x03, 0x06, 0x29, 0x02, 0xF2, 0x05, 0xB2, 0x05, 0x03, 0x06, 0x29, 0x03, 0x06,
    0x29, 0x02, 0xFA, 0x04, 0xC6, 0x05, 0x05, 0x05, 0x02, 0xFC, 0x13, 0xA2, 0xA1, 0x28, 0x5A, 0xDA, 0xE6, 0x00, 0x00,
    0xA1, 0x29, 0x91, 0x00, 0x28, 0x9F, 0x58, 0xE3, 0x28, 0xA2, 0xE2, 0x00, 0x29, 0xE8, 0x00, 0xF8, 0x06, 0xFF, 0x00,
    0x00, 0x11, 0xEB, 0xB2, 0x06, 0xDE, 0x07, 0xE6, 0x00, 0x49, 0xEB, 0xDE, 0x07, 0xE6, 0x00, 0x00, 0x00, 0x41, 0xEB,
    0xDE, 0x07, 0xE6, 0x00, 0x00, 0x00, 0xA0, 0x00, 0xA1, 0x0A, 0x91, 0x00, 0x28, 0x9F, 0xE3, 0x01, 0xE2, 0x00, 0x02,
    0x0B, 0x00, 0x00, 0xA0, 0x00, 0xA1, 0x0A, 0x91, 0x00, 0x28, 0x9F, 0xA2, 0xE3, 0x03, 0xA1, 0x0C, 0x94, 0x00, 0x28,
    0x9F, 0xE3, 0x04, 0xA2, 0xFF, 0x00, 0x00, 0x00, 0xDE, 0x08, 0xFF, 0xEB, 0xDE, 0x09, 0x9F, 0xE2, 0xFF, 0xFF, 0xF0,
    0xE6, 0xDE, 0x0B, 0x0A, 0x00, 0xDE, 0x0C, 0x01, 0x40, 0x00, 0x00, 0x00, 0x00};
/* D_801F53B8 */
void* g_SteelShoreScripts[AREA075_SCRIPT_COUNT] ALIGNED(4) = {
    (void*)s_SteelShoreScriptStream,           (void*)(s_SteelShoreScriptStream + 0x4),
    (void*)(s_SteelShoreScriptStream + 0x18),  (void*)(s_SteelShoreScriptStream + 0x60),
    (void*)(s_SteelShoreScriptStream + 0xB0),  (void*)(s_SteelShoreScriptStream + 0xC0),
    (void*)(s_SteelShoreScriptStream + 0xD8),  (void*)(s_SteelShoreScriptStream + 0x130),
    (void*)(s_SteelShoreScriptStream + 0x144), (void*)(s_SteelShoreScriptStream + 0x14C),
    (void*)(s_SteelShoreScriptStream + 0x154), (void*)(s_SteelShoreScriptStream + 0x15C),
    (void*)(s_SteelShoreScriptStream + 0x16C), (void*)(s_SteelShoreScriptStream + 0x184),
    (void*)(s_SteelShoreScriptStream + 0x190)};
/* D_801F53F4 */
u8 g_SteelShoreScript14Stream[AREA075_SCRIPT14_STREAM_BYTES] ALIGNED(4) = {
    0xC3, 0x00, 0x01, 0x01, 0x03, 0x02, 0x80, 0x80, 0x02, 0x03, 0x03, 0x00, 0x03, 0x02, 0x80, 0x80, 0x04, 0x05, 0x06,
    0x00, 0x03, 0x02, 0x80, 0x80, 0x07, 0x08, 0x09, 0x00, 0x03, 0x02, 0x80, 0x80, 0x0A, 0x0B, 0x0B, 0x00, 0x33, 0x02,
    0x80, 0x80, 0x0C, 0x0D, 0x0D, 0x00, 0x03, 0x02, 0x80, 0x80, 0x0E, 0x0F, 0x10, 0x00, 0xC3, 0x11, 0x01, 0x01, 0xC3,
    0x12, 0x01, 0x01, 0xAD, 0x0B, 0xE3, 0x0C, 0xC8, 0x01, 0x82, 0x8C, 0x93, 0x9F, 0xE3, 0x0D, 0xAC, 0x00, 0xF0, 0xEF,
    0xEF, 0x00, 0x00, 0x00, 0xA0, 0x00, 0x62, 0x54, 0xE4, 0x54, 0x58, 0xE3, 0x0F, 0xA2, 0xA1, 0x03, 0x58, 0xE3, 0x10,
    0x8C, 0x93, 0x9F, 0xDE, 0x01, 0xEF, 0x00, 0x00, 0x00, 0xA1, 0x01, 0x8C, 0x93, 0x9F, 0xA2, 0xEF, 0x00, 0x0D, 0x19,
    0x80, 0x1B, 0x80, 0x38, 0x0E, 0x5B, 0x00, 0x01, 0xEE, 0x04, 0x13, 0x03, 0x40, 0x01, 0x40, 0x00, 0x0A, 0x00, 0xA1,
    0x01, 0x8C, 0x92, 0x9F, 0xE3, 0x11, 0xA2, 0x54, 0xE3, 0x12, 0xA2, 0xA1, 0x05, 0xE3, 0x14, 0x8C, 0x94, 0x9F, 0xE3,
    0x15, 0xA2, 0x0A, 0x01, 0x50, 0x06, 0x14, 0x03, 0x40, 0x01, 0x40, 0x02, 0x0A, 0x02, 0x04, 0x14, 0x03, 0x40, 0x00,
    0x40, 0x03, 0x0A, 0x03, 0xFF, 0xA1, 0x19, 0x8C, 0x93, 0x9F, 0xA2, 0xFF, 0x00, 0x0D, 0x19, 0x00, 0x1E, 0x80, 0x18,
    0x04, 0x13, 0x03, 0x40, 0x01, 0x40, 0x00, 0x0A, 0x00, 0xA1, 0x08, 0x62, 0x54, 0xE4, 0x54, 0xA2, 0xA1, 0x0A, 0x8C,
    0x94, 0x9F, 0x0A, 0x01, 0x50, 0x06, 0x14, 0x03, 0x40, 0x01, 0x40, 0x02, 0x0A, 0x02, 0x04, 0x14, 0x03, 0x40, 0x00,
    0x40, 0x03, 0x0A, 0x03, 0xFF, 0x00, 0x00, 0x00, 0x0D, 0x1B, 0x00, 0x1E, 0x80, 0x18, 0x04, 0x13, 0x03, 0x40, 0x01,
    0x40, 0x00, 0x0A, 0x00, 0xA1, 0x08, 0x62, 0x54, 0xE4, 0x54, 0xA1, 0x0A, 0x8C, 0x94, 0x9F, 0x0A, 0x01, 0x50, 0x06,
    0x14, 0x03, 0x40, 0x01, 0x40, 0x02, 0x0A, 0x02, 0x04, 0x14, 0x03, 0x40, 0x00, 0x40, 0x03, 0x0A, 0x03, 0xFF, 0x0D,
    0x19, 0x80, 0x1B, 0x80, 0x18, 0xA1, 0x01, 0xDA, 0xE3, 0x1C, 0xA2, 0xA1, 0x00, 0xEF, 0x00, 0x0D, 0x19, 0x00, 0x1E,
    0x80, 0x18, 0xA1, 0x02, 0x8C, 0x94, 0x9F, 0xA0, 0x00, 0xEF, 0x00, 0x00, 0x0D, 0x1B, 0x00, 0x1E, 0x80, 0x18, 0xA1,
    0x02, 0x8C, 0x94, 0x9F, 0xEF, 0x62, 0x54, 0xE4, 0x54, 0xDE, 0x01, 0xFF, 0x00, 0xFF, 0x00, 0x00, 0x00, 0x0E, 0x5B,
    0x00, 0x01, 0xA1, 0x20, 0x48, 0xE4, 0xA1, 0x21, 0xE3, 0x21, 0xA1, 0x23, 0xD9, 0x9B, 0x00, 0x2D, 0x9F, 0xA2, 0xFF,
    0x00, 0x00, 0x00, 0xA1, 0x20, 0x48, 0xE4, 0xFF, 0x00, 0x00, 0x00, 0x0D, 0x19, 0x80, 0x18, 0x80, 0x18, 0xDE, 0x05,
    0xDA, 0xE3, 0x26, 0x0E, 0x25, 0x00, 0x00, 0x52, 0x0E, 0x01, 0x00, 0x00, 0x52, 0x0E, 0x2D, 0x00, 0x00, 0x52, 0x0E,
    0x01, 0x00, 0x00, 0x52, 0x02, 0xEC, 0x01, 0xE3, 0x27, 0xA2, 0xA1, 0x2B, 0xE4, 0xC8, 0x05, 0x82, 0x0E, 0x21, 0x00,
    0x00, 0x52, 0x0E, 0x05, 0x00, 0x00, 0x52, 0xA0, 0x00, 0xD8, 0x0D, 0x19, 0x00, 0x1A, 0x00, 0x18, 0xA1, 0x2A, 0x0E,
    0x1D, 0x00, 0x00, 0x52, 0x0E, 0x01, 0x00, 0x00, 0x52, 0x02, 0xF6, 0x01, 0xA2, 0xA1, 0x00, 0xEF, 0x00, 0x00, 0x00,
    0x0D, 0x1B, 0x00, 0x1A, 0x00, 0x18, 0xA1, 0x2A, 0x0E, 0x1D, 0x00, 0x00, 0x52, 0x0E, 0x01, 0x00, 0x00, 0x52, 0x02,
    0xF6, 0x01, 0xA1, 0x00, 0xEF, 0xA0, 0x0A, 0xA1, 0x00, 0x8C, 0x93, 0x9F, 0xEF, 0xA0, 0x0A, 0xA1, 0x0B, 0xC8, 0x01,
    0x82, 0xD9, 0x62, 0x52, 0xE4, 0x52, 0x02, 0xFC, 0x01, 0xA2, 0xA1, 0x0D, 0x62, 0x52, 0xE4, 0x52, 0xC8, 0x07, 0x02,
    0xA2, 0x4A, 0xFF};
/* D_801F55F8 */
u8* g_SteelShoreScripts14[AREA075_SCRIPT14_COUNT] = {
    (u8*)g_SteelShoreScript14Stream,         (u8*)g_SteelShoreScript14Stream + 0x4,
    (u8*)g_SteelShoreScript14Stream + 0xC,   (u8*)g_SteelShoreScript14Stream + 0x14,
    (u8*)g_SteelShoreScript14Stream + 0x1C,  (u8*)g_SteelShoreScript14Stream + 0x24,
    (u8*)g_SteelShoreScript14Stream + 0x2C,  (u8*)g_SteelShoreScript14Stream + 0x34,
    (u8*)g_SteelShoreScript14Stream + 0x38,  (u8*)g_SteelShoreScript14Stream + 0x3C,
    (u8*)g_SteelShoreScript14Stream + 0x4C,  (u8*)g_SteelShoreScript14Stream + 0x50,
    (u8*)g_SteelShoreScript14Stream + 0x68,  (u8*)g_SteelShoreScript14Stream + 0x70,
    (u8*)g_SteelShoreScript14Stream + 0xB8,  (u8*)g_SteelShoreScript14Stream + 0xEC,
    (u8*)g_SteelShoreScript14Stream + 0x11C, (u8*)g_SteelShoreScript14Stream + 0x12C,
    (u8*)g_SteelShoreScript14Stream + 0x13C, (u8*)g_SteelShoreScript14Stream + 0x148,
    (u8*)g_SteelShoreScript14Stream + 0x150, (u8*)g_SteelShoreScript14Stream + 0x154,
    (u8*)g_SteelShoreScript14Stream + 0x16C, (u8*)g_SteelShoreScript14Stream + 0x174,
    (u8*)g_SteelShoreScript14Stream + 0x1AC, (u8*)g_SteelShoreScript14Stream + 0x1C8,
    (u8*)g_SteelShoreScript14Stream + 0x1E0, (u8*)g_SteelShoreScript14Stream + 0x1E8};
/* D_801F5668 */
u8  g_SteelShoreCameraScript0[AREA075_CAMERA_SCRIPT_BYTES] ALIGNED(4) = {0xE8, 0x02, 0xA1, 0x1F, 0xF2, 0x07, 0x10,
                                                                         0xA2, 0xA1, 0x21, 0xE8, 0x03, 0xF2, 0x03,
                                                                         0x1E, 0xA2, 0xEF, 0x00, 0x00, 0x00};
/* D_801F567C */
u8* g_SteelShoreCameraScripts[AREA075_CAMERA_SCRIPT_COUNT]            = {(u8*)g_SteelShoreCameraScript0};
/* D_801F5680 */
u8  g_SteelShoreSetupChains[AREA075_SETUP_CHAINS_BYTES] ALIGNED(4)    = {
    0xF0, 0x00, 0x0A, 0xF1, 0x02, 0x02, 0xD0, 0x00, 0x00, 0x05, 0xFD, 0xD0, 0x00, 0x00, 0x2B, 0xFE, 0xFD, 0xD0, 0x00,
    0x00, 0x2D, 0xFE, 0xFF, 0x00, 0xF1, 0x02, 0x02, 0xD0, 0x00, 0x00, 0x09, 0xFD, 0xD0, 0x00, 0x00, 0x2C, 0xFE, 0xFF,
    0x00, 0x00, 0xF1, 0x02, 0x02, 0xD0, 0x00, 0x00, 0x0A, 0xFD, 0xD0, 0x00, 0x00, 0x2A, 0xFE, 0xFF, 0x00, 0x00, 0xF9,
    0x0A, 0xF1, 0x02, 0x02, 0xF1, 0x02, 0x01, 0xF1, 0x0B, 0x02, 0xD0, 0x00, 0x00, 0x0B, 0xFD, 0xD0, 0x00, 0x00, 0x0E,
    0xD0, 0x08, 0x80, 0x00, 0xFE, 0xFD, 0xF1, 0x0B, 0x02, 0xD0, 0x00, 0x00, 0x1D, 0xFD, 0xD0, 0x00, 0x00, 0x1E, 0xD0,
    0x08, 0x80, 0x01, 0xFE, 0xFE, 0xFD, 0xD0, 0x00, 0x00, 0x29, 0xFE, 0xFF, 0x00, 0xD0, 0x00, 0xFF, 0xFF, 0xD0, 0x08,
    0x80, 0x05, 0xFF, 0x00, 0x00, 0x00, 0xF1, 0x0B, 0x07, 0xF1, 0x0B, 0x00, 0xD0, 0x00, 0x20, 0xF8, 0xFD, 0xD0, 0x00,
    0x20, 0xF9, 0xD0, 0x08, 0x80, 0x29, 0xFE, 0xFD, 0xD0, 0x00, 0x20, 0xF9, 0xD0, 0x08, 0x80, 0x29, 0xFE, 0xFF, 0x00};
/* D_801F5718 */
u8* g_SteelShoreSetupLists[AREA075_SETUP_LIST_COUNT] = {
    (u8*)g_SteelShoreSetupChains,        (u8*)g_SteelShoreSetupChains + 0x18, (u8*)g_SteelShoreSetupChains + 0x28,
    (u8*)g_SteelShoreSetupChains + 0x38, (u8*)g_SteelShoreSetupChains + 0x6C, (u8*)g_SteelShoreSetupChains + 0x78};
/* D_801F5730 */
PORT(const)
Callback g_SteelShoreSteps[AREA075_STEP_COUNT] ALIGNED(4) = {
    (Callback)Area_AnswerForemanStartTest, (Callback)Area_AnswerForemanReady,
    (Callback)Area_SetupPartyLeader,       (Callback)Area_StartEvent30,
    (Callback)Area_MarkActorSlot,          (Callback)Area_MarkPartnerActor,
    (Callback)Area_ShowSlotEffects,        (Callback)Area_StartForemanCutscene,
    (Callback)Area_SpawnFiveActors,        (Callback)Area_RunSubStep};
/* D_801F5758 */
PORT(const)
Callback g_SteelShorePartAreaScripts[AREA075_PART_SCRIPT_COUNT] ALIGNED(4) = {(Callback)Scene_SelectPickupScript,
                                                                              (Callback)Scene_SpawnPartsWindows};
/* D_801F5760 */
PORT(const)
Callback g_SteelShoreContestAreaScripts[AREA075_CONTEST_SCRIPT_COUNT] ALIGNED(4) = {
    (Callback)Area_ScrollBothRopes, (Callback)Area_RunContestPhase, (Callback)Area_TrackScrollYUntilAreaChange};
/* D_801F576C */
AreaLoad g_AreaLoad = {
    s_SteelShoreSetupStream,
    g_SteelShoreSetupLists,
    g_SteelShoreSteps,
    NULL,
    g_SteelShoreScripts,
    g_SteelShoreScripts14,
    &g_SteelShoreScripts14[9],
    g_SteelShoreCameraScripts,
    s_SteelShoreExits,
    NULL,
    NULL,
    NULL,
    3,
    0,
    0,
    0,
    g_SteelShoreSteps,
    NULL,
    &g_SteelShoreSteps[2],
    Area_ContestDoNothing,
};
/* D_801F57B0 */
u8 g_SteelShoreScrapActorSpawns[AREA075_SCRAP_SPAWN_COUNT][AREA075_SCRAP_SPAWN_BYTES] ALIGNED(4) = {
    {0x00, 0x00, 0x67, 0x81, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00, 0x04, 0x03, 0x00, 0x89, 0xFF, 0xFF, 0x08},
    {0x00, 0x00, 0x67, 0x81, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00, 0x04, 0x03, 0x00, 0x89, 0xFF, 0xFF, 0x09},
    {0x00, 0x00, 0x67, 0x81, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00, 0x04, 0x03, 0x00, 0x89, 0xFF, 0xFF, 0x0A},
    {0x00, 0x00, 0x67, 0x81, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00, 0x04, 0x03, 0x00, 0x89, 0xFF, 0xFF, 0x08},
    {0x00, 0x00, 0x67, 0x81, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00, 0x04, 0x03, 0x00, 0x89, 0xFF, 0xFF, 0x0A}
};
/* D_801F5808 */
PORT(const)
Callback g_AreaSubStepHandlers[AREA075_SUB_STEP_COUNT] ALIGNED(4)   = {(Callback)Area_DebrisInitRise,
                                                                       (Callback)Area_DebrisFadeAndMove};
/* D_801F5810 */
u8 g_SteelShoreScrapRiseSpeeds[AREA075_RISE_SPEED_COUNT] ALIGNED(4) = {0x12, 0x12, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801F5818 */
PORT(const)
Callback g_SteelShoreContestPhaseHandlers[AREA075_CONTEST_PHASE_COUNT] ALIGNED(4) = {
    (Callback)Area_PlayAreaSE0AndHold, (Callback)Area_TrackScrollYWhileBusy, (Callback)Area_DoNothing,
    (Callback)Area_DealPhase,          (Callback)Area_ContestPhasePlay,      (Callback)Area_ContestPhaseMissed,
    (Callback)Area_ContestPhaseReached};
/* D_801F5834 */
u8 g_SteelShoreContestPoseSteps[AREA075_POSE_STEPS_BYTES] ALIGNED(4) = {
    0x01, 0x78, 0x04, 0x1E, 0x02, 0x78, 0x04, 0x1E, 0x02, 0x78, 0x04, 0x1E, 0x01, 0xF0, 0x04, 0x10, 0x02, 0x50,
    0x04, 0x1E, 0x03, 0x78, 0x04, 0x10, 0x01, 0x50, 0x04, 0x10, 0x01, 0x50, 0x04, 0x10, 0x02, 0x78, 0x04, 0x1E};
/* D_801F5858 */
Area075PoseSequence g_AreaContestPoseSequences[AREA075_POSE_SEQ_COUNT] ALIGNED(4) = {
    {g_SteelShoreContestPoseSteps,        4, {0, 0, 0}},
    {g_SteelShoreContestPoseSteps + 0x08, 8, {0, 0, 0}},
    {g_SteelShoreContestPoseSteps + 0x18, 6, {0, 0, 0}}
};
/* D_801F5870 */
u8 g_SteelShoreContestPatternPicks[AREA075_PATTERN_PICK_COUNT] = {
    0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x01, 0x01, 0x00,
};
/* D_801F5880 */
u8 g_SteelShoreContestSequencePicks[AREA075_PATTERN_PICK_COUNT] = {
    0x00, 0x01, 0x01, 0x02, 0x00, 0x01, 0x02, 0x01, 0x00, 0x02, 0x00, 0x01, 0x00, 0x02, 0x01, 0x01,
};
/* D_801F5890 */
u8 g_SteelShoreContestPoseScripts[AREA075_POSE_SCRIPT_DIM][AREA075_POSE_SCRIPT_DIM] = {
    {0x00, 0x00, 0x04, 0x03},
    {0x00, 0x00, 0x08, 0x07},
    {0x09, 0x05, 0x00, 0x0B},
    {0x02, 0x06, 0x0A, 0x00},
};
/* D_801F58A0 */
u8 g_AreaContestPressTimings[AREA075_PRESS_TIMING_ROWS][AREA075_PRESS_TIMING_COLS] = {
    {0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00},
};
/* D_801F58C0 */
Area075ContestState g_Area075Contest ALIGNED(4) = {{0}};
