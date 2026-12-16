#ifndef SCENARIO_FAMILY_H
#define SCENARIO_FAMILY_H

#include "game.h"
#include "area/effects.h"
#include "scenario/effect.h"
#include "scenario/runtime.h"

/* The callers pass x and y as u16; the callee compares their low bytes. */
/* func_801A7AD8 */
s8 Game_FindAreaTrigger(u8* entry, u8 count, u16 x, u16 y);

/* The body of a scene's position probe. */
#define SCENE_PROBE_POSITION(table, count, handlers)          \
    do {                                                      \
        s8 index;                                             \
                                                              \
        index = Game_FindAreaTrigger((table), (count), x, y); \
        if (index < 0) {                                      \
            return -1;                                        \
        }                                                     \
        return (handlers)[index]();                           \
    } while (0)

/* Hand a scene over to the actor routine of `scene`: enter mode 4 with the given state and clear the actor's word at +0x7E. */
#define SCENE_START_ACTOR(actor, scene, step) \
    Scene_SetupParty(scene);                  \
    (actor)->header.mode   = 4;               \
    (actor)->move_mode     = 2;               \
    (actor)->script_index  = (step);          \
    (actor)->script_cursor = 0

void Scene_DrawRedGradient(s32 red);

/* The red-gradient fade step of the sce15ef images. */
#define SCENE_RED_GRADIENT_FADE(timer, peak, shift)              \
    (timer) = SELF(Actor)->timer;                                \
    if ((timer) == (peak)) {                                     \
        Scene_DrawRedGradient(0xFF);                             \
    } else {                                                     \
        Scene_DrawRedGradient(((timer) << (shift)) & BYTE_MASK); \
    }                                                            \
    if (--SELF(Actor)->timer == 0) {                             \
        Actor_Clear();                                           \
    }

#define SCRATCH_COLUMN_COUNT  0x80
#define SCRATCH_COLUMN_OFFSET 0
#define SCRATCH_COLUMN_STRIDE 0x14
#define SCAN_BAR_COUNT        16

typedef struct ScanBar {
    /* 0x00 */ u8  in_use;
    /* 0x01 */ u8  unk_01;
    /* 0x02 */ u8  state;
    /* 0x03 */ u8  half_height;
    /* 0x04 */ s16 y;
} ScanBar;

ASSERT_OFFSET(ScanBar, in_use, 0x00);
ASSERT_OFFSET(ScanBar, state, 0x02);
ASSERT_OFFSET(ScanBar, half_height, 0x03);
ASSERT_OFFSET(ScanBar, y, 0x04);
ASSERT_SIZE(ScanBar, 6);

/* The scene context record the entity dispatchers pass to their handler. */

/* Advance the current actor's step byte. */
static inline void Scene_AdvanceActorStep(void) {
    Actor* actor;

    actor              = SELF(Actor);
    actor->header.step = (u8)(actor->header.step + 1);
}

/* Advance the current actor's mode byte. */
static inline void Scene_AdvanceActorMode(void) {
    Actor* actor;

    actor              = SELF(Actor);
    actor->header.mode = (u8)(actor->header.mode + 1);
}

/* Clear the scenario variables and the scene's step pair, so the scene restarts at its first step. */
static inline void Scene_ClearScriptState(u8* step) {
    g_ScriptVars[1]      = 0;
    g_ScriptVars[2]      = 0;
    g_ScriptVars[3]      = 0;
    *step                = 0;
    g_ScenarioState.step = 0;
}

/* The scenario request cell: the step machine stores and steps it as a byte, while the frontend reset clears the whole word. */
typedef union SceneRequest {
    u32 word;
    u8  byte;
} SceneRequest;

ASSERT_OFFSET(SceneRequest, word, 0x00);
ASSERT_OFFSET(SceneRequest, byte, 0x00);
ASSERT_SIZE(SceneRequest, 4);

#define g_ScriptVarsReq (*(SceneRequest*)&g_ScriptVars)

void Area_ClearWorkColumn(void);

/* Scene dispatch table indexed by the mode byte at g_ScenarioMode. */
FAKE_ALIAS_DECL(s8 g_ScenarioMode);

#define SCENE_RODATA_FILL_BYTES      4
#define SCENE_RODATA_FILL_PAIR_BYTES 8
#define SCENE_SHAKE_OFFSET_COUNT     4

/* The dispatch tables the scenario step code indexes. */
#ifdef SCENE_ACTOR_DISPATCH_COUNT
extern SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT];
#endif
#ifdef SCENE_ENTITY_DISPATCH_COUNT
extern PORT(const) Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT];
#endif
#ifdef SCENE_ACTOR_MODE_HANDLER_COUNT
extern PORT(const) Callback g_SceneActorModeHandlers[SCENE_ACTOR_MODE_HANDLER_COUNT];
#endif
#ifdef SCENE_ACTOR_STEP_HANDLER_COUNT
extern PORT(const) Callback g_SceneActorStepHandlers[SCENE_ACTOR_STEP_HANDLER_COUNT];
#endif
#ifdef SCENE_FRAME_HANDLER_COUNT
extern PORT(const) Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT];
#endif
#ifdef SCENE_STATE_HANDLER_COUNT
extern PORT(const) Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT];
#endif

void Game_ScenarioDispatch(s32 handler_index);

void Area_DrawSpawnSlot(AreaSpawnSlot* slot);

void Game_BattleStartEncounter(s32 origin_x, s32 origin_y, s32 scroll_mode);

s32 Camera_TurnX(s16 target_degrees, s8 step_degrees);

s32 Camera_TurnZ(s16 target_degrees, s8 step_degrees);

void UI_WindowDrawPanelBox(s16 x, s16 y, u8 w, u8 h);

void Party_FlashDamage(s32 color_index);

/* Shows a one-shot warning message, then clears script active and sets the scenario step. */
#define SCENE_SHOW_WARNING_STEP(msg_id, next_step)       \
    u8* state = &g_ScenarioState.sub_step;               \
    switch (*state) {                                    \
        case 0:                                          \
            MESSAGE_START_WAIT(msg_id);                  \
            *state = 1;                                  \
            return;                                      \
        case 1:                                          \
            if (g_GameRequest != GAME_REQUEST_MESSAGE) { \
                Game_ClearScriptActive();                \
                *state               = 0;                \
                g_ScenarioState.step = (next_step);      \
            }                                            \
            return;                                      \
    }

#define SCENE_INIT_CHAPTER_FLAGS(flag_var) \
    do {                                   \
        g_ScenarioMode = 1;                \
        (flag_var)     = 0;                \
    } while (0)

#define SCENE_PARTY_HAS_CHAR(char_id)                          \
    u8 i;                                                      \
    for (i = 0; i < g_Game.party_size; i++) {                  \
        if (g_Game.members[i].chr.character_id == (char_id)) { \
            return 1;                                          \
        }                                                      \
    }                                                          \
    return 0

#define SCENE_START_STEP(s, sub)     \
    Game_SetScriptActive();          \
    g_ScenarioState.step     = (s);  \
    g_ScenarioState.sub_step = (sub)

#define SCENE_CLEAR_ACTOR_START_STEP(s, sub) \
    *SELF(s8) = 0;                           \
    Game_SetScriptActive();                  \
    g_ScenarioState.step     = (s);          \
    g_ScenarioState.sub_step = (sub)

#endif
