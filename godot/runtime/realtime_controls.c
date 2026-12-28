#include "realtime_controls.h"
#include <string.h>

static int focusable(const Bof3RtCandidate *c, unsigned side) {
    return c->id && c->present && c->side == side && (c->living || (side == RT_SIDE_PARTY && c->defeated));
}
static const Bof3RtCandidate *find(const Bof3RtCandidate *c, unsigned n, Bof3RtId id) {
    unsigned i;
    for (i=0; id && i<n; ++i) if (c[i].present && c[i].id==id) return &c[i];
    return 0;
}
static Bof3RtId select_id(Bof3RtFocus *f,Bof3RtId id) {
    f->selected=id;
    if(id)f->remembered[f->side]=id;
    return id;
}
void Bof3RtFocus_Init(Bof3RtFocus *f) {
    memset(f,0,sizeof(*f)); f->side=RT_SIDE_ENEMY;
}
Bof3RtId Bof3RtFocus_Cycle(Bof3RtFocus *f,const Bof3RtCandidate *c,unsigned n,int direction) {
    unsigned i,start=n,step;
    if(!n)return select_id(f,0);
    for(i=0;i<n;++i)if(c[i].id==f->selected && focusable(&c[i],f->side)){start=i;break;}
    if(start==n) {
        for(i=0;i<n;++i) {
            unsigned at=direction<0?n-1-i:i;
            if(focusable(&c[at],f->side))return select_id(f,c[at].id);
        }
    } else {
        for(step=1;step<=n;++step) {
            unsigned at=direction<0?(start+n-(step%n))%n:(start+step)%n;
            if(focusable(&c[at],f->side))return select_id(f,c[at].id);
        }
    }
    return select_id(f,0);
}
Bof3RtId Bof3RtFocus_SelectSide(Bof3RtFocus *f,const Bof3RtCandidate *c,unsigned n,unsigned side) {
    const Bof3RtCandidate *previous;
    if(side>RT_SIDE_ENEMY)return f->selected;
    if(f->side==side)return Bof3RtFocus_Cycle(f,c,n,1);
    f->side=(uint8_t)side;
    previous=find(c,n,f->remembered[side]);
    if(previous && focusable(previous,side))return select_id(f,previous->id);
    f->selected=0;
    return Bof3RtFocus_Cycle(f,c,n,1);
}
Bof3RtId Bof3RtFocus_Resolve(const Bof3RtFocus *f,const Bof3RtCandidate *c,unsigned n,
                           Bof3RtId caster,enum Bof3RtTargetRule rule) {
    const Bof3RtCandidate *self=find(c,n,caster),*target=find(c,n,f->selected);
    if(!self || !self->living)return 0;
    if(rule==RT_TARGET_SELF)return caster;
    if(rule==RT_TARGET_HOSTILE)return target && target->living && self->side!=target->side?target->id:0;
    if(rule==RT_TARGET_REVIVE)return target && target->defeated && self->side==target->side?target->id:0;
    if(rule==RT_TARGET_FRIENDLY) {
        if(!target || target->side!=self->side) return f->side!=self->side?caster:0;
        return target->living?target->id:0;
    }
    return 0;
}
void Bof3RtShortcuts_Init(Bof3RtShortcuts *p) {
    memset(p,0,sizeof(*p)); p->action[0][0]=BOF3_RT_ATTACK;
}
int Bof3RtShortcuts_Assign(Bof3RtShortcuts *p,unsigned bank,unsigned slot,uint32_t key) {
    if(bank>=BOF3_RT_BANKS || slot>=BOF3_RT_SHORTCUTS)return 0;
    if(key && key!=BOF3_RT_ATTACK && key!=BOF3_RT_DEFEND && key!=BOF3_RT_EXAMINE && key!=BOF3_RT_ESCAPE && (key&0xffff0000u)!=0x10000u && (key&0xffff0000u)!=0x20000u)return 0;
    p->action[bank][slot]=key;return 1;
}
void Bof3RtShortcuts_Switch(Bof3RtShortcuts *p){p->bank^=1u;}
uint32_t Bof3RtShortcuts_Get(const Bof3RtShortcuts *p,unsigned slot){
    return p->bank<BOF3_RT_BANKS && slot<BOF3_RT_SHORTCUTS?p->action[p->bank][slot]:0;
}
