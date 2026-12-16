#include "scena10_00.h"

/* D_801FE8F4 */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_ModeStart, Scene_ModeEnterArea, Scene_ModeRun};

/* D_801FE900 */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] = {Scene_ModeIdle,
                                                            Scene_RunGarrFlashback,
                                                            Scene_RunDeisMeeting,
                                                            Scene_RunGuildDock,
                                                            Scene_RunShipParts,
                                                            Scene_RunAnglerFight,
                                                            Scene_RunSeaVoyage,
                                                            Scene_RunZigVoyage,
                                                            0,
                                                            0,
                                                            Scene_RunCaveTrigger,
                                                            Scene_RunTowerEntry,
                                                            Scene_RunTidalCaves,
                                                            Scene_RunGaistDuel};

/* D_801FE938 */
u8  g_SceneDockNpcSpawn[SCENA10_DOCK_NPC_SPAWN_COUNT]    = {0x01, 0x01, 0xEB, 0x00, 0x03, 0x03, 0x00, 0x55, 0x00, 0x08,
                                                            0x04, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00};
/* D_801FE94C */
s8  g_SceneShakeOffsets[SCENE_SHAKE_OFFSET_COUNT]        = {0, 1, 0, -1};
/* D_801FE950 */
u8  g_SceneAnglerCharIds[SCENA10_ANGLER_CHAR_IDS_COUNT]  = {0x04, 0x08, 0x05, 0x06};
/* D_801FE954 */
u16 g_SceneAnglerMessages[SCENA10_ANGLER_MESSAGES_COUNT] = {0x0022, 0x0024, 0x0023, 0x0025};
/* D_801FE95C */
u8  g_SceneDeisCharIds[SCENA10_DEIS_CHAR_IDS_COUNT]      = {0x02, 0x08, 0x04, 0x05, 0x06};
/* D_801FE964 */
u16 g_SceneDeisMessages[SCENA10_DEIS_MESSAGES_COUNT]     = {0x0003, 0x0004, 0x0005, 0x0006, 0x0007};
/* D_801FE970 */
u8  g_SceneDockCharIds[SCENA10_DOCK_CHAR_IDS_COUNT]      = {0x08, 0x05, 0x02};
/* D_801FE974 */
u16 g_SceneDockMessages[SCENA10_DOCK_MESSAGES_COUNT]     = {0x0010, 0x0011, 0x0012};
