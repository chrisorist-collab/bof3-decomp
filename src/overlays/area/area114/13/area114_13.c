/* area114: one source file; the bytes show no boundary inside this image. */
#include "area114_13.h"
#include "hooks/mods.h"

#define AREA114_EXITS_BYTES                    36
#define AREA114_FISHERMAN_RANK_TILE_RUNS_BYTES 8
#define AREA114_SETUP_STREAM_BYTES             40
#define AREA114_SCRIPT_0_BYTES                 4
#define AREA114_SCRIPTS_COUNT                  1
#define AREA114_SETUP_CHAIN_0_BYTES            32
#define AREA114_SETUP_CHAIN_1_BYTES            28
#define AREA114_SETUP_LISTS_COUNT              2

static s32 Area_GrantFishermanRankReward(void);

/* func_801F2C68 */
MATCH static s32 Area_StartGeneFoundEvent(void) {
    Game_SetScriptActive();
    g_SceneEventState.mode      = SCENE_EVENT_GENE_FOUND;
    g_SceneEventState.step      = 0;
    g_SceneEventState.selection = 13;
    return 0;
}

/* func_801F2CA8 */
MATCH s32 Area_StartFishermanRankEvent(Actor* work) {
    Game_SetScriptActive();
    g_SceneEventState.mode = 62;
    g_SceneEventState.step = 0;
    work->message_id       = 5;
    return 0;
}

/* FAKE: the scene event reads stay on the symbol cells; as record members they moved the schedule. */
/* func_801F2CF0 */
MATCH void Area_RunFishermanRankEvent(void) {
    switch (g_SceneEventStep) {
        case 0:
            g_SceneEventStep = Area_GrantFishermanRankReward();
            break;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SceneEventMode = SCENE_EVENT_NONE;
                g_SceneEventStep = 0;
            }
            break;
        case 5:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                Game_ClearScriptActive();
                g_SceneEventMode = SCENE_EVENT_NONE;
                g_SceneEventStep = 0;
            }
            break;
        case 10:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                SND_BGMPause(g_SndBGMId);
                SND_XAStartStream(2, 1);
                g_SceneEventStep = 0xB;
            }
            break;
        case 11:
            if (SND_XAIsIdle() & BYTE_MASK) {
                if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                    SND_BGMResume(g_SndBGMId);
                    Game_ClearScriptActive();
                    g_ScriptActor->message_id = 9;
                    g_SceneEventMode          = SCENE_EVENT_NONE;
                    g_SceneEventStep          = 0;
                }
            }
            break;
    }
}

/* func_801F2E48 */
MATCH static s32 Area_GrantFishermanRankReward(void) {
    s32 message;
    s32 result;

    switch (g_FishingRank) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        default:
            message = 1;
            goto set_result_1;

        case 10: {
            u8* flags = g_SceneEventFlags;

            if (SYS_TestFlag(flags, 0x96) != 0) {
                goto set_msg5_result1;
            }
            Item_Add(ITEM_CATEGORY_ACCESSORY, ACCESSORY_DING_FROG,
                     HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 3, SOURCE_EVENT, ITEM_CATEGORY_ACCESSORY, ACCESSORY_DING_FROG),
                     0);
            SYS_SetFlag(flags, 0x96);
            message = 2;
            result  = 5;
            break;
        }

        case 11: {
            u8* flags = g_SceneEventFlags;

            if (SYS_TestFlag(flags, 0x97) != 0) {
                message = 5;
                goto set_result_1;
            }
            Item_Add(
                ITEM_CATEGORY_ACCESSORY, ACCESSORY_MASTERS_ROD,
                HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_EVENT, ITEM_CATEGORY_ACCESSORY, ACCESSORY_MASTERS_ROD), 0);
            SYS_SetFlag(flags, 0x97);
            message = 6;
            result  = 5;
            if (SYS_TestFlag(flags, 0x96) == 0) {
                Item_Add(
                    ITEM_CATEGORY_ACCESSORY, ACCESSORY_DING_FROG,
                    HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 3, SOURCE_EVENT, ITEM_CATEGORY_ACCESSORY, ACCESSORY_DING_FROG),
                    0);
                SYS_SetFlag(flags, 0x96);
                message = 3;
            }
            break;
        }

        case 12:
            if (Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN) != 0) {
                message = 5;
                goto set_result_1;
            }
            Item_VitalAdd(VITAL_ITEM_FOUNTAIN_PEN);
            message = 8;
            {
                u8* flags = g_SceneEventFlags;

                if (SYS_TestFlag(flags, 0x97) == 0) {
                    Item_Add(ITEM_CATEGORY_ACCESSORY, ACCESSORY_MASTERS_ROD,
                             HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_EVENT, ITEM_CATEGORY_ACCESSORY,
                                        ACCESSORY_MASTERS_ROD),
                             0);
                    SYS_SetFlag(flags, 0x97);
                    message = 7;
                    if (SYS_TestFlag(flags, 0x96) == 0) {
                        Item_Add(ITEM_CATEGORY_ACCESSORY, ACCESSORY_DING_FROG,
                                 HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 3, SOURCE_EVENT, ITEM_CATEGORY_ACCESSORY,
                                            ACCESSORY_DING_FROG),
                                 0);
                        SYS_SetFlag(flags, 0x96);
                        message = 4;
                    }
                }
            }
            result = 10;
            break;
    }

    goto tail;

