#ifndef SCENARIO_STATE_H
#define SCENARIO_STATE_H

#include "common/callback.h"
#include "types.h"
#include "match/match.h"

/* Copied whole from the save image 0x801448D8 by etc/start/08 SAVE_RunLoadRestore.
 * scenario_id selects the overlay and its handler table (func_801A782C); flags_01
 * bit 0x80 and 0x20 are set by Scene_RequestChapterAdvance and Camera_PanAngleStart; mode is the
 * dispatch byte of every scenario overlay (scena09 75C.c); sub_step is the step
 * each controller switches on (scena00 8.c); timer counts that step down. */
/* g_ScenarioState.flags_01. Bit 0x01 is read by the script type 9 and by the Ryu pajama intro checks; its role is
 * not named. */
typedef enum ScenarioStateFlags {
    SCENARIO_STATE_CAMERA_MOVING = 1
        << 5, /* set when a camera move starts, cleared when it ends (Camera_PanAngleStart, Camera_PanAngleEnd) */
    SCENARIO_STATE_SCRIPT_ACTIVE   = 1 << 6, /* set with GAME_FLAG_SCRIPT_ACTIVE by Game_SetScriptActive */
    SCENARIO_STATE_CHAPTER_ADVANCE = 1 << 7, /* set by Scene_RequestChapterAdvance; Game_EnterArea steps the scenario */
} ScenarioStateFlags;

/* The scene event the overlays step through: mode selects the g_SceneEvents handler, step advances inside it and
 * selection is the entry it works on (a fairy job, a master, a menu cursor). SaveData keeps a copy. */
typedef struct SceneEventState {
    s8 mode;
    s8 step;
    u8 selection;
} SceneEventState;

ASSERT_SIZE(SceneEventState, 3);

/* The live scene event; the overlay entries set mode and selection and the handlers dispatch on step. */
FAKE_ALIAS_DECL(SceneEventState g_SceneEventState); /* g_SceneEventMode */

#define SCENARIO_STATE_PAD_0A_BYTES        6
#define SCENE_SAVED_BATTLE_ORDER_BYTES     8

#define SCENARIO_00_RUN_HANDLER_COUNT      1
#define SCENARIO_01_RUN_HANDLER_COUNT      3
#define SCENARIO_01_DISPATCH_HANDLER_COUNT 1
#define SCENARIO_02_RUN_HANDLER_COUNT      1
#define SCENARIO_02_DISPATCH_HANDLER_COUNT 2
#define SCENARIO_03_RUN_HANDLER_COUNT      2
#define SCENARIO_03_DISPATCH_HANDLER_COUNT 1
#define SCENARIO_04_RUN_HANDLER_COUNT      2
#define SCENARIO_04_DISPATCH_HANDLER_COUNT 1
#define SCENARIO_05_RUN_HANDLER_COUNT      11
#define SCENARIO_05_DISPATCH_HANDLER_COUNT 5
#define SCENARIO_06_RUN_HANDLER_COUNT      10
#define SCENARIO_06_DISPATCH_HANDLER_COUNT 8
#define SCENARIO_07_RUN_HANDLER_COUNT      2
#define SCENARIO_07_DISPATCH_HANDLER_COUNT 2
#define SCENARIO_08_RUN_HANDLER_COUNT      7
#define SCENARIO_08_DISPATCH_HANDLER_COUNT 1
#define SCENARIO_09_RUN_HANDLER_COUNT      14
#define SCENARIO_09_DISPATCH_HANDLER_COUNT 10
#define SCENARIO_10_RUN_HANDLER_COUNT      6
#define SCENARIO_10_DISPATCH_HANDLER_COUNT 4
#define SCENARIO_11_RUN_HANDLER_COUNT      9
#define SCENARIO_11_DISPATCH_HANDLER_COUNT 5
#define SCENARIO_12_RUN_HANDLER_COUNT      10
#define SCENARIO_12_DISPATCH_HANDLER_COUNT 5
#define SCENARIO_13_RUN_HANDLER_COUNT      8
#define SCENARIO_13_DISPATCH_HANDLER_COUNT 1
#define SCENARIO_14_RUN_HANDLER_COUNT      13
#define SCENARIO_14_DISPATCH_HANDLER_COUNT 1
#define SCENARIO_15_RUN_HANDLER_COUNT      4
#define SCENARIO_15_DISPATCH_HANDLER_COUNT 1
#define SCENARIO_16_RUN_HANDLER_COUNT      1
#define SCENARIO_16_DISPATCH_HANDLER_COUNT 1
#define SCENARIO_17_RUN_HANDLER_COUNT      1
#define SCENARIO_17_DISPATCH_HANDLER_COUNT 1
#define SCENARIO_18_RUN_HANDLER_COUNT      1
#define SCENARIO_18_DISPATCH_HANDLER_COUNT 1
#define SCENARIO_19_RUN_HANDLER_COUNT      1
#define SCENARIO_19_DISPATCH_HANDLER_COUNT 1

