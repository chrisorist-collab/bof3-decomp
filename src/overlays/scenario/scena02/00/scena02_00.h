#ifndef OVERLAY_SCENARIO_SCENA02_00_H
#define OVERLAY_SCENARIO_SCENA02_00_H

/* The scenario/scena02/00 overlay's local declarations. */

#define SCENE_STATE_HANDLER_COUNT 28
#include "overlays/scenario/scenario.h"

enum {
    SCENA02_MANOR_FRAME_HANDLERS_COUNT = 3,
    SCENA02_PARTY_SLOT_SELECTION_COUNT = 8,
    SCENA02_MANOR_ACTOR_HANDLERS_COUNT = 27,
};

/* D_801FE26C */
extern u8                 g_PartySlotSelection[SCENA02_PARTY_SLOT_SELECTION_COUNT];
/* D_801FE274 */
extern ScenarioHandlers   g_Scenario02Handlers;
/* D_801FE288 */
extern Callback           g_SceneManorFrameHandlers[SCENA02_MANOR_FRAME_HANDLERS_COUNT];
/* D_801FE304 */
extern SceneActorCallback g_SceneManorActorHandlers[SCENA02_MANOR_ACTOR_HANDLERS_COUNT];

/* The party-in-range triggers of scenario_triggers.c: while g_GameCellType is 0, start Scene_ManorAreaPart2Begin when the party position (g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed) lies inside a window around g_Actors[actor_id]. Each macro is one window shape; the members differ only in the distances. */

/* Within `y_pad` of the actor's y, and from its x to `x_len` past it. */
#define SCENA02_TRIGGER_NEAR_Y(actor_id, y_pad, x_len)                                       \
    {                                                                                        \
        if (g_GameCellType == 0) {                                                           \
            if (g_Actors[actor_id].pos.y.fixed + (y_pad) >= g_Game.members[0].pos.y.fixed && \
                g_Game.members[0].pos.y.fixed >= g_Actors[actor_id].pos.y.fixed - (y_pad) && \
                g_Game.members[0].pos.x.fixed >= g_Actors[actor_id].pos.x.fixed &&           \
                g_Actors[actor_id].pos.x.fixed + (x_len) >= g_Game.members[0].pos.x.fixed) { \
                Scene_TriggerGuardCapture();                                                 \
            }                                                                                \
        }                                                                                    \
    }

/* Within `x_pad` of the actor's x, and from its y to `y_len` past it. */
#define SCENA02_TRIGGER_NEAR_X(actor_id, x_pad, y_len)                                       \
    {                                                                                        \
        if (g_GameCellType == 0) {                                                           \
            if (g_Actors[actor_id].pos.x.fixed + (x_pad) >= g_Game.members[0].pos.x.fixed && \
                g_Game.members[0].pos.x.fixed >= g_Actors[actor_id].pos.x.fixed - (x_pad) && \
                g_Game.members[0].pos.y.fixed >= g_Actors[actor_id].pos.y.fixed &&           \
                g_Actors[actor_id].pos.y.fixed + (y_len) >= g_Game.members[0].pos.y.fixed) { \
                Scene_TriggerGuardCapture();                                                 \
            }                                                                                \
        }                                                                                    \
    }

/* From `y_below` under to `y_above` over the actor's y, and from its x to `x_len` past it. */
#define SCENA02_TRIGGER_BAND_Y(actor_id, y_above, y_below, x_len)                              \
    {                                                                                          \
        if (g_GameCellType == 0) {                                                             \
            if (g_Actors[actor_id].pos.y.fixed + (y_above) >= g_Game.members[0].pos.y.fixed && \
                g_Game.members[0].pos.y.fixed >= g_Actors[actor_id].pos.y.fixed - (y_below) && \
                g_Game.members[0].pos.x.fixed >= g_Actors[actor_id].pos.x.fixed &&             \
                g_Actors[actor_id].pos.x.fixed + (x_len) >= g_Game.members[0].pos.x.fixed) {   \
                Scene_TriggerGuardCapture();                                                   \
            }                                                                                  \
        }                                                                                      \
    }

/* From `x_len` before the actor's x up to it, and within `y_pad` of its y. */
#define SCENA02_TRIGGER_BEHIND_X(actor_id, x_len, y_pad)                                     \
    {                                                                                        \
        if (g_GameCellType == 0) {                                                           \
            if (g_Game.members[0].pos.x.fixed >= g_Actors[actor_id].pos.x.fixed - (x_len) && \
                g_Actors[actor_id].pos.x.fixed >= g_Game.members[0].pos.x.fixed &&           \
                g_Game.members[0].pos.y.fixed >= g_Actors[actor_id].pos.y.fixed - (y_pad) && \
                g_Actors[actor_id].pos.y.fixed + (y_pad) >= g_Game.members[0].pos.y.fixed) { \
                Scene_TriggerGuardCapture();                                                 \
            }                                                                                \
        }                                                                                    \
    }

