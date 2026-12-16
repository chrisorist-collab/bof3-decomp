#include "area091_13.h"

#define AREA091_EXITS_BYTES        12
#define AREA091_TILE_RUNS_BYTES    24
#define AREA091_SETUP_STREAM_BYTES 116
#define AREA091_SCRIPT0_BYTES      28
#define AREA091_SCRIPT1_BYTES      20
#define AREA091_SCRIPT_COUNT       2
#define AREA091_SCRIPTS14_BYTES    8
#define AREA091_SCRIPTS14_COUNT    2
#define AREA091_ACTOR_SCRIPT_BYTES 52
#define AREA091_ACTOR_INDEX_COUNT  5
#define AREA091_SETUP_CHAIN_BYTES  12
#define AREA091_SETUP_LIST_COUNT   1
#define AREA091_STEP_HANDLER_COUNT 5

static u8 s_AreaScramasaxExits[AREA091_EXITS_BYTES] ALIGNED(4)        = {0x24, 0x36, 0x41, 0x00, 0x00, 0x16,
                                                                         0x00, 0x28, 0x00, 0x04, 0x04, 0x00};
static u8 s_AreaScramasaxTileRuns[AREA091_TILE_RUNS_BYTES] ALIGNED(4) = {
    0x0F, 0x2C, 0x08, 0x01, 0x51, 0x04, 0x00, 0x00, 0x33, 0x24, 0x88, 0x01,
    0x52, 0x12, 0x03, 0x00, 0x24, 0x27, 0x81, 0x01, 0x16, 0x80, 0x01, 0x00};
static u8 s_AreaScramasaxSetupStream[AREA091_SETUP_STREAM_BYTES] ALIGNED(4) = {
    0xF1, 0x0C, 0x6B, 0x30, 0x01, 0x87, 0x00, 0x03, 0x03, 0x00, 0x1E, 0x00, 0x1A, 0x04, 0x02, 0x00, 0x09,
    0xFF, 0xFF, 0x00, 0x03, 0xE0, 0x18, 0x00, 0x1F, 0x00, 0x1B, 0x47, 0xFD, 0x30, 0x01, 0x87, 0x00, 0x03,
    0x03, 0x00, 0x1E, 0x00, 0x1A, 0x04, 0x02, 0x00, 0x09, 0xFF, 0xFF, 0x01, 0x03, 0xFE, 0x90, 0x00, 0x4F,
    0x00, 0x00, 0x18, 0x00, 0x16, 0x2F, 0x1C, 0x00, 0x00, 0x01, 0x90, 0x00, 0x4F, 0x00, 0x00, 0x30, 0x00,
    0x13, 0x30, 0x14, 0xFF, 0x00, 0x01, 0x90, 0x00, 0x4B, 0x00, 0x00, 0x2B, 0x00, 0x0D, 0x31, 0x06, 0x01,
    0x00, 0x00, 0xE0, 0x17, 0x00, 0x0F, 0x00, 0x2C, 0x4A, 0xE0, 0x17, 0x00, 0x33, 0x00, 0x24, 0x4A, 0xE0,
    0x17, 0x00, 0x1F, 0x00, 0x21, 0x4A, 0xE0, 0x17, 0x00, 0x29, 0x00, 0x2A, 0x4A, 0xFF};
static u8 s_AreaScramasaxScript0[AREA091_SCRIPT0_BYTES] ALIGNED(4) = {
    0xCA, 0x00, 0xFF, 0xCA, 0xFF, 0xED, 0xFA, 0x05, 0x06, 0xFF, 0x00, 0xE4, 0x5F, 0x0E,
    0x0A, 0x01, 0x01, 0xE3, 0x00, 0xE4, 0xAC, 0x00, 0xE2, 0xC0, 0x00, 0xFF, 0x00, 0x00};
static u8 s_AreaScramasaxScript1[AREA091_SCRIPT1_BYTES] ALIGNED(4) = {0xCA, 0x00, 0xFF, 0xCA, 0xFF, 0xED, 0xFA,
                                                                      0x05, 0x06, 0xFF, 0x00, 0xE4, 0xAC, 0x00,
                                                                      0xE2, 0xC0, 0x00, 0xFF, 0x00, 0x00};
