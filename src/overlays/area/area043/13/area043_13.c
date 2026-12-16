/* area043: one source file; the bytes show no boundary inside this image. */
#include "area043_13.h"

#define AREA043_EXITS_BYTES           60
#define AREA043_UNK_2_C_BYTES         72
#define AREA043_SETUP_STREAM_BYTES    196
#define AREA043_SCRIPT_0_BYTES        4
#define AREA043_SCRIPT_1_BYTES        164
#define AREA043_SCRIPT_2_BYTES        4
#define AREA043_SCRIPT_3_BYTES        12
#define AREA043_SCRIPT_4_BYTES        60
#define AREA043_SCRIPT_5_BYTES        116
#define AREA043_SCRIPT_6_BYTES        44
#define AREA043_SCRIPTS_COUNT         7
#define AREA043_SCRIPT_14_0_BYTES     8
#define AREA043_SCRIPT_14_1_BYTES     8
#define AREA043_SCRIPT_14_2_BYTES     8
#define AREA043_SCRIPT_14_3_BYTES     8
#define AREA043_SCRIPT_14_4_BYTES     8
#define AREA043_SCRIPT_14_5_BYTES     8
#define AREA043_SCRIPT_14_6_BYTES     12
#define AREA043_SCRIPT_14_7_BYTES     8
#define AREA043_SCRIPT_14_8_BYTES     40
#define AREA043_SCRIPT_14_9_BYTES     40
#define AREA043_SCRIPT_14_10_BYTES    184
#define AREA043_SCRIPT_14_11_BYTES    16
#define AREA043_SCRIPT_14_12_BYTES    8
#define AREA043_SCRIPT_14_13_BYTES    4
#define AREA043_SCRIPT_14_14_BYTES    8
#define AREA043_SCRIPT_14_15_BYTES    44
#define AREA043_SCRIPT_14_16_BYTES    84
#define AREA043_SCRIPT_14_17_BYTES    264
#define AREA043_SCRIPT_14_18_BYTES    84
#define AREA043_SCRIPTS_14_COUNT      19
#define AREA043_CAMERA_SCRIPT_0_BYTES 24
#define AREA043_CAMERA_SCRIPTS_COUNT  1
#define AREA043_SETUP_CHAIN_0_BYTES   24
#define AREA043_SETUP_CHAIN_1_BYTES   24
#define AREA043_SETUP_CHAIN_2_BYTES   20
#define AREA043_SETUP_LISTS_COUNT     3
#define AREA043_AREA_SCRIPTS_COUNT    3

/* func_801F2C04 */
MATCH static void Area_UpdateActorStep(void) {
    SYS_DISPATCH_BYTE(g_AreaActorStepHandlers, SELF(Actor)->vars[1]);
}

/* func_801F2C48 */
MATCH void Area_MikbaFadeOutStart(void) {
    Actor* tint;

    g_CurrentActor->fade_slot = GFX_PaletteAllocFade(g_Self, 0, 0, 0, 1);
    SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    /* The ActorTint word: its flags byte and three signed fade steps; unk_04 and
     * unk_7E have no names. */
    tint                          = SELF(Actor);
    tint->tint.delta.b            = -0x40;
    tint->tint.delta.g            = -0x40;
    tint->tint.delta.r            = -0x40;
    SELF(Actor)->tint.rgb.flags   = 1;
    SELF(Actor)->scale_flag       = 2;
    SELF(Actor)->vars[1]          = 1;
    g_CurrentActor->script_cursor = g_CurrentActor->script_cursor - 2;
}

