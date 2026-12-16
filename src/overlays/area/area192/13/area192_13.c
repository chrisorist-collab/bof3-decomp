/* area192: one source file; the bytes show no boundary inside this image. */
#include "area192_13.h"

#define AREA192_BUFFER_BYTES        8
#define AREA192_EXITS_BYTES         24
#define AREA192_UNK_2_C_BYTES       8
#define AREA192_SETUP_STREAM_BYTES  36
#define AREA192_SCRIPT_0_BYTES      4
#define AREA192_SCRIPT_1_BYTES      16
#define AREA192_SCRIPT_2_BYTES      8
#define AREA192_SCRIPTS_COUNT       3
#define AREA192_SETUP_CHAIN_0_BYTES 12
#define AREA192_SETUP_CHAIN_1_BYTES 12
#define AREA192_SETUP_CHAIN_2_BYTES 12
#define AREA192_SETUP_CHAIN_3_BYTES 12
#define AREA192_SETUP_CHAIN_4_BYTES 28
#define AREA192_SETUP_LISTS_COUNT   7
#define AREA192_STEPS_COUNT         7

/* func_801F2C80 */
#include "overlays/area/shared/Area_AnswerMessage.inc.c"

/* func_801F2CFC */
MATCH static void Area_AnswerPickRecordPair(void) {
    AREA_ANSWER_PICK_SPEC(g_AreaDesertCampSecondAnswerArgs);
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
                g_AreaDesertThirstSteps = 0;
                {
                    s32 write_value;

                    write_value              = 0;
                    g_AreaDesertDrainCounter = write_value;
                    write_value              = *flag;
                    flag_value               = write_value;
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
MATCH u16 Area_DesertCampSecondTalkMessage(u8 character_id) {
    AREA_CAMP_TALK_MESSAGE_BODY(g_AreaDesertCampSecondTalkCharIds, g_AreaDesertCampSecondDayOffsets,
                                g_AreaDesertCampSecondAltTalkMessages, g_AreaDesertCampSecondTalkMessages);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_IndexedEntry.inc.c"

/* func_801F33E4 */
MATCH static u16 Area_SelectIndexedEntry(s32 base, s32 character_id, s32 row, s32 mode) {
    AREA_INDEXED_ENTRY(g_AreaDesertCampSecondIndexedRowOffsets, g_AreaDesertCampSecondIndexedMessages);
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
    u8         buffer[AREA192_BUFFER_BYTES];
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
        dest_base = g_BattlePartyCharacters;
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
        flag                     = &g_ScenarioState.flags_01;
        g_SaveData.desert.clock  = 0x1E0;
        g_AreaDesertThirstSteps  = 0;
        g_AreaDesertDrainCounter = 0;
        *flag                    = *flag & 0xFE;
        Actor_Clear();
    }
}

u8 g_AreaExits[AREA192_EXITS_BYTES] = {19, 19, 192, 0, 0,   62, 0, 16, 0, 2, 1, 0,
                                       61, 17, 192, 0, 128, 19, 0, 20, 0, 3, 5, 0};

u8 g_AreaUnk2C[AREA192_UNK_2_C_BYTES] = {65, 13, 136, 1, 107, 128, 1, 0};

u8 g_AreaSetupStream[AREA192_SETUP_STREAM_BYTES] = {240, 8,  1, 85, 0, 2,   3,  3,   0,   64,  5,  13,
                                                    6,   0,  0, 65, 0, 106, 2,  1,   0,   241, 12, 119,
                                                    224, 24, 0, 0,  0, 0,   78, 254, 254, 255, 0,  0};

u8 g_AreaScript0[AREA192_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA192_SCRIPT_1_BYTES] = {202, 0, 255, 148, 5, 20, 159, 227, 102, 226, 128, 6, 240, 11, 0, 0};

u8 g_AreaScript2[AREA192_SCRIPT_2_BYTES] = {244, 1, 0, 0, 255, 0, 0, 0};

u8* g_AreaScripts[AREA192_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2};

u8 g_AreaSetupChain0[AREA192_SETUP_CHAIN_0_BYTES] = {208, 0, 255, 255, 208, 8, 128, 0, 255, 0, 0, 0};

u8 g_AreaSetupChain1[AREA192_SETUP_CHAIN_1_BYTES] = {208, 0, 255, 255, 208, 8, 128, 1, 255, 0, 0, 0};

u8 g_AreaSetupChain2[AREA192_SETUP_CHAIN_2_BYTES] = {208, 0, 255, 255, 208, 8, 128, 2, 255, 0, 0, 0};

u8 g_AreaSetupChain3[AREA192_SETUP_CHAIN_3_BYTES] = {208, 0, 255, 255, 208, 8, 128, 3, 255, 0, 0, 0};

u8 g_AreaSetupChain4[AREA192_SETUP_CHAIN_4_BYTES] = {208, 0, 255, 255, 208, 8, 128, 4,   255, 0, 0, 0,   249, 14,
                                                     241, 2, 10,  208, 0,   0, 103, 253, 208, 0, 0, 163, 254, 255};

u8* g_AreaSetupLists[AREA192_SETUP_LISTS_COUNT] = {g_AreaSetupChain0,     g_AreaSetupChain1, g_AreaSetupChain2,
                                                   g_AreaSetupChain3,     g_AreaSetupChain4, NULL,
                                                   &g_AreaSetupChain4[12]};

PORT(const)
Callback g_AreaSteps[AREA192_STEPS_COUNT] = {Area_AnswerSelectMessage,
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

/* D_801F380C */
ScriptSelectorSpec g_AreaDesertCampSecondAnswerArgs[AREA192_ANSWER_COUNT] ALIGNED(4) = {
    {8, 0},
    {1, 0},
    {4, 0},
    {5, 0},
    {7, 0},
    {9, 0}
};

/* D_801F3818 */
u8 g_AreaDesertCampSecondTalkMessages[AREA192_TALK_MSG_BYTES] ALIGNED(4) = {
    0x02, 0x02, 0x0F, 0x0F, 0x1C, 0x21, 0x26, 0x2A, 0x2F, 0x03, 0x0B, 0x0B, 0x18, 0x1D, 0x22,
    0x27, 0x2B, 0x30, 0x05, 0x05, 0x12, 0x19, 0x1E, 0x23, 0x28, 0x2C, 0x31, 0x07, 0x07, 0x14,
    0x1A, 0x1F, 0x24, 0x29, 0x2D, 0x32, 0x08, 0x08, 0x15, 0x15, 0x20, 0x25, 0x20, 0x2E, 0x33};

/* D_801F3848 */
u8 g_AreaDesertCampSecondAltTalkMessages[AREA192_TALK_MSG_BYTES] ALIGNED(4) = {
    0x02, 0x02, 0x0F, 0x0F, 0x1C, 0x4E, 0x53, 0x57, 0x5C, 0x0B, 0x0B, 0x0B, 0x18, 0x4B, 0x4F,
    0x54, 0x58, 0x5D, 0x05, 0x05, 0x12, 0x48, 0x4C, 0x50, 0x55, 0x59, 0x5E, 0x07, 0x07, 0x14,
    0x49, 0x4D, 0x51, 0x56, 0x5A, 0x5F, 0x08, 0x08, 0x15, 0x15, 0x20, 0x52, 0x20, 0x5B, 0x33};

/* D_801F3878 */
u8 g_AreaDesertCampSecondTalkCharIds[CAMP_MESSAGE_CHARACTER_COUNT] ALIGNED(4) = {0x08, 0x04, 0x02, 0x05, 0x06};

/* D_801F3880 */
u8 g_AreaDesertCampSecondDayOffsets[AREA192_DAY_OFFSET_COUNT] ALIGNED(4) = {0x00, 0x01, 0x01, 0x02, 0x03, 0x04, 0x05,
                                                                            0x06, 0x06, 0x06, 0x06, 0x06, 0x06};

/* D_801F3890 */
u8 g_AreaDesertCampSecondIndexedMessages[AREA192_TALK_MSG_BYTES] ALIGNED(4) = {
    0x8A, 0x8F, 0x94, 0x99, 0xFF, 0xFF, 0xFF, 0xFF, 0x9E, 0x8C, 0x91, 0x96, 0x9B, 0xFF, 0xFF,
    0xFF, 0xFF, 0xA0, 0x8B, 0x90, 0x95, 0x9A, 0xFF, 0xFF, 0xFF, 0xFF, 0x9F, 0x8D, 0x92, 0x97,
    0x9C, 0xFF, 0xFF, 0xFF, 0xFF, 0xA1, 0x8E, 0x93, 0x98, 0x9D, 0xFF, 0xFF, 0xFF, 0xFF, 0xA2};

/* D_801F38C0 */
u8 g_AreaDesertCampSecondIndexedRowOffsets[AREA192_DAY_OFFSET_COUNT] ALIGNED(4) = {
    0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03};

/* D_801F38D0 */
u8 g_AreaDesertCampSecondActorSpawns[AREA192_SPAWN_SET_COUNT][AREA192_SPAWN_SET_BYTES] ALIGNED(4) = {
    {0x02, 0x02, 0xB6, 0x00, 0x03, 0x03, 0x05, 0x10, 0x05, 0x1A, 0x04, 0x02, 0x00, 0x48, 0x80, 0x00, 0x00, 0x01,
     0x02, 0x53, 0x00, 0x03, 0x03, 0x05, 0x11, 0x05, 0x18, 0x04, 0x02, 0x00, 0x58, 0x80, 0x01, 0x00, 0x00, 0x01,
     0x8A, 0x00, 0x03, 0x03, 0x05, 0x14, 0x05, 0x17, 0x04, 0x02, 0x00, 0x58, 0x80, 0x02, 0x00, 0x00, 0x02, 0xB7,
     0x00, 0x03, 0x03, 0x05, 0x17, 0x05, 0x18, 0x04, 0x02, 0x00, 0x48, 0x80, 0x03, 0x00, 0x05, 0x02, 0xB4, 0x00,
     0x03, 0x03, 0x05, 0x14, 0x05, 0x1D, 0x04, 0x02, 0x00, 0x58, 0x80, 0x04, 0x00, 0x05, 0x02, 0xD1, 0x00, 0x03,
     0x03, 0x00, 0x19, 0x00, 0x15, 0x04, 0x02, 0x00, 0x42, 0x80, 0x06, 0x01, 0x00, 0x00},
    {0x02, 0x02, 0xB6, 0x00, 0x03, 0x03, 0x00, 0x3A, 0x00, 0x0F, 0x04, 0x02, 0x00, 0x48, 0x80, 0x00, 0x00, 0x02,
     0x02, 0x53, 0x00, 0x03, 0x03, 0x05, 0x11, 0x00, 0x14, 0x04, 0x02, 0x00, 0x48, 0x80, 0x01, 0x00, 0x00, 0x01,
     0x8A, 0x00, 0x03, 0x03, 0x05, 0x14, 0x05, 0x17, 0x04, 0x02, 0x00, 0x58, 0x80, 0x02, 0x00, 0x06, 0x02, 0xB7,
     0x00, 0x03, 0x03, 0x05, 0x3B, 0x05, 0x0C, 0x04, 0x02, 0x00, 0x58, 0x80, 0x03, 0x00, 0x05, 0x02, 0xB4, 0x00,
     0x03, 0x03, 0x05, 0x10, 0x05, 0x1A, 0x04, 0x02, 0x00, 0x48, 0x80, 0x04, 0x00, 0x05, 0x02, 0xD1, 0x00, 0x03,
     0x03, 0x00, 0x19, 0x00, 0x15, 0x04, 0x02, 0x00, 0x42, 0x80, 0x06, 0x01, 0x00, 0x00},
    {0x00, 0x02, 0xB6, 0x00, 0x03, 0x03, 0x05, 0x3B, 0x05, 0x0D, 0x04, 0x02, 0x00, 0x48, 0x80, 0x00, 0x00, 0x02,
     0x02, 0x53, 0x00, 0x03, 0x03, 0x05, 0x3E, 0x00, 0x0A, 0x04, 0x02, 0x00, 0x48, 0x80, 0x01, 0x00, 0x05, 0x01,
     0x8A, 0x00, 0x03, 0x03, 0x05, 0x11, 0x05, 0x14, 0x04, 0x02, 0x00, 0x58, 0x80, 0x02, 0x00, 0x06, 0x02, 0xB7,
     0x00, 0x03, 0x03, 0x05, 0x3B, 0x05, 0x0B, 0x04, 0x02, 0x00, 0x58, 0x80, 0x03, 0x00, 0x03, 0x02, 0xB4, 0x00,
     0x03, 0x03, 0x05, 0x0E, 0x05, 0x17, 0x04, 0x02, 0x00, 0x48, 0x80, 0x04, 0x00, 0x05, 0x02, 0xD1, 0x00, 0x03,
     0x03, 0x00, 0x19, 0x00, 0x15, 0x04, 0x02, 0x00, 0x42, 0x80, 0x06, 0x01, 0x00, 0x00}
};

/* D_801F3A08 */
u8* g_AreaDesertCamp2SpawnRows[AREA192_SPAWN_SET_COUNT] = {
    g_AreaDesertCampSecondActorSpawns[0], g_AreaDesertCampSecondActorSpawns[1], g_AreaDesertCampSecondActorSpawns[2]};
