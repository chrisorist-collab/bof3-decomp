#ifndef BOF3_REALTIME_SYNC_H
#define BOF3_REALTIME_SYNC_H
#include "realtime_combat.h"
#include <stddef.h>
#define BOF3_RT_SYNC_VERSION 1u
#define BOF3_RT_SYNC_MAX_WORDS (8u+BOF3_RT_ACTORS*(14u+2u*BOF3_RT_COOLDOWNS))
/* Pointer-free sparse encounter scheduler state. All numeric fields are
 * 32-bit protocol words; native scene reconstruction remains independent. */
size_t Bof3RtSync_Encode(const Bof3RtBattle *,uint32_t *words,size_t capacity);
int Bof3RtSync_Decode(Bof3RtBattle *,const uint32_t *words,size_t count,Bof3RtSink,void *);
typedef struct Bof3RtIntent {
    uint32_t epoch,actor,sequence,key,target,selector,estimated_tick;
} Bof3RtIntent;
typedef struct Bof3RtIntentOwner {
    Bof3RtId actor;
    uint32_t peer,sequence;
} Bof3RtIntentOwner;
typedef struct Bof3RtIntentLedger {
    uint32_t epoch;
    Bof3RtIntentOwner owners[BOF3_RT_ACTORS];
} Bof3RtIntentLedger;
enum Bof3RtIntentResult { RT_INTENT_ACCEPT,RT_INTENT_EPOCH,RT_INTENT_OWNER,RT_INTENT_DUPLICATE,
    RT_INTENT_INVALID,RT_INTENT_STALE };
void Bof3RtIntent_Init(Bof3RtIntentLedger *,uint32_t epoch);
int Bof3RtIntent_Bind(Bof3RtIntentLedger *,Bof3RtId actor,uint32_t peer);
void Bof3RtIntent_Unbind(Bof3RtIntentLedger *,Bof3RtId actor);
enum Bof3RtIntentResult Bof3RtIntent_Receive(Bof3RtIntentLedger *,uint32_t sender,
    const Bof3RtIntent *,const Bof3RtBattle *,uint32_t max_age,uint32_t max_ahead);
#endif