/* func_801F2D0C */
MATCH void Area_MikbaFadeOutStep(void) {
    s8     tune_a;
    s8     tune_b;
    s8     tune_c;
    Actor* spad;
    Actor* spad2;

    spad   = SELF(Actor);
    tune_a = spad->tint.delta.r;
    if (tune_a != -0x80) {
        spad->tint.delta.r = (tune_a - 2);
    }
    spad2  = SELF(Actor);
    tune_b = spad2->tint.delta.g;
    if (tune_b != -0x80) {
        spad2->tint.delta.g = (tune_b - 2);
        spad2               = SELF(Actor);
    }
    tune_c = spad2->tint.delta.b;
    if (tune_c != -0x80) {
        spad2->tint.delta.b = (tune_c - 2);
    }
    SELF(Actor)->scale.x += 2048;
    SELF(Actor)->scale.y += 2048;
    if ((SELF(Actor)->tint.raw & ~0xFF) == 0x80808000) {
        GFX_PaletteFreeFade(g_CurrentActor->fade_slot);
        SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
        SELF(Actor)->vars[1] = 0;
    } else {
        g_CurrentActor->script_cursor -= 2;
    }
}

/* func_801F2E28 */
MATCH static void Area_MikbaSpawnEffect(void) {
    u8 slot;

    slot                        = Actor_FindFreeSpawned();
    g_ScratchPad.cells.bytes[0] = slot;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
        /* Kept: retail re-reads the staged slot byte for every row store, so this index must come
         * back from the scratchpad instead of from the local. */
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x37;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].script_section = 0x64;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 1;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].area_slot      = 0;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.x.fixed    = SELF(Actor)->pos.x.fixed;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.y.fixed    = SELF(Actor)->pos.y.fixed;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.z.fixed    = SELF(Actor)->pos.z.fixed + TO_COORD(128);
    }
}

/* func_801F2FBC */
MATCH static void Area_MikbaSetupFadeActor(void) {
    Actor* work;

    GFX_PaletteFreeFadeTarget(g_Self);
    Area_SceneSelectRecord(0x1BD);
    Script_Select(0);
    SELF(Actor)->mirror         = 0;
    SELF(Actor)->scale.x        = 57344;
    SELF(Actor)->scale.y        = 57344;
    g_CurrentActor->fade_slot   = GFX_PaletteAllocFade(SELF(u8), 0, 0, 0, 1);
    SELF(Actor)->tint.rgb.flags = 1;
    work                        = SELF(Actor);
    work->tint.delta.b          = 0x14;
    work->tint.delta.g          = 0x14;
    work->tint.delta.r          = 0x14;
    SELF(Actor)->rotation       = 3;
}

/* func_801F3070 */
MATCH void Area_MikbaActivateSwitch(void) {
    SYS_SetFlag(g_SaveData.scene_event_flags, 127U);
    Area_CellSetPalette(68, 11);
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
}

u8 g_AreaExits[AREA043_EXITS_BYTES] = {35, 1,   115, 0,  0,  26, 0,  53,  0,  2,  4,   0,  12, 21,  43,
                                       0,  128, 61,  0,  13, 0,  2,  1,   0,  61, 14,  43, 0,  128, 12,
                                       0,  22,  0,   2,  5,  0,  68, 10,  43, 0,  128, 80, 0,  34,  0,
                                       2,  1,   0,   80, 35, 43, 0,  128, 68, 0,  11,  0,  2,  5,   0};

u8 g_AreaUnk2C[AREA043_UNK_2_C_BYTES] = {
    57, 4,  1,   2, 46, 2,   255, 0, 63, 4,  1,   2, 1,  128, 0, 0, 57, 11, 135, 2, 47, 3,   0, 0,
    78, 5,  1,   2, 1,  128, 0,   0, 78, 30, 136, 1, 48, 20,  0, 0, 79, 29, 8,   1, 1,  128, 0, 0,
    80, 28, 136, 1, 49, 14,  0,   0, 81, 28, 8,   1, 1,  128, 0, 0, 68, 10, 1,   2, 2,  192, 2, 0};