set_msg5_result1:
    message = 5;
set_result_1:
    result = 1;

tail:
    UI_MessageStartArea(message);
    g_GameRequest = GAME_REQUEST_MESSAGE;
    return result;
}

/* Payload data after the last function. */
/* D_801F3020 */
u8  g_AreaExits[AREA114_EXITS_BYTES] = {0x1B, 0x26, 0x72, 0x00, 0x00, 0x4C, 0x00, 0x08, 0x01, 0x02, 0x07, 0x00,
                                        0x4D, 0x07, 0x72, 0x00, 0x00, 0x1C, 0x80, 0x26, 0x01, 0x03, 0x03, 0x00,
                                        0x1B, 0x12, 0x58, 0x00, 0x00, 0x16, 0x00, 0x36, 0x00, 0x07, 0x04, 0x00};
/* D_801F3044 */
u8  g_AreaFishermanRankTileRuns[AREA114_FISHERMAN_RANK_TILE_RUNS_BYTES] = {0x42, 0x0B, 0x87, 0x02,
                                                                           0x66, 0x1D, 0x00, 0x00};
/* D_801F304C */
u8  g_AreaSetupStream[AREA114_SETUP_STREAM_BYTES]  = {0xF1, 0x10, 0x0D, 0x00, 0x02, 0x79, 0x00, 0x03, 0x03, 0x00,
                                                      0x45, 0x00, 0x02, 0x04, 0x02, 0x00, 0x48, 0xC0, 0x00, 0x00,
                                                      0xFE, 0x10, 0x01, 0x60, 0x00, 0x01, 0x01, 0x00, 0x1B, 0x00,
                                                      0x32, 0x06, 0x00, 0x00, 0x18, 0xC0, 0x01, 0xFF, 0x00, 0x00};
/* D_801F3074 */
u8  g_AreaScript0[AREA114_SCRIPT_0_BYTES]          = {0xFF, 0x00, 0x00, 0x00};
/* D_801F3078 */
u8* g_AreaScripts[AREA114_SCRIPTS_COUNT]           = {g_AreaScript0};
/* D_801F307C */
u8  g_AreaSetupChain0[AREA114_SETUP_CHAIN_0_BYTES] = {0xF1, 0x0B, 0x07, 0xF1, 0x0B, 0x00, 0xD0, 0x00, 0x20, 0xF8, 0xFD,
                                                      0xD0, 0x00, 0x20, 0xF9, 0xD0, 0x08, 0x80, 0x27, 0xFE, 0xFD, 0xD0,
                                                      0x00, 0x20, 0xF9, 0xD0, 0x08, 0x80, 0x27, 0xFE, 0xFF, 0x00};
/* D_801F309C */
u8  g_AreaSetupChain1[AREA114_SETUP_CHAIN_1_BYTES] = {0xF1, 0x0C, 0x92, 0xD0, 0x00, 0x00, 0x00, 0xFD, 0xF1, 0x0D,
                                                      0x0F, 0xD0, 0x00, 0xFF, 0xFF, 0xD0, 0x08, 0x80, 0x3F, 0xFD,
                                                      0xD0, 0x00, 0x00, 0x09, 0xFE, 0xFE, 0xFF, 0x00};
/* D_801F30B8 */
u8* g_AreaSetupLists[AREA114_SETUP_LISTS_COUNT]    = {g_AreaSetupChain0, g_AreaSetupChain1};
/* g_AreaLoad */
AreaLoad g_AreaLoad                                = {g_AreaSetupStream,
                                                      g_AreaSetupLists,
                                                      (u8*)&g_AreaLoad,
                                                      NULL,
                                                      (u8*)g_AreaScripts,
                                                      NULL,
                                                      NULL,
                                                      NULL,
                                                      g_AreaExits,
                                                      NULL,
                                                      NULL,
                                                      g_AreaFishermanRankTileRuns,
                                                      2,
                                                      0,
                                                      0,
                                                      0,
                                                      NULL,
                                                      NULL,
                                                      NULL,
                                                      NULL};
