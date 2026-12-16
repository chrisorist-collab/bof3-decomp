#ifndef OVERLAY_SCENARIO_SCENA14_00_H
#define OVERLAY_SCENARIO_SCENA14_00_H

/* The scenario/scena14/00 overlay's local declarations. */

#define SCENE_ACTOR_DISPATCH_COUNT 8
#define SCENE_FRAME_HANDLER_COUNT  3
#define SCENE_STATE_HANDLER_COUNT  10
#include "overlays/scenario/scenario.h"

enum {
    SCENA14_EDEN_INTRO_MESSAGES_COUNT = 4,
    SCENA14_EDEN_INTRO_ORDER_COUNT    = 4,
    SCENA14_EDEN_REPLY_MESSAGES_COUNT = 4,
    SCENA14_EDEN_REPLY_ORDER_COUNT    = 4,
};

FAKE_ALIAS_DECL(u8 g_StashedPartyIds[PARTY_SLOT_COUNT]);

FAKE_ALIAS_DECL(u8 g_PartyBattleOrderSlot2);

/* kept: written as g_ScenarioState.flags_01, Scene_BeginManmoFight changes size and the image symbols move. */
FAKE_ALIAS_DECL(u8 D_80146871);

/* D_801FC418 */
extern ScenarioHandlers g_Scenario14Handlers;

/* D_801FC44C */
extern s8  g_SceneShakeOffsets[SCENE_SHAKE_OFFSET_COUNT];
/* D_801FC450 */
extern u8  g_EdenIntroOrder[SCENA14_EDEN_INTRO_ORDER_COUNT];
/* D_801FC454 */
extern u8  g_EdenReplyOrder[SCENA14_EDEN_REPLY_ORDER_COUNT];
/* D_801FC458 */
extern u16 g_EdenIntroMessages[SCENA14_EDEN_INTRO_MESSAGES_COUNT];
/* D_801FC460 */
extern u16 g_EdenReplyMessages[SCENA14_EDEN_REPLY_MESSAGES_COUNT];
/* D_801FC4C0 */
extern u8  g_SceneActorSlot;

/* func_801F7960 */
void Scene_GrayscalePalettes(void);
/* D_801FC468 */

bool Scene_SpawnActor(u8 type, s16 angle_x, s16 angle_y, s16 angle_z, u8 layer, s32 vx);
/* func_801F8800 */
void Scene_ShakeCameraY(u8 amount);

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
/* func_801F7014 */
void Scene_ModeStart(void);
void Scene_CaerXhanLiftRun(void);
void Scene_ModeIdle(void);
void Scene_ModeIdleSlot9(void);
void Scene_OasisRun(void);
/* func_801F9320 */
void Scene_RunMyriaStation(void);
/* func_801F9834 */
void Scene_RunEdenFlashback(void);
/* func_801FA9C8 */
void Scene_RunTeepoFight(void);

void Scene_RunFrame(void);
void Scene_DispatchActor(Actor* entity);
s8   Scene_Scenario14TestStepTrigger(s32 x, s32 y);
s8   Scene_Scenario14TestArriveTrigger(s32 x, s32 y);
void Scene_TalkNinaCamp(void);
void Scene_TalkReiCamp(void);
void Scene_TalkGarrCamp(void);
void Scene_TalkMomoCamp(void);
void Scene_TalkPecoCamp(void);
void Scene_BeginStationScroll(void);
void Scene_BeginCardKeyB(void* entity);
void Scene_BeginCardKeyA(void* entity);
void Scene_JoinPartyRyuAdultReiNinaAdult(void);
void Scene_SetPartyRyuAdultReiPeco(void);
void Scene_SetPartyRyuAdultMomoPeco(void);
void Party_SwapToWhelp(void);
void Party_JoinRyuReiNinaAdult(void);
void Party_JoinRyuNinaMomoYoung(void);
void Scene_SetPartyRyuAdultGarrPeco(void);
void Scene_SetPartyRyuAdultGarrNinaAdult(void);
void Party_JoinRyuReiSaved(void);
void Party_SwapToRyuNinaRei(void);
void Party_LoadRyuGarrPecoAdult(void);
void Scene_SetPartyRyuAdultNinaAdultRei(void);
void Party_JoinRyuReiSavedCompanion(void);
void Party_KeepOnlyRyuAdult(void);

/* D_801FC488 */
extern PORT(const) Callback g_Scenario14RunHandlers[SCENARIO_14_RUN_HANDLER_COUNT];
/* D_801FC4BC */
extern PORT(const) Callback g_Scenario14DispatchHandlers[SCENARIO_14_DISPATCH_HANDLER_COUNT];

#endif
