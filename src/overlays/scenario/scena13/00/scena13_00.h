#ifndef OVERLAY_SCENARIO_SCENA13_00_H
#define OVERLAY_SCENARIO_SCENA13_00_H

/* The scenario/scena13/00 overlay's local declarations. */

#define FAKE_DECL_GRAPHICS_PALETTE_PENDING_VOLATILE
#define SCENE_ACTOR_DISPATCH_COUNT     4
#define SCENE_ACTOR_MODE_HANDLER_COUNT 5
#define SCENE_ENTITY_DISPATCH_COUNT    3
#define SCENE_FRAME_HANDLER_COUNT      3
#define SCENE_STATE_HANDLER_COUNT      9
#include "overlays/scenario/scenario.h"

enum {
    SCENA13_SPIRIT_MODE_HANDLERS_COUNT = 4,
    SCENA13_SPIRIT_SPAWN_COUNT         = 20,
    SCENA13_CAMP_INTRO_SPAWNS_COUNT    = 32,
    SCENA13_CAMP_NIGHT_SPAWNS_COUNT    = 32,
};

FAKE_ALIAS_DECL(u8 D_80144908[PARTY_SLOT_COUNT]);
FAKE_ALIAS_DECL(u8 D_8014490B[PARTY_SLOT_COUNT]);
/* D_801468E4 and D_80147B5C declared in sys/actor.h. */

/* D_801FBEF0 */

/* D_801FBF10 */
extern Callback g_SceneSpiritModeHandlers[SCENA13_SPIRIT_MODE_HANDLERS_COUNT];

/* D_801FBF20 */
extern u8               g_SceneSpiritSpawn[SCENA13_SPIRIT_SPAWN_COUNT];
extern ScenarioHandlers g_Scenario13Handlers;
/* D_801FBF78 */
extern u8               g_SceneCampIntroSpawns[SCENA13_CAMP_INTRO_SPAWNS_COUNT];
/* D_801FBF98 */
extern u8               g_SceneCampNightSpawns[SCENA13_CAMP_NIGHT_SPAWNS_COUNT];
/* D_801FBFB8 */
/* Active spawned actor slot used across Scenario 13 cutscenes. */
/* D_801FBFEC */
extern u8               g_SceneActorSlot;

/* Reserve two actor slots and start the same pair of scripts on them; the second script sits 0x10 bytes after the first. */
#define SCENE_START_SCRIPT_PAIR(script)                                 \
    do {                                                                \
        s32 first;                                                      \
        s32 second;                                                     \
        s32 first_index;                                                \
        s32 second_index;                                               \
                                                                        \
        first       = Actor_FindFreeField();                            \
        first_index = first & BYTE_MASK;                                \
        if (first_index != GAME_NONE) {                                 \
            g_Actors[first_index].header.flags = 1;                     \
            second                             = Actor_FindFreeField(); \
            second_index                       = second & BYTE_MASK;    \
            if (second_index == GAME_NONE) {                            \
                g_Actors[first_index].header.flags = 0;                 \
                return;                                                 \
            }                                                           \
            g_Actors[second_index].header.flags = 1;                    \
            g_ScratchPad.cells.halves[0]        = (u8)first;            \
            Actor_SpawnPartyFromRecord(script);                         \
            g_ScratchPad.cells.halves[0] = (u8)second;                  \
            Actor_SpawnPartyFromRecord((script) + 0x10);                \
        }                                                               \
    } while (0)

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
void Scene_ModeStart(void);

/* func_801F72A0 */
void Scene_MonologueFade(void);
/* func_801F735C */
void Scene_MonologueNext(void);
void Scene_DragnierSurfaceRun(void);
void Scene_RunKombinatArrival(void);
void Scene_RunKombinatCamp(void);
void Scene_RunColonyPortal(void);
void Scene_RunFreighterArrival(void);
void Scene_RunRadioTuning(void);
void Scene_RunElderFight(void);
void Scene_RunDragnierExit(void);
void Scene_ModeIdle(void);

s8              Scene_Scenario13TestArriveTrigger(s32 x, s32 y);
s8              Scene_Scenario13TestStepTrigger(s32 x, s32 y);
void            Scene_DispatchActor(Actor* entity);
void            Scene_AdvanceActor(Actor* entity);
void            Scene_BeginColonyTalk(void);
void            Scene_BeginDragnierReunion(void);
void            Scene_BeginElderEvent(void);
void            Scene_JoinPartyRyuAdultPecoMomo(void);
void            Party_SwapToRyuReiNina(void);
void            Scene_LoadPartyRyuAdult(void);
void            Party_RestoreSavedParty(void);
void            Scene_SetPartyRyuAdultMomoNinaAdult(void);
void            Party_ReplaceWithRyuReiGarr(void);
void            Scene_JoinRei(void);
void            Scene_JoinGarr(void);
void            Scene_DispatchIdle(void);
/* D_801FBFC8 */
extern Callback g_Scenario13RunHandlers[SCENARIO_13_RUN_HANDLER_COUNT];
/* D_801FBFE8 */
extern Callback g_Scenario13DispatchHandlers[SCENARIO_13_DISPATCH_HANDLER_COUNT];

#endif

/* The character whose party setup the Dragonier elder event selects. */