u8 g_AreaSetupStream[AREA043_SETUP_STREAM_BYTES] = {
    240, 0,   8,   240, 2,   20,  241, 2,   21,  112, 1,   189, 3,   3,   0,   14, 0,   25,  4,   2,   0,  201,
    255, 255, 4,   0,   0,   1,   193, 0,   3,   3,   0,   23,  0,   25,  4,   2,  0,   200, 255, 255, 1,  0,
    1,   193, 131, 3,   3,   0,   14,  0,   25,  4,   2,   0,   201, 255, 255, 6,  0,   1,   201, 0,   3,  3,
    0,   25,  0,   25,  4,   2,   0,   136, 255, 255, 2,   1,   0,   36,  0,   3,  3,   5,   9,   5,   25, 4,
    2,   0,   25,  255, 255, 3,   253, 5,   1,   200, 0,   3,   3,   5,   14,  5,  24,  4,   2,   0,   8,  255,
    255, 5,   254, 254, 254, 240, 0,   14,  240, 2,   19,  241, 2,   20,  24,  1,  193, 0,   3,   3,   0,  14,
    0,   25,  6,   0,   0,   88,  255, 255, 254, 254, 254, 240, 8,   1,   16,  0,  144, 0,   3,   3,   0,  59,
    5,   8,   6,   0,   0,   8,   128, 0,   16,  0,   144, 0,   3,   3,   0,   65, 5,   11,  6,   0,   0,  24,
    128, 1,   254, 144, 0,   75,  0,   0,   81,  0,   30,  97,  48,  3,   0,   0,  255, 0,   0,   0};

u8 g_AreaScript0[AREA043_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA043_SCRIPT_1_BYTES] = {
    161, 2,   14,  2,   1,   1,   74,  14,  1,   1,   0,   95,  2,   255, 3,   154, 0,   40,  159, 14,  0,
    0,   0,   84,  14,  0,   1,   0,   88,  157, 0,   40,  159, 162, 161, 4,   227, 1,   161, 6,   156, 5,
    40,  14,  0,   0,   0,   88,  14,  1,   1,   0,   159, 232, 3,   162, 14,  2,   1,   1,   242, 7,   12,
    162, 76,  14,  1,   1,   0,   161, 9,   153, 0,   40,  159, 14,  0,   0,   0,   88,  14,  0,   1,   0,
    88,  227, 2,   162, 161, 11,  147, 0,   40,  159, 227, 4,   162, 161, 13,  148, 5,   40,  14,  3,   1,
    0,   253, 178, 5,   227, 5,   145, 0,   40,  159, 162, 95,  85,  178, 3,   14,  5,   1,   0,   253, 161,
    15,  14,  6,   1,   1,   238, 227, 6,   162, 161, 19,  165, 30,  164, 0,   230, 161, 27,  196, 2,   1,
    0,   1,   0,   135, 162, 161, 29,  196, 2,   0,   16,  255, 254, 2,   250, 15,  230};

u8 g_AreaScript2[AREA043_SCRIPT_2_BYTES] = {161, 5, 136, 230};

u8 g_AreaScript3[AREA043_SCRIPT_3_BYTES] = {244, 3, 224, 0, 161, 9, 235, 178, 1, 255, 0, 0};

u8 g_AreaScript4[AREA043_SCRIPT_4_BYTES] = {201, 3,   192, 32,  32,  32, 0,   161, 19,  86,  178, 6,   165, 30,  235,
                                            194, 1,   1,   1,   80,  2,  251, 31,  161, 22,  14,  1,   0,   0,   95,
                                            84,  178, 7,   253, 161, 24, 14,  3,   0,   0,   253, 162, 161, 27,  162,
                                            161, 29,  178, 8,   196, 2,  0,   16,  255, 254, 2,   250, 15,  230, 0};

