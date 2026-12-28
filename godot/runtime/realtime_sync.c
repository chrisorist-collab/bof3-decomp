#include "realtime_sync.h"
#include <string.h>
#define RT_SYNC_MAGIC 0x31535452u
static int key_valid(uint32_t key) {
    return (key>=BOF3_RT_ATTACK&&key<=BOF3_RT_REPRISAL) || (key&0xffff0000u)==0x10000u || (key&0xffff0000u)==0x20000u;
}
static int later(uint32_t a,uint32_t b){uint32_t d=a-b;return d&&d<0x80000000u;}
static int append(uint32_t *out,size_t cap,size_t *n,uint32_t value){
    if(*n>=cap)return 0;out[(*n)++]=value;return 1;
}
#define PUT(v) do{if(!append(out,cap,&n,(uint32_t)(v)))return 0;}while(0)
size_t Bof3RtSync_Encode(const Bof3RtBattle *b,uint32_t *out,size_t cap){
    unsigned i,j,actors=0;size_t n=0,actor_count;
    if(!b||!out)return 0;
    PUT(RT_SYNC_MAGIC);PUT(BOF3_RT_SYNC_VERSION);PUT(b->tick);PUT(b->next_actor);PUT(b->next_sequence);
    actor_count=n;PUT(0);
    for(i=0;i<BOF3_RT_ACTORS;++i){
        const Bof3RtActor *a=&b->actor[i];size_t count_index;unsigned cool=0;
        uint32_t flags;
        if(!a->present)continue;
        ++actors;
        flags=a->state|((uint32_t)a->strike<<2)|((uint32_t)a->can_act<<4)|((uint32_t)a->targetable<<5)|
              ((uint32_t)a->link_queued<<6)|((uint32_t)a->native_done<<7)|((uint32_t)a->committed<<8)|
              ((uint32_t)a->chain_cooldown_due<<9);
        PUT(i);PUT(a->id);PUT(a->target);PUT(a->action);PUT(a->sequence);
        PUT(a->recovery_until);PUT(a->link_open);PUT(a->link_close);PUT(flags);
        PUT(a->timing.recovery|((uint32_t)a->timing.cooldown<<16));
        PUT(a->timing.link_delay|((uint32_t)a->timing.link_window<<16));
        PUT(a->timing.interrupt_recovery);
        count_index=n;PUT(0);
        for(j=0;j<BOF3_RT_COOLDOWNS;++j){
            const Bof3RtCooldown *c=&a->cooldowns[j];
            if(!c->action||!later(c->until,b->tick))continue;
            PUT(c->action);PUT(c->until);++cool;
        }
        out[count_index]=cool;
    }
    out[actor_count]=actors;return n;
}
#undef PUT
static int read_word(const uint32_t *in,size_t count,size_t *n,uint32_t *v){
    if(*n>=count)return 0;*v=in[(*n)++];return 1;
}
#define GET(v) do{if(!read_word(in,count,&n,&word))return 0;(v)=word;}while(0)
int Bof3RtSync_Decode(Bof3RtBattle *dst,const uint32_t *in,size_t count,Bof3RtSink sink,void *user){
    Bof3RtBattle b;size_t n=0;uint32_t word,magic,version,tick,next_actor,next_sequence,actors;
    unsigned i,j,k;
    if(!dst||!in||count>BOF3_RT_SYNC_MAX_WORDS)return 0;
    GET(magic);GET(version);GET(tick);GET(next_actor);GET(next_sequence);GET(actors);
    if(magic!=RT_SYNC_MAGIC||version!=BOF3_RT_SYNC_VERSION||actors>BOF3_RT_ACTORS)return 0;
    Bof3Rt_Init(&b,tick,sink,user);b.next_actor=next_actor;b.next_sequence=next_sequence;
    for(i=0;i<actors;++i){
        Bof3RtActor *a;uint32_t slot,flags,timing,cool;
        GET(slot);if(slot>=BOF3_RT_ACTORS||b.actor[slot].present)return 0;
        a=&b.actor[slot];a->present=1;GET(a->id);
        if(!a->id)return 0;
        for(j=0;j<BOF3_RT_ACTORS;++j)if(j!=slot&&b.actor[j].present&&b.actor[j].id==a->id)return 0;
        GET(a->target);GET(a->action);GET(a->sequence);GET(a->recovery_until);GET(a->link_open);GET(a->link_close);GET(flags);
        if(flags&~1023u)return 0;
        a->state=(uint8_t)(flags&3u);a->strike=(uint8_t)((flags>>2)&3u);
        a->can_act=(uint8_t)((flags>>4)&1u);a->targetable=(uint8_t)((flags>>5)&1u);
        a->link_queued=(uint8_t)((flags>>6)&1u);a->native_done=(uint8_t)((flags>>7)&1u);
        a->committed=(uint8_t)((flags>>8)&1u);a->chain_cooldown_due=(uint8_t)((flags>>9)&1u);
        if(a->state>RT_RECOVERY||(a->state!=RT_READY&&(!key_valid(a->action)||!a->sequence||!a->strike)))return 0;
        if(a->state==RT_READY&&a->action)return 0;
        GET(timing);a->timing.recovery=(uint16_t)timing;a->timing.cooldown=(uint16_t)(timing>>16);
        GET(timing);a->timing.link_delay=(uint16_t)timing;a->timing.link_window=(uint16_t)(timing>>16);
        GET(timing);if(timing>65535)return 0;a->timing.interrupt_recovery=(uint16_t)timing;
        GET(cool);if(cool>BOF3_RT_COOLDOWNS)return 0;
        for(j=0;j<cool;++j){
            Bof3RtCooldown *c=&a->cooldowns[j];GET(c->action);GET(c->until);
            if(!key_valid(c->action)||!later(c->until,tick)||c->until-tick>65535)return 0;
            for(k=0;k<j;++k)if(a->cooldowns[k].action==c->action)return 0;
        }
    }
    if(n!=count)return 0;
    for(i=0;i<BOF3_RT_ACTORS;++i){
        Bof3RtActor *a=&b.actor[i];
        if(a->present&&a->state==RT_STARTUP&&a->target&&!Bof3Rt_Find(&b,a->target))return 0;
    }
    *dst=b;return 1;
}
#undef GET
void Bof3RtIntent_Init(Bof3RtIntentLedger *l,uint32_t epoch){memset(l,0,sizeof(*l));l->epoch=epoch;}
int Bof3RtIntent_Bind(Bof3RtIntentLedger *l,Bof3RtId actor,uint32_t peer){
    unsigned i,empty=BOF3_RT_ACTORS;
    if(!actor||!peer)return 0;
    for(i=0;i<BOF3_RT_ACTORS;++i){
        if(l->owners[i].actor==actor)return l->owners[i].peer==peer;
        if(!l->owners[i].actor&&empty==BOF3_RT_ACTORS)empty=i;
    }
    if(empty==BOF3_RT_ACTORS)return 0;
    l->owners[empty].actor=actor;l->owners[empty].peer=peer;l->owners[empty].sequence=0;return 1;
}
void Bof3RtIntent_Unbind(Bof3RtIntentLedger *l,Bof3RtId actor){
    unsigned i;for(i=0;i<BOF3_RT_ACTORS;++i)if(l->owners[i].actor==actor)memset(&l->owners[i],0,sizeof(l->owners[i]));
}
enum Bof3RtIntentResult Bof3RtIntent_Receive(Bof3RtIntentLedger *l,uint32_t sender,
    const Bof3RtIntent *intent,const Bof3RtBattle *b,uint32_t max_age,uint32_t max_ahead){
    unsigned i;const Bof3RtActor *actor;Bof3RtIntentOwner *owner=0;
    if(!intent||!key_valid(intent->key)||intent->key==BOF3_RT_REPRISAL||!intent->sequence)return RT_INTENT_INVALID;
    if(intent->epoch!=l->epoch)return RT_INTENT_EPOCH;
    for(i=0;i<BOF3_RT_ACTORS;++i)if(l->owners[i].actor==intent->actor){owner=&l->owners[i];break;}
    if(!owner||owner->peer!=sender||!(actor=Bof3Rt_Find(b,intent->actor)))return RT_INTENT_OWNER;
    if(owner->sequence&&!later(intent->sequence,owner->sequence))return RT_INTENT_DUPLICATE;
    if((later(b->tick,intent->estimated_tick)&&b->tick-intent->estimated_tick>max_age)||
       (later(intent->estimated_tick,b->tick)&&intent->estimated_tick-b->tick>max_ahead))return RT_INTENT_STALE;
    owner->sequence=intent->sequence;
    if(intent->target){
        const Bof3RtActor *target=Bof3Rt_Find(b,intent->target);
        if(!target||!target->targetable||intent->selector)return RT_INTENT_INVALID;
    }else if(intent->key==BOF3_RT_ATTACK||!(intent->selector&0xc0u)||(intent->selector&~0xc0u))return RT_INTENT_INVALID;
    (void)actor;return RT_INTENT_ACCEPT;
}
