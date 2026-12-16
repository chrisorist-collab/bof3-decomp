#include "area121_14.h"

/* D_801F64E8 */
WorldMapPoint g_AreaSteelBeachMapCellActors[AREA121_CELL_ACTOR_COUNT] ALIGNED(4) = {
    {0x20, 0x2B, 0x1E, 0x00}
};

u8 g_AreaExits[AREA121_EXIT_BYTES] = {40, 24, 128, 0, 128, 31, 0,  57, 1,   1, 1,   0,  44, 24, 128, 0, 128, 31,
                                      0,  57, 1,   2, 1,   0,  40, 25, 128, 0, 128, 31, 0,  57, 0,   5, 1,   0,
                                      45, 63, 94,  0, 128, 49, 0,  27, 0,   5, 5,   0,  29, 66, 130, 0, 128, 39,
                                      0,  33, 0,   4, 5,   0,  32, 67, 130, 0, 128, 39, 0,  33, 1,   4, 5,   0,
                                      23, 44, 104, 0, 0,   66, 0,  66, 0,   2, 1,   0,  24, 45, 104, 0, 0,   66,
                                      0,  66, 1,   2, 1,   0,  23, 47, 104, 0, 0,   66, 0,  66, 0,   1, 1,   0};

u8 g_AreaSetupStream[AREA121_SETUP_STREAM_BYTES] = {
    224, 0,  0,  0,   0,  0,   0,  224, 88,  0,   0,   0,   0,   0,   224, 24,  0,   20,  0,   20,  3,   224, 24,
    0,   28, 0,  40,  2,  224, 24, 0,   35,  0,   30,  3,   224, 24,  0,   45,  0,   70,  2,   224, 24,  0,   55,
    0,   50, 3,  224, 92, 0,   0,  0,   0,   0,   224, 24,  0,   0,   0,   0,   70,  240, 0,   10,  240, 2,   17,
    241, 2,  20, 183, 0,  42,  0,  24,  4,   1,   0,   0,   1,   1,   0,   255, 255, 253, 241, 2,   22,  182, 0,
    44,  0,  55, 4,   2,  0,   0,  1,   2,   0,   255, 255, 253, 240, 2,   18,  241, 2,   24,  183, 0,   45,  0,
    64,  4,  2,  0,   0,  1,   3,  0,   255, 255, 254, 254, 254, 254, 254, 254, 240, 0,   12,  241, 2,   21,  177,
    0,   13, 0,  52,  4,  2,   0,  0,   0,   6,   0,   255, 255, 254, 241, 2,   40,  253, 241, 2,   41,  182, 0,
    33,  0,  49, 4,   1,  0,   0,  0,   4,   1,   255, 255, 254, 254, 254, 255, 0,   0,   0};

u8 g_AreaScript0[AREA121_SCRIPT0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA121_SCRIPT1_BYTES] = {160, 0, 222, 0, 74, 66, 60, 232, 3, 60, 162, 63, 63, 255, 0, 0};

u8 g_AreaScript2[AREA121_SCRIPT2_BYTES] = {160, 0,   212, 0,   0,  0,  0,  1,   0,   0, 214, 54,
                                           214, 232, 1,   162, 60, 60, 68, 162, 255, 0, 0,   0};

u8 g_AreaScript3[AREA121_SCRIPT3_BYTES] = {160, 0,  232, 1,   214, 46, 74,  162, 214, 232,
                                           2,   20, 20,  162, 31,  31, 255, 0,   0,   0};

u8 g_AreaScript4[AREA121_SCRIPT4_BYTES] = {201, 1,  95, 95, 95, 162, 222, 2,   67, 232,
                                           2,   79, 79, 79, 74, 162, 74,  160, 5,  255};

