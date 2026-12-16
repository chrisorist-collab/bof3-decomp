#ifndef OVERLAY_WORLD01_AREA075_13_H
#define OVERLAY_WORLD01_AREA075_13_H

/* The world01/area075/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"
#include "platform/platform.h"

#define AREA075_DISTANCE_FORMAT_SIZE  12
#define AREA075_MODE_HANDLER_COUNT    3
#define AREA075_EXIT_BYTES            48
#define AREA075_SETUP_STREAM_BYTES    524
#define AREA075_SCRIPT_STREAM_BYTES   412
#define AREA075_SCRIPT_COUNT          15
#define AREA075_SCRIPT14_STREAM_BYTES 516
#define AREA075_SCRIPT14_COUNT        28
#define AREA075_CAMERA_SCRIPT_BYTES   20
#define AREA075_CAMERA_SCRIPT_COUNT   1
#define AREA075_SETUP_CHAINS_BYTES    152
#define AREA075_SETUP_LIST_COUNT      6
#define AREA075_STEP_COUNT            10
#define AREA075_PART_SCRIPT_COUNT     2
#define AREA075_CONTEST_SCRIPT_COUNT  3
#define AREA075_SCRAP_SPAWN_COUNT     5
#define AREA075_SCRAP_SPAWN_BYTES     0x11
#define AREA075_SUB_STEP_COUNT        2
#define AREA075_RISE_SPEED_COUNT      8
#define AREA075_CONTEST_PHASE_COUNT   7
#define AREA075_POSE_STEPS_BYTES      36
#define AREA075_POSE_SEQ_COUNT        3
#define AREA075_POSE_SEQ_PAD_BYTES    3
#define AREA075_PATTERN_PICK_COUNT    16
#define AREA075_POSE_SCRIPT_DIM       4
#define AREA075_PRESS_TIMING_ROWS     2
#define AREA075_PRESS_TIMING_COLS     15
#define AREA075_CORNER_AXES           3

FAKE_ALIAS_DECL(s32 g_Scenario10FlagsWord);
/* D_801F2C94 */
extern const u8 g_AreaContestDistanceFormat[AREA075_DISTANCE_FORMAT_SIZE];
/* D_801F4FD4 */
extern PORT(const) Callback g_AreaModeHandlers[AREA075_MODE_HANDLER_COUNT];
extern u8 g_SteelShoreScrapActorSpawns[AREA075_SCRAP_SPAWN_COUNT][AREA075_SCRAP_SPAWN_BYTES];
/* D_801F5808 */
extern PORT(const) Callback g_AreaSubStepHandlers[AREA075_SUB_STEP_COUNT];
extern u8 g_SteelShoreScrapRiseSpeeds[AREA075_RISE_SPEED_COUNT];
extern PORT(const) Callback g_SteelShoreContestPhaseHandlers[AREA075_CONTEST_PHASE_COUNT];

/* A pose sequence: step and duration pairs, and how many the sequence holds. */
typedef struct Area075PoseSequence {
    u8* steps; /* 0x0 */
    u8  count; /* 0x4 */
    u8  pad_05[AREA075_POSE_SEQ_PAD_BYTES];
} Area075PoseSequence;

ASSERT_PSX_SIZE(Area075PoseSequence, 0x8);

extern Area075PoseSequence g_AreaContestPoseSequences[AREA075_POSE_SEQ_COUNT];
extern u8                  g_SteelShoreContestPatternPicks[AREA075_PATTERN_PICK_COUNT];
extern u8                  g_SteelShoreContestSequencePicks[AREA075_PATTERN_PICK_COUNT];
extern u8                  g_SteelShoreContestPoseScripts[AREA075_POSE_SCRIPT_DIM][AREA075_POSE_SCRIPT_DIM];
extern u8                  g_AreaContestPressTimings[AREA075_PRESS_TIMING_ROWS][AREA075_PRESS_TIMING_COLS];

#define AREA075_CONTEST_PAD_BYTES      2
#define AREA075_CONTEST_OPPONENT_COUNT 1
#define AREA075_CONTEST_SLOT_COUNT     2
#define AREA075_CONTEST_SIZE           0x14

