/* area191: one source file; the bytes show no boundary inside this image. */
#include "area191_13.h"

#define AREA191_BUFFER_BYTES        8
#define AREA191_EXITS_BYTES         24
#define AREA191_UNK_2_C_BYTES       8
#define AREA191_SETUP_STREAM_BYTES  408
#define AREA191_SCRIPT_0_BYTES      4
#define AREA191_SCRIPT_1_BYTES      16
#define AREA191_SCRIPT_2_BYTES      8
#define AREA191_SCRIPT_3_BYTES      4
#define AREA191_SCRIPT_4_BYTES      56
#define AREA191_SCRIPT_5_BYTES      12
#define AREA191_SCRIPT_6_BYTES      32
#define AREA191_SCRIPT_7_BYTES      60
#define AREA191_SCRIPT_8_BYTES      56
#define AREA191_SCRIPT_9_BYTES      32
#define AREA191_SCRIPT_10_BYTES     28
#define AREA191_SCRIPTS_COUNT       11
#define AREA191_SCRIPT_14_0_BYTES   4
#define AREA191_SCRIPT_14_1_BYTES   4
#define AREA191_SCRIPT_14_2_BYTES   4
#define AREA191_SCRIPT_14_3_BYTES   4
#define AREA191_SCRIPT_14_4_BYTES   4
#define AREA191_SCRIPT_14_5_BYTES   4
#define AREA191_SCRIPT_14_6_BYTES   8
#define AREA191_SCRIPT_14_7_BYTES   88
#define AREA191_SCRIPT_14_8_BYTES   84
#define AREA191_SCRIPT_14_9_BYTES   24
#define AREA191_SCRIPT_14_10_BYTES  44
#define AREA191_SCRIPT_14_11_BYTES  28
#define AREA191_SCRIPT_14_12_BYTES  12
#define AREA191_SCRIPTS_14_COUNT    13
#define AREA191_SETUP_CHAIN_0_BYTES 12
#define AREA191_SETUP_CHAIN_1_BYTES 12
#define AREA191_SETUP_CHAIN_2_BYTES 12
#define AREA191_SETUP_CHAIN_3_BYTES 12
#define AREA191_SETUP_CHAIN_4_BYTES 12
#define AREA191_SETUP_CHAIN_5_BYTES 24
#define AREA191_SETUP_CHAIN_6_BYTES 16
#define AREA191_SETUP_LISTS_COUNT   7
#define AREA191_STEPS_COUNT         9

/* func_801F2C80 */
MATCH static void Area_DesertCampTintUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaDesertCampTintModeHandlers, SELF(Actor)->header.mode);
}

#define AREA_DESERT_CAMP_TINT_TICKS 60

/* func_801F2CC4 */
MATCH static void Area_DesertCampTintStart(void) {
    ACTOR_INIT_SCREEN_FADE(AREA_DESERT_CAMP_TINT_TICKS);
}

/* func_801F2D00 */
MATCH static void Area_DesertCampTintBrighten(void) {
    u8 mode;

    ACTOR_COUNT_DOWN(SELF(Actor), mode, timer);
    if (mode & BYTE_MASK) {
        SELF(Actor)->tint.rgb.r += 1;
        SELF(Actor)->tint.rgb.g += 1;
        SELF(Actor)->tint.rgb.b += 1;
    } else {
        MESSAGE_START_WAIT(MSG_AREA191_RAKDA_SACRIFICE);
        SELF(Actor)->header.mode = 2;
    }
    Area_DrawScreenTint();
}

/* func_801F2DBC */
MATCH static void Area_DesertCampTintWaitMessage(void) {
    u8* state;

    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        state                    = &g_ScenarioState.sub_step;
        *state                   = *state + 1;
        SELF(Actor)->header.mode = 3;
    }
    Area_DrawScreenTint();
}