u8 g_AreaScript5[AREA043_SCRIPT_5_BYTES] = {
    161, 36,  149, 0,  45, 159, 161, 42, 14,  0,   0,  0,  82, 162, 227, 24,  162, 14,  2,   0,   0,   84, 14, 0,
    0,   0,   84,  14, 3,  0,   0,   84, 14,  0,   0,  0,  84, 2,   236, 1,   227, 25,  162, 161, 46,  14, 4,  1,
    0,   253, 14,  2,  0,  0,   227, 26, 162, 161, 48, 14, 0,  0,   0,   82,  227, 27,  14,  2,   0,   0,  84, 14,
    0,   0,   0,   84, 14, 3,   0,   0,  84,  14,  0,  0,  0,  84,  2,   236, 1,   162, 161, 50,  147, 0,  45, 159,
    161, 53,  14,  1,  0,  0,   84,  14, 0,   0,   0,  84, 95, 227, 31,  162, 161, 0,   230, 0};

u8 g_AreaScript6[AREA043_SCRIPT_6_BYTES] = {192, 0,   0, 0,   1, 198, 0, 32, 32,  161, 19,  14, 8,   1,  1,
                                            235, 195, 2, 0,   4, 0,   2, 2,  250, 63,  222, 2,  195, 2,  0,
                                            2,   0,   1, 193, 2, 2,   2, 2,  252, 15,  164, 30, 82,  230};

u8* g_AreaScripts[AREA043_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3,
                                            g_AreaScript4, g_AreaScript5, g_AreaScript6};

u8 g_AreaScript14_0[AREA043_SCRIPT_14_0_BYTES] = {243, 0, 1, 1, 0, 0, 0, 0};

u8 g_AreaScript14_1[AREA043_SCRIPT_14_1_BYTES] = {3, 7, 8, 4, 2, 3, 4, 0};

u8 g_AreaScript14_2[AREA043_SCRIPT_14_2_BYTES] = {3, 7, 4, 128, 5, 6, 7, 0};

u8 g_AreaScript14_3[AREA043_SCRIPT_14_3_BYTES] = {3, 7, 4, 128, 8, 9, 7, 0};

u8 g_AreaScript14_4[AREA043_SCRIPT_14_4_BYTES] = {3, 7, 4, 8, 10, 11, 12, 0};

u8 g_AreaScript14_5[AREA043_SCRIPT_14_5_BYTES] = {3, 7, 4, 8, 7, 7, 7, 0};

u8 g_AreaScript14_6[AREA043_SCRIPT_14_6_BYTES] = {160, 0, 140, 146, 159, 162, 200, 7, 130, 255, 216, 0};

u8 g_AreaScript14_7[AREA043_SCRIPT_14_7_BYTES] = {161, 1, 200, 7, 130, 255, 239, 0};

u8 g_AreaScript14_8[AREA043_SCRIPT_14_8_BYTES] = {13,  0,  0,   0,   0,   72,  161, 17,  13, 26,  0,   27, 0, 72,
                                                  242, 7,  14,  200, 1,   130, 162, 161, 20, 217, 200, 7,  2, 145,
                                                  0,   40, 159, 162, 161, 22,  14,  73,  0,  0,   253, 255};

u8 g_AreaScript14_9[AREA043_SCRIPT_14_9_BYTES] = {13,  0,   0, 0,   0, 72,  161, 17,  13, 26,  0,   25, 0,   72,
                                                  242, 7,   8, 200, 6, 2,   161, 19,  84, 145, 0,   45, 187, 0,
                                                  0,   100, 8, 200, 7, 130, 162, 185, 0,  0,   255, 0};

