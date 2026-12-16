/* area075: one source file; the bytes show no boundary inside this image. */
#include "area075_13.h"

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
