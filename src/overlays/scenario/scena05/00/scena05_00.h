#ifndef OVERLAY_SCENARIO_SCENA05_00_H
#define OVERLAY_SCENARIO_SCENA05_00_H

/* The scenario/scena05/00 overlay's local declarations. */

#define SCENE_ACTOR_DISPATCH_COUNT     9
#define SCENE_ACTOR_MODE_HANDLER_COUNT 3
#define SCENE_ENTITY_DISPATCH_COUNT    3
#define SCENE_FRAME_HANDLER_COUNT      3
#define SCENE_STATE_HANDLER_COUNT      23
#include "overlays/scenario/scenario.h"
#include "sys/exe.h"

enum {
    SCENA05_DUMP_CELL_HANDLERS_COUNT = 2,
    SCENA05_CONTEST_SEED_IDS_COUNT   = 8,
    SCENA05_DUMP_CELL_TRIGGERS_COUNT = 12,
    SCENA05_GAP_BYTES                = 0x40,
};

/* The scene starter func_801FD178 and func_801FD208 share. Every change must keep both members matching. */
#define SCENA05_START_SCENE(event_flag, next_step)                                  \
    if (SYS_TestFlag(g_SceneFlags, 6) == 0 || SYS_TestFlag(g_SceneFlags, 9) != 0) { \
        return -1;                                                                  \
    }                                                                               \
    SYS_SetFlag(g_SaveData.scene_event_flags, event_flag);                          \
    Game_SetScriptActive();                                                         \
    g_ScriptVars[2] = 0;                                                            \
    g_ScriptVars[3] = 0;                                                            \
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));                                        \
    g_ScenarioState.sub_step = next_step;                                           \
    g_ScenarioState.timer    = 0;                                                   \
    return 1

/* D_801FD5A8 */

/* D_801FD5C0 */
extern u8 g_SceneContestSeedIds[SCENA05_CONTEST_SEED_IDS_COUNT];

/* D_801FD644 */

/* D_801FD668 */
extern u8 g_SceneDumpCellTriggers[SCENA05_DUMP_CELL_TRIGGERS_COUNT];
extern s8 (*g_SceneDumpCellHandlers[SCENA05_DUMP_CELL_HANDLERS_COUNT])(void);

/* Start the scene script at state 13 with its variables and first step cleared. */
#define SCENE_ENTER_STATE_13()     \
    Game_SetScriptActive();        \
    g_ScriptVars[0]          = 0;  \
    g_ScriptVars[1]          = 0;  \
    g_ScriptVars[2]          = 0;  \
    g_ScriptVars[3]          = 0;  \
    g_ScenarioState.sub_step = 0;  \
    g_ScenarioState.step     = 13;

void Scene_InitContestChapter(void);
void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
void Scene_ModeIdle(void);
/* func_801F8430 */
void Scene_RunCafeVisit(void);
void Scene_ModeIdleSlot2(void);
void Scene_ModeIdleSlot3(void);
/* func_801F9384 */
void Scene_SwapArenaPartner(void);
/* func_801F96E0 */
void Scene_PromptArenaEntry(void);
void Scene_ModeIdleSlot15(void);
void Scene_ContestFirstFightRun(void);
void Scene_EmitaiFightRun(void);
void Scene_RunGarrMatch(void);
void Scene_ShowGarrPrompt(void);
/* func_801FC380 */
void Scene_RunContestEnding(void);
/* func_801FC6A8 */
void Scene_RunArenaPan(void);
/* func_801FC778 */
void Scene_ShowArenaClosed(void);
/* func_801FC808 */
void Scene_DetectArenaPartner(void);

void Scene_InitAuraRing(void);
void Scene_ExpandAuraRing(void);
void Scene_ClearActor(void);
void Scene_InitRingEmitter(void);
void Scene_StepRingEmitter(void);
void Scene_ClearRingEmitter(void);
void Scene_DispatchActor(Actor* entity);
s8   Scene_CheckContestStep(s32 x, s32 y);
s8   Scene_CheckNever(s32 x, s32 y);
s8   Scene_CheckContestCell(s32 x, s32 y);
void Scene_ActorIdleSlot0(void);
void Scene_BeginArenaPan(void);
void Scene_BeginPlantRest(void);
void Scene_BeginContestWait(void);
void Scene_BeginPartnerSwap(void);
void Scene_ContestFirstFightBegin(void);
void Scene_EmitaiFightBegin(void);
void Scene_BeginGarrMatch(void);
void Scene_PromptPartnerSwap(void);
s32  Scene_PullDumpLever(void);
s32  Scene_OpenDumpGate(void);
void Scene_JoinMomoNinaPeco(void);
void Party_JoinNinaYoung(void);
void Party_JoinMomo(void);
void Party_JoinPeco(void);
void Party_JoinRyuYoung(void);
void Party_LoadMomo(void);
void Scene_JoinNinaYoung(void);
void Party_LoadPeco(void);
void Party_JoinGarr(void);
void Scene_JoinNina(void);
void Scene_JoinNinaSlot10(void);
void Scene_RemoveMomoNina(void);
void Scene_RemoveNina(void);
void Scene_RemoveMomo(void);
void Scene_RemovePeco(void);
void Scene_RemoveRyuYoung(void);

void                    Scene_RunFrame(void);
extern ScenarioHandlers g_Scenario05Handlers;
/* D_801FD67C */
extern PORT(const) Callback g_Scenario05RunHandlers[SCENARIO_05_RUN_HANDLER_COUNT];
/* D_801FD6A8 */
extern PORT(const) Callback g_Scenario05DispatchHandlers[SCENARIO_05_DISPATCH_HANDLER_COUNT];

#endif