u8 g_AreaScript14_10[AREA043_SCRIPT_14_10_BYTES] = {
    13, 0,   0,   0,   0,   130, 56,  162, 13,  25, 0,   25,  0,   131, 162, 200, 7,   130, 161, 10,  232, 2,  78,
    78, 227, 3,   162, 161, 12,  14,  51,  0,   0,  84,  14,  7,   0,   0,   84,  14,  43,  0,   0,   84,  14, 7,
    0,  0,   84,  88,  14,  51,  0,   0,   84,  14, 7,   0,   0,   84,  14,  43,  0,   0,   84,  14,  7,   0,  0,
    84, 2,   236, 1,   201, 1,   14,  80,  0,   0,  93,  178, 4,   253, 162, 161, 14,  14,  81,  0,   0,   92, 178,
    2,  253, 14,  82,  0,   0,   238, 162, 161, 16, 228, 88,  200, 5,   2,   162, 14,  74,  0,   0,   227, 7,  161,
    18, 228, 87,  147, 0,   40,  14,  49,  0,   0,  84,  14,  5,   0,   0,   84,  14,  41,  0,   0,   84,  14, 5,
    0,  0,   84,  2,   236, 2,   14,  33,  0,   0,  238, 162, 227, 8,   161, 21,  200, 7,   128, 162, 95,  84, 3,
    1,  178, 9,   14,  83,  0,   0,   253, 14,  84, 0,   0,   253, 95,  95,  95,  95,  95,  95,  162, 255, 0,  0};

u8 g_AreaScript14_11[AREA043_SCRIPT_14_11_BYTES] = {218, 227, 10,  162, 161, 25,  148, 5,
                                                    38,  159, 227, 11,  162, 255, 0,   0};

u8 g_AreaScript14_12[AREA043_SCRIPT_14_12_BYTES] = {14, 84, 0, 0, 201, 1, 255, 0};

u8 g_AreaScript14_13[AREA043_SCRIPT_14_13_BYTES] = {72, 255, 0, 0};

u8 g_AreaScript14_14[AREA043_SCRIPT_14_14_BYTES] = {72, 161, 29, 148, 5, 40, 159, 255};

u8 g_AreaScript14_15[AREA043_SCRIPT_14_15_BYTES] = {72,  161, 28, 227, 12,  14, 51,  0,  0,  84,  14,  7,   0, 0,   84,
                                                    14,  43,  0,  0,   84,  14, 7,   0,  0,  84,  2,   236, 3, 227, 13,
                                                    162, 145, 0,  40,  227, 14, 159, 95, 95, 162, 255, 0,   0, 0};

u8 g_AreaScript14_16[AREA043_SCRIPT_14_16_BYTES] = {
    13, 17,  0,   25,  0,   56,  161, 32,  14,  49,  0,   0,   82, 161, 33,  228, 84,  14,  33,  0,   0,
    84, 227, 17,  162, 161, 35,  14,  41,  0,   0,   82,  227, 18, 162, 149, 0,   38,  159, 228, 200, 1,
    2,  162, 161, 43,  145, 0,   45,  159, 200, 7,   2,   161, 50, 147, 0,   38,  159, 162, 161, 54,  200,
    3,  130, 162, 161, 56,  148, 5,   38,  159, 162, 228, 82,  14, 47,  0,   0,   161, 0,   239, 0,   0};

