#ifndef PLATFORM_SEAMS_H
#define PLATFORM_SEAMS_H

#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"

/*
 * Native-portability safety seams for retail defects and out-of-bounds guards.
 *
 * Under MATCHING=1 every seam expands to nothing (or the exact retail
 * expression) so GCC 2.7.2 emits byte-identical PS1 machine code. Under
 * !MATCHING each seam delegates cleanly to a typed static inline helper so
 * retail function bodies remain single readable statements with no inline
 * multi-statement PORT(...)/FIX(...) blocks.
 */
#if MATCHING

  #define PORT_EXPR(matching_expr, port_expr)         (matching_expr)
  #define PSX_TO_COORD(n)                             ((n) << 16)
  #define PSX_TILE1_X0(tile)                          (*(s16*)&((u8*)(tile))[0x8])
  #define PSX_TILE1_Y0(tile)                          (*(s16*)&((u8*)(tile))[0xA])
  #define Psx_ActorStateWordLE32(vel_x, battlers)     (*(u32*)(uptr)(vel_x))
  #define Psx_TextVarCursor(base, slot, slots, shift) (((u8*)(base) - 1) + ((slot) << (shift)))
  #define Psx_ClearHighLowGuesses(i, ptr, guesses, count, end) \
      do {                                                     \
          (i)   = (count) - 1;                                 \
          (ptr) = (end);                                       \
          do {                                                 \
              *(ptr) = 0;                                      \
              (i) -= 1;                                        \
              (ptr) -= 1;                                      \
          } while ((i) >= 0);                                  \
      } while (0)
  #define Psx_PartyActorSlot(slot, count)                           slot
  #define Psx_TurnRampSlot(slot, count)                             slot
  #define Psx_TurnRampSlotU32(slot, count)                          slot
  #define Psx_ClampU8(value, max_value)                             ((void)0)
  #define Psx_EnemyBattlerIndex(slot, party_count)                  (slot)
  #define Psx_SafeShopCountMax(zenny, price, stack_max)             ((zenny) / (u32)(price))
  #define Psx_ReturnZeroProjectionIfZeroDepth(vz, out_xy)           ((void)0)
  #define Psx_ReturnZeroIfZeroTimer(timer, vel_z)                   ((void)0)
  #define Psx_ReturnZeroIfNullExamine(record, direction, saved_dir) ((void)0)
  #define Psx_ActorExamineNullOrContinue(record, msg_id, request, req_val, step, set_step, request_message) ((void)0)
  #define Psx_GameFadeGuardStepOrContinue(step, limit, fade_slot, fade_count, matches_owner, free_fade, flags, mask, \
                                          mode, saved_mode, step_out, reset_step)                                    \
      ((void)0)
  #define Psx_IdentifyGuardTargetOrContinue(selector, party_count, combatant_count, pick_vars) ((void)0)
  #define Psx_BattleGuardNoTargetOrContinue(type_index, none_val, active_battler, clear_pending, cancel_turn,      \
                                            actor_mode, is_player, actor_step, phase_mode, turns_mode, phase_step, \
                                            phase_sub, ui_step)                                                    \
      ((void)0)
  #define Psx_BattleGuardEffectTargetOrContinue(type_index, combatant_count, action_id, load_effect, ui_step) ((void)0)
  #define Psx_BattleFallbackFormationTargetOrContinue(party_count, two_count, three_count, formation, partial_limit, \
                                                      full_limit, is_blocked, next_random, none_val)                 \
      ((void)0)
  #define Psx_PartyRemoveGuardOrContinue(party_size, slot_count, field_order, char_id) ((void)0)

#else

  #define PSX_TO_COORD(n)                     ((s32)((u32)(n) << 16))

enum {
    PSX_TEXT_VAR_MAX_LENGTH   = 64,
    PSX_TEXT_VAR_EMPTY_LENGTH = 2
};