/* D_801F3AC0 */
void*     g_AreaScramasaxScripts[AREA091_SCRIPT_COUNT] ALIGNED(4)  = {s_AreaScramasaxScript0, s_AreaScramasaxScript1};
/* D_801F3AC8 */
u8        g_AreaScramasaxScripts14Stream[AREA091_SCRIPTS14_BYTES] ALIGNED(4) = {0xC3, 0x00, 0x01, 0x02,
                                                                                0xC3, 0x03, 0x04, 0x04};
/* D_801F3AD0 */
u8*       g_AreaScramasaxScripts14[AREA091_SCRIPTS14_COUNT] = {(u8*)g_AreaScramasaxScripts14Stream,
                                                               (u8*)g_AreaScramasaxScripts14Stream + 0x4};
/* D_801F3AD8 */
u8        g_AreaScramasaxActorScriptStream[AREA091_ACTOR_SCRIPT_BYTES] ALIGNED(4) = {
    0xAC, 0x02, 0x82, 0x0D, 0x1F, 0x00, 0x1F, 0x00, 0x83, 0xAD, 0x01, 0x85, 0xAD, 0x00, 0xEF, 0x00, 0x82, 0x0D,
    0x1E, 0x00, 0x21, 0x00, 0x83, 0xAD, 0x00, 0xEF, 0x00, 0x00, 0x82, 0x0D, 0x20, 0x00, 0x21, 0x00, 0x83, 0xAD,
    0x00, 0xEF, 0x00, 0x00, 0xAC, 0x02, 0xAD, 0x01, 0x85, 0xAD, 0x00, 0xEF, 0xAD, 0x00, 0xEF, 0x00};
/* D_801F3B0C */
void* g_AreaScramasaxActorIndices[AREA091_ACTOR_INDEX_COUNT] ALIGNED(4) = {
    (void*)g_AreaScramasaxActorScriptStream, (void*)((u8*)g_AreaScramasaxActorScriptStream + 0x10),
    (void*)((u8*)g_AreaScramasaxActorScriptStream + 0x1C), (void*)((u8*)g_AreaScramasaxActorScriptStream + 0x28),
    (void*)((u8*)g_AreaScramasaxActorScriptStream + 0x30)};
/* D_801F3B20 */
u8       g_AreaScramasaxSetupChain[AREA091_SETUP_CHAIN_BYTES] ALIGNED(4)    = {0xD0, 0x00, 0xFF, 0xFF, 0xD0, 0x08,
                                                                               0x80, 0x31, 0xFF, 0x00, 0x00, 0x00};
/* D_801F3B2C */
u8*      g_AreaScramasaxSetupLists[AREA091_SETUP_LIST_COUNT]                = {(u8*)g_AreaScramasaxSetupChain};
/* D_801F3B30 */
Callback g_AreaScramasaxStepHandlers[AREA091_STEP_HANDLER_COUNT] ALIGNED(4) = {
    (Callback)Area_AnswerMasterFlowerJewel, (Callback)Area_AnswerMasterSubStep3, (Callback)Area_AnswerMasterSubStep5,
    (Callback)Area_AnswerMasterFarewell, (Callback)Area_AnswerMeryleepFarewell};
/* D_801F3B44 */
Callback g_AreaSubStepHandlers[AREA091_SUB_STEP_COUNT] ALIGNED(4) = {(Callback)Area_ShrineCheckLeaderAndTiara,
                                                                     (Callback)Area_ShrineWaitLeaderStop,
                                                                     (Callback)Area_ShrineExpandLightAndPan,
                                                                     (Callback)Area_ShrineClearPaletteAndReveal,
                                                                     (Callback)Area_ShrineFadeInPalette,
                                                                     (Callback)Area_ShrineShrinkLightAndEnd,
                                                                     (Callback)Area_RunSubStep};
/* D_801F3B60 */
AreaLoad g_AreaLoad                                               = {
    s_AreaScramasaxSetupStream,
    g_AreaScramasaxSetupLists,
    g_AreaScramasaxSetupChain,
    NULL,
    g_AreaScramasaxScripts,
    g_AreaScramasaxScripts14,
    g_AreaScramasaxActorIndices,
    NULL,
    s_AreaScramasaxExits,
    NULL,
    NULL,
    s_AreaScramasaxTileRuns,
    0,
    2,
    0,
    0,
    g_AreaScramasaxStepHandlers,
    NULL,
    &g_AreaSubStepHandlers[6],
    NULL,
};
