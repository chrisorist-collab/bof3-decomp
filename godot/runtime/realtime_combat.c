#include "realtime_combat.h"
#include <string.h>

/* Tick intervals are bounded to uint16, so modular comparisons are safe. */
static int reached(Bof3RtTick now, Bof3RtTick deadline) {
    return (uint32_t)(now - deadline) < 0x80000000u;
}
static uint32_t next_nonzero(uint32_t *counter) {
    ++*counter;
    if (!*counter) ++*counter;
    return *counter;
}
static Bof3RtActor *find_actor(Bof3RtBattle *battle, Bof3RtId id) {
    unsigned i;
    if (!id) return 0;
    for (i = 0; i < BOF3_RT_ACTORS; ++i)
        if (battle->actor[i].present && battle->actor[i].id == id) return &battle->actor[i];
    return 0;
}
const Bof3RtActor *Bof3Rt_Find(const Bof3RtBattle *battle, Bof3RtId id) {
    unsigned i;
    if (!id) return 0;
    for (i = 0; i < BOF3_RT_ACTORS; ++i)
        if (battle->actor[i].present && battle->actor[i].id == id) return &battle->actor[i];
    return 0;
}
static int target_valid(const Bof3RtBattle *b, const Bof3RtActor *a) {
    const Bof3RtActor *target;
    if (!a->target) return a->action != BOF3_RT_ATTACK;
    target = Bof3Rt_Find(b, a->target);
    return target && target->targetable;
}
static void notify(Bof3RtBattle *b, const Bof3RtActor *a, enum Bof3RtEventKind kind) {
    Bof3RtEvent e;
    if (!b->sink) return;
    memset(&e, 0, sizeof(e));
    e.kind = kind; e.tick = b->tick; e.actor = a->id; e.target = a->target;
    e.sequence = a->sequence; e.action = a->action; e.strike = a->strike;
    b->sink(b->user, &e);
}
static Bof3RtCooldown *cooldown_slot(Bof3RtBattle *b, Bof3RtActor *a, uint32_t key) {
    unsigned i;
    Bof3RtCooldown *free_slot = 0;
    for (i = 0; i < BOF3_RT_COOLDOWNS; ++i) {
        Bof3RtCooldown *c = &a->cooldowns[i];
        if (c->action == key) return c;
        if (!free_slot && (!c->action || reached(b->tick, c->until))) free_slot = c;
    }
    return free_slot;
}
static void begin_cooldown(Bof3RtBattle *b, Bof3RtActor *a) {
    Bof3RtCooldown *c = cooldown_slot(b, a, a->action);
    if (c) { c->action = a->action; c->until = b->tick + a->timing.cooldown; }
}
void Bof3Rt_Init(Bof3RtBattle *b, Bof3RtTick tick, Bof3RtSink sink, void *user) {
    memset(b, 0, sizeof(*b)); b->tick = tick; b->sink = sink; b->user = user;
}
Bof3RtId Bof3Rt_AddActor(Bof3RtBattle *b, unsigned slot) {
    Bof3RtActor *a;
    if (slot >= BOF3_RT_ACTORS || b->actor[slot].present) return 0;
    a = &b->actor[slot]; memset(a, 0, sizeof(*a));
    a->id = next_nonzero(&b->next_actor); a->present = a->can_act = a->targetable = 1;
    return a->id;
}
void Bof3Rt_RemoveActor(Bof3RtBattle *b, Bof3RtId id) {
    Bof3RtActor *a = find_actor(b, id);
    if (!a) return;
    if (a->state != RT_READY) notify(b, a, RT_INTERRUPTED);
    memset(a, 0, sizeof(*a));
}
void Bof3Rt_SetEligibility(Bof3RtBattle *b, Bof3RtId id, int can_act, int targetable) {
    Bof3RtActor *a = find_actor(b, id);
    if (!a) return;
    a->can_act = can_act != 0; a->targetable = targetable != 0;
    if (!can_act && a->state == RT_STARTUP) Bof3Rt_Interrupt(b, id);
    if (!can_act) a->link_queued = 0;
}
unsigned Bof3Rt_CooldownRemaining(const Bof3RtBattle *b, Bof3RtId id, uint32_t key) {
    const Bof3RtActor *a = Bof3Rt_Find(b, id);
    unsigned i;
    if (!a || !key) return 0;
    for (i = 0; i < BOF3_RT_COOLDOWNS; ++i)
        if (a->cooldowns[i].action == key && !reached(b->tick, a->cooldowns[i].until))
            return (unsigned)(a->cooldowns[i].until - b->tick);
    return 0;
}
unsigned Bof3Rt_RecoveryTicks(unsigned base, unsigned agility, unsigned floor) {
    /* Initial tuning curve only. Does not participate in the cooldown calculation. */
    uint64_t scaled = ((uint64_t)base * 100u + 100u + agility - 1u) / (100u + (uint64_t)agility);
    return (unsigned)(scaled < floor ? floor : scaled);
}
static void start_strike(Bof3RtBattle *b, Bof3RtActor *a) {
    a->state = RT_STARTUP; a->committed = a->native_done = a->link_queued = 0;
    notify(b, a, RT_STARTED);
}
enum Bof3RtResult Bof3Rt_Submit(Bof3RtBattle *b, Bof3RtId id, Bof3RtId target,
                               uint32_t action, Bof3RtTiming timing) {
    Bof3RtActor *a = find_actor(b, id);
    const Bof3RtActor *t = Bof3Rt_Find(b, target);
    if (!a || !a->can_act) return RT_BAD_ACTOR;
    if (!action || !timing.cooldown || !timing.recovery ||
        (action == BOF3_RT_ATTACK && !timing.link_window)) return RT_BAD_ACTION;
    if ((target && (!t || !t->targetable)) || (action == BOF3_RT_ATTACK && !target))
        return RT_BAD_TARGET;
    if (a->state != RT_READY) {
        if (a->state == RT_RECOVERY && a->committed && a->action == BOF3_RT_ATTACK &&
            action == BOF3_RT_ATTACK && a->strike < 3 && a->target == target) {
            if (a->link_queued || !reached(b->tick, a->link_open) ||
                reached(b->tick, a->link_close + 1)) return RT_BAD_TIMING;
            a->link_queued = 1;
            return RT_CHAIN_BUFFERED;
        }
        return RT_BUSY;
    }
    if (Bof3Rt_CooldownRemaining(b, id, action)) return RT_COOLDOWN;
    if (!cooldown_slot(b, a, action)) return RT_BAD_ACTION;
    a->target = target; a->action = action; a->timing = timing;
    a->sequence = next_nonzero(&b->next_sequence); a->strike = 1; a->chain_cooldown_due = 0;
    start_strike(b, a);
    return RT_ACCEPTED;
}
int Bof3Rt_Release(Bof3RtBattle *b, Bof3RtId id, uint32_t sequence, unsigned strike) {
    Bof3RtActor *a = find_actor(b, id);
    if (!a || a->state != RT_STARTUP || a->sequence != sequence || a->strike != strike)
        return 0;
    if (!a->can_act || !target_valid(b, a)) { Bof3Rt_Interrupt(b, id); return 0; }
    a->committed = 1; a->state = RT_RECOVERY;
    a->recovery_until = b->tick + a->timing.recovery;
    a->link_open = b->tick + a->timing.link_delay;
    a->link_close = a->link_open + a->timing.link_window - 1u;
    if (a->action != BOF3_RT_ATTACK) begin_cooldown(b, a);
    else a->chain_cooldown_due = 1;
    notify(b, a, RT_RELEASED);
    return 1;
}
int Bof3Rt_NativeDone(Bof3RtBattle *b, Bof3RtId id, uint32_t sequence, unsigned strike) {
    Bof3RtActor *a = find_actor(b, id);
    if (!a || a->state == RT_READY || a->sequence != sequence || a->strike != strike)
        return 0;
    /* A completed native motion without a release is an interruption, not a hit. */
    if (a->state == RT_STARTUP) Bof3Rt_Interrupt(b, id);
    a->native_done = 1;
    return 1;
}
void Bof3Rt_Interrupt(Bof3RtBattle *b, Bof3RtId id) {
    Bof3RtActor *a = find_actor(b, id);
    if (!a || a->state == RT_READY || (a->state==RT_RECOVERY && !a->committed)) return;
    if (a->chain_cooldown_due) { begin_cooldown(b, a); a->chain_cooldown_due = 0; }
    a->state = RT_RECOVERY; a->link_queued = a->committed = 0;
    a->recovery_until = b->tick + a->timing.interrupt_recovery;
    notify(b, a, RT_INTERRUPTED);
}
void Bof3Rt_Update(Bof3RtBattle *b, Bof3RtTick tick) {
    unsigned i;
    if (!reached(tick, b->tick)) return; /* stale host tick */
    b->tick = tick;
    for (i = 0; i < BOF3_RT_ACTORS; ++i) {
        Bof3RtActor *a = &b->actor[i];
        int valid;
        if (!a->present || a->state == RT_READY) continue;
        valid = target_valid(b, a);
        if (a->state == RT_STARTUP) {
            if (!a->can_act || !valid) Bof3Rt_Interrupt(b, a->id);
            continue;
        }
        if (!valid || !a->can_act) a->link_queued = 0;
        if (!a->native_done || !reached(tick, a->recovery_until)) continue;
        if (a->action == BOF3_RT_ATTACK && a->committed && a->strike < 3 && a->can_act && valid) {
            if (a->link_queued) { ++a->strike; start_strike(b, a); continue; }
            if (!reached(tick, a->link_close + 1)) continue;
        }
        if (a->chain_cooldown_due) { begin_cooldown(b, a); a->chain_cooldown_due = 0; }
        notify(b, a, RT_FINISHED);
        a->state = RT_READY; a->action = 0; a->target = 0; a->link_queued = 0;
    }
}
