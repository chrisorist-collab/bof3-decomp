#ifndef BOF3_REALTIME_COMBAT_H
#define BOF3_REALTIME_COMBAT_H

/* ONLINE encounter scheduler. No retail battle globals or rendering dependency.
 * Time is an integer authoritative simulation tick, never a render-frame count. */
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define BOF3_RT_ACTORS 11u
#define BOF3_RT_COOLDOWNS 256u
#define BOF3_RT_ATTACK 1u
#define BOF3_RT_DEFEND 2u
#define BOF3_RT_EXAMINE 3u
#define BOF3_RT_ESCAPE 4u
#define BOF3_RT_REPRISAL 5u
#define BOF3_RT_ABILITY(id) (0x10000u | (uint32_t)(id))
#define BOF3_RT_ITEM(id) (0x20000u | (uint32_t)(id))
typedef uint32_t Bof3RtId;
typedef uint32_t Bof3RtTick;
enum Bof3RtState { RT_READY, RT_STARTUP, RT_RECOVERY };
enum Bof3RtResult { RT_ACCEPTED, RT_CHAIN_BUFFERED, RT_BAD_ACTOR, RT_BAD_TARGET,
                    RT_BUSY, RT_COOLDOWN, RT_BAD_TIMING, RT_BAD_ACTION };
enum Bof3RtEventKind { RT_STARTED, RT_RELEASED, RT_INTERRUPTED, RT_FINISHED };
typedef struct Bof3RtTiming {
    uint16_t recovery, cooldown, link_delay, link_window, interrupt_recovery;
} Bof3RtTiming;
typedef struct Bof3RtEvent {
    enum Bof3RtEventKind kind;
    Bof3RtTick tick;
    Bof3RtId actor, target;
    uint32_t sequence, action;
    uint8_t strike;
} Bof3RtEvent;
typedef void (*Bof3RtSink)(void *user, const Bof3RtEvent *event);
typedef struct Bof3RtCooldown {
    uint32_t action;
    Bof3RtTick until;
} Bof3RtCooldown;
typedef struct Bof3RtActor {
    Bof3RtId id, target;
    uint32_t action, sequence;
    Bof3RtTiming timing;
    Bof3RtTick recovery_until, link_open, link_close;
    uint8_t state, strike, present, can_act, targetable;
    uint8_t link_queued, native_done, committed, chain_cooldown_due;
    Bof3RtCooldown cooldowns[BOF3_RT_COOLDOWNS];
} Bof3RtActor;
typedef struct Bof3RtBattle {
    Bof3RtTick tick;
    Bof3RtId next_actor;
    uint32_t next_sequence;
    Bof3RtActor actor[BOF3_RT_ACTORS];
    Bof3RtSink sink;
    void *user;
} Bof3RtBattle;
void Bof3Rt_Init(Bof3RtBattle *, Bof3RtTick, Bof3RtSink, void *);
Bof3RtId Bof3Rt_AddActor(Bof3RtBattle *, unsigned slot);
void Bof3Rt_RemoveActor(Bof3RtBattle *, Bof3RtId);
void Bof3Rt_SetEligibility(Bof3RtBattle *, Bof3RtId, int can_act, int targetable);
const Bof3RtActor *Bof3Rt_Find(const Bof3RtBattle *, Bof3RtId);
unsigned Bof3Rt_CooldownRemaining(const Bof3RtBattle *, Bof3RtId, uint32_t action);
unsigned Bof3Rt_RecoveryTicks(unsigned base, unsigned agility, unsigned floor);
enum Bof3RtResult Bof3Rt_Submit(Bof3RtBattle *, Bof3RtId actor, Bof3RtId target,
                               uint32_t action, Bof3RtTiming timing);
/* A native animation/event marker commits a release exactly once. The caller
 * applies native damage/costs only when this returns true; no damage here. */
int Bof3Rt_Release(Bof3RtBattle *, Bof3RtId, uint32_t sequence, unsigned strike);
int Bof3Rt_NativeDone(Bof3RtBattle *, Bof3RtId, uint32_t sequence, unsigned strike);
void Bof3Rt_Interrupt(Bof3RtBattle *, Bof3RtId);
void Bof3Rt_Update(Bof3RtBattle *, Bof3RtTick);
#ifdef __cplusplus
}
#endif
#endif