/* func_801FBF94 */
void Scene_TestPartyNearY(u8 actor_id);
/* func_801FC044 */
void Scene_TestPartyBehindX(u8 actor_id);
/* func_801FC0F4 */
void Scene_CheckGuardSouth(u8 actor_id);
/* func_801FC1A4 */
void Scene_CheckGuardNorth(u8 actor_id);
/* func_801FC25C */
void Scene_CheckGuard1East(u8 actor_id);
/* func_801FC308 */
void Scene_CheckGuardAhead(u8 actor_id);
/* func_801FC3B4 */
void Scene_CheckGuard6West(s32 actor_id);
/* func_801FC46C */
void Scene_CheckGuard7East(u8 actor_id);
/* func_801FC518 */
void Scene_TestPartyBandY(s32 actor_id);
/* func_801FC5D0 */
void Scene_CheckGuard4Band(s32 actor_id);
/* func_801FC688 */
void Scene_TestPartyNearX(u8 actor_id);
/* func_801FC734 */
void Scene_CheckGuard9South(u8 actor_id);
/* func_801FC7E4 */
void Scene_CheckAlarmTrigger(void);
/* func_801FC9CC */
void Scene_CheckAlarmRepeat(void);
/* func_801FCBDC */
void Scene_ShakeManorCamera(s32 delta);

/* D_80146258: the world input/scheduler lock word; retail reads and writes it as a halfword. */
/* D_80146871: g_ScenarioState.flags_01; retail folds its address into each access. */
FAKE_ALIAS_DECL(u8 g_ScenarioFlags);

/* Starts the scene script 0x1A with the camera shake state cleared. */
#define SCENA02_START_SCRIPT_1A()    \
    Game_SetScriptActive();          \
    *g_ScriptVars            = 0x23; \
    g_ScriptVars[1]          = 0;    \
    g_ScriptVars[2]          = 0;    \
    g_ScriptVars[3]          = 0;    \
    g_ScenarioState.sub_step = 0;    \
    g_ScenarioState.step     = 0x1A

/* func_801FBF24 */
void Scene_StepCourtyardSwitch(void);
/* func_801FD6FC */
void Scene_ReturnMemberSkills(u8 character);

void Scene_RunFrame(void);
void Scene_DispatchManorActor(Actor* record);
s8   Scene_CheckManorStep(s32 x, s32 y);
s8   Scene_CheckNever(s32 x, s32 y);
void Scene_InitManorChapter(void);
void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
void Scene_CheckCourtyardGuards(void);
void Scene_ModeIdle(void);
void Scene_RunManorApproach(void);
void Scene_ModeIdleSlot3(void);
void Scene_RunWallInfiltration(void);
void Scene_ShowManorBoundary(void);
void Scene_RunCourtyardRetreat(void);
void Scene_RunGuardCapture(void);
void Scene_RunCourtyardGate(void);
void Scene_RunManorEntry(void);
void Scene_RunHallAmbush(void);
void Scene_CedarWoodsHouseRun(void);
void Scene_RunManorFight(void);
void Scene_RunGalleryFight(void);
void Scene_RunUpperFight(void);
void Scene_ManorCutsceneRun(void);
void Scene_ManorRoofRun(void);
void Scene_RunMcneilHeist(void);
void Scene_RunFarmReturn(void);
void Scene_RunCabinAttack(void);
void Scene_ModeIdleSlot20(void);
void Scene_RunBunyanRecovery(void);
void Scene_ModeIdleSlot22(void);
void Scene_GrantManorZenny(void);
void Scene_RunGuardBribe(void);
void Scene_RunWalletEvent(void);
void Scene_RunManorAlarm(void);
void Scene_RunManorRest(void);
void Scene_ActorIdleSlot0(void);
void Scene_BeginManorShop(void);
void Scene_BeginWoodsShop(void);
void Scene_ActorIdleSlot3(void);
void Scene_BeginWallClimb(void);
void Scene_BeginSideClimb(void);
void Scene_FlagFirstSwitch(void);
void Scene_FlagSecondSwitch(void);
void Scene_MarkGuardSignal(void);
void Scene_MarkManorHall(void);
void Scene_MarkManorVault(void);
void Scene_BeginGuardCapture(void);
void Scene_BeginWoodsRest(void);
void Scene_BeginWoodsSleep(void);
void Scene_EnterCourtyardGate(void);
void Scene_ManorCutsceneBegin(void);
void Scene_OpenRoofHatch(void);
void Scene_BeginFarmReturn(void);
void Scene_ActorIdleSlot18(void);
void Scene_BeginManorCamp(void);
void Scene_OpenManorShop(void);
void Scene_BeginManorZenny(void);
void Scene_ReturnManorWallet(void);
void Scene_TakeManorWallet(void);
void Scene_MarkAlarmCleared(void);
void Scene_DistractManorGuard(void);
void Scene_BeginManorRest(void);
void Party_JoinRei(void);
void Scene_RemoveRei(void);
void Scene_RemoveReiTeepo(void);

/* D_801FE370 */
extern PORT(const) Callback g_Scenario02RunHandlers[SCENARIO_02_RUN_HANDLER_COUNT];
/* D_801FE374 */
extern PORT(const) Callback g_Scenario02DispatchHandlers[SCENARIO_02_DISPATCH_HANDLER_COUNT];

#endif