PORT_HELPER static inline u8* Psx_TextVarCursor(u8* base, u32 slot, u32 slots, u32 shift) {
    static u8 zero_slot[PSX_TEXT_VAR_EMPTY_LENGTH + PSX_TEXT_VAR_MAX_LENGTH];
    static u8 empty_slot[PSX_TEXT_VAR_EMPTY_LENGTH];
    u32       len = 1u << shift;
    u32       i;

    if (slot >= slots || len > (u32)PSX_TEXT_VAR_MAX_LENGTH) {
        return empty_slot;
    }
    if (slot == 0u) {
        for (i = 0; i < len; i++) {
            zero_slot[1u + i] = base[i];
        }
        zero_slot[1u + len] = 0;
        return zero_slot;
    }
    return base + (slot << shift) - 1;
}

PORT_HELPER static inline void Psx_ClampU8Value(u8* value, u8 max_value) {
    if (*value > max_value) {
        *value = max_value;
    }
}

PORT_HELPER static inline s32 Psx_ClampPartyActorSlot(s32 slot, s32 count) {
    return slot >= 0 && slot < count ? slot : 0;
}

PORT_HELPER static inline s32 Psx_ClampTurnRampSlot(s32 slot, s32 count) {
    return slot >= 0 && slot < count ? slot : count - 1;
}

PORT_HELPER static inline u32 Psx_ClampTurnRampSlotU32(u32 slot, u32 count) {
    return slot < count ? slot : count - 1;
}

PORT_HELPER static inline u32 Psx_SafeShopCountMaxValue(u32 zenny, s32 price, u32 stack_max) {
    if (price <= 0) {
        return stack_max;
    }
    return zenny / (u32)price;
}

PORT_HELPER static inline int Psx_CheckZeroProjectionDepth(s32 vz, s16* out_xy) {
    if (vz != 0) {
        return 0;
    }
    out_xy[0] = 0;
    out_xy[1] = 0;
    return 1;
}

PORT_HELPER static inline int Psx_CheckZeroMoveTimer(u8 timer, s32* vel_z) {
    if (timer != 0) {
        return 0;
    }
    *vel_z = 0;
    return 1;
}

PORT_HELPER static inline int Psx_CheckNullExamineRecord(const void* record, u8* direction, u8 saved_dir) {
    if (record != NULL) {
        return 0;
    }
    *direction = saved_dir;
    return 1;
}

PORT_HELPER static inline int Psx_CheckNullExamineAction(const void* record, s32 msg_id, u8* request, u8 req_val,
                                                         u8* step, s32 set_step, void (*request_message)(s32)) {
    if (record != NULL) {
        return 0;
    }
    request_message(msg_id);
    *request = req_val;
    if (set_step >= 0) {
        *step = (u8)set_step;
    } else {
        *step += 1;
    }
    return 1;
}

PORT_HELPER static inline int Psx_ResetInvalidFadeStep(u32 step, u32 limit, u8 fade_slot, u32 fade_count,
                                                       int matches_owner, void (*free_fade)(u8), u8* flags,
                                                       u8 clear_mask, u8* mode, u8 saved_mode, u8* step_out,
                                                       u8 reset_step) {
    if (step < limit) {
        return 0;
    }
    if (fade_slot < fade_count && matches_owner) {
        free_fade(fade_slot);
    }
    *flags &= (u8)~clear_mask;
    *mode     = saved_mode;
    *step_out = reset_step;
    return 1;
}

PORT_HELPER static inline int Psx_CheckInvalidIdentifyTarget(u8 selector, u8 party_count, u8 combatant_count,
                                                             u8* pick_vars) {
    if (selector >= party_count && selector < combatant_count) {
        return 0;
    }
    *pick_vars = 0;
    return 1;
}

PORT_HELPER static inline int Psx_CancelMissingBattleTarget(u8 type_index, u8 none_val, u8 active_battler,
                                                            void (*clear_pending)(u32), void (*cancel_turn)(u8),
                                                            u8* actor_mode, int is_player, u8* actor_step,
                                                            u8* phase_mode, u8 turns_mode, u8* phase_step,
                                                            u8* phase_sub, u8* ui_step) {
    if (type_index != none_val) {
        return 0;
    }
    clear_pending(active_battler);
    cancel_turn(active_battler);
    *actor_mode = is_player ? 2 : 1;
    *actor_step = 0;
    *phase_mode = turns_mode;
    *phase_step = 0;
    *phase_sub  = 0;
    *ui_step    = 0;
    return 1;
}

