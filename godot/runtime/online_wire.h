#pragma once

#include <stdint.h>

/* Corpus maximum playable grid dimensions and cell budget. */
#define BOF3_CUSTOM_MAX_AXIS 250u
/* Internal installation flag, never accepted directly from world wire. */
#define BOF3_WALL_SUPPRESS_FLAG 0x20000000u
#define BOF3_CUSTOM_MAX_CELLS 9600u
#define BOF3_ONLINE_WORLD_MAX_BYTES (8u*0x28000u+32768u+(3u*4096u+3u*BOF3_CUSTOM_MAX_CELLS)*12u+BOF3_CUSTOM_MAX_CELLS*16u)

#ifdef __cplusplus
extern "C" {
#endif

enum Bof3OnlinePhase {
  BOF3_ONLINE_OFFLINE,
  BOF3_ONLINE_CONNECTING,
  BOF3_ONLINE_LOADING,
  BOF3_ONLINE_READY,
  BOF3_ONLINE_SPAWN_FAILED,
  BOF3_ONLINE_MENU,
  BOF3_ONLINE_RETURNING,
  BOF3_ONLINE_SETUP,
  BOF3_ONLINE_AUTH
};

enum Bof3OnlineCommand {
  BOF3_ONLINE_NO_COMMAND,
  BOF3_ONLINE_ACCEPT,
  BOF3_ONLINE_CANCEL,
  BOF3_ONLINE_TRAVEL,
  BOF3_ONLINE_JOIN_CLOSED,
  BOF3_ONLINE_JOIN_OFFER,
  BOF3_ONLINE_JOIN_COMMIT,
  BOF3_ONLINE_REPLAY_START,
  BOF3_ONLINE_BATTLE_OUTCOME,
  BOF3_ONLINE_SCRIPT_TRAVEL
};

enum Bof3OnlineActivity {
  BOF3_ONLINE_FREE,
  BOF3_ONLINE_BUSY,
  BOF3_ONLINE_BATTLE,
  BOF3_ONLINE_JOIN_PENDING,
  BOF3_ONLINE_GUEST,
  BOF3_ONLINE_DEBUG,
  BOF3_ONLINE_SCRIPT
};

#define BOF3_ONLINE_BATTLE_WORDS 53
#define BOF3_ONLINE_REPLAY_SETUP_WORDS 8192
#define BOF3_ONLINE_RT_ENEMIES 8
#define BOF3_ONLINE_REPLAY_FRAME_WORDS (11 + BOF3_ONLINE_RT_ENEMIES)
#define BOF3_ONLINE_RT_INTENT_WORDS 7
#define BOF3_ONLINE_RT_JOURNAL_WORDS 313
#define BOF3_ONLINE_REPLAY_WINDOW 512
#define BOF3_ONLINE_REPLAY_BATCH 128
#define BOF3_ONLINE_CHOICE_WORDS 8
#define BOF3_ONLINE_PROFILE_WORDS 338

enum Bof3OnlineRoundPhase {
  BOF3_ONLINE_ROUND_IDLE,
  BOF3_ONLINE_ROUND_SELECTING,
  BOF3_ONLINE_ROUND_LOCKED,
  BOF3_ONLINE_ROUND_RESOLVING
};

typedef struct Bof3OnlineChoice {
  int32_t type, target, id, item_slot, flags;
  int32_t equipment_low, equipment_high, genes;
} Bof3OnlineChoice;

typedef struct Bof3OnlineBattleFrame {
  uint32_t pad;
  uint32_t flags;
  /* Accepted player actions, one per player per simulation tick:
   * stable actor ID, action key, stable target ID, native selector. */
  uint32_t rt_action[2][4];
  uint32_t rt_hash;
  /* One authoritative native AI choice per active enemy per tick. */
  uint32_t rt_enemy[BOF3_ONLINE_RT_ENEMIES];
} Bof3OnlineBattleFrame;

typedef struct Bof3OnlinePose {
  int32_t x, y, z;
  int32_t facing, motion;
} Bof3OnlinePose;

#define BOF3_ONLINE_SAVE_IMAGE 0x12b0
#define BOF3_ONLINE_SAVE_DATA 0x10b0
typedef struct Bof3OnlineInput {
  int32_t auth_result, auth_key_count, auth_keys[32], recent_token[2], save_ack;
  unsigned char recent_name[2][33], auth_error[96], resume_data[BOF3_ONLINE_SAVE_DATA];
  int32_t command, slot;
  int32_t peer_id;
  Bof3OnlinePose peer;
  int32_t peer_activity, peer_battle, debug_open, peer_character;
  int32_t resolved_round;
  Bof3OnlineChoice round_choices[2];
  int32_t guest_profile[BOF3_ONLINE_PROFILE_WORDS];
  int32_t replay_setup[BOF3_ONLINE_REPLAY_SETUP_WORDS];
  int32_t rt_intent[BOF3_ONLINE_RT_INTENT_WORDS];
  int32_t replay_first, replay_count;
  Bof3OnlineBattleFrame replay_frames[BOF3_ONLINE_REPLAY_BATCH];
} Bof3OnlineInput;

typedef struct Bof3OnlineOutput {
  int32_t auth_serial, auth_op, save_sequence, save_kind, save_round, save_shared;
  unsigned char auth_user[33], auth_secret[129], save_image[BOF3_ONLINE_SAVE_IMAGE];
  int32_t phase;
  Bof3OnlinePose self;
  int32_t peer_drawn;
  int32_t area, activity, prompt, join_request, join_cancel, marker_drawn;
  int32_t battle_open, battle_end, battle_waiting;
  int32_t battle[BOF3_ONLINE_BATTLE_WORDS];
  int32_t replay_epoch, replay_recorded, replay_consumed, replay_backlog, replay_failed;
  int32_t replay_setup[BOF3_ONLINE_REPLAY_SETUP_WORDS];
  Bof3OnlineBattleFrame replay_frames[BOF3_ONLINE_REPLAY_WINDOW];
  int32_t rt_active, rt_intent[BOF3_ONLINE_RT_INTENT_WORDS];
  int32_t rt_guest_journal[BOF3_ONLINE_RT_JOURNAL_WORDS];
  int32_t command_round, command_eligible, command_phase;
  Bof3OnlineChoice selected_command;
  int32_t field_profile[BOF3_ONLINE_PROFILE_WORDS];
} Bof3OnlineOutput;

// Both interfaces run on the native worker between scheduler calls.
#ifdef __cplusplus
void bof3_game_online_v14(const Bof3OnlineInput *input, Bof3OnlineOutput *output);
#endif
void bof3_online_exchange_v14(const Bof3OnlineInput *input, Bof3OnlineOutput *output);

#ifdef __cplusplus
}
#endif
