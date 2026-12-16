#include "scena15_00.h"

/* D_801FE6EC */
SceneActorCallback g_SceneActorDispatch[12] ALIGNED(4) = {(SceneActorCallback)(void (*)(void))Scene_ShowEntityMessage,
                                                          (SceneActorCallback)(void (*)(void))Scene_ShowEntityMessage,
                                                          (SceneActorCallback)(void (*)(void))Scene_ShowEntityMessage,
                                                          (SceneActorCallback)(void (*)(void))Scene_ShowEntityMessage,
                                                          (SceneActorCallback)(void (*)(void))Scene_ShowEntityMessage,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginDaunaVision,
                                                          (SceneActorCallback)(void (*)(void))Scene_TalkReiRoom,
                                                          (SceneActorCallback)(void (*)(void))Scene_TalkGarrRoom,
                                                          (SceneActorCallback)(void (*)(void))Scene_TalkNinaRoom,
                                                          (SceneActorCallback)(void (*)(void))Scene_TalkMomoRoom,
                                                          (SceneActorCallback)(void (*)(void))Scene_TalkPecoRoom,
                                                          (SceneActorCallback)(void (*)(void))Scene_AdvanceActorScript};
/* D_801FE71C */
u8                 g_CampCharacterIds[8] ALIGNED(4)    = {0x08, 0x04, 0x02, 0x05, 0x06, 0x0A, 0x0A, 0x0A};
/* D_801FE724 */
Callback           g_Scenario15RunHandlers[SCENARIO_15_RUN_HANDLER_COUNT] = {
    Party_ReplaceWithRyuReiGarr,
    Party_JoinReiGarr,
    Scene_SetPartyRyuAdultNinaAdultGarr,
    Scene_SetPartyRyuAdultNinaAdultRei,
};

/* D_801FE734 */
Callback g_Scenario15DispatchHandlers[SCENARIO_15_DISPATCH_HANDLER_COUNT] = {
    Scene_DispatchIdle,
};
/* D_801FE738 */
Vec3S32 g_SceneBandVelocity ALIGNED(4)        = {0, 0, 0};
static u8                   s_gap_801FE744[4] = {0x00, 0x00, 0x00, 0x00};
/* D_801FE748 */
u8 g_SceneActorSlot         ALIGNED(4)        = 0x00;
/* D_801FE74C */
u8 g_ScenePulseTimer        ALIGNED(4)        = 0x00;
/* D_801FE750 */
u8 g_SceneShakeActive       ALIGNED(4)        = 0x00;
/* D_801FE754 */
u8 g_SceneShakeShift        ALIGNED(4)        = 0x00;
