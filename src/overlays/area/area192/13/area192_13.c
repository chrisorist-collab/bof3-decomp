/* area192: one source file; the bytes show no boundary inside this image. */
#include "area192_13.h"

/* func_801F2C80 */
#include "overlays/area/shared/Area_AnswerMessage.inc.c"

/* func_801F2CFC */
MATCH static void Area_AnswerPickRecordPair(void) {
    AREA_ANSWER_PICK_RECORD_PAIR(D_801F380C, D_801F380D);
}

/* func_801F2D54 */
MATCH static void Area_AnswerCampMessage(void) {
    WORLD_SELECT_ANSWER_MESSAGE(0xFFFF, 0x6C);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_WorldMapSelectEventStep.inc.c"

/* func_801F2D7C */
MATCH static void Area_RunSelectEventStep(void) {
    Area_WorldMapSelectEventStep();
}

/* func_801F2DBC */
MATCH static void Area_AnswerBreakCamp(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 1) {
        Scene_StartEvent(0x36, 0x1E);
    } else if (g_UIMessageChoice == 2) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 1;
        g_ScenarioState.sub_step = 0x14;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_CloseTalk.inc.c"

static void Area_DesertCampHealAndSyncParty(void);
static u16  Area_SelectIndexedEntry(s32 base, s32 character_id, s32 row, s32 mode);
static void Area_DesertCampSpawnParty(void);

/* func_801F2E98 */
MATCH void Area_BreakCampEvent(void) {
    switch (g_SaveData.scene_event.step) {
        case 0:
            MESSAGE_START_WAIT(MSG_AREA192_ASK_BREAK_CAMP);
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
                u8  flag_value;

                SYS_SetFlag(g_SaveData.scene_event_flags, 0x82);
                g_SaveData.desert.clock = 0x1E0;
                flag                    = &g_ScenarioState.flags_01;
                D_80146880              = 0;
                {
                    s32 write_value;

                    write_value = 0;
                    D_80146881  = write_value;
                    write_value = *flag;
                    flag_value  = write_value;
                }
                g_SaveData.scene_event.step = 0xA;
                flag_value &= ~1;
                *flag = flag_value;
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

/* func_801F3118 */
MATCH static u8 Area_DesertCampSecondStartEntryEvent36(s32 x, s32 y) {
    AREA_START_ENTRY_EVENT(0x36);
}

#include "overlays/area/shared/Area_CampTalkMessageBody.inc.c"

/* func_801F326C */
MATCH u16 Area_CampTalkMessage(u8 character_id) {
    AREA_CAMP_TALK_MESSAGE_BODY(D_801F3878, D_801F3880, D_801F3848, D_801F3818);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_IndexedEntry.inc.c"

/* func_801F33E4 */
MATCH static u16 Area_SelectIndexedEntry(s32 base, s32 character_id, s32 row, s32 mode) {
    AREA_INDEXED_ENTRY(D_801F38C0, D_801F3890);
}

/* func_801F3424 */
MATCH static void Area_CampInit(void) {
    Area_DesertCampSpawnParty();
}

#include "overlays/area/shared/Area_DesertCamp.inc.c"

/* func_801F3444 */
MATCH static void Area_DesertCampSpawnParty(void) {
    AREA_DESERT_CAMP_SPAWN_BODY(g_AreaDesertCamp2SpawnRows);
}

/* func_801F3548 */
MATCH static void Area_DesertCampHealAndSyncParty(void) {
    Character* record;
    s32        count;
    s32        dest_off;
    Character* src_base;
    u8*        dest_base;
    /* FAKE: address-taken 8-byte local reserves retail's unused frame slot;
     * the pointer itself is never dereferenced. */
    u8         buffer[8];
    u8*        buffer_ptr;

    buffer_ptr = buffer;
    count      = 0;
    record     = g_SaveData.characters;
    do {
        if (g_SaveData.characters[count].party_flags & 0x1) {
            g_SaveData.characters[count].status = 0;
            g_SaveData.characters[count].hp     = g_SaveData.characters[count].stats.max_hp;
            g_SaveData.characters[count].ap     = g_SaveData.characters[count].stats.max_ap;
        }
        record += 1;
        count += 1;
    } while (count < CHAR_INDEX_COUNT);

    /* Signed gate: retail tests the party byte with blez. */
    count = 0;
    if ((s16)g_Game.party_size > 0) {
        src_base  = g_SaveData.characters;
        dest_base = D_80145F04;
        dest_off  = 0;
        do {
            /* Destination offset-first addition keeps retail's addu operand order. */
            *(Character*)(dest_off + (uptr)dest_base) =
                src_base[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][count]]];
            dest_off += sizeof(PartyMember);
            count += 1;
        } while (count < g_PartySize);
    }
}

/* func_801F3678 */
MATCH void Area_DesertCampResetClockOnFlag(void) {
    u8* flag;

    if (SYS_TestFlag(g_SaveData.scene_event_flags, 119)) {
        flag                    = &g_ScenarioState.flags_01;
        g_SaveData.desert.clock = 0x1E0;
        D_80146880              = 0;
        D_80146881              = 0;
        *flag                   = *flag & 0xFE;
        Actor_Clear();
    }
}

u8 g_AreaExits[24] = {19, 19, 192, 0, 0, 62, 0, 16, 0, 2, 1, 0, 61, 17, 192, 0, 128, 19, 0, 20, 0, 3, 5, 0};

u8 g_AreaUnk2C[8] = {65, 13, 136, 1, 107, 128, 1, 0};

u8 g_AreaSetupStream[36] = {240, 8, 1, 85,  0,  2,   3,   3,  0, 64, 5, 13, 6,  0,   0,   65,  0, 106,
                            2,   1, 0, 241, 12, 119, 224, 24, 0, 0,  0, 0,  78, 254, 254, 255, 0, 0};

u8 g_AreaScript0[4] = {255, 0, 0, 0};

u8 g_AreaScript1[16] = {202, 0, 255, 148, 5, 20, 159, 227, 102, 226, 128, 6, 240, 11, 0, 0};

u8 g_AreaScript2[8] = {244, 1, 0, 0, 255, 0, 0, 0};

u8* g_AreaScripts[3] = {g_AreaScript0, g_AreaScript1, g_AreaScript2};

u8 g_AreaSetupChain0[12] = {208, 0, 255, 255, 208, 8, 128, 0, 255, 0, 0, 0};

u8 g_AreaSetupChain1[12] = {208, 0, 255, 255, 208, 8, 128, 1, 255, 0, 0, 0};

u8 g_AreaSetupChain2[12] = {208, 0, 255, 255, 208, 8, 128, 2, 255, 0, 0, 0};

u8 g_AreaSetupChain3[12] = {208, 0, 255, 255, 208, 8, 128, 3, 255, 0, 0, 0};

u8 g_AreaSetupChain4[28] = {208, 0, 255, 255, 208, 8, 128, 4,   255, 0, 0, 0,   249, 14,
                            241, 2, 10,  208, 0,   0, 103, 253, 208, 0, 0, 163, 254, 255};

u8* g_AreaSetupLists[7] = {g_AreaSetupChain0,     g_AreaSetupChain1, g_AreaSetupChain2,
                           g_AreaSetupChain3,     g_AreaSetupChain4, NULL,
                           &g_AreaSetupChain4[12]};

Callback g_AreaSteps[7] = {Area_AnswerSelectMessage,
                           Area_SceneResumeAfterMessage,
                           Area_AnswerPickRecordPair,
                           Area_AnswerCampMessage,
                           Area_RunSelectEventStep,
                           Area_AnswerBreakCamp,
                           Area_CloseTalk};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaSteps,
                       NULL,
                       g_AreaScripts,
                       NULL,
                       NULL,
                       NULL,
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

u8 D_801F380C[508] = {
    8,   0,   1,   0,   4,   0,   5,   0,   7,   0,   9,   0,   2,   2,   15,  15,  28,  33,  38,  42,  47,  3,   11,
    11,  24,  29,  34,  39,  43,  48,  5,   5,   18,  25,  30,  35,  40,  44,  49,  7,   7,   20,  26,  31,  36,  41,
    45,  50,  8,   8,   21,  21,  32,  37,  32,  46,  51,  0,   0,   0,   2,   2,   15,  15,  28,  78,  83,  87,  92,
    11,  11,  11,  24,  75,  79,  84,  88,  93,  5,   5,   18,  72,  76,  80,  85,  89,  94,  7,   7,   20,  73,  77,
    81,  86,  90,  95,  8,   8,   21,  21,  32,  82,  32,  91,  51,  0,   0,   0,   8,   4,   2,   5,   6,   0,   0,
    0,   0,   1,   1,   2,   3,   4,   5,   6,   6,   6,   6,   6,   6,   0,   0,   0,   138, 143, 148, 153, 255, 255,
    255, 255, 158, 140, 145, 150, 155, 255, 255, 255, 255, 160, 139, 144, 149, 154, 255, 255, 255, 255, 159, 141, 146,
    151, 156, 255, 255, 255, 255, 161, 142, 147, 152, 157, 255, 255, 255, 255, 162, 0,   0,   0,   0,   0,   0,   1,
    1,   2,   2,   3,   3,   3,   3,   3,   3,   0,   0,   0,   2,   2,   182, 0,   3,   3,   5,   16,  5,   26,  4,
    2,   0,   72,  128, 0,   0,   1,   2,   83,  0,   3,   3,   5,   17,  5,   24,  4,   2,   0,   88,  128, 1,   0,
    0,   1,   138, 0,   3,   3,   5,   20,  5,   23,  4,   2,   0,   88,  128, 2,   0,   0,   2,   183, 0,   3,   3,
    5,   23,  5,   24,  4,   2,   0,   72,  128, 3,   0,   5,   2,   180, 0,   3,   3,   5,   20,  5,   29,  4,   2,
    0,   88,  128, 4,   0,   5,   2,   209, 0,   3,   3,   0,   25,  0,   21,  4,   2,   0,   66,  128, 6,   1,   0,
    0,   2,   2,   182, 0,   3,   3,   0,   58,  0,   15,  4,   2,   0,   72,  128, 0,   0,   2,   2,   83,  0,   3,
    3,   5,   17,  0,   20,  4,   2,   0,   72,  128, 1,   0,   0,   1,   138, 0,   3,   3,   5,   20,  5,   23,  4,
    2,   0,   88,  128, 2,   0,   6,   2,   183, 0,   3,   3,   5,   59,  5,   12,  4,   2,   0,   88,  128, 3,   0,
    5,   2,   180, 0,   3,   3,   5,   16,  5,   26,  4,   2,   0,   72,  128, 4,   0,   5,   2,   209, 0,   3,   3,
    0,   25,  0,   21,  4,   2,   0,   66,  128, 6,   1,   0,   0,   0,   2,   182, 0,   3,   3,   5,   59,  5,   13,
    4,   2,   0,   72,  128, 0,   0,   2,   2,   83,  0,   3,   3,   5,   62,  0,   10,  4,   2,   0,   72,  128, 1,
    0,   5,   1,   138, 0,   3,   3,   5,   17,  5,   20,  4,   2,   0,   88,  128, 2,   0,   6,   2,   183, 0,   3,
    3,   5,   59,  5,   11,  4,   2,   0,   88,  128, 3,   0,   3,   2,   180, 0,   3,   3,   5,   14,  5,   23,  4,
    2,   0,   72,  128, 4,   0,   5,   2,   209, 0,   3,   3,   0,   25,  0,   21,  4,   2,   0,   66,  128, 6,   1,
    0,   0};

/* D_801F3A08 */
u8* g_AreaDesertCamp2SpawnRows[3] = {&D_801F380C[0xC4], &D_801F380C[0x12C], &D_801F380C[0x194]};