/* func_801F2E14 */
MATCH static void Area_DrawScreenTintOp(void) {
    Area_DrawScreenTint();
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawScreenTint.inc.c"

/* func_801F2E34 */
MATCH void Area_DrawScreenTint(void) {
    GFX_DrawTintLayer(GFX_LAYER_SCENE_BACK,
                      (GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK));
}

/* func_801F2F18 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_AnswerMessage.inc.c"

/* func_801F2F94 */
MATCH static void Area_AnswerPickRecordPair(void) {
    AREA_ANSWER_PICK_SPEC(g_AreaDesertCampFirstAnswerArgs);
}

/* func_801F2FEC */
MATCH static void Area_AnswerCampMessage(void) {
    WORLD_SELECT_ANSWER_MESSAGE(0xFFFF, 0x6C);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_WorldMapSelectEventStep.inc.c"

/* func_801F3014 */
MATCH static void Area_RunSelectEventStep(void) {
    Area_WorldMapSelectEventStep();
}

/* func_801F3054 */
MATCH static void Area_AnswerBreakCamp(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 1) {
        Scene_StartEvent(0x35, 0x1E);
    } else if (g_UIMessageChoice == 2) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 1;
        g_ScenarioState.sub_step = 0x14;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_CloseTalk.inc.c"

/* func_801F3AB0 */
static void Area_DesertCampHealAndSyncParty(void);
static u16  Area_SelectIndexedEntry(s32 base, s32 character_id, s32 row, s32 mode);
/* func_801F39AC */
static void Area_DesertCampSpawnParty(void);

/* func_801F3130 */
MATCH static void Area_DesertCampTriggerStep2(void) {
    Actor* work;

    Game_SetScriptActive();
    work = g_CurrentActor;
    work->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    work = g_CurrentActor;
    work->script_cursor++;
    g_ScenarioState.step     = 2;
    g_ScenarioState.sub_step = 0x19;
}

/* func_801F31A0 */
MATCH void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaDesertCampPulseStepHandlers, SELF(Actor)->vars[1]);
}

/* func_801F31E4 */
MATCH void Area_DesertCampPulseStart(void) {
    SELF(Actor)->scale_flag      = 2;
    SELF(Actor)->scale.x         = 65536;
    SELF(Actor)->scale.y         = 65536;
    SELF(Actor)->counter         = 0xFF;
    SELF(Actor)->voice_flags.raw = 1;
    SELF(Actor)->tint.rgb.r      = 0x50;
    SELF(Actor)->tint.rgb.g      = 0x3C;
    SELF(Actor)->tint.rgb.b      = 0;
    SELF(Actor)->vars[1]         = 1;
    g_ScriptState->cursor -= 2;
}