u8 g_AreaScript14_17[AREA043_SCRIPT_14_17_BYTES] = {
    13,  19,  0,   24,  0,   14,  85,  0,   0,   40,  161, 31,  218, 95,  95,  95,  95,  227, 15,  162, 238, 14,
    86,  0,   0,   84,  14,  85,  0,   2,   10,  84,  14,  87,  0,   0,   84,  14,  85,  0,   2,   10,  84,  2,
    234, 1,   227, 16,  162, 14,  86,  0,   0,   84,  14,  85,  0,   2,   10,  84,  14,  87,  0,   0,   84,  14,
    85,  0,   2,   10,  84,  2,   234, 1,   161, 34,  228, 200, 7,   130, 88,  162, 161, 37,  14,  78,  0,   0,
    253, 227, 19,  162, 161, 39,  228, 84,  88,  162, 161, 41,  200, 3,   2,   42,  88,  227, 21,  14,  47,  0,
    0,   86,  14,  3,   0,   0,   86,  14,  47,  0,   0,   86,  14,  3,   0,   0,   86,  2,   236, 1,   228, 200,
    7,   130, 227, 22,  14,  78,  0,   0,   253, 95,  95,  228, 227, 23,  88,  162, 161, 43,  145, 0,   45,  159,
    161, 45,  14,  51,  0,   0,   86,  14,  7,   0,   0,   86,  14,  51,  0,   0,   86,  14,  7,   0,   0,   86,
    2,   236, 1,   162, 161, 47,  146, 0,   45,  159, 88,  162, 161, 51,  146, 0,   45,  159, 14,  78,  0,   0,
    253, 162, 227, 30,  162, 161, 55,  228, 80,  200, 5,   2,   14,  75,  0,   0,   253, 95,  236, 227, 32,  14,
    76,  0,   0,   84,  14,  75,  0,   2,   10,  84,  14,  77,  0,   0,   84,  14,  75,  0,   2,   10,  84,  236,
    217, 14,  41,  0,   0,   162, 161, 57,  14,  74,  0,   1,   238, 227, 33,  162, 161, 0,   239, 0,   0,   0};

u8 g_AreaScript14_18[AREA043_SCRIPT_14_18_BYTES] = {
    13,  17, 0,   23,  0,   14,  89,  0,   0,   56,  161, 36,  149, 0,  38,  159, 161, 38,  228, 80,  200,
    3,   2,  14,  90,  0,   0,   253, 227, 20,  162, 161, 40,  228, 84, 162, 161, 44,  200, 5,   130, 14,
    82,  0,  0,   253, 161, 49,  228, 84,  200, 7,   130, 145, 0,   40, 227, 28,  14,  87,  0,   0,   253,
    227, 29, 162, 228, 84,  161, 52,  200, 5,   2,   14,  88,  0,   0,  253, 161, 0,   239, 0,   0,   0};

u8* g_AreaScripts14[AREA043_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,
    g_AreaScript14_5,  g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,
    g_AreaScript14_10, g_AreaScript14_11, g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14,
    g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17, g_AreaScript14_18};

u8 g_AreaCameraScript0[AREA043_CAMERA_SCRIPT_0_BYTES] = {232, 5,   161, 2,  232, 3,  243, 5, 20, 1,   128, 161,
                                                         7,   242, 7,   18, 161, 10, 232, 2, 46, 161, 0,   216};

u8* g_AreaCameraScripts[AREA043_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

u8 g_AreaSetupChain0[AREA043_SETUP_CHAIN_0_BYTES] = {244, 0, 246, 8,   208, 0,   0, 35, 248, 246, 9,   208,
                                                     0,   0, 36,  248, 247, 208, 0, 0,  35,  248, 245, 255};

u8 g_AreaSetupChain1[AREA043_SETUP_CHAIN_1_BYTES] = {244, 0, 246, 8,   208, 0,   0, 37, 248, 246, 9,   208,
                                                     0,   0, 38,  248, 247, 208, 0, 0,  37,  248, 245, 255};

u8 g_AreaSetupChain2[AREA043_SETUP_CHAIN_2_BYTES] = {241, 11,  4,   208, 0,   0,  42,  253, 208, 0,
                                                     255, 255, 208, 8,   128, 58, 254, 255, 0,   0};

u8* g_AreaSetupLists[AREA043_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2};

PORT(const)
Callback g_AreaAreaScripts[AREA043_AREA_SCRIPTS_COUNT] = {Area_UpdateActorStep, Area_MikbaSpawnEffect,
                                                          Area_MikbaSetupFadeActor};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[6],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       4,
                       8,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F37F8 */
PORT(const)
Callback g_AreaActorStepHandlers[AREA043_ACTOR_STEP_HANDLERS_COUNT] = {Area_MikbaFadeOutStart, Area_MikbaFadeOutStep};
