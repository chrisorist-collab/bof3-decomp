#include "area152_13.h"

u8    area152_13_payload[64] ALIGNED(4) = {0x20, 0x2B, 0x1E, 0x00, 0x1F, 0x1D, 0x93, 0x00, 0x00, 0x3B, 0x80, 0x22, 0x00,
                                           0x01, 0x07, 0x00, 0x24, 0x19, 0x92, 0x00, 0x00, 0x1D, 0x00, 0x2D, 0x00, 0x01,
                                           0x01, 0x00, 0x30, 0x2B, 0x96, 0x00, 0x00, 0x0B, 0x80, 0x1A, 0x00, 0x01, 0x03,
                                           0x00, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x58, 0x00, 0x00, 0x00,
                                           0x00, 0x00, 0xE0, 0x18, 0x00, 0x23, 0x00, 0x1E, 0x03, 0xFF, 0x00, 0x00};
/* D_801F4C88 */
void* g_AreaDragnierWorldMapScripts[1] ALIGNED(4)          = {(void*)g_AreaDragnierWorldMapScripts};
/* D_801F4C8C */
u8    g_AreaDragnierWorldMapScripts14Stream[24] ALIGNED(4) = {0x31, 0x07, 0x00, 0x00, 0xEB, 0xDA, 0xE3, 0x05,
                                                              0xA1, 0x0E, 0xA0, 0x00, 0xFF, 0x00, 0x00, 0x00,
                                                              0xE8, 0x02, 0xF2, 0x01, 0x22, 0xA2, 0xEF, 0x00};
/* D_801F4CA4 */
u8*   g_AreaDragnierWorldMapScripts14[3] ALIGNED(4)        = {g_AreaDragnierWorldMapScripts14Stream,
                                                              g_AreaDragnierWorldMapScripts14Stream + 0x4,
                                                              g_AreaDragnierWorldMapScripts14Stream + 0x10};
Callback g_AreaSteps[1]                                    = {UI_MessageClearOnCancel};

/* D_801F4CB4 */
AreaLoad g_AreaLoad = {
    area152_13_payload + 0x28,
    NULL,
    g_AreaSteps,
    NULL,
    g_AreaDragnierWorldMapScripts,
    g_AreaDragnierWorldMapScripts14,
    &g_AreaDragnierWorldMapScripts14[1],
    &g_AreaDragnierWorldMapScripts14[2],
    area152_13_payload + 0x4,
    NULL,
    NULL,
    NULL,
    2,
    0,
    1,
    0,
    g_AreaSteps,
    NULL,
    NULL,
    Area_Init,
};
/* D_801F4CF8 */
WorldMapMessageRow g_AreaDragnierWorldMapMessages[3] ALIGNED(4) = {
    {{150, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
    {{146, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}},
    {{147, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3}}};
Callback D_801F4D58[15] ALIGNED(4)  = {(Callback)Area_WorldMapStartScene, (Callback)Area_WorldMapSelectKeyScript,
                                       (Callback)Area_WidenActor,         (Callback)Area_RequestRestartOnEntryChange,
                                       (Callback)Area_ActorZoomOut,       (Callback)Area_ActorNextStep,
                                       (Callback)Area_UpdateHUD,          (Callback)Area_SlideScreenLeft,
                                       (Callback)Area_SlideScreenX,       (Callback)Area_Update,
                                       (Callback)Area_SlideHUDBannerLeft, (Callback)Area_SetScreenBottom,
                                       (Callback)Area_RaiseHUDBanner,     (Callback)Area_CountHUDBannerHold,
                                       (Callback)Area_StepHUDBannerDown};
u8       D_801F4D94[112] ALIGNED(4) = {
    0x70, 0x30, 0x00, 0x00, 0x38, 0x10, 0x08, 0x50, 0x38, 0x08, 0x08, 0x60, 0x38, 0x10, 0x08, 0x68, 0x80, 0x18, 0x00,
    0x38, 0x08, 0x18, 0x00, 0x50, 0x08, 0x08, 0x40, 0x50, 0x08, 0x08, 0x48, 0x50, 0x08, 0x08, 0x40, 0x58, 0x08, 0x08,
    0x48, 0x58, 0x08, 0x08, 0x40, 0x60, 0x08, 0x08, 0x48, 0x60, 0x08, 0x08, 0x40, 0x68, 0x08, 0x08, 0x48, 0x68, 0x08,
    0x08, 0x50, 0x50, 0x08, 0x08, 0x58, 0x50, 0x08, 0x08, 0x50, 0x58, 0x08, 0x08, 0x58, 0x58, 0x08, 0x08, 0x50, 0x60,
    0x08, 0x08, 0x58, 0x60, 0x08, 0x08, 0x50, 0x68, 0x08, 0x08, 0x58, 0x68, 0x10, 0x00, 0x06, 0x00, 0x80, 0x00, 0x08,
    0x00, 0x20, 0x00, 0x0A, 0x00, 0x40, 0x00, 0x0C, 0x00, 0x08, 0x00, 0x0E, 0x00, 0x04, 0x00, 0x12, 0x00};
/* D_801F4E04 */
Callback g_AreaDragnierWorldMapFlockModeHandlers[3] ALIGNED(4) = {
    (Callback)Area_ActorSpawnFlock, (Callback)Area_ActorStartFlying, (Callback)Area_ActorFly};
/* D_801F4E10 */
Vec2U16 g_FlockVelocity[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0,     57344},
    {57344, 0    },
    {0,     8192 },
    {8192,  0    }
};
/* D_801F4E20 */
FlockFacingScript g_FlockScript[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0x00, 0x00},
    {0x00, 0x01},
    {0x01, 0x00},
    {0x01, 0x01}
};
/* D_801F4E28 */
Callback g_AreaDragnierWorldMapCellActorModeHandlers[2] ALIGNED(4) = {(Callback)Area_WorldMapStartCellActor,
                                                                      (Callback)Area_StepStreamSetDrawMode};