u8 g_AreaScript5[AREA121_SCRIPT5_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript6[AREA121_SCRIPT6_BYTES] = {
    202, 1,   10,  0,  30, 36, 44, 44,  52,  52, 46,  54,  46, 34, 232, 3,   34, 232, 2,   34, 30, 22, 30,  232,
    3,   30,  232, 2,  28, 38, 43, 232, 3,   44, 232, 2,   43, 54, 59,  232, 3,  63,  232, 2,  60, 67, 232, 3,
    69,  232, 2,   66, 76, 76, 70, 75,  232, 3,  78,  232, 2,  75, 70,  79,  77, 22,  1,   64, 0,  0,  0,   0};

u8* g_AreaScripts[AREA121_SCRIPT_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3,
                                           g_AreaScript4, g_AreaScript5, g_AreaScript6};

u8 g_AreaScript14_0[AREA121_SCRIPT14_SHORT_BYTES] = {195, 0, 0, 0};

u8 g_AreaScript14_1[AREA121_SCRIPT14_SHORT_BYTES] = {129, 1, 0, 0};

u8 g_AreaScript14_2[AREA121_SCRIPT14_SHORT_BYTES] = {129, 2, 0, 0};

u8 g_AreaScript14_3[AREA121_SCRIPT14_SHORT_BYTES] = {129, 3, 0, 0};

u8 g_AreaScript14_4[AREA121_SCRIPT14_SHORT_BYTES] = {129, 4, 0, 0};

u8 g_AreaScript14_5[AREA121_SCRIPT14_MEDIUM_BYTES] = {13, 0, 0, 0, 0, 235, 255, 0};

u8 g_AreaScript14_6[AREA121_SCRIPT14_MEDIUM_BYTES] = {211, 78, 160, 1, 76, 160, 2, 255};

u8 g_AreaScript14_7[AREA121_SCRIPT14_LONG_BYTES] = {13, 37, 5, 49, 5, 72, 201, 1, 255, 0, 0, 0};

u8 g_AreaScript14_8[AREA121_SCRIPT14_MEDIUM_BYTES] = {211, 70, 160, 1, 68, 160, 2, 255};

u8 g_AreaScript14_9[AREA121_SCRIPT14_MEDIUM_BYTES] = {211, 22, 160, 1, 20, 160, 2, 255};

u8* g_AreaScripts14[AREA121_SCRIPT14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2, g_AreaScript14_3,
                                               g_AreaScript14_4, g_AreaScript14_5, g_AreaScript14_6, g_AreaScript14_7,
                                               g_AreaScript14_8, g_AreaScript14_9};

u8 g_AreaCameraScript0[AREA121_CAMERA_SCRIPT_BYTES] = {232, 2, 54, 80, 232, 1, 60, 60, 68, 239, 0, 0};

u8 g_AreaCameraScript1[AREA121_CAMERA_SCRIPT_BYTES] = {244, 2, 136, 0, 161, 2, 244, 0, 0, 60, 239, 0};

u8* g_AreaCameraScripts[AREA121_CAMERA_SCRIPT_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1};

/* D_801F6750 */
AreaDefRow g_AreaSteelBeachMapDefRows[AREA121_DEF_ROW_COUNT] = {
    {{45, 2, 2, 0}, (PanelPiece*)AREA_PANEL_BASE          },
    {{36, 0, 0, 0}, (PanelPiece*)(AREA_PANEL_BASE + 0x708)},
};

PORT(const)
Callback g_AreaAreaScripts[AREA121_AREA_SCRIPT_COUNT] = {
    Area_SteelBeachUpdateCamera, Area_SteelBeachTriggerScenarioStep4, Area_SteelBeachSpawnEffectBA};

PORT(const) Callback g_AreaSteps[AREA121_STEP_CALLBACK_COUNT] = {UI_MessageClearOnCancel};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaSteelBeachMapDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[5],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       8,
                       0,
                       33,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F67B4 */
PORT(const)
Callback g_AreaSteelBeachMapCameraStepHandlers[AREA121_CAMERA_STEP_COUNT] = {Area_SteelBeachCameraStart,
                                                                             Area_SteelBeachCameraApproach};

/* D_801F67BC */
u16 g_AreaSteelBeachMapRequestAreas[AREA121_REQUEST_AREA_COUNT] = {94, 130, 128, 104};

/* D_801F67C4 */
PORT(const)
Callback g_AreaSteelBeachMapCellTypeStepHandlers[AREA121_CELL_TYPE_STEP_COUNT] = {
    Area_SceneInitActor, Area_SelectWorldMapKeyScript, Area_WidenActor, Area_RequestRestartOnEntryChange,
    Area_NarrowActorOrClear};

/* D_801F67D8 */
PORT(const) Callback g_AreaModeHandlers[AREA121_MODE_COUNT] = {Area_ActorNextStep, Area_UpdateHUD};

/* D_801F67E0 */
PORT(const)
Callback g_AreaStepHandlers[AREA121_STEP_COUNT] = {Area_SlideScreenLeft, Area_SlideScreenX, Area_Update,
                                                   Area_SlideHUDBannerLeft};

/* D_801F67F0 */
PORT(const)
Callback g_AreaSubStepHandlers[AREA121_SUB_STEP_COUNT] = {Area_SetScreenBottom, Area_RaiseHUDBanner,
                                                          Area_CountHUDBannerHold, Area_StepHUDBannerDown};

/* D_801F6800 */
u8 g_AreaSteelBeachMapHUDSpriteCells[AREA_HUD_SPRITE_CELL_BYTES] = {
    112, 48, 0,  0,  56, 16, 8,  80,  56, 8,  8,  96,  56, 16, 8,  104, 128, 24,  0,  56, 8,  24,
    0,   80, 8,  8,  64, 80, 8,  8,   72, 80, 8,  8,   64, 88, 8,  8,   72,  88,  8,  8,  64, 96,
    8,   8,  72, 96, 8,  8,  64, 104, 8,  8,  72, 104, 8,  8,  80, 80,  8,   8,   88, 80, 8,  8,
    80,  88, 8,  8,  88, 88, 8,  8,   80, 96, 8,  8,   88, 96, 8,  8,   80,  104, 8,  8,  88, 104};

/* D_801F6858 */
WorldMapMarker g_AreaSteelBeachMapHUDMarkers[AREA_HUD_MARKER_COUNT] = {
    {16,  6,  0},
    {128, 8,  0},
    {32,  10, 0},
    {64,  12, 0},
    {8,   14, 0},
    {4,   18, 0}
};

/* D_801F6870 */
PORT(const)
Callback g_AreaSteelBeachMapFlockModeHandlers[AREA121_FLOCK_MODE_COUNT] = {Area_ActorSpawnFlock, Area_ActorStartFlying,
                                                                           Area_ActorFly};

/* D_801F687C */
Vec2U16 g_FlockVelocity[FLOCK_FACING_COUNT] = {
    {0,      0xE000},
    {0xE000, 0     },
    {0,      0x2000},
    {0x2000, 0     }
};

/* D_801F688C */
FlockFacingScript g_FlockScript[FLOCK_FACING_COUNT] = {
    {0x00, 0x00},
    {0x00, 0x01},
    {0x01, 0x00},
    {0x01, 0x01}
};

/* D_801F6894 */
PORT(const)
Callback g_AreaSteelBeachMapCellActorModeHandlers[AREA121_CELL_ACTOR_MODE_COUNT] = {Area_StartCellActor,
                                                                                    Area_StepStreamSetDrawMode};

/* D_801F689C */
PORT(const)
Callback g_AreaStepGaugeStepHandlers[AREA121_STEP_GAUGE_STEP_COUNT] = {(Callback)Area_SteelBeachWalkLeaderByPad,
                                                                       Area_SteelBeachStepLeaderMove};

/* D_801F68A4 */
PORT(const)
Callback g_AreaSteelBeachMapTorchModeHandlers[AREA121_TORCH_MODE_COUNT] = {
    Area_SpawnSpinEffect, Area_EndTurn, Area_UpdateTurn, Area_WaitAndDrawRisingQuad, Area_DrawRisingGroundQuad};

/* D_801F68B8 */
u8 g_AreaSteelBeachMapSkyHeights[AREA121_SKY_HEIGHT_COUNT] = {0, 120, 200};
