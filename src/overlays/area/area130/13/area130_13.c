#include "area130_13.h"

/* area130: the overlay's own code, ahead of the first recurring or proven edge. */

static void Area_DrawSpinTriangle(const SpinEffect* spin);

/* func_801F2C1C */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaParchSpinModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C60 */
MATCH void Area_SpinStart(void) {
    s32         i;
    SpinEffect* work;

    work = AREA_SPIN_EFFECTS;
    i    = 0;
    do {
        Area_InitSpin(work);
        i += 1;
        work++;
    } while ((i & BYTE_MASK) < 0x20U);
    SELF(Actor)->timer = 0;
    SELF(Actor)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_UpdateSpin.inc.c"

/* func_801F2E10 */
MATCH void Area_ClearActor(void) {
    Actor_Clear();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_DrawSpinTriangle.inc.c"

/* func_801F2E30 */
MATCH static void Area_DrawSpinTriangle(const SpinEffect* spin) {
    Area_DrawSpinTriangleOn(spin, 1);
}

/* area130: code that recurs in other area overlays. */

#define AREA130_EXITS_BYTES                     108
#define AREA130_UNK_2_C_BYTES                   24
#define AREA130_SETUP_STREAM_BYTES              1344
#define AREA130_SCRIPT_0_BYTES                  4
#define AREA130_SCRIPT_1_BYTES                  8
#define AREA130_SCRIPT_2_BYTES                  8
#define AREA130_SCRIPT_3_BYTES                  16
#define AREA130_SCRIPT_4_BYTES                  32
#define AREA130_SCRIPT_5_BYTES                  16
#define AREA130_SCRIPT_6_BYTES                  12
#define AREA130_SCRIPT_7_BYTES                  20
#define AREA130_SCRIPT_8_BYTES                  12
#define AREA130_SCRIPT_9_BYTES                  12
#define AREA130_SCRIPT_10_BYTES                 72
#define AREA130_SCRIPT_11_BYTES                 4
#define AREA130_SCRIPT_12_BYTES                 28
#define AREA130_SCRIPTS_COUNT                   13
#define AREA130_SETUP_CHAIN_0_BYTES             24
#define AREA130_SETUP_CHAIN_1_BYTES             16
#define AREA130_SETUP_CHAIN_2_BYTES             24
#define AREA130_SETUP_CHAIN_3_BYTES             16
#define AREA130_SETUP_CHAIN_4_BYTES             28
#define AREA130_SETUP_CHAIN_5_BYTES             20
#define AREA130_SETUP_CHAIN_6_BYTES             16
#define AREA130_SETUP_CHAIN_7_BYTES             24
#define AREA130_SETUP_CHAIN_8_BYTES             20
#define AREA130_SETUP_CHAIN_9_BYTES             16
#define AREA130_SETUP_LISTS_COUNT               10
#define AREA130_PARCH_SETUP_LISTS_PADDING_BYTES 4
#define AREA130_SCRIPT_14_0_BYTES               4
#define AREA130_SCRIPT_14_1_BYTES               4
#define AREA130_SCRIPT_14_2_BYTES               8
#define AREA130_SCRIPT_14_3_BYTES               8
#define AREA130_SCRIPT_14_4_BYTES               8
#define AREA130_SCRIPT_14_5_BYTES               8
#define AREA130_SCRIPT_14_6_BYTES               28
#define AREA130_SCRIPT_14_7_BYTES               4
#define AREA130_SCRIPT_14_8_BYTES               36
#define AREA130_SCRIPT_14_9_BYTES               4
#define AREA130_SCRIPT_14_10_BYTES              32
#define AREA130_SCRIPT_14_11_BYTES              12
#define AREA130_SCRIPT_14_12_BYTES              12
#define AREA130_SCRIPT_14_13_BYTES              56
#define AREA130_SCRIPT_14_14_BYTES              32
#define AREA130_SCRIPT_14_15_BYTES              16
#define AREA130_SCRIPT_14_16_BYTES              52
#define AREA130_SCRIPT_14_17_BYTES              24
#define AREA130_SCRIPT_14_18_BYTES              40
#define AREA130_SCRIPT_14_19_BYTES              112
#define AREA130_SCRIPT_14_20_BYTES              20
#define AREA130_SCRIPT_14_21_BYTES              28
#define AREA130_SCRIPTS_14_COUNT                22
#define AREA130_CAMERA_SCRIPT_0_BYTES           4
#define AREA130_CAMERA_SCRIPTS_COUNT            1
#define AREA130_DEF_TARGET_0_COUNT              19
#define AREA130_DEF_TARGET_1_COUNT              21
#define AREA130_DEF_ROWS_COUNT                  2
#define AREA130_AREA_SCRIPTS_COUNT              16
#define AREA130_STEPS_COUNT                     1

#include "shared/Area_InitSpin.inc.c"

static void Area_ParchRingDraw(s16 x, s16 y, s16 radius_x, s16 radius_y);

/* func_801F31E8 */
MATCH static void Area_RunParchRing(void) {
    SYS_DISPATCH_BYTE(g_AreaParchRingModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F322C */
MATCH static void Area_ParchRingStart(void) {
    Actor* work;
    Actor* next;

    work           = SELF(Actor);
    work->sort_key = g_Actors[2].sort_key;
    work->timer    = 20;
    next           = SELF(Actor);
    next->vel.x    = 0;
    next->vel.y    = 0;
    next->screen_x = g_Actors[2].screen_x;
    next->screen_y = g_Actors[2].screen_y;
    next->header.mode++;
}

/* func_801F3284 */
MATCH static void Area_ParchRingGrow(void) {
    u16* cell;
    u8   timer;

    cell = &g_Actors[2].sort_key;
    *cell += 0xF00;
    SELF(Actor)->vel.x += 15;
    SELF(Actor)->vel.y += 10;
    Area_ParchRingDraw(SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->vel.x, SELF(Actor)->vel.y);
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if (timer == 0) {
        SELF(Actor)->timer = 60;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F333C */
MATCH static void Area_ParchRingSpin(void) {
    u16* cell;
    u8   timer;

    cell = &g_Actors[2].sort_key;
    *cell += 0xF00;
    Area_ParchRingDraw(SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->vel.x, SELF(Actor)->vel.y);
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if (timer == 0) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801F33CC */
MATCH static void Area_ParchRingEnd(void) {
    g_Actors[2].sort_key = SELF(Actor)->sort_key;
    Actor_Clear();
}

/* Draws a 32-wedge triangle fan around the screen point, alternating red and white with the frame
 * clock, and files it into the actor's cell. */
/* func_801F3400 */
MATCH static void Area_ParchRingDraw(s16 x, s16 y, s16 radius_x, s16 radius_y) {
    POLY_F3* prim;
    Vec2U16  point;
    u16      angle;
    u16      i;

    angle   = 0;
    point.x = FIXED_MUL(radius_x, rcos(angle));
    point.y = FIXED_MUL(radius_y, rsin(angle));
    i       = 0;
    do {
        prim = GFX_CURSOR(POLY_F3);
        SetPolyF3(prim);
        angle += 128;
        setXY2(prim, x, y, x + point.x, y + point.y);
        point.x  = FIXED_MUL(radius_x, rcos(angle));
        point.y  = FIXED_MUL(radius_y, rsin(angle));
        prim->x2 = x + point.x;
        prim->y2 = y + point.y;
        if (((g_FrameCount >> 2) & 1) != (i & 1)) {
            setRGB0(prim, 255, 0, 0);
        } else {
            setRGB0(prim, 255, 255, 255);
        }
        i += 1;
        Area_CellAddPrim(g_Actors[2].pos.x.fixed, g_Actors[2].pos.y.fixed, 12, sizeof(POLY_F3));
    } while (i < 32);
}

/* func_801F35B0 */
MATCH static void Area_AnswerParchConfirm(void) {
    g_UIMessageState.request = g_AreaParchChoiceMessages[g_UIMessageChoice];
    switch (g_UIMessageChoice) {
        case 0:
            g_ScenarioState.sub_step = 0xA;
            *g_ScriptVars            = 0;
            SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
            g_ScenarioState.step = 6;
            break;
        case 1:
            *g_ScriptVars = 0;
            break;
    }
}

/* func_801F363C */
MATCH static void Area_ParchSpawnType4AtMember0(void) {
    Area_ClaimPartyActor(0, g_AreaParchActorSelections, 4);
}

/* func_801F36BC */
MATCH static void Area_ParchSpawnType3AtMember0(void) {
    Area_ClaimPartyActor(0, (g_AreaParchActorSelections + 0xCu), 3);
}

/* func_801F373C */
MATCH static void Area_StopSequence(void) {
    SND_SeqStop(0, 0);
}

/* func_801F3760 */
MATCH static void Area_PlaySequence(void) {
    SND_SeqPlay(0, 1, 0x64, 0x64);
}

/* func_801F378C */
MATCH static void Area_FadeOutSequence(void) {
    SND_SeqFadeOut(0, 1, 4, 0x1E);
}

/* func_801F37B8 */
MATCH static void Area_PlayBGM(void) {
    SND_SeqPlay(0, 0, 0x64, 0x64);
    g_SaveData.snd_bgm_id = 0x83;
}

/* func_801F37F0 */
MATCH static void Area_ParchSpawnType3AtMember1(void) {
    Area_ClaimPartyActor(1, (g_AreaParchActorSelections + 0xCu), 3);
}

/* func_801F3870 */
MATCH static void Area_ParchSpawnType3AtMember2(void) {
    Area_ClaimPartyActor(2, g_AreaParchActorSelections + 0xCu, 3);
}

/* func_801F38F0 */
MATCH static void Area_ParchSpawnEffect78(void) {
    SpawnedActor* slot;
    Actor*        work;
    u8            index;

    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->type         = 0x78;
        work               = SELF(Actor);
        WorldPos_Copy(&slot->pos, &work->pos);
    }
}

/* func_801F397C */
MATCH static void Area_ParchSpawnType1AtMember1(void) {
    Area_ClaimPartyActor(1, g_AreaParchActorSelections + 0xCu, 1);
}

/* func_801F39FC */
MATCH static void Area_ParchSpawnType1AtMember2(void) {
    Area_ClaimPartyActor(2, g_AreaParchActorSelections + 0xCu, 1);
}

/* func_801F3A7C */
MATCH static void Area_ParchSpawnType4AtMember1(void) {
    Area_ClaimPartyActor(1, g_AreaParchActorSelections + 0x18u, 4);
}

/* func_801F3AFC */
MATCH static void Area_ParchSpawnType4AtMember2(void) {
    Area_ClaimPartyActor(2, g_AreaParchActorSelections + 0x18u, 4);
}

/* func_801F3B7C */
MATCH static void Area_ParchSpawnType5AtMember1(void) {
    Area_ClaimPartyActor(1, g_AreaParchActorSelections + 0x18u, 5);
}

/* func_801F3BFC */
MATCH static void Area_ParchSpawnType5AtMember2(void) {
    Area_ClaimPartyActor(2, g_AreaParchActorSelections + 0x18u, 5);
}

/* func_801F3C7C */
MATCH static void Area_GiveSeaCharts(void) {
    Item_VitalAdd(VITAL_ITEM_SEA_CHARTS);
}

/* func_801F3C9C */
MATCH static void Area_ParchStartEvent3F(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.mode      = 0x3F;
    g_SaveData.scene_event.selection = 0;
}

/* func_801F3CD0 */
MATCH void Area_ParchGiveItemEvent(void) {
    u8* record;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            switch (g_SaveData.characters[CHAR_INDEX_WHELP].abilities.skill[0]) {
                case 0:
                    record = Item_GetRecord(ITEM_CATEGORY_ITEM, ITEM_AMMONIA);
                    strncpy((char*)g_TextVariables[0], (char*)record, ITEM_NAME_LENGTH);
                    Item_Add(ITEM_CATEGORY_ITEM, ITEM_AMMONIA, 1, 0);
                    break;
                case 1:
                    record = Item_GetRecord(ITEM_CATEGORY_ITEM, ITEM_WISDOM_SEED);
                    strncpy((char*)g_TextVariables[0], (char*)record, ITEM_NAME_LENGTH);
                    Item_Add(ITEM_CATEGORY_ITEM, ITEM_WISDOM_SEED, 1, 0);
                    break;
                case 2:
                    record = Item_GetRecord(ITEM_CATEGORY_ITEM, ITEM_WISDOM_FRUIT);
                    strncpy((char*)g_TextVariables[0], (char*)record, ITEM_NAME_LENGTH);
                    Item_Add(ITEM_CATEGORY_ITEM, ITEM_WISDOM_FRUIT, 1, 0);
                    break;
                case 3:
                    record = Item_GetRecord(ITEM_CATEGORY_ARMOR, ARMOR_LACQUER_ARMOR);
                    strncpy((char*)g_TextVariables[0], (char*)record, ITEM_NAME_LENGTH);
                    Item_Add(ITEM_CATEGORY_ARMOR, ARMOR_LACQUER_ARMOR, 1, 0);
                    break;
                case 4:
                    record = Item_GetRecord(ITEM_CATEGORY_WEAPON, WEAPON_BARBAROSSA);
                    strncpy((char*)g_TextVariables[0], (char*)record, ITEM_NAME_LENGTH);
                    Item_Add(ITEM_CATEGORY_WEAPON, WEAPON_BARBAROSSA, 1, 0);
                    break;
                case 5:
                    record = Item_GetRecord(ITEM_CATEGORY_ACCESSORY, ACCESSORY_SHAMANS_RING);
                    strncpy((char*)g_TextVariables[0], (char*)record, ITEM_NAME_LENGTH);
                    Item_Add(ITEM_CATEGORY_ACCESSORY, ACCESSORY_SHAMANS_RING, 1, 0);
                    break;
            }
            g_TextVariables[0][ITEM_NAME_LENGTH] = 0;
            g_TextVariables[1][8]                = 0;
            SCENARIO_MESSAGE_WAIT(MSG_AREA130_REWARD_THANKS, 1);
            break;
        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x98);
            Game_ClearScriptActive();
            g_SaveData.scene_event.mode      = 0;
            g_SaveData.scene_event.selection = 0;
            break;
    }
}

/* D_801F3ED8 */
PORT(const)
Callback g_AreaParchSpinModeHandlers[AREA130_PARCH_SPIN_MODE_HANDLERS_COUNT] = {Area_SpinStart, Area_UpdateSpin,
                                                                                Area_ClearActor};

/* D_801F3EE4 */
PORT(const)
Callback g_AreaParchRingModeHandlers[AREA130_PARCH_RING_MODE_HANDLERS_COUNT] = {Area_ParchRingStart, Area_ParchRingGrow,
                                                                                Area_ParchRingSpin, Area_ParchRingEnd};

/* D_801F3EF4 */
u8 g_AreaParchActorSelections[AREA130_PARCH_ACTOR_SELECTIONS_BYTES] = {0, 0, 40, 0, 44, 38, 18, 32, 32, 0, 0, 0,
                                                                       0, 0, 44, 0, 40, 38, 18, 38, 38, 0, 0, 0,
                                                                       0, 0, 44, 0, 40, 38, 18, 32, 34, 0, 0, 0};

u8 g_AreaExits[AREA130_EXITS_BYTES] = {14,  32, 130, 0, 0,   11, 0,  141, 0,   2, 1, 0,  10,  142, 130, 0, 128, 14,
                                       0,   33, 0,   3, 5,   0,  17, 12,  130, 0, 0, 41, 0,   89,  0,   2, 1,   0,
                                       40,  90, 130, 0, 128, 17, 0,  13,  0,   3, 5, 0,  12,  20,  130, 0, 0,   12,
                                       0,   84, 1,   2, 7,   0,  13, 83,  130, 0, 0, 13, 128, 20,  1,   3, 3,   0,
                                       12,  51, 130, 0, 0,   50, 0,  111, 1,   2, 7, 0,  51,  110, 130, 0, 0,   13,
                                       128, 51, 1,   3, 3,   0,  39, 32,  121, 0, 0, 31, 0,   66,  0,   2, 7,   0};

u8 g_AreaUnk2C[AREA130_UNK_2_C_BYTES] = {2,  126, 135, 2, 86, 44,  3,   0, 2, 87,  135, 2,
                                         87, 10,  255, 0, 40, 114, 135, 2, 1, 128, 0,   0};

u8 g_AreaSetupStream[AREA130_SETUP_STREAM_BYTES] = {
    244, 0,   246, 11,  244, 8,   246, 0,   17,  2,   15,  0,   3,   3,   0,   27,  0,   43,  3,   2,   1,   0,   0,
    1,   19,  1,   230, 0,   1,   1,   0,   16,  0,   42,  6,   0,   0,   0,   0,   2,   16,  2,   94,  0,   1,   1,
    0,   17,  0,   41,  6,   0,   0,   8,   0,   3,   16,  1,   245, 0,   1,   1,   0,   32,  0,   34,  6,   0,   0,
    72,  0,   4,   19,  2,   16,  0,   1,   1,   0,   31,  0,   17,  6,   0,   0,   0,   128, 0,   23,  1,   230, 0,
    1,   1,   0,   32,  0,   17,  6,   0,   0,   0,   128, 1,   23,  0,   5,   0,   3,   3,   0,   26,  0,   55,  3,
    1,   1,   0,   128, 2,   17,  0,   56,  0,   1,   1,   5,   14,  0,   17,  6,   0,   0,   8,   0,   8,   19,  0,
    110, 0,   3,   3,   0,   16,  0,   44,  3,   2,   1,   0,   0,   9,   21,  0,   110, 0,   3,   3,   0,   18,  0,
    44,  3,   2,   1,   0,   0,   10,  23,  0,   87,  0,   1,   1,   0,   12,  0,   53,  6,   0,   0,   8,   255, 255,
    21,  0,   87,  0,   3,   3,   0,   15,  0,   49,  3,   2,   1,   0,   0,   11,  21,  1,   94,  0,   3,   3,   0,
    37,  0,   37,  3,   3,   0,   0,   0,   12,  21,  1,   94,  0,   3,   3,   0,   38,  0,   38,  3,   3,   0,   0,
    0,   12,  17,  1,   94,  0,   3,   3,   0,   20,  0,   33,  3,   3,   0,   0,   0,   12,  17,  1,   94,  0,   3,
    3,   0,   18,  0,   30,  3,   3,   0,   0,   0,   12,  16,  1,   190, 0,   8,   8,   0,   20,  0,   51,  1,   2,
    1,   8,   0,   13,  16,  1,   190, 0,   3,   3,   0,   25,  0,   58,  3,   2,   1,   8,   0,   13,  248, 246, 1,
    16,  2,   95,  0,   1,   1,   5,   8,   0,   84,  6,   0,   0,   72,  128, 3,   17,  1,   183, 0,   1,   1,   0,
    9,   0,   81,  6,   0,   0,   64,  0,   15,  248, 246, 2,   241, 2,   9,   16,  1,   252, 0,   1,   1,   0,   39,
    0,   84,  6,   0,   0,   88,  128, 4,   253, 241, 2,   10,  0,   1,   252, 0,   1,   1,   0,   39,  0,   84,  4,
    2,   0,   88,  128, 4,   4,   253, 241, 2,   11,  244, 6,   246, 0,   0,   1,   252, 0,   1,   1,   0,   39,  0,
    84,  4,   2,   0,   72,  0,   52,  5,   248, 246, 1,   0,   1,   252, 0,   1,   1,   0,   39,  0,   84,  4,   2,
    0,   72,  255, 255, 6,   1,   2,   165, 0,   1,   1,   5,   42,  5,   84,  4,   2,   0,   72,  255, 255, 8,   248,
    246, 2,   0,   1,   252, 0,   1,   1,   0,   39,  0,   84,  4,   2,   0,   72,  255, 255, 7,   0,   2,   165, 0,
    1,   1,   5,   42,  5,   84,  4,   2,   0,   72,  255, 255, 9,   248, 245, 253, 241, 2,   12,  0,   1,   252, 0,
    1,   1,   0,   39,  0,   84,  4,   2,   0,   72,  192, 8,   11,  253, 16,  1,   252, 0,   1,   1,   0,   39,  0,
    84,  6,   0,   0,   72,  192, 8,   254, 254, 254, 254, 241, 2,   5,   1,   2,   28,  0,   1,   1,   5,   41,  5,
    80,  4,   2,   0,   72,  128, 5,   3,   253, 241, 2,   9,   16,  2,   28,  0,   1,   1,   5,   41,  5,   80,  6,
    0,   0,   72,  0,   36,  253, 241, 2,   11,  244, 6,   246, 0,   246, 1,   16,  2,   28,  0,   1,   1,   5,   41,
    5,   80,  6,   0,   0,   72,  0,   39,  248, 246, 2,   0,   2,   28,  0,   1,   1,   5,   41,  5,   80,  4,   2,
    0,   72,  255, 255, 10,  248, 245, 253, 241, 2,   12,  0,   2,   28,  0,   1,   1,   5,   41,  0,   82,  4,   2,
    0,   72,  0,   72,  12,  253, 16,  2,   28,  0,   1,   1,   5,   41,  5,   80,  6,   0,   0,   72,  0,   72,  254,
    254, 254, 254, 21,  0,   113, 0,   3,   3,   0,   36,  0,   87,  3,   2,   0,   64,  0,   18,  19,  2,   6,   0,
    3,   3,   0,   38,  0,   80,  3,   2,   1,   64,  128, 9,   248, 246, 4,   23,  2,   6,   0,   1,   1,   0,   41,
    0,   107, 6,   0,   0,   64,  128, 6,   19,  2,   17,  0,   3,   3,   0,   47,  0,   109, 3,   2,   1,   64,  128,
    7,   23,  0,   87,  0,   1,   1,   5,   46,  5,   105, 6,   0,   0,   72,  0,   21,  248, 246, 5,   80,  1,   246,
    1,   1,   5,   12,  0,   134, 6,   0,   0,   88,  0,   22,  0,   1,   10,  83,  2,   207, 1,   1,   0,   3,   5,
    138, 6,   0,   0,   64,  0,   23,  0,   0,   36,  83,  2,   207, 1,   1,   0,   3,   0,   133, 6,   0,   0,   64,
    0,   24,  0,   0,   35,  16,  0,   33,  0,   1,   1,   5,   4,   5,   126, 6,   0,   0,   88,  0,   25,  248, 245,
    248, 246, 12,  246, 13,  246, 14,  246, 15,  246, 16,  246, 17,  244, 8,   246, 0,   17,  2,   15,  0,   3,   3,
    0,   27,  0,   43,  3,   2,   1,   0,   0,   1,   19,  1,   230, 0,   1,   1,   0,   16,  0,   42,  6,   0,   0,
    0,   0,   2,   16,  2,   94,  0,   1,   1,   0,   17,  0,   41,  6,   0,   0,   8,   0,   3,   16,  1,   245, 0,
    1,   1,   0,   32,  0,   34,  6,   0,   0,   8,   0,   4,   19,  2,   16,  0,   1,   1,   0,   31,  0,   17,  6,
    0,   0,   0,   128, 0,   23,  1,   230, 0,   1,   1,   0,   32,  0,   17,  6,   0,   0,   0,   128, 1,   23,  0,
    5,   0,   3,   3,   0,   26,  0,   55,  3,   1,   1,   0,   128, 2,   17,  0,   56,  0,   1,   1,   5,   14,  0,
    17,  6,   0,   0,   8,   0,   8,   19,  0,   110, 0,   3,   3,   0,   16,  0,   44,  3,   2,   1,   0,   0,   9,
    21,  0,   110, 0,   3,   3,   0,   18,  0,   44,  3,   2,   1,   0,   0,   10,  23,  0,   87,  0,   1,   1,   0,
    12,  0,   53,  6,   0,   0,   8,   255, 255, 21,  0,   87,  0,   3,   3,   0,   15,  0,   49,  3,   2,   1,   0,
    0,   11,  21,  1,   94,  0,   3,   3,   0,   37,  0,   37,  3,   3,   0,   0,   0,   12,  21,  1,   94,  0,   3,
    3,   0,   38,  0,   38,  3,   3,   0,   0,   0,   12,  17,  1,   94,  0,   3,   3,   0,   20,  0,   33,  3,   3,
    0,   0,   0,   12,  17,  1,   94,  0,   3,   3,   0,   18,  0,   30,  3,   3,   0,   0,   0,   12,  16,  1,   190,
    0,   8,   8,   0,   20,  0,   51,  1,   2,   1,   8,   0,   13,  16,  1,   190, 0,   3,   3,   0,   25,  0,   58,
    3,   2,   1,   8,   0,   13,  248, 246, 1,   16,  2,   95,  0,   1,   1,   5,   8,   0,   84,  6,   0,   0,   72,
    128, 3,   17,  1,   183, 0,   1,   1,   0,   9,   0,   81,  6,   0,   0,   64,  0,   15,  248, 246, 2,   16,  1,
    252, 0,   1,   1,   0,   39,  0,   84,  6,   0,   0,   72,  192, 8,   16,  2,   28,  0,   1,   1,   5,   41,  5,
    80,  6,   0,   0,   72,  0,   72,  21,  0,   113, 0,   3,   3,   0,   36,  0,   87,  3,   2,   0,   64,  0,   21,
    19,  2,   6,   0,   3,   3,   0,   38,  0,   80,  3,   2,   1,   64,  0,   78,  248, 246, 4,   23,  2,   6,   0,
    1,   1,   0,   41,  0,   107, 6,   0,   0,   64,  128, 6,   19,  2,   17,  0,   3,   3,   0,   47,  0,   109, 3,
    2,   1,   64,  128, 7,   23,  0,   87,  0,   1,   1,   5,   46,  5,   105, 6,   0,   0,   72,  0,   21,  248, 246,
    5,   80,  1,   246, 1,   1,   5,   12,  0,   134, 6,   0,   0,   88,  0,   22,  0,   1,   10,  83,  2,   207, 1,
    1,   0,   3,   5,   138, 6,   0,   0,   64,  0,   23,  0,   0,   36,  83,  2,   207, 1,   1,   0,   3,   0,   133,
    6,   0,   0,   64,  0,   24,  0,   0,   35,  16,  0,   33,  0,   1,   1,   5,   4,   5,   126, 6,   0,   0,   88,
    0,   25,  248, 245, 248, 245, 255, 0,   0,   0};

u8 g_AreaScript0[AREA130_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA130_SCRIPT_1_BYTES] = {244, 1, 192, 0, 255, 0, 0, 0};

u8 g_AreaScript2[AREA130_SCRIPT_2_BYTES] = {244, 2, 96, 0, 255, 0, 0, 0};

u8 g_AreaScript3[AREA130_SCRIPT_3_BYTES] = {161, 1, 146, 8, 26, 159, 227, 31, 162, 226, 0, 36, 255, 0, 0, 0};

u8 g_AreaScript4[AREA130_SCRIPT_4_BYTES] = {161, 1,   227, 38, 146, 2,   40, 159, 162, 161, 3,   145, 2,  42,  159, 227,
                                            40,  222, 2,   95, 162, 161, 5,  148, 2,   34,  159, 227, 41, 162, 255, 0};

u8 g_AreaScript5[AREA130_SCRIPT_5_BYTES] = {161, 1, 147, 254, 38, 159, 227, 50, 162, 226, 0, 52, 255, 0, 0, 0};

u8 g_AreaScript6[AREA130_SCRIPT_6_BYTES] = {161, 2, 147, 254, 38, 159, 226, 0, 52, 255, 0, 0};

u8 g_AreaScript7[AREA130_SCRIPT_7_BYTES] = {161, 1,   145, 254, 40, 159, 95,  95,  227, 59,
                                            162, 161, 4,   145, 0,  38,  159, 255, 0,   0};

u8 g_AreaScript8[AREA130_SCRIPT_8_BYTES] = {244, 1, 160, 0, 161, 1, 14, 2, 0, 0, 253, 255};

u8 g_AreaScript9[AREA130_SCRIPT_9_BYTES] = {244, 1, 160, 0, 161, 4, 14, 2, 0, 0, 253, 255};

u8 g_AreaScript10[AREA130_SCRIPT_10_BYTES] = {
    161, 1,  145, 8,  30,  159, 161, 2,   14,  2,  0, 0, 253, 14,  3,  0,  1,  238, 60,  14,  5,   0, 0,   253,
    227, 60, 95,  95, 162, 161, 5,   238, 14,  4,  0, 1, 222, 8,   95, 95, 95, 95,  14,  5,   0,   0, 253, 162,
    161, 8,  14,  3,  0,   1,   238, 26,  238, 14, 6, 0, 0,   253, 14, 0,  0,  0,   253, 162, 255, 0, 0,   0};

u8 g_AreaScript11[AREA130_SCRIPT_11_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript12[AREA130_SCRIPT_12_BYTES] = {161, 2,  14, 2, 0, 0,   253, 162, 161, 6,  14,  6, 0, 0,
                                              253, 14, 0,  0, 0, 253, 162, 226, 0,   72, 255, 0, 0, 0};

u8* g_AreaScripts[AREA130_SCRIPTS_COUNT] = {g_AreaScript0,  g_AreaScript1,  g_AreaScript2, g_AreaScript3, g_AreaScript4,
                                            g_AreaScript5,  g_AreaScript6,  g_AreaScript7, g_AreaScript8, g_AreaScript9,
                                            g_AreaScript10, g_AreaScript11, g_AreaScript12};

u8 g_AreaSetupChain0[AREA130_SETUP_CHAIN_0_BYTES] = {241, 2, 4,  208, 0,   0, 5, 253, 241, 2,   12,  208,
                                                     0,   0, 26, 253, 208, 0, 0, 75,  254, 254, 255, 0};

u8 g_AreaSetupChain1[AREA130_SETUP_CHAIN_1_BYTES] = {241, 2, 4, 208, 0, 0, 6, 253, 208, 0, 0, 27, 254, 255, 0, 0};

u8 g_AreaSetupChain2[AREA130_SETUP_CHAIN_2_BYTES] = {241, 2, 4,  208, 0,   0, 7, 253, 241, 2,   12,  208,
                                                     0,   0, 28, 253, 208, 0, 0, 76,  254, 254, 255, 0};

u8 g_AreaSetupChain3[AREA130_SETUP_CHAIN_3_BYTES] = {241, 2, 4, 208, 0, 0, 14, 253, 208, 0, 0, 29, 254, 255, 0, 0};

u8 g_AreaSetupChain4[AREA130_SETUP_CHAIN_4_BYTES] = {241, 2,   4,   208, 0,   0,   16,  253, 241, 2, 9,   208, 0,   0,
                                                     30,  253, 208, 0,   255, 255, 208, 8,   128, 5, 254, 254, 255, 0};

u8 g_AreaSetupChain5[AREA130_SETUP_CHAIN_5_BYTES] = {241, 2,   4,   208, 0,   0, 17,  253, 208, 0,
                                                     255, 255, 208, 8,   128, 1, 254, 255, 0,   0};

u8 g_AreaSetupChain6[AREA130_SETUP_CHAIN_6_BYTES] = {241, 2, 4, 208, 0, 0, 19, 253, 208, 0, 0, 32, 254, 255, 0, 0};

u8 g_AreaSetupChain7[AREA130_SETUP_CHAIN_7_BYTES] = {241, 2, 4,  208, 0,   0, 20, 253, 241, 2,   12,  208,
                                                     0,   0, 33, 253, 208, 0, 0,  77,  254, 254, 255, 0};

u8 g_AreaSetupChain8[AREA130_SETUP_CHAIN_8_BYTES] = {241, 12,  152, 208, 0, 255, 255, 208, 8, 128,
                                                     65,  253, 208, 0,   0, 74,  254, 255, 0, 0};

u8 g_AreaSetupChain9[AREA130_SETUP_CHAIN_9_BYTES] = {241, 2, 12, 208, 0, 0, 34, 253, 208, 0, 0, 78, 254, 255, 0, 0};

u8* g_AreaSetupLists[AREA130_SETUP_LISTS_COUNT] = {
    g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2, g_AreaSetupChain3, g_AreaSetupChain4,
    g_AreaSetupChain5, g_AreaSetupChain6, g_AreaSetupChain7, g_AreaSetupChain8, g_AreaSetupChain9};

/* D_801F46F8 */
u8 g_AreaParchSetupListsPadding[AREA130_PARCH_SETUP_LISTS_PADDING_BYTES] = {0, 0, 0, 0};

u8 g_AreaScript14_0[AREA130_SCRIPT_14_0_BYTES] = {131, 0, 1, 1};

u8 g_AreaScript14_1[AREA130_SCRIPT_14_1_BYTES] = {131, 2, 3, 3};

u8 g_AreaScript14_2[AREA130_SCRIPT_14_2_BYTES] = {3, 7, 128, 128, 4, 5, 6, 0};

u8 g_AreaScript14_3[AREA130_SCRIPT_14_3_BYTES] = {3, 7, 128, 128, 7, 8, 9, 0};

u8 g_AreaScript14_4[AREA130_SCRIPT_14_4_BYTES] = {3, 7, 128, 128, 10, 11, 12, 0};

u8 g_AreaScript14_5[AREA130_SCRIPT_14_5_BYTES] = {3, 7, 128, 128, 13, 14, 15, 0};

u8 g_AreaScript14_6[AREA130_SCRIPT_14_6_BYTES] = {161, 2,  222, 0,  99,  84, 96, 82,  100, 84,  99, 84,  96, 82,
                                                  100, 84, 227, 35, 222, 1,  95, 227, 37,  160, 3,  161, 3,  239};

u8 g_AreaScript14_7[AREA130_SCRIPT_14_7_BYTES] = {161, 3, 239, 0};

u8 g_AreaScript14_8[AREA130_SCRIPT_14_8_BYTES] = {161, 2,  98, 84, 96, 82,  98,  84,  96, 82,  95,  162,
                                                  161, 4,  98, 84, 96, 82,  222, 3,   95, 95,  162, 161,
                                                  6,   98, 84, 96, 82, 160, 7,   161, 99, 239, 0,   0};

u8 g_AreaScript14_9[AREA130_SCRIPT_14_9_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_10[AREA130_SCRIPT_14_10_BYTES] = {13, 41,  0,   84,  0,   40,  95, 95,  32,  24, 147,
                                                    0,  38,  159, 162, 161, 2,   16, 72,  222, 4,  227,
                                                    51, 222, 5,   160, 3,   161, 3,  239, 0,   0};

u8 g_AreaScript14_11[AREA130_SCRIPT_14_11_BYTES] = {13, 40, 5, 86, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_12[AREA130_SCRIPT_14_12_BYTES] = {13, 42, 0, 88, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_13[AREA130_SCRIPT_14_13_BYTES] = {13, 41,  0,   84,  0,   40,  95, 95,  32, 24, 222, 4,   95,  95,
                                                    95, 95,  227, 55,  147, 0,   38, 159, 32, 40, 88,  227, 56,  14,
                                                    17, 0,   0,   253, 95,  162, 14, 85,  0,  0,  253, 14,  3,   0,
                                                    0,  253, 162, 161, 3,   228, 32, 24,  16, 72, 161, 6,   239, 0};

u8 g_AreaScript14_14[AREA130_SCRIPT_14_14_BYTES] = {13, 40,  5,   86,  0,   24, 161, 2,   222, 6,   95,
                                                    95, 95,  95,  227, 57,  95, 162, 227, 58,  162, 227,
                                                    51, 217, 161, 5,   222, 5,  162, 161, 6,   239};

u8 g_AreaScript14_15[AREA130_SCRIPT_14_15_BYTES] = {13, 42, 0, 88, 0, 24, 161, 2, 222, 7, 161, 6, 239, 0, 0, 0};

u8 g_AreaScript14_16[AREA130_SCRIPT_14_16_BYTES] = {13,  41, 0,   84,  0,  40,  95, 95, 32,  24,  222, 4,   162,
                                                    161, 3,  14,  29,  0,  0,   84, 14, 1,   0,   0,   82,  162,
                                                    161, 6,  145, 0,   36, 159, 95, 95, 95,  227, 61,  162, 148,
                                                    0,   32, 159, 161, 9,  149, 0,  36, 159, 161, 99,  239, 0};

u8 g_AreaScript14_17[AREA130_SCRIPT_14_17_BYTES] = {13,  40, 0,   86, 0,   24, 161, 4,  222, 9, 161, 7,
                                                    222, 11, 161, 9,  222, 13, 161, 99, 239, 0, 0,   0};

u8 g_AreaScript14_18[AREA130_SCRIPT_14_18_BYTES] = {13,  42,  0,   88, 0,  24,  161, 4,   222, 10, 95,  95, 95, 162,
                                                    161, 7,   222, 12, 95, 95,  95,  162, 161, 9,  222, 14, 95, 95,
                                                    95,  227, 63,  95, 95, 162, 161, 99,  239, 0,  0,   0};

u8 g_AreaScript14_19[AREA130_SCRIPT_14_19_BYTES] = {
    13,  41,  0,   83,  0,  24,  95, 95, 14,  29,  0,   0,  84,  14, 1,   0,  0,   82, 14, 29,  0,  0,   84,
    14,  1,   0,   0,   82, 227, 65, 14, 29,  0,   0,   84, 14,  1,  0,   0,  82,  95, 95, 227, 66, 162, 148,
    0,   32,  159, 161, 3,  145, 0,  36, 159, 162, 227, 68, 222, 15, 227, 69, 146, 0,  36, 159, 88, 227, 70,
    162, 161, 7,   14,  29, 0,   0,  84, 14,  1,   0,   0,  82,  14, 29,  0,  0,   84, 14, 1,   0,  0,   82,
    227, 71,  14,  29,  0,  0,   84, 14, 1,   0,   0,   82, 160, 10, 161, 10, 239, 0,  0,  0};

u8 g_AreaScript14_20[AREA130_SCRIPT_14_20_BYTES] = {13,  40, 0,   86, 0,   24, 161, 1, 222, 11,
                                                    161, 5,  222, 9,  161, 10, 239, 0, 0,   0};

u8 g_AreaScript14_21[AREA130_SCRIPT_14_21_BYTES] = {13, 40,  0,   88, 0,   24, 161, 1,  222, 12,  95,  95, 95,  227,
                                                    67, 162, 161, 5,  222, 10, 95,  95, 95,  162, 161, 10, 239, 0};

u8* g_AreaScripts14[AREA130_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21};

u8 g_AreaCameraScript0[AREA130_CAMERA_SCRIPT_0_BYTES] = {239, 0, 0, 0};

u8* g_AreaCameraScripts[AREA130_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

PanelPiece g_AreaDefTarget0[AREA130_DEF_TARGET_0_COUNT] = {
    {3,
     {{80, -80, -48}, {-80, -80, -48}, {80, -64, 0}, {-80, -64, 0}},
     {0, -3942, 1113},
     {0x88C8, 0x88E7, 0x93C8, 0x93E7}                                                                                         },
    {3, {{-80, 64, -48}, {80, 64, -48}, {-80, 48, 0}, {80, 48, 0}},          {0, 3942, 1113}, {0xABE7, 0xABC8, 0xA0E7, 0xA0C8}},
    {3,
     {{128, 48, -16}, {144, 48, -48}, {128, -48, -16}, {144, -64, -48}},
     {3894, 0, 1270},
     {0xA3BB, 0xA3B0, 0x8CBB, 0x8CB0}                                                                                         },
    {3,
     {{-128, 48, -16}, {-128, -48, -16}, {-144, 48, -48}, {-144, -64, -48}},
     {-3894, 0, 1270},
     {0xA3F4, 0x8CF4, 0xA3FF, 0x8CFF}                                                                                         },
    {3,
     {{-144, -64, -48}, {-128, -48, -16}, {-80, -80, -48}, {-80, -64, 0}},
     {-1433, -3414, 1752},
     {0x88F3, 0x93F3, 0x88E8, 0x93E8}                                                                                         },
    {3,
     {{144, -64, -48}, {80, -80, -48}, {128, -48, -16}, {80, -64, 0}},
     {888, -3848, 1086},
     {0x88BC, 0x88C7, 0x93BC, 0x93C7}                                                                                         },
    {3,
     {{-144, 48, -48}, {-80, 64, -48}, {-128, 48, -16}, {-80, 48, 0}},
     {-888, 3848, 1086},
     {0xABF3, 0xABE8, 0xA0F3, 0xA0E8}                                                                                         },
    {3,
     {{144, 48, -48}, {128, 48, -16}, {80, 64, -48}, {80, 48, 0}},
     {1433, 3414, 1752},
     {0xABBC, 0xA0BC, 0xABC7, 0xA0C7}                                                                                         },
    {3,
     {{-80, 48, -96}, {-80, -64, -96}, {80, 48, -96}, {80, -64, -96}},
     {0, 0, -ONE},
     {0x60E7, 0x77E7, 0x60C8, 0x77C8}                                                                                         },
    {3,
     {{-80, 48, -96}, {-128, 48, -80}, {-80, -64, -96}, {-128, -48, -80}},
     {-1014, 0, -3968},
     {0x60E8, 0x60F3, 0x77E8, 0x77F3}                                                                                         },
    {3,
     {{80, 48, -96}, {80, -64, -96}, {128, 48, -80}, {128, -48, -80}},
     {1014, 0, -3968},
     {0x60C7, 0x77C7, 0x60BC, 0x77BC}                                                                                         },
    {3,
     {{80, 48, -96}, {128, 48, -80}, {80, 64, -48}, {144, 48, -48}},
     {1433, 3414, -1752},
     {0x5FC7, 0x5FBC, 0x54C7, 0x54BC}                                                                                         },
    {3,
     {{-80, 48, -96}, {-80, 64, -48}, {-128, 48, -80}, {-144, 48, -48}},
     {-888, 3848, -1086},
     {0x5FE8, 0x54E8, 0x5FF3, 0x54F3}                                                                                         },
    {3,
     {{128, 48, -80}, {128, -48, -80}, {144, 48, -48}, {144, -64, -48}},
     {3894, 0, -1270},
     {0x60BB, 0x77BB, 0x60B0, 0x77B0}                                                                                         },
    {3,
     {{-128, 48, -80}, {-144, 48, -48}, {-128, -48, -80}, {-144, -64, -48}},
     {-3894, 0, -1270},
     {0x60F4, 0x60FF, 0x77F4, 0x77FF}                                                                                         },
    {3,
     {{80, -64, -96}, {80, -80, -48}, {128, -48, -80}, {144, -64, -48}},
     {888, -3848, -1086},
     {0x78C7, 0x83C7, 0x7ABC, 0x83BC}                                                                                         },
    {3,
     {{-80, -64, -96}, {-128, -48, -80}, {-80, -80, -48}, {-144, -64, -48}},
     {-1433, -3414, -1752},
     {0x78E8, 0x78F3, 0x83E8, 0x83F3}                                                                                         },
    {3,
     {{-80, 48, -96}, {80, 48, -96}, {-80, 64, -48}, {80, 64, -48}},
     {0, 3942, -1113},
     {0x5FE7, 0x5FC8, 0x54E7, 0x54C8}                                                                                         },
    {3,
     {{80, -64, -96}, {-80, -64, -96}, {80, -80, -48}, {-80, -80, -48}},
     {0, -3942, -1113},
     {0x78C8, 0x78E7, 0x83C8, 0x83E7}                                                                                         },
};

PanelPiece g_AreaDefTarget1[AREA130_DEF_TARGET_1_COUNT] = {
    {4,
     {{144, -112, 0}, {144, -112, -32}, {96, -112, -16}, {96, -112, -32}},
     {0, -ONE, 0},
     {0x8C6B, 0x8C66, 0x8168, 0x8164}},
    {4,
     {{144, -112, 0}, {144, -48, -16}, {144, -112, -32}, {144, -48, -48}},
     {ONE, 0, 0},
     {0x9BA6, 0x9898, 0x96A6, 0x9098}},
    {4,
     {{144, -48, -16}, {144, 48, -16}, {144, -48, -48}, {144, 48, -48}},
     {ONE, 0, 0},
     {0x9898, 0x9884, 0x9098, 0x9084}},
    {4,
     {{144, 112, 0}, {144, 112, -32}, {144, 48, -16}, {144, 48, -48}},
     {ONE, 0, 0},
     {0x9B79, 0x9679, 0x9884, 0x9084}},
    {4,
     {{144, 112, 0}, {96, 112, -16}, {144, 112, -32}, {96, 112, -32}},
     {0, ONE, 0},
     {0x8D6E, 0x8271, 0x8D73, 0x8275}},
    {4,
     {{-32, -96, -16}, {-32, -96, -32}, {-128, -80, -16}, {-128, -80, -32}},
     {-585, -4054, 0},
     {0x6868, 0x6864, 0x5668, 0x5664}},
    {4,
     {{-128, -80, -16}, {-128, -80, -32}, {-160, -48, -32}, {-160, -48, -48}},
     {-3547, -2049, 0},
     {0xA879, 0xA379, 0xA582, 0xA082}},
    {4,
     {{-160, -48, -32}, {-160, -48, -48}, {-160, 48, -32}, {-160, 48, -48}},
     {-4065, -503, 0},
     {0xA582, 0xA082, 0xA597, 0xA097}},
    {4,
     {{-160, 112, 0}, {-160, 48, -32}, {-160, 112, -32}, {-160, 48, -48}},
     {-ONE, 0, 0},
     {0xABA2, 0xA597, 0xA5A2, 0xA097}},
    {4,
     {{-160, 112, 0}, {-160, 112, -32}, {-32, 112, -16}, {-32, 112, -32}},
     {0, ONE, 0},
     {0x516E, 0x5173, 0x6A71, 0x6A75}},
    {4,
     {{144, -112, -32}, {144, -48, -48}, {96, -112, -32}, {96, -48, -64}},
     {775, -1343, -3791},
     {0x8CA7, 0x8C99, 0x80A7, 0x8099}},
    {4,
     {{96, -112, -16}, {96, -112, -32}, {-32, -96, -16}, {-32, -96, -32}},
     {-427, -4074, 0},
     {0x8168, 0x8164, 0x6868, 0x6864}},
    {4,
     {{-160, -48, -48}, {-128, -80, -32}, {-32, -48, -64}, {-32, -96, -32}},
     {-181, -1255, -3895},
     {0x5399, 0x57A1, 0x6899, 0x68A3}},
    {4,
     {{144, 112, -32}, {96, 112, -32}, {144, 48, -48}, {96, 48, -64}},
     {753, 1630, -3681},
     {0x8C79, 0x8079, 0x8C84, 0x8084}},
    {4,
     {{96, 112, -16}, {-32, 112, -16}, {96, 112, -32}, {-32, 112, -32}},
     {0, ONE, 0},
     {0x8271, 0x6A71, 0x8275, 0x6A75}},
    {4,
     {{-160, 112, -32}, {-160, 48, -48}, {-32, 112, -32}, {-32, 48, -64}},
     {-347, 1653, -3732},
     {0x5179, 0x5184, 0x6879, 0x6884}},
    {4,
     {{-32, 112, -32}, {-32, 48, -64}, {96, 112, -32}, {96, 48, -64}},
     {0, 1659, -3745},
     {0x6879, 0x6884, 0x8079, 0x8084}},
    {4,
     {{144, 48, -48}, {96, 48, -64}, {144, -48, -48}, {96, -48, -64}},
     {821, 0, -4013},
     {0x8C84, 0x8084, 0x8C99, 0x8099}},
    {4,
     {{96, -112, -32}, {96, -48, -64}, {-32, -96, -32}, {-32, -48, -64}},
     {0, -1368, -3861},
     {0x80A7, 0x8099, 0x68A3, 0x6899}},
    {4,
     {{-160, 48, -48}, {-160, -48, -48}, {-32, 48, -64}, {-32, -48, -64}},
     {-417, -52, -4074},
     {0x5184, 0x5399, 0x6884, 0x6899}},
    {4,
     {{96, -48, -64}, {96, 48, -64}, {-32, -48, -64}, {-32, 48, -64}},
     {0, 0, -ONE},
     {0x8099, 0x8084, 0x6899, 0x6884}},
};

AreaDefRow g_AreaDefRows[AREA130_DEF_ROWS_COUNT] = {
    {{19, 0, 0, 0},  g_AreaDefTarget0},
    {{21, 1, 0, 16}, g_AreaDefTarget1}
};

PORT(const)
Callback g_AreaAreaScripts[AREA130_AREA_SCRIPTS_COUNT] = {Area_ParchSpawnType4AtMember0,
                                                          Area_ParchSpawnType3AtMember0,
                                                          Area_StopSequence,
                                                          Area_PlaySequence,
                                                          Area_FadeOutSequence,
                                                          Area_PlayBGM,
                                                          Area_ParchSpawnType3AtMember1,
                                                          Area_ParchSpawnType3AtMember2,
                                                          Area_ParchSpawnEffect78,
                                                          Area_ParchSpawnType1AtMember1,
                                                          Area_ParchSpawnType1AtMember2,
                                                          Area_ParchSpawnType4AtMember1,
                                                          Area_ParchSpawnType4AtMember2,
                                                          Area_ParchSpawnType5AtMember1,
                                                          Area_ParchSpawnType5AtMember2,
                                                          Area_GiveSeaCharts};

PORT(const) Callback g_AreaSteps[AREA130_STEPS_COUNT] = {Area_AnswerParchConfirm};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[6],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       8,
                       2,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F5058 */
u16 g_AreaParchChoiceMessages[AREA130_PARCH_CHOICE_MESSAGES_COUNT] = {53, 54};