PORT_HELPER static inline int Psx_RunBattleEffectTarget(u8 type_index, u8 combatant_count, s32 action_id,
                                                        void (*load_effect)(s32), u8* ui_step) {
    if (type_index < combatant_count) {
        return 0;
    }
    load_effect(action_id);
    *ui_step += 1;
    return 1;
}

PORT_HELPER static inline s32 Psx_TryFallbackFormationTarget(u8 party_count, u8 two_count, u8 three_count, u8 formation,
                                                             u8 partial_limit, u8 full_limit, u8 (*is_blocked)(u32),
                                                             int (*next_random)(void), u8 none_val) {
    u8 formation_limit;
    u8 total;
    u8 running;
    u8 index;
    u8 pick;

    if (party_count != two_count && party_count != three_count) {
        return -1;
    }
    formation_limit = (party_count == two_count) ? partial_limit : full_limit;
    if (formation < formation_limit) {
        return -1;
    }
    total = 0;
    for (index = 0; index < party_count; index++) {
        if (!is_blocked(index)) {
            total++;
        }
    }
    if (total == 0) {
        return none_val;
    }
    pick    = (u8)(next_random() % total);
    running = 0;
    for (index = 0; index < party_count; index++) {
        if (is_blocked(index)) {
            continue;
        }
        running++;
        if (pick < running) {
            return index;
        }
    }
    return none_val;
}

PORT_HELPER static inline int Psx_IsPartyMemberMissing(s32 party_size, s32 slot_count, const u8* field_order,
                                                       u32 char_id) {
    s32 slot;

    if (party_size <= 0 || party_size > slot_count) {
        return 1;
    }
    for (slot = 0; slot < party_size; slot++) {
        if (field_order[slot] == char_id) {
            return 0;
        }
    }
    return 1;
}

PORT_HELPER static inline u32 Psx_PackBytesLE32(u8 b0, u8 b1, u8 b2, u8 b3) {
    return (u32)b0 | ((u32)b1 << 8) | ((u32)b2 << 16) | ((u32)b3 << 24);
}