typedef struct ScenarioState {
    s8  scenario_id;
    u8  flags_01;
    u8  mode;
    u8  staged_actor_slot;
    s8  step;
    u8  sub_step;
    u16 timer;
    u16 last_encounter_steps;
    u8  pad_0A[SCENARIO_STATE_PAD_0A_BYTES]; /* the copy is 0x10 bytes; these six bytes have no reader */
} ScenarioState;

ASSERT_OFFSET(ScenarioState, flags_01, 0x01);
ASSERT_OFFSET(ScenarioState, mode, 0x02);
ASSERT_OFFSET(ScenarioState, step, 0x04);
ASSERT_OFFSET(ScenarioState, sub_step, 0x05);
ASSERT_OFFSET(ScenarioState, timer, 0x06);
ASSERT_SIZE(ScenarioState, 0x10);

/* The scenario record the overlays switch on. */
/* D_80146870 */
/* The byte nine bytes before g_ScenarioState; the field readers still name it by address. */
/* D_80146870 */
extern ScenarioState g_ScenarioState; /* 0x80146870 */
/* step and sub_step as one halfword (sub_step in the high byte); area085 and area105 compare the pair with one lhu. */
#define SCENARIO_PROGRESS (*(u16*)&g_ScenarioState.step)
/* mode as a signed byte so Scene_RunFrame dispatches with lb. */
#define SCENARIO_MODE     (*(s8*)&g_ScenarioState.mode)

/* Put the scene back at the state and step that Scene_Start begins it with. */
#define SCENARIO_RETURN_TO_START() \
    g_ScenarioState.sub_step = 0;  \
    g_ScenarioState.step     = 0

/* Open the area message `id`, wait for its window, and leave the scene at step `next_step`. */
#define SCENARIO_MESSAGE_WAIT(id, next_step) \
    MESSAGE_START_WAIT(id);                  \
    g_ScenarioState.sub_step = (next_step)

struct Actor;

/* The handlers of one scenario, behind g_ScenarioHandlers: update (+0x00), record, step_test, cell_test and call (+0x10). */
typedef struct ScenarioHandlers {
    Callback update;
    void (*record)(struct Actor*);
    s8 (*step_test)(s32, s32);
    s8 (*cell_test)(s32, s32);
    s8 (*call)(s32, s32);
} ScenarioHandlers;

ASSERT_PSX_SIZE(ScenarioHandlers, 0x14);

/* Contest rematch HP/AP state persisted in scena05 and read/written by boss018. */
typedef struct ContestSavedStats {
    u16 left_dodai_hp;  /* 0x00 */
    u16 boss_ap;        /* 0x02 */
    u16 boss_hp;        /* 0x04 */
    u16 right_dodai_hp; /* 0x06 */
} ContestSavedStats;

ASSERT_SIZE(ContestSavedStats, 0x08);

/* D_801FD6FC */
extern ContestSavedStats g_SceneContestSavedStats;
/* Direct-address views of g_SceneContestSavedStats for boss018/16 PS1 codegen. */
FAKE_ALIAS_DECL(u16 g_SceneSavedLeftDodaiHP);
FAKE_ALIAS_DECL(u16 g_SceneSavedContestBossAP);
FAKE_ALIAS_DECL(u16 g_SceneSavedContestBossHP);
FAKE_ALIAS_DECL(u16 g_SceneSavedRightDodaiHP);
/* Saved party size and battle order persisted in scena06 during Beyd's solo sparring in boss025. */
/* D_801FE4E4 */
extern u8 g_SceneSavedPartySize;
/* D_801FE4EC */
extern u8 g_SceneSavedBattleOrder[SCENE_SAVED_BATTLE_ORDER_BYTES];

#endif