/* func_801F3278 */
MATCH static void Area_DesertCampPulseGrow(void) {
    Actor* scratch;
    Actor* actor;
    Actor* check;
    u8     mode;
    s32    x;
    s32    step;
    s32    angle;
    s32    spin;

    scratch              = SELF(Actor);
    mode                 = scratch->counter - 1;
    x                    = scratch->pos.x.fixed;
    step                 = scratch->vel.x;
    angle                = scratch->scale.x;
    scratch->pos.x.fixed = x + step;
    spin                 = scratch->scale.y;
    scratch->scale.x     = angle + 0x2000;
    scratch->counter     = mode;
    check                = SELF(Actor);
    scratch->scale.y     = spin + 0x2000;

    if ((check->counter & 0x3) == 0) {
        check->vars[1] = 2;
    }

    /* FAKE: retail splits the last re-read across the copy so the row stays
     * in one register. */
    actor   = SELF(Actor);
    scratch = actor;
    if (scratch->counter == 0) {
        actor->vars[1] = 0;
    } else {
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F3320 */
MATCH static void Area_DesertCampPulseShrink(void) {
    Actor* scratch;
    Actor* actor;
    Actor* check;
    u8     mode;
    s32    x;
    s32    step;
    s32    angle;
    s32    spin;

    scratch              = SELF(Actor);
    mode                 = scratch->counter - 1;
    x                    = scratch->pos.x.fixed;
    step                 = scratch->vel.x;
    angle                = scratch->scale.x;
    scratch->pos.x.fixed = x + step;
    spin                 = scratch->scale.y;
    scratch->scale.x     = angle - 0x2000;
    scratch->counter     = mode;
    check                = SELF(Actor);
    scratch->scale.y     = spin - 0x2000;

    if ((check->counter & 0x3) == 0) {
        check->vars[1] = 1;
    }

    /* FAKE: retail splits the last re-read across the copy so the row stays
     * in one register. */
    actor   = SELF(Actor);
    scratch = actor;
    if (scratch->counter == 0) {
        actor->vars[1] = 0;
    } else {
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F33C8 */
MATCH void Area_BreakCampEvent(void) {
    switch (g_SaveData.scene_event.step) {
        case 0:
            MESSAGE_START_WAIT(MSG_AREA191_ASK_BREAK_CAMP);
            g_SaveData.scene_event.step = 1;
            break;
        case 2:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_SaveData.scene_event.step = 3;
            }
            break;
        case 3:
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaDrawFlags = 0;
                SND_BGMPause(g_SaveData.snd_bgm_id);
                Area_DesertCampHealAndSyncParty();
                SND_XAStartStream(0, 1);
                g_SaveData.scene_event.step = 4;
            }
            break;
        case 4:
            if ((SND_XAIsIdle() & BYTE_MASK) != 0) {
                u8* flag;
                FAKE_REG(u8, counter, "v0"); /* FAKE: retail keeps the counter in v0. */
                u8 flag_value;

                SYS_SetFlag(g_SaveData.scene_event_flags, 0x82);
                /* FAKE: statement boundary holds the step store above the counter loads. */
                do {
                    g_SaveData.scene_event.step = 0xA;
                } while (0);
                counter                 = g_DesertDays;
                flag                    = &g_ScenarioState.flags_01;
                g_DesertClock           = 0;
                g_AreaDesertThirstSteps = 0;
                {
                    s32 write_value;

                    write_value              = 0;
                    g_AreaDesertDrainCounter = write_value;
                    write_value              = *flag;
                    flag_value               = write_value;
                }
                counter++;
                flag_value |= 1;
                g_DesertDays = counter;
                *flag        = flag_value;
            }
            break;
        case 10:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                u16* area;

                Game_ClearScriptActive();
                area = &g_SaveData.return_point.area_id;
                Game_RequestAreaChange(*area, g_SaveData.return_point.x, g_SaveData.return_point.y, FACING_DOWN_RIGHT);
                g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
                g_SaveData.return_point.pending = 0;
                /* The scene-event flag block sits 0x120 bytes before the saved area id. */
                SYS_ClearFlag((u8*)area - 0x120, 0x77);
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 20:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 30:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                s8* word;
                u8* flag;
                u8  value;

                Game_ClearScriptActive();
                Game_RequestAreaChange(AREA_ID_OASIS, TO_COORD(24), TO_COORD(48), FACING_UP);
                g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
                word  = &g_SaveData.return_point.pending;
                *word = 0;
                /* The scene-event flag block sits 0x122 bytes before the saved area byte. */
                SYS_ClearFlag((u8*)word - 0x122, 0x77);
                flag                        = &g_ScenarioState.flags_01;
                value                       = *flag;
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
                value &= ~1;
                *flag = value;
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryEvent.inc.c"

/* func_801F3658 */
MATCH static u8 Area_DesertCampFirstStartEntryEvent35(s32 x, s32 y) {
    AREA_START_ENTRY_EVENT(0x35);
}

#include "overlays/area/shared/Area_CampTalkMessageBody.inc.c"

/* func_801F37AC */
MATCH u16 Area_DesertCampFirstTalkMessage(u8 character_id) {
    AREA_CAMP_TALK_MESSAGE_BODY(g_AreaDesertCampFirstTalkCharIds, g_AreaDesertCampFirstDayOffsets,
                                g_AreaDesertCampFirstAltTalkMessages, g_AreaDesertCampFirstTalkMessages);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_IndexedEntry.inc.c"

/* func_801F3924 */
MATCH static u16 Area_SelectIndexedEntry(s32 base, s32 character_id, s32 row, s32 mode) {
    AREA_INDEXED_ENTRY(g_AreaDesertCampFirstIndexedRowOffsets, g_AreaDesertCampFirstIndexedMessages);
}

/* func_801F3964 */
MATCH static void Area_CampInit(void) {
    if (g_ScenarioState.scenario_id == SCENARIO_DESERT_OF_DEATH) {
        if (SYS_TestFlag(g_SceneFlags, 5)) {
            return;
        }
    }
    Area_DesertCampSpawnParty();
}

#include "overlays/area/shared/Area_DesertCamp.inc.c"

/* func_801F39AC */
MATCH static void Area_DesertCampSpawnParty(void) {
    AREA_DESERT_CAMP_SPAWN_BODY(g_AreaDesertCampSpawnRows);
}

/* func_801F3AB0 */
MATCH static void Area_DesertCampHealAndSyncParty(void) {
    s32        count;
    s32        dest_off;
    Character* src_base;
    u8*        dest_base;
    /* FAKE: address-taken 8-byte local reserves retail's unused frame slot;
     * the pointer itself is never dereferenced. */
    u8         buffer[AREA191_BUFFER_BYTES];
    u8*        buffer_ptr;

    buffer_ptr = buffer;
    count      = 0;
    do {
        if (g_SaveData.characters[count].party_flags & 0x1) {
            g_SaveData.characters[count].status = 0;
            g_SaveData.characters[count].hp     = g_SaveData.characters[count].stats.max_hp;
            g_SaveData.characters[count].ap     = g_SaveData.characters[count].stats.max_ap;
        }
        count += 1;
    } while (count < CHAR_INDEX_COUNT);

    /* kept: the byte loads unsigned; the signed `> 0` test becomes `blez`. */
    count = 0;
    if ((s16)g_Game.party_size > 0) {
        src_base  = g_SaveData.characters;
        dest_base = g_BattlePartyCharacters;
        dest_off  = 0;
        do {
            /* kept: D_80145F04 is g_Game.members[0].chr; the member form and the offset-first sum change the bytes. */
            *(Character*)(dest_off + (uptr)dest_base) =
                src_base[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][count]]];
            dest_off += sizeof(PartyMember);
            count += 1;
        } while (count < g_PartySize); /* kept: g_Game.party_size here adds a load. */
    }
}

/* func_801F3BE0 */
MATCH void Area_DesertCampAdvanceDayOnFlag(void) {
    /* FAKE: Retail keeps the scene-flag address in v0; no pure-C shape moves
     * it off a0 without the pin (best draft 96.93%, work/.../801F3BE0). */
    FAKE_REG(u8*, flag, "v0");
    u8 counter;

    flag = g_SaveData.scene_event_flags;
    if (SYS_TestFlag(flag, 119)) {
        /* FAKE: Retail keeps the scene flag byte in a0 through the delay slot. */
        FAKE_REG(u8, flag_value, "a0");

        counter                  = g_DesertDays;
        flag                     = &g_ScenarioState.flags_01;
        g_DesertClock            = 0;
        g_AreaDesertThirstSteps  = 0;
        g_AreaDesertDrainCounter = 0;
        flag_value               = *flag;
        counter                  = counter + 1;
        flag_value |= 1;
        g_DesertDays = counter;
        *flag        = flag_value;
        Actor_Clear();
    }
}

/* D_801F3C54 */
PORT(const)
Callback g_AreaDesertCampTintModeHandlers[AREA191_DESERT_CAMP_TINT_MODE_HANDLERS_COUNT] = {
    Area_DesertCampTintStart, Area_DesertCampTintBrighten, Area_DesertCampTintWaitMessage, Area_DrawScreenTintOp};

u8 g_AreaExits[AREA191_EXITS_BYTES] = {30, 19, 191, 0, 0,   73, 0, 16, 0, 2, 1, 0,
                                       72, 17, 191, 0, 128, 30, 0, 20, 0, 3, 5, 0};

u8 g_AreaUnk2C[AREA191_UNK_2_C_BYTES] = {76, 13, 136, 1, 107, 128, 1, 0};

u8 g_AreaSetupStream[AREA191_SETUP_STREAM_BYTES] = {
    240, 8,   1,   85,  0,   2,   3,   3,   0,   75,  5,   13,  6,   0,   0,   65,  128, 5,   2,   9,   0,   241, 12,
    119, 224, 24,  0,   0,   0,   0,   77,  254, 254, 240, 0,   14,  240, 2,   5,   241, 2,   6,   240, 8,   0,   5,
    2,   209, 0,   1,   1,   0,   26,  5,   30,  4,   2,   0,   66,  255, 255, 0,   0,   2,   184, 0,   1,   1,   5,
    32,  0,   20,  4,   2,   0,   8,   255, 255, 0,   0,   0,   103, 128, 1,   1,   0,   13,  0,   29,  4,   2,   0,
    8,   255, 255, 3,   0,   0,   103, 128, 1,   1,   0,   15,  0,   27,  4,   2,   0,   8,   255, 255, 3,   0,   0,
    103, 128, 1,   1,   0,   10,  0,   23,  4,   2,   0,   8,   255, 255, 3,   254, 240, 8,   1,   0,   2,   182, 0,
    1,   1,   5,   70,  5,   13,  4,   2,   0,   72,  0,   120, 0,   0,   2,   181, 0,   1,   1,   5,   70,  5,   11,
    4,   2,   0,   88,  0,   117, 4,   0,   2,   183, 0,   1,   1,   5,   75,  0,   15,  4,   2,   0,   72,  0,   118,
    5,   0,   2,   180, 0,   1,   1,   0,   69,  5,   12,  4,   2,   0,   72,  0,   119, 6,   254, 253, 240, 8,   0,
    241, 2,   8,   241, 2,   7,   0,   2,   184, 0,   1,   1,   5,   32,  0,   20,  4,   2,   0,   72,  255, 255, 7,
    253, 0,   2,   184, 0,   1,   1,   5,   32,  0,   20,  4,   2,   0,   72,  0,   121, 8,   254, 5,   2,   209, 0,
    1,   1,   0,   26,  5,   30,  4,   2,   0,   66,  0,   126, 9,   253, 241, 2,   9,   0,   2,   184, 0,   1,   1,
    5,   32,  0,   20,  4,   2,   0,   72,  0,   121, 8,   253, 0,   2,   184, 0,   1,   1,   5,   32,  0,   20,  4,
    2,   0,   72,  0,   133, 0,   254, 254, 254, 240, 8,   1,   0,   2,   182, 0,   1,   1,   5,   70,  5,   13,  4,
    2,   0,   72,  0,   120, 0,   0,   2,   180, 0,   1,   1,   0,   69,  5,   12,  4,   2,   0,   72,  0,   119, 0,
    1,   2,   181, 0,   1,   1,   0,   70,  5,   11,  4,   2,   0,   88,  0,   117, 0,   241, 2,   9,   0,   2,   183,
    0,   1,   1,   5,   75,  0,   15,  4,   2,   0,   72,  0,   118, 0,   253, 4,   2,   183, 0,   1,   1,   5,   72,
    5,   13,  4,   2,   0,   72,  0,   118, 10,  254, 254, 254, 254, 254, 255, 0,   0};

u8 g_AreaScript0[AREA191_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA191_SCRIPT_1_BYTES] = {202, 0, 255, 148, 5, 20, 159, 227, 102, 226, 128, 6, 240, 11, 0, 0};

u8 g_AreaScript2[AREA191_SCRIPT_2_BYTES] = {244, 1, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript3[AREA191_SCRIPT_3_BYTES] = {41, 222, 2, 230};

u8 g_AreaScript4[AREA191_SCRIPT_4_BYTES] = {161, 4,  148, 5, 38, 159, 95, 95, 14, 1, 1, 0,  162, 161, 6, 14,  5,   0, 1,
                                            45,  14, 1,   1, 0,  161, 7,  14, 2,  1, 0, 84, 162, 161, 9, 14,  1,   1, 0,
                                            161, 10, 14,  4, 1,  0,   84, 14, 1,  1, 0, 84, 162, 226, 0, 117, 255, 0};

u8 g_AreaScript5[AREA191_SCRIPT_5_BYTES] = {161, 2, 14, 1, 0, 0, 226, 0, 118, 255, 0, 0};

u8 g_AreaScript6[AREA191_SCRIPT_6_BYTES] = {161, 3,  14, 1, 0, 0,  84, 14, 0,   0,   0,   84,  14, 2,   0,   0,
                                            84,  14, 0,  0, 0, 84, 95, 95, 227, 114, 162, 226, 0,  119, 255, 0};

u8 g_AreaScript7[AREA191_SCRIPT_7_BYTES] = {218, 227, 122, 14,  1,   0,   0,  84,  162, 161, 2,  14,  0,   0,  0,
                                            84,  227, 123, 162, 161, 4,   14, 1,   0,   0,   84, 162, 161, 6,  14,
                                            1,   0,   0,   84,  14,  0,   0,  0,   84,  14,  2,  0,   0,   84, 14,
                                            0,   0,   0,   84,  2,   236, 1,  160, 0,   226, 0,  121, 134, 8,  0};

u8 g_AreaScript8[AREA191_SCRIPT_8_BYTES] = {
    161, 20, 14, 1, 0,  0,  84, 14, 0, 0,  0,  84, 14, 2, 0,  0,  84, 14, 0, 0,  0,   84,  2, 236, 1,   162, 161, 22,
    14,  1,  0,  0, 84, 14, 0,  0,  0, 84, 14, 2,  0,  0, 84, 14, 0,  0,  0, 84, 162, 226, 0, 133, 255, 0,   0,   0};

u8 g_AreaScript9[AREA191_SCRIPT_9_BYTES] = {202, 1,  255, 178, 0,   178, 1,   14, 6, 1,   0,  253, 14,  7, 0, 0,
                                            253, 95, 95,  162, 161, 2,   235, 81, 2, 254, 29, 162, 230, 0, 0, 0};

u8 g_AreaScript10[AREA191_SCRIPT_10_BYTES] = {161, 1,  14, 3, 0, 0,  83, 14, 2, 0, 0,  83,  162, 161,
                                              3,   14, 3,  0, 0, 83, 14, 4,  0, 0, 83, 162, 255, 0};

u8* g_AreaScripts[AREA191_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3,
                                            g_AreaScript4, g_AreaScript5, g_AreaScript6, g_AreaScript7,
                                            g_AreaScript8, g_AreaScript9, g_AreaScript10};

u8 g_AreaScript14_0[AREA191_SCRIPT_14_0_BYTES] = {49, 7, 0, 0};

u8 g_AreaScript14_1[AREA191_SCRIPT_14_1_BYTES] = {1, 7, 1, 0};

u8 g_AreaScript14_2[AREA191_SCRIPT_14_2_BYTES] = {1, 7, 2, 0};

u8 g_AreaScript14_3[AREA191_SCRIPT_14_3_BYTES] = {1, 7, 3, 0};

u8 g_AreaScript14_4[AREA191_SCRIPT_14_4_BYTES] = {1, 7, 4, 0};

u8 g_AreaScript14_5[AREA191_SCRIPT_14_5_BYTES] = {33, 7, 5, 0};

u8 g_AreaScript14_6[AREA191_SCRIPT_14_6_BYTES] = {13, 0, 0, 0, 0, 255, 0, 0};

u8 g_AreaScript14_7[AREA191_SCRIPT_14_7_BYTES] = {
    13,  70,  0,   15, 128, 14,  52,  0, 0,   232, 2,   24,  84,  218, 148, 5,   30,  159, 162, 227, 113, 162,
    161, 4,   148, 5,  30,  159, 161, 5, 145, 0,   35,  159, 162, 228, 200, 3,   129, 46,  29,  227, 115, 14,
    29,  0,   0,   83, 14,  1,   0,   0, 83,  162, 161, 8,   14,  45,  0,   0,   83,  95,  95,  162, 228, 82,
    227, 116, 95,  95, 14,  29,  0,   0, 83,  14,  1,   0,   0,   83,  162, 161, 11,  160, 0,   216, 0,   0};

u8 g_AreaScript14_8[AREA191_SCRIPT_14_8_BYTES] = {
    13,  0,  0,   0,   0, 130, 56, 218, 13,  30, 128, 20, 0,  131, 145, 0,   40, 159, 200, 3,  2,
    161, 1,  14,  31,  0, 0,   83, 14,  3,   0,  0,   83, 95, 95,  162, 161, 3,  14,  31,  0,  0,
    83,  95, 162, 161, 5, 14,  47, 0,   0,   83, 14,  3,  0,  0,   83,  14,  39, 0,   0,   83, 14,
    3,   0,  0,   83,  2, 236, 1,  227, 124, 14, 31,  0,  0,  83,  162, 161, 0,  239, 0,   0,  0};

u8 g_AreaScript14_9[AREA191_SCRIPT_14_9_BYTES] = {161, 1,  101, 227, 127, 162, 161, 3,   177, 6,   227, 128,
                                                  228, 95, 95,  98,  84,  228, 84,  160, 0,   239, 0,   0};

u8 g_AreaScript14_10[AREA191_SCRIPT_14_10_BYTES] = {
    227, 129, 88,  98,  84, 228, 84,  95, 95, 160, 20, 161, 21,  227, 130, 98, 84,  95,  95, 162, 161, 23,
    228, 84,  227, 131, 98, 84,  228, 84, 2,  252, 1,  227, 132, 148, 5,   35, 159, 160, 0,  239, 0,   0};

u8 g_AreaScript14_11[AREA191_SCRIPT_14_11_BYTES] = {160, 0,   13,  0, 0,  0,  0,  130, 24,  13, 72,  128, 17,  0,
                                                    131, 162, 161, 2, 25, 19, 24, 162, 161, 4,  101, 84,  162, 255};

u8 g_AreaScript14_12[AREA191_SCRIPT_14_12_BYTES] = {160, 0, 232, 2, 242, 1, 29, 162, 239, 0, 0, 0};

u8* g_AreaScripts14[AREA191_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2, g_AreaScript14_3, g_AreaScript14_4,
    g_AreaScript14_5,  g_AreaScript14_6,  g_AreaScript14_7, g_AreaScript14_8, g_AreaScript14_9,
    g_AreaScript14_10, g_AreaScript14_11, g_AreaScript14_12};

u8 g_AreaSetupChain0[AREA191_SETUP_CHAIN_0_BYTES] = {208, 0, 255, 255, 208, 8, 128, 0, 255, 0, 0, 0};

u8 g_AreaSetupChain1[AREA191_SETUP_CHAIN_1_BYTES] = {208, 0, 255, 255, 208, 8, 128, 1, 255, 0, 0, 0};

u8 g_AreaSetupChain2[AREA191_SETUP_CHAIN_2_BYTES] = {208, 0, 255, 255, 208, 8, 128, 2, 255, 0, 0, 0};

u8 g_AreaSetupChain3[AREA191_SETUP_CHAIN_3_BYTES] = {208, 0, 255, 255, 208, 8, 128, 3, 255, 0, 0, 0};

u8 g_AreaSetupChain4[AREA191_SETUP_CHAIN_4_BYTES] = {208, 0, 255, 255, 208, 8, 128, 4, 255, 0, 0, 0};

u8 g_AreaSetupChain5[AREA191_SETUP_CHAIN_5_BYTES] = {240, 0, 14,  240, 2,   5,   208, 0, 0,   111, 253, 208,
                                                     0,   0, 106, 254, 253, 208, 0,   0, 106, 254, 255, 0};

u8 g_AreaSetupChain6[AREA191_SETUP_CHAIN_6_BYTES] = {249, 14,  241, 2, 10, 208, 0,   0,
                                                     103, 253, 208, 0, 0,  163, 254, 255};

u8* g_AreaSetupLists[AREA191_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2,
                                                   g_AreaSetupChain3, g_AreaSetupChain4, g_AreaSetupChain5,
                                                   g_AreaSetupChain6};

PORT(const)
Callback g_AreaSteps[AREA191_STEPS_COUNT] = {
    Area_AnswerSelectMessage, Area_SceneResumeAfterMessage, Area_AnswerPickRecordPair,
    Area_AnswerCampMessage,   Area_RunSelectEventStep,      Area_AnswerBreakCamp,
    Area_CloseTalk,           Area_DesertCampTriggerStep2,  Area_RunSubStep};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaSteps,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[6],
                       &g_AreaScripts14[12],
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       1,
                       0,
                       64,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[6],
                       Area_CampInit};

/* D_801F41D0 */
ScriptSelectorSpec g_AreaDesertCampFirstAnswerArgs[AREA191_ANSWER_COUNT] ALIGNED(4) = {
    {8, 0},
    {1, 0},
    {4, 0},
    {5, 0},
    {7, 0},
    {9, 0}
};

/* D_801F41DC */
PORT(const)
Callback g_AreaDesertCampPulseStepHandlers[AREA191_DESERT_CAMP_PULSE_STEP_HANDLERS_COUNT] = {
    Area_DesertCampPulseStart, Area_DesertCampPulseGrow, Area_DesertCampPulseShrink};

/* D_801F41E8 */
u8 g_AreaDesertCampFirstTalkMessages[AREA191_TALK_MSG_BYTES] ALIGNED(4) = {
    0x01, 0x09, 0x0E, 0x16, 0x1B, 0x21, 0x26, 0x2A, 0x2F, 0x03, 0x0A, 0x10, 0x17, 0x1D, 0x22,
    0x27, 0x2B, 0x30, 0x04, 0x0C, 0x11, 0x19, 0x1E, 0x23, 0x28, 0x2C, 0x31, 0x06, 0x0D, 0x13,
    0x1A, 0x1F, 0x24, 0x29, 0x2D, 0x32, 0x08, 0x08, 0x15, 0x15, 0x20, 0x25, 0x20, 0x2E, 0x33};

/* D_801F4218 */
u8 g_AreaDesertCampFirstAltTalkMessages[AREA191_TALK_MSG_BYTES] ALIGNED(4) = {
    0x3E, 0x41, 0x43, 0x16, 0x4A, 0x4E, 0x53, 0x57, 0x5C, 0x3F, 0x0A, 0x44, 0x47, 0x4B, 0x4F,
    0x54, 0x58, 0x5D, 0x04, 0x0C, 0x45, 0x48, 0x4C, 0x50, 0x55, 0x59, 0x5E, 0x40, 0x42, 0x46,
    0x49, 0x4D, 0x51, 0x56, 0x5A, 0x5F, 0x08, 0x08, 0x15, 0x15, 0x20, 0x52, 0x20, 0x5B, 0x33};

/* D_801F4248 */
u8 g_AreaDesertCampFirstTalkCharIds[CAMP_MESSAGE_CHARACTER_COUNT] ALIGNED(4) = {0x08, 0x04, 0x02, 0x05, 0x06};

/* D_801F4250 */
u8 g_AreaDesertCampFirstDayOffsets[AREA191_DAY_OFFSET_COUNT] ALIGNED(4) = {0x00, 0x01, 0x01, 0x02, 0x03, 0x04, 0x05,
                                                                           0x06, 0x06, 0x06, 0x06, 0x06, 0x06};

/* D_801F4260 */
u8 g_AreaDesertCampFirstIndexedMessages[AREA191_TALK_MSG_BYTES] ALIGNED(4) = {
    0x8A, 0x8F, 0x94, 0x99, 0xFF, 0xFF, 0xFF, 0xFF, 0x9E, 0x8C, 0x91, 0x96, 0x9B, 0xFF, 0xFF,
    0xFF, 0xFF, 0xA0, 0x8B, 0x90, 0x95, 0x9A, 0xFF, 0xFF, 0xFF, 0xFF, 0x9F, 0x8D, 0x92, 0x97,
    0x9C, 0xFF, 0xFF, 0xFF, 0xFF, 0xA1, 0x8E, 0x93, 0x98, 0x9D, 0xFF, 0xFF, 0xFF, 0xFF, 0xA2};

/* D_801F4290 */
u8 g_AreaDesertCampFirstIndexedRowOffsets[AREA191_DAY_OFFSET_COUNT] ALIGNED(4) = {
    0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03};

/* D_801F42A0 */
u8 g_AreaDesertCampFirstActorSpawns[AREA191_SPAWN_SET_COUNT][AREA191_SPAWN_SET_BYTES] ALIGNED(4) = {
    {0x02, 0x02, 0xB6, 0x00, 0x03, 0x03, 0x05, 0x46, 0x05, 0x0B, 0x04, 0x02, 0x00, 0x48, 0x80, 0x00, 0x00, 0x01,
     0x02, 0x53, 0x00, 0x03, 0x03, 0x05, 0x4B, 0x05, 0x0B, 0x04, 0x02, 0x00, 0x48, 0x80, 0x01, 0x00, 0x00, 0x02,
     0xB5, 0x00, 0x03, 0x03, 0x05, 0x49, 0x05, 0x0A, 0x04, 0x02, 0x00, 0x58, 0x80, 0x02, 0x00, 0x00, 0x02, 0xB7,
     0x00, 0x03, 0x03, 0x05, 0x46, 0x05, 0x0D, 0x04, 0x02, 0x00, 0x58, 0x80, 0x03, 0x00, 0x05, 0x02, 0xB4, 0x00,
     0x03, 0x03, 0x05, 0x22, 0x05, 0x12, 0x04, 0x02, 0x00, 0x48, 0x80, 0x04, 0x00, 0x05, 0x02, 0xD1, 0x00, 0x03,
     0x03, 0x00, 0x23, 0x00, 0x15, 0x04, 0x02, 0x00, 0x42, 0x80, 0x06, 0x01, 0x00, 0x00},
    {0x03, 0x02, 0xB6, 0x00, 0x03, 0x03, 0x00, 0x45, 0x00, 0x0F, 0x04, 0x02, 0x00, 0x48, 0x80, 0x00, 0x00, 0x02,
     0x02, 0x53, 0x00, 0x03, 0x03, 0x05, 0x1C, 0x00, 0x14, 0x04, 0x02, 0x00, 0x48, 0x80, 0x01, 0x00, 0x05, 0x01,
     0x8A, 0x00, 0x03, 0x03, 0x05, 0x1A, 0x05, 0x15, 0x04, 0x02, 0x00, 0x48, 0x80, 0x02, 0x00, 0x06, 0x02, 0xB7,
     0x00, 0x03, 0x03, 0x05, 0x46, 0x05, 0x0C, 0x04, 0x02, 0x00, 0x58, 0x80, 0x03, 0x00, 0x05, 0x02, 0xB4, 0x00,
     0x03, 0x03, 0x05, 0x49, 0x05, 0x0A, 0x04, 0x02, 0x00, 0x58, 0x80, 0x04, 0x00, 0x05, 0x02, 0xD1, 0x00, 0x03,
     0x03, 0x00, 0x23, 0x00, 0x15, 0x04, 0x02, 0x00, 0x42, 0x80, 0x06, 0x01, 0x00, 0x00},
    {0x00, 0x02, 0xB6, 0x00, 0x03, 0x03, 0x05, 0x46, 0x05, 0x0D, 0x04, 0x02, 0x00, 0x48, 0x80, 0x00, 0x00, 0x02,
     0x02, 0x53, 0x00, 0x03, 0x03, 0x05, 0x49, 0x00, 0x0A, 0x04, 0x02, 0x00, 0x48, 0x80, 0x01, 0x00, 0x05, 0x01,
     0x8A, 0x00, 0x03, 0x03, 0x05, 0x1C, 0x05, 0x14, 0x04, 0x02, 0x00, 0x58, 0x80, 0x02, 0x00, 0x06, 0x02, 0xB7,
     0x00, 0x03, 0x03, 0x05, 0x46, 0x05, 0x0B, 0x04, 0x02, 0x00, 0x58, 0x80, 0x03, 0x00, 0x03, 0x02, 0xB4, 0x00,
     0x03, 0x03, 0x05, 0x19, 0x05, 0x17, 0x04, 0x02, 0x00, 0x48, 0x80, 0x04, 0x00, 0x05, 0x02, 0xD1, 0x00, 0x03,
     0x03, 0x00, 0x23, 0x00, 0x15, 0x04, 0x02, 0x00, 0x42, 0x80, 0x06, 0x01, 0x00, 0x00}
};

/* D_801F43D8 */
u8* g_AreaDesertCampSpawnRows[AREA191_SPAWN_SET_COUNT] = {
    g_AreaDesertCampFirstActorSpawns[0], g_AreaDesertCampFirstActorSpawns[1], g_AreaDesertCampFirstActorSpawns[2]};