PORT_HELPER static inline void Psx_ZeroBytesAndEnd(u8* bytes, u32 count, s8* end) {
    u32 i;

    for (i = 0; i < count; i++) {
        bytes[i] = 0;
    }
    *end = 0;
}

  #define PORT_EXPR(matching_expr, port_expr) (port_expr)
  #define PSX_TILE1_X0(tile)                  ((tile)->x0)
  #define PSX_TILE1_Y0(tile)                  ((tile)->y0)
  #if PSX_ABI
    #define Psx_ActorStateWordLE32(vel_x, battlers)     (*(u32*)(uptr)(vel_x))
    #define Psx_TextVarCursor(base, slot, slots, shift) (((u8*)(base) - 1) + ((slot) << (shift)))
  #else
    #define Psx_ActorStateWordLE32(vel_x, battlers)                                                  \
        Psx_PackBytesLE32((battlers)[(vel_x) + 1].header.flags, (battlers)[(vel_x) + 1].header.mode, \
                          (battlers)[(vel_x) + 1].header.step, (battlers)[(vel_x) + 1].sub_step)
  #endif
  #define Psx_ClearHighLowGuesses(i, ptr, guesses, count, end) Psx_ZeroBytesAndEnd((guesses), (count), (end))
  #define Psx_ClampU8(value, max_value)                        Psx_ClampU8Value((value), (max_value))
  #define Psx_PartyActorSlot(slot, count)                      Psx_ClampPartyActorSlot((slot), (count))
  #define Psx_TurnRampSlot(slot, count)                        Psx_ClampTurnRampSlot((slot), (count))
  #define Psx_TurnRampSlotU32(slot, count)                     Psx_ClampTurnRampSlotU32((slot), (count))
  #define Psx_EnemyBattlerIndex(slot, party_count)             ((slot) - (party_count))
  #define Psx_SafeShopCountMax(zenny, price, stack_max)        Psx_SafeShopCountMaxValue((zenny), (price), (stack_max))

  #define Psx_ReturnZeroProjectionIfZeroDepth(vz, out_xy)     \
      do {                                                    \
          if (Psx_CheckZeroProjectionDepth((vz), (out_xy))) { \
              return;                                         \
          }                                                   \
      } while (0)

  #define Psx_ReturnZeroIfZeroTimer(timer, vel_z)         \
      do {                                                \
          if (Psx_CheckZeroMoveTimer((timer), (vel_z))) { \
              return 0;                                   \
          }                                               \
      } while (0)

  #define Psx_ReturnZeroIfNullExamine(record, direction, saved_dir)             \
      do {                                                                      \
          if (Psx_CheckNullExamineRecord((record), (direction), (saved_dir))) { \
              return 0;                                                         \
          }                                                                     \
      } while (0)

  #define Psx_ActorExamineNullOrContinue(record, msg_id, request, req_val, step, set_step, request_message) \
      do {                                                                                                  \
          if (Psx_CheckNullExamineAction((record), (msg_id), (request), (req_val), (step), (set_step),      \
                                         (request_message))) {                                              \
              return;                                                                                       \
          }                                                                                                 \
      } while (0)

  #define Psx_GameFadeGuardStepOrContinue(step, limit, fade_slot, fade_count, matches_owner, free_fade, flags, mask, \
                                          mode, saved_mode, step_out, reset_step)                                    \
      do {                                                                                                           \
          if (Psx_ResetInvalidFadeStep((step), (limit), (fade_slot), (fade_count), (matches_owner), (free_fade),     \
                                       (flags), (mask), (mode), (saved_mode), (step_out), (reset_step))) {           \
              return;                                                                                                \
          }                                                                                                          \
      } while (0)

  #define Psx_IdentifyGuardTargetOrContinue(selector, party_count, combatant_count, pick_vars)             \
      do {                                                                                                 \
          if (Psx_CheckInvalidIdentifyTarget((selector), (party_count), (combatant_count), (pick_vars))) { \
              return;                                                                                      \
          }                                                                                                \
      } while (0)

  #define Psx_BattleGuardNoTargetOrContinue(type_index, none_val, active_battler, clear_pending, cancel_turn,      \
                                            actor_mode, is_player, actor_step, phase_mode, turns_mode, phase_step, \
                                            phase_sub, ui_step)                                                    \
      do {                                                                                                         \
          if (Psx_CancelMissingBattleTarget((type_index), (none_val), (active_battler), (clear_pending),           \
                                            (cancel_turn), (actor_mode), (is_player), (actor_step), (phase_mode),  \
                                            (turns_mode), (phase_step), (phase_sub), (ui_step))) {                 \
              return;                                                                                              \
          }                                                                                                        \
      } while (0)

  #define Psx_BattleGuardEffectTargetOrContinue(type_index, combatant_count, action_id, load_effect, ui_step)      \
      do {                                                                                                         \
          if (Psx_RunBattleEffectTarget((type_index), (combatant_count), (action_id), (load_effect), (ui_step))) { \
              return;                                                                                              \
          }                                                                                                        \
      } while (0)

  #define Psx_BattleFallbackFormationTargetOrContinue(party_count, two_count, three_count, formation, partial_limit,  \
                                                      full_limit, is_blocked, next_random, none_val)                  \
      do {                                                                                                            \
          s32 fallback_target_ =                                                                                      \
              Psx_TryFallbackFormationTarget((party_count), (two_count), (three_count), (formation), (partial_limit), \
                                             (full_limit), (is_blocked), (next_random), (none_val));                  \
          if (fallback_target_ >= 0) {                                                                                \
              return (u8)fallback_target_;                                                                            \
          }                                                                                                           \
      } while (0)

  #define Psx_PartyRemoveGuardOrContinue(party_size, slot_count, field_order, char_id)          \
      do {                                                                                      \
          if (Psx_IsPartyMemberMissing((party_size), (slot_count), (field_order), (char_id))) { \
              return;                                                                           \
          }                                                                                     \
      } while (0)

#endif

#endif