/* Rope-pull contest state at 0x801F58C0..0x801F58D3. */
typedef union Area075ContestState {
    struct {
        u8  phase;                                         /* 0x00: D_801F58C0 */
        u8  pad_01[AREA075_CONTEST_PAD_BYTES];             /* 0x01 */
        u8  pose;                                          /* 0x03: D_801F58C3 */
        u16 timer;                                         /* 0x04: D_801F58C4 */
        u8  flags;                                         /* 0x06: D_801F58C6 */
        u8  miss_count;                                    /* 0x07: D_801F58C7 */
        u8  idle_frames;                                   /* 0x08: D_801F58C8 */
        u8  pattern_row;                                   /* 0x09: D_801F58C9 */
        u16 player_dist;                                   /* 0x0A: D_801F58CA */
        u16 opponent_dist[AREA075_CONTEST_OPPONENT_COUNT]; /* 0x0C: D_801F58CC */
        u8  slots[AREA075_CONTEST_SLOT_COUNT];             /* 0x0E: D_801F58CE */
        u8  partner_actor;                                 /* 0x10: D_801F58D0 */
        u8  foreman_actor;                                 /* 0x11: D_801F58D1 */
        u8  seq;                                           /* 0x12: D_801F58D2 */
        u8  step_index;                                    /* 0x13: D_801F58D3 */
    } f;

    u8 raw[AREA075_CONTEST_SIZE];
} Area075ContestState;

ASSERT_SIZE(Area075ContestState, 0x14);
DECOMP_STATIC_ASSERT(Area075ContestState_pose, DECOMP_OFFSETOF(Area075ContestState, f.pose) == 0x03);
DECOMP_STATIC_ASSERT(Area075ContestState_timer, DECOMP_OFFSETOF(Area075ContestState, f.timer) == 0x04);
DECOMP_STATIC_ASSERT(Area075ContestState_player_dist, DECOMP_OFFSETOF(Area075ContestState, f.player_dist) == 0x0A);
DECOMP_STATIC_ASSERT(Area075ContestState_opponent_dist, DECOMP_OFFSETOF(Area075ContestState, f.opponent_dist) == 0x0C);
DECOMP_STATIC_ASSERT(Area075ContestState_slots, DECOMP_OFFSETOF(Area075ContestState, f.slots) == 0x0E);
DECOMP_STATIC_ASSERT(Area075ContestState_step_index, DECOMP_OFFSETOF(Area075ContestState, f.step_index) == 0x13);

/* D_801F58C0 */
extern Area075ContestState g_Area075Contest;
/* D_801F58CA */
extern u16                 g_Area075PlayerGauge;

void Area_AnswerForemanStartTest(void);
void Area_AnswerForemanReady(void);
/* func_801F2CE4 */
void Area_RopeEffectInit(void);
/* func_801F317C */
void Area_SetupPartyLeader(void);
void Area_StartEvent30(void);
void Area_MarkActorSlot(void);
void Area_MarkPartnerActor(void);
void Area_ShowSlotEffects(void);
/* func_801F32C8 */
void Area_StartForemanCutscene(void);
void Area_SpawnFiveActors(void);
void Area_RunSubStep(void);
/* func_801F3530 */
void Area_ScrollBothRopes(void);
void Area_RunContestPhase(void);
/* func_801F36DC */
void Area_TrackScrollYUntilAreaChange(void);
void Area_ContestDoNothing(void);
/* func_801F3414 */
void Area_DebrisInitRise(void);
/* func_801F346C */
void Area_DebrisFadeAndMove(void);
/* func_801F3638 */
void Area_PlayAreaSE0AndHold(void);
/* func_801F3680 */
void Area_TrackScrollYWhileBusy(void);
void Area_DoNothing(void);
void Area_DealPhase(void);
void Area_ContestPhasePlay(void);
void Area_ContestPhaseMissed(void);
void Area_ContestPhaseReached(void);

#endif
