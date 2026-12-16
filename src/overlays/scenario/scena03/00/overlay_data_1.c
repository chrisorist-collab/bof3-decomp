#include "scena03_00.h"

/* D_801FCF24 */
PORT(const)
Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] ALIGNED(4) = {
    (Callback)Scene_SpawnAfterimages, (Callback)Scene_StepAfterimages, (Callback)Actor_FreePaletteFades};
/* D_801FCF30 */
u8 g_SceneAfterimageSetup[SCENA03_AFTERIMAGE_SETUP_COUNT] ALIGNED(4) = {0x65, 0x00, 0x03, 0x03, 0x00, 0x03, 0x00, 0x07,
                                                                        0x06, 0x02, 0x00, 0xC0, 0x00, 0x00, 0x00, 0x01};
/* D_801FCF40 */
DVECTOR g_SceneGlyphBlits[SCENE_GLYPH_BLIT_COUNT] ALIGNED(4)         = {
    {40,  216},
    {0,   112},
    {64,  112},
    {128, 112}
};
/* D_801FCF50 */
PORT(const)
Callback g_SceneActorModeHandlers[SCENE_ACTOR_MODE_HANDLER_COUNT] ALIGNED(4) = {
    (Callback)Scene_FadePairStart, (Callback)Actor_Reveal, (Callback)Scene_FreePaletteFades};
/* D_801FCF5C */
u8       g_SceneFadePairSetup[SCENA03_FADE_PAIR_SETUP_COUNT] ALIGNED(4) = {0x01, 0x00, 0xED, 0x00, 0x03, 0x03, 0x01,
                                                                           0x24, 0x01, 0x48, 0x06, 0x02, 0x00, 0x48,
                                                                           0xFF, 0xFF, 0x00, 0x66, 0x61, 0x6B};
/* D_801FCF70 */
Callback g_SceneBurstArmHandlers[SCENA03_BURST_ARM_HANDLERS_COUNT] ALIGNED(4) = {
    (Callback)Scene_InitBurstArm, (Callback)Scene_ExtendBurstArm, (Callback)Scene_WidenBurstArm,
    (Callback)Scene_HoldBurstArm, (Callback)Scene_SpinBurstArm,   (Callback)Scene_CollapseBurstArm};
/* D_801FCF88 */
Callback g_SceneBurstHandlers[SCENA03_BURST_HANDLERS_COUNT] ALIGNED(4) = {
    (Callback)Scene_BurstStart, (Callback)Scene_BurstSpawn, (Callback)Scene_BurstWait};
/* D_801FCF94 */
Callback g_SceneEmitterHandlers[SCENA03_EMITTER_HANDLERS_COUNT] ALIGNED(4) = {
    (Callback)Scene_InitRayEmitter, (Callback)Scene_StepRayEmitter, (Callback)Scene_ClearActor};
/* D_801FCFA0 */
Callback g_SceneRayHandlers[SCENA03_RAY_HANDLERS_COUNT] ALIGNED(4) = {(Callback)Scene_RayStart, (Callback)Scene_RayDraw,
                                                                      (Callback)Scene_RayClear};
/* D_801FCFAC */
Callback g_SceneDiscHandlers[SCENA03_DISC_HANDLERS_COUNT] ALIGNED(4) = {
    (Callback)Actor_TrackFocus, (Callback)Scene_DiscGrow, (Callback)Scene_DiscPulse, (Callback)Area_ShrinkDisc,
    (Callback)Scene_DiscClear};
/* D_801FCFC0 */
ScenarioHandlers g_Scenario03Handlers ALIGNED(4) = {
    Scene_RunFrame, Scene_DispatchActor, Scene_CheckWyndiaStep, Scene_CheckWyndiaArrive, Scene_CheckWyndiaCell,
};
