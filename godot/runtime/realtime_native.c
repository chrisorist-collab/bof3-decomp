/* Native ONLINE real-time combat.
 * The existing BOF3 actor scripts, damage rules and result flow remain owners
 * of animation and damage. Keep one action context per actor/reaction/effect.
 * Offline gameplay and explicitly selected legacy ONLINE turns stay native. */
#include "overlays/battle/battle/03/battle_03.h"
#include "hooks/online.h"
#include "realtime_combat.h"
#include "realtime_controls.h"
#include "realtime_profile.h"
#include "realtime_sync.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void Battle_ClearMenuPanels(void);
extern Offset2S8 g_BattlePanelOffsets[COMBATANT_COUNT][BATTLE_SCROLL_DIR_COUNT];

typedef struct RtNativeContext {
    BattleState state;
    Stats stats[2];
    unsigned valid, release, owner, owns_action;
    uint32_t sequence;
    BattleAction action_data;
} RtNativeContext;
typedef struct RtIncoming {
    RtNativeContext context;
    unsigned attacker;
    uint32_t seq;
    uint8_t strike;
} RtIncoming;

#define RT_HIT_QUEUE 16u
#define RT_ACTION_FLAGS (BATTLE_STATE_EFFECT_PLAYING|BATTLE_STATE_CRITICAL|BATTLE_STATE_DAMAGE_APPLIED|BATTLE_STATE_AP_PAID|BATTLE_STATE_REPRISAL_PENDING|BATTLE_STATE_REPRISAL_DONE|BATTLE_STATE_EFFECT_LOADING)
#define RT_COPY_FIELDS(X) \
 X(active_battler) X(action_type) X(active_screen_x) X(active_screen_y) X(active_screen_depth) \
 X(active_actor) X(action) X(target_selector) X(target_action_type) X(target_screen_x) \
 X(target_screen_y) X(target_screen_depth) X(selected_actor) X(active_turn) X(target) \
 X(actor_self) X(target_record) X(action_id) X(last_action) X(pending_status) X(wake_cure_flags) X(ap_cost)

static Bof3RtBattle rt;
static Bof3RtFocus focus;
static Bof3RtShortcuts shortcuts;
enum RtMenuMode { RT_MENU_CLOSED,RT_MENU_COMMANDS,RT_MENU_ABILITIES,RT_MENU_ITEMS,RT_MENU_ASSIGN };
static const uint32_t root_actions[]={BOF3_RT_ATTACK,0,0,BOF3_RT_DEFEND,BOF3_RT_EXAMINE,BOF3_RT_ESCAPE,0};
static const char *const command_names[]={"","Attack","Defend","Examine","Escape","Reprisal"};
static int queue_empty(void);
static void notice_action(const char *msg);
static unsigned menu_mode,menu_parent,menu_tab,menu_index,menu_count,field_mapping,field_hint,profile_character;
static uint32_t menu_entries[128],menu_assignment;
static char menu_message[42],hud_notice[32];
static uint32_t hud_notice_until;
static Bof3RtId ids[COMBATANT_COUNT];
static RtNativeContext attacks[COMBATANT_COUNT], reactions[COMBATANT_COUNT];
static RtNativeContext effects[BATTLE_EFFECT_COUNT], ambient;
static RtIncoming incoming[COMBATANT_COUNT][RT_HIT_QUEUE];
static unsigned read_hit[COMBATANT_COUNT], write_hit[COMBATANT_COUNT];
static RtNativeContext *current;
static unsigned enabled, waiting_sounds, player_slot, focus_slot, boundary_requested;
static uint32_t enemy_ready[COMBATANT_COUNT], status_ready[COMBATANT_COUNT], tick, player_ready_at, lock_ready;
static u8 status_passive[COMBATANT_COUNT];
int OnlineRt_NativeTryLearn(unsigned slot);
static u32 stance_until[COMBATANT_COUNT],reprisal_target[COMBATANT_COUNT];
static unsigned escape_phase;
int OnlineRt_NativeEscapeRoll(void);
void OnlineRt_NativeEscapePresentation(void);
#define RT_STATUS_INTERVAL 120u
static unsigned starts, releases, overlaps, reaction_hp[COMBATANT_COUNT];
/* The retail EMI selection archive is a single mutable resource. Own that
 * resource per cast; physical actors continue independently while it loads.
 * The lease ends only after the native effects finish and BATL_RET is ready. */
static unsigned skill_owner, skill_phase, skill_reload, skill_committed;
static uint32_t skill_sequence,skill_handshake;
static Bof3RtIntentLedger network_intents;
#define RT_SKILL_HANDSHAKE (BATTLE_STATE_EFFECT_PLAYING|BATTLE_STATE_AP_PAID)
static unsigned skill_selector[COMBATANT_COUNT],skill_cost[COMBATANT_COUNT],skill_waiting[COMBATANT_COUNT];

static void take_context(RtNativeContext *c) {
#define TAKE(f) c->state.f = g_Battle.f;
    RT_COPY_FIELDS(TAKE)
#undef TAKE
    c->state.flags = g_Battle.flags & RT_ACTION_FLAGS;
    if(c->owns_action&&skill_phase==2&&c->owner==skill_owner&&c->sequence==skill_sequence)
        skill_handshake|=c->state.flags&RT_SKILL_HANDSHAKE;
    if(c->owns_action && g_Battle.action)c->action_data=*g_Battle.action;
    c->stats[0] = g_BattleCalcStats[0]; c->stats[1] = g_BattleCalcStats[1];
    c->valid = 1;
}
static void apply_context(const RtNativeContext *c) {
#define APPLY(f) g_Battle.f = c->state.f;
    RT_COPY_FIELDS(APPLY)
#undef APPLY
    g_Battle.flags = (g_Battle.flags & ~RT_ACTION_FLAGS) | c->state.flags;
    if(c->owns_action){
        g_Battle.action=&((RtNativeContext*)c)->action_data;
        if(skill_phase==2&&c->owner==skill_owner&&c->sequence==skill_sequence)
            g_Battle.flags|=skill_handshake;
    }
    g_BattleCalcStats[0] = c->stats[0]; g_BattleCalcStats[1] = c->stats[1];
}
static PartyMember *actor(unsigned slot) {
    return slot < BATTLE_PARTY_CHARACTERS_COUNT ? &g_Game.members[slot] : (PartyMember*)&ENEMY_COMBATANT(slot);
}
static BattleTurn *turn(unsigned slot) {
    return slot < BATTLE_PARTY_CHARACTERS_COUNT ? &g_Game.members[slot].u.turn : &ENEMY_COMBATANT(slot).turn;
}
static Stats stats(unsigned slot) {
    return slot < BATTLE_PARTY_CHARACTERS_COUNT ? g_Game.members[slot].chr.stats : ENEMY_COMBATANT(slot).stats;
}
static unsigned slot_of(Bof3RtId id) {
    unsigned i;
    for (i=0;i<COMBATANT_COUNT;++i) if (ids[i]==id && id) return i;
    return COMBATANT_COUNT;
}
static void set_stance(unsigned slot) {
    PartyMember *p=actor(slot);
    p->header.mode=2; p->header.step=0; p->sub.sub_step=0; p->pick.variant=0;
    Battle_ClearSlotPending(slot);
    turn(slot)->command.type=BATTLE_COMMAND_EXAMINE;
    turn(slot)->damage_flags.value &= ~BATTLER_DAMAGE_ROW_PRESENT;
}
static void build_attack(RtNativeContext *c,unsigned attacker,unsigned target) {
    PartyMember *a=actor(attacker),*t=actor(target);
    const Stats as=stats(attacker),ts=stats(target);
    memset(c,0,sizeof(*c));c->valid=1;
    c->state.active_battler=(u8)attacker;
    c->state.action_type=BATTLE_ACTION_ATTACK;
    c->state.active_actor=a;
    c->state.action=(BattleAction*)&turn(attacker)->command.target;
    c->state.target_selector=(u8)target;
    c->state.target=(u8)target;
    c->state.selected_actor=t;
    c->state.active_turn=(BattleTurn*)&turn(target)->command.target;
    c->state.target_record=turn(target);
    c->state.actor_self=t;
    c->stats[0]=ts;c->stats[1]=as;
    c->state.active_screen_x=a->screen_x.value;
    c->state.active_screen_y=a->screen_y.value;
    c->state.active_screen_depth=a->depth;
    c->state.target_screen_x=t->screen_x.value;
    c->state.target_screen_y=t->screen_y.value;
    c->state.target_screen_depth=t->depth;
    if(attacker<3){
        c->state.active_screen_x+=g_BattlePanelOffsets[a->chr.character_id][a->facing].x;
        c->state.active_screen_y+=g_BattlePanelOffsets[a->chr.character_id][a->facing].y;
    }else{
        c->state.active_screen_x+=ENEMY_COMBATANT(attacker).panel_offset_x;
        c->state.active_screen_y+=ENEMY_COMBATANT(attacker).panel_offset_y;
    }
    if(target<3){
        c->state.target_screen_x+=g_BattlePanelOffsets[t->chr.character_id][t->facing].x;
        c->state.target_screen_y+=g_BattlePanelOffsets[t->chr.character_id][t->facing].y;
    }else{
        c->state.target_screen_x+=ENEMY_COMBATANT(target).panel_offset_x;
        c->state.target_screen_y+=ENEMY_COMBATANT(target).panel_offset_y;
    }
}
static unsigned representative(unsigned selector) {
    unsigned i;
    if(selector<COMBATANT_COUNT)return selector;
    for(i=0;i<COMBATANT_COUNT;++i)if(ids[i]&&!Battle_SlotIsBlocked(i)&&
       ((i<3&&(selector&BATTLE_TARGET_PARTY_SIDE))||(i>=3&&(selector&BATTLE_TARGET_ENEMY_SIDE))))return i;
    return COMBATANT_COUNT;
}
u32 OnlineRt_NativeRandomAbility(void);
static int random_ability(unsigned id) {
    return id==ABILITY_RECALL||id==ABILITY_MAGIC_SHUFFLE||id==ABILITY_TRUMP;
}
static void prepare_skill(unsigned s,unsigned selector,unsigned id,uint32_t seq,int item) {
    RtNativeContext *c=&attacks[s];
    unsigned witness=representative(selector);
    if(witness>=COMBATANT_COUNT)return;
    turn(s)->command.type=item?BATTLE_COMMAND_ITEM:BATTLE_COMMAND_ABILITY;
    turn(s)->command.target=(u8)selector;turn(s)->command.id=(u16)id;
    build_attack(c,s,witness);c->owner=s;c->sequence=seq;c->owns_action=1;
    c->action_data.type=item?BATTLE_COMMAND_ITEM:BATTLE_COMMAND_ABILITY;c->action_data.ability_id=(u16)id;
    c->action_data.pad_00[0]=(u8)selector;
    c->state.action_type=item?BATTLE_ACTION_ITEM:BATTLE_ACTION_ABILITY;c->state.target_selector=(u8)selector;
    c->state.action_id=(u16)id;c->state.last_action=(u8)id;c->state.ap_cost=(u8)skill_cost[s];
    if(!item&&random_ability(id)){
        u32 choice;unsigned requested=id;
        take_context(&ambient);current=c;apply_context(c);
        srand(tick*0x9e3779b9u^(s+1u)*0xc2b2ae35u^seq*0x45d9f3bu);
        choice=OnlineRt_NativeRandomAbility();
        apply_context(&ambient);current=0;
        selector=choice&255u;id=choice>>8;witness=representative(selector);
        if(witness>=COMBATANT_COUNT||id>=ABILITY_COUNT){
            c->valid=0;Bof3Rt_Interrupt(&rt,ids[s]);Bof3Rt_NativeDone(&rt,ids[s],seq,1);
            return;
        }
        turn(s)->command.target=(u8)selector;turn(s)->command.id=(u16)id;
        build_attack(c,s,witness);c->owner=s;c->sequence=seq;c->owns_action=1;
        c->action_data.type=BATTLE_COMMAND_ABILITY;c->action_data.ability_id=(u16)id;
        c->action_data.pad_00[0]=(u8)selector;
        c->state.action_type=BATTLE_ACTION_ABILITY;c->state.target_selector=(u8)selector;
        c->state.action_id=(u16)id;c->state.last_action=(u8)id;c->state.ap_cost=(u8)skill_cost[s];
        skill_selector[s]=selector;
        printf("BOF3_RT_RANDOM_ABILITY actor=%u requested=%u resolved=%u target=%u cost=%u\n",s,requested,id,selector,skill_cost[s]);
    }
    skill_waiting[s]=1;
    printf("BOF3_RT_CAST_ACCEPTED tick=%u actor=%u id=%u seq=%u waiting=%u\n",tick,s,id,seq,skill_phase!=0);fflush(stdout);
}
static void acquire_skill(void){
    unsigned i,s=COMBATANT_COUNT;
    RtNativeContext *c;
    if(skill_phase)return;
    for(i=0;i<COMBATANT_COUNT;++i)if(skill_waiting[i]){
        const Bof3RtActor *a=Bof3Rt_Find(&rt,ids[i]);
        if(!a||a->state!=RT_STARTUP||!attacks[i].valid){
            skill_waiting[i]=0;attacks[i].valid=0;
            if(a&&a->state!=RT_READY)Bof3Rt_NativeDone(&rt,a->id,a->sequence,a->strike);
            continue;
        }
        if(attacks[i].state.action_type==BATTLE_ACTION_ABILITY){
            unsigned ap=i<3?g_Game.members[i].chr.ap:ENEMY_COMBATANT(i).ap;
            unsigned status=i<3?g_Game.members[i].chr.status:ENEMY_COMBATANT(i).status;
            unsigned id=attacks[i].state.action_id;
            if(skill_cost[i]>ap||((status&STATUS_SILENCED)&&(g_Abilities[id].ability_flags&ABILITY_SILENCEABLE))){
                skill_waiting[i]=0;attacks[i].valid=0;
                Bof3Rt_Interrupt(&rt,a->id);Bof3Rt_NativeDone(&rt,a->id,a->sequence,a->strike);
                continue;
            }
        }
        if(s==COMBATANT_COUNT||(int32_t)(attacks[i].sequence-attacks[s].sequence)<0)s=i;
    }
    if(s==COMBATANT_COUNT)return;
    c=&attacks[s];skill_waiting[s]=0;
    skill_owner=s;skill_sequence=c->sequence;skill_phase=1;skill_committed=0;skill_handshake=0;
    take_context(&ambient);current=c;apply_context(c);
    if(c->state.action_type==BATTLE_ACTION_ITEM)Battle_LoadItemSelectionEffect(c->state.action_id);
    else Battle_LoadSelectionEffect(c->state.action_id);
    skill_reload=(g_Battle.flags&BATTLE_STATE_EFFECT_LOADING)!=0;
    take_context(c);apply_context(&ambient);current=0;
    printf("BOF3_RT_SKILL_LOAD tick=%u actor=%u id=%u selector=%u cost=%u archive=%u\n",tick,s,c->state.action_id,skill_selector[s],skill_cost[s],skill_reload);fflush(stdout);
}
static void start_skill(unsigned s,unsigned selector,unsigned id,u32 seq,int item){
    prepare_skill(s,selector,id,seq,item);
    acquire_skill();
}
static void native_event(void *user,const Bof3RtEvent *evt) {
    unsigned s=slot_of(evt->actor),target=slot_of(evt->target),i,simultaneous=0;
    (void)user;
    if(s>=COMBATANT_COUNT)return;
    printf("BOF3_RT_EVENT tick=%u kind=%d actor=%u target=%u seq=%u strike=%u\n",
           evt->tick,(int)evt->kind,s,target,evt->sequence,evt->strike);
    if(evt->kind==RT_STARTED){
        ++starts;
        turn(s)->damage_flags.value&=~(BATTLER_DAMAGE_DEFENDING|BATTLER_DAMAGE_EXAMINING);
        stance_until[s]=0;
        if(evt->action==BOF3_RT_DEFEND||evt->action==BOF3_RT_EXAMINE||evt->action==BOF3_RT_ESCAPE){
            if(evt->action==BOF3_RT_DEFEND){
                turn(s)->damage_flags.value|=BATTLER_DAMAGE_DEFENDING;
                turn(s)->command.type=BATTLE_COMMAND_DEFEND;turn(s)->command.target=(u8)s;
                stance_until[s]=tick+RT_STATUS_INTERVAL;
                actor(s)->header.mode=2;actor(s)->header.step=0;
            }else if(evt->action==BOF3_RT_EXAMINE){
                turn(s)->damage_flags.value|=BATTLER_DAMAGE_EXAMINING;
                turn(s)->command.type=BATTLE_COMMAND_EXAMINE;turn(s)->command.target=(u8)target;
                stance_until[s]=tick+RT_STATUS_INTERVAL;
                actor(s)->header.mode=2;actor(s)->header.step=0;
            }else{
                if(OnlineRt_NativeEscapeRoll()){escape_phase=1;printf("BOF3_RT_ESCAPE_SUCCESS tick=%u actor=%u\n",tick,s);}
                else {if(s==player_slot)notice_action("Could not escape");printf("BOF3_RT_ESCAPE_FAILED tick=%u actor=%u\n",tick,s);}
            }
            Bof3Rt_Release(&rt,evt->actor,evt->sequence,evt->strike);
            Bof3Rt_NativeDone(&rt,evt->actor,evt->sequence,evt->strike);
            printf("BOF3_RT_STANCE tick=%u actor=%u key=%u target=%u\n",tick,s,evt->action,target);
            return;
        }
        for(i=0;i<COMBATANT_COUNT;++i)if(i!=s && attacks[i].valid)++simultaneous;
        if(simultaneous){++overlaps;printf("BOF3_RT_CONCURRENT tick=%u actor=%u other=%u\n",evt->tick,s,simultaneous);}
        if((evt->action&0xffff0000u)==0x10000u||(evt->action&0xffff0000u)==0x20000u){
            start_skill(s,skill_selector[s],evt->action&0xffffu,evt->sequence,(evt->action&0xffff0000u)==0x20000u);
            return;
        }
        if(target>=COMBATANT_COUNT)return;
        turn(s)->command.type=BATTLE_COMMAND_ATTACK;
        turn(s)->command.target=(u8)target;
        build_attack(&attacks[s],s,target);attacks[s].owner=s;attacks[s].sequence=evt->sequence;
        if(evt->action==BOF3_RT_REPRISAL)attacks[s].state.flags|=BATTLE_STATE_REPRISAL_PENDING;
        actor(s)->header.mode=4;
        actor(s)->header.step=0;
        actor(s)->sub.sub_step=0;
        Battle_SetSlotPending(s);
    }else if(evt->kind==RT_RELEASED)++releases;
    fflush(stdout);
}
static void abort_motion(unsigned slot) {
    const Bof3RtActor *a=Bof3Rt_Find(&rt,ids[slot]);
    if(!a || a->state==RT_READY)return;
    if(skill_owner==slot&&skill_phase==2&&skill_committed)return;
    Bof3Rt_Interrupt(&rt,a->id);
    Bof3Rt_NativeDone(&rt,a->id,a->sequence,a->strike);
    attacks[slot].valid=0;skill_waiting[slot]=0;
    if(actor(slot)->header.mode==4 || actor(slot)->header.mode==5 || actor(slot)->header.mode==7 || actor(slot)->header.mode==8 || actor(slot)->header.mode==12)set_stance(slot);
}
static void enqueue_hit(unsigned target, unsigned source,const RtNativeContext *c) {
    unsigned n=write_hit[target]-read_hit[target];
    const Bof3RtActor *a=Bof3Rt_Find(&rt,ids[source]);
    RtIncoming *hit;
    /* At most one committed strike per actor before the next simulation tick.
     * For this physical-only prototype the bounded queue is never an admission
     * rule. A full queue is a qualification failure, not a silent lost hit. */
    if(n>=RT_HIT_QUEUE){printf("BOF3_RT_UNSUPPORTED hit queue overflow\n");fflush(stdout);return;}
    hit=&incoming[target][write_hit[target]++%RT_HIT_QUEUE];
    hit->context=*c;hit->attacker=source;hit->seq=a->sequence;hit->strike=a->strike;
}
int OnlineRt_NativeRecoveryKind(unsigned action_type,unsigned id);
static int revival_action(unsigned action_type,unsigned id);
static void begin_hit(unsigned slot) {
    RtIncoming *hit;
    int friendly_recovery;
    PartyMember *p=actor(slot);
    if(reactions[slot].valid || read_hit[slot]==write_hit[slot])return;
    if(skill_owner==slot&&skill_phase==2&&skill_committed&&attacks[slot].valid)return;
    hit=&incoming[slot][read_hit[slot]%RT_HIT_QUEUE];
    friendly_recovery=(hit->attacker<3)==(slot<3)&&OnlineRt_NativeRecoveryKind(hit->context.state.action_type,hit->context.state.action_id)!=0;
    /* A friendly recovery must not cancel an ally's valid physical action.
     * Wait for that native motion to finish before showing its hit reaction. */
    if(friendly_recovery&&attacks[slot].valid)return;
    ++read_hit[slot];
    if(Battle_SlotIsBlocked(slot)&&!revival_action(hit->context.state.action_type,hit->context.state.action_id))return;
    if(attacks[slot].valid)abort_motion(slot);
    else if(!friendly_recovery) {
        const Bof3RtActor *a=Bof3Rt_Find(&rt,ids[slot]);
        if(a && a->state==RT_RECOVERY) Bof3Rt_Interrupt(&rt,a->id);
    }
    reactions[slot]=hit->context;
    reactions[slot].state.flags|=BATTLE_STATE_EFFECT_PLAYING;
    turn(slot)->damage_flags.value|=BATTLER_DAMAGE_TAKEN;
    p->header.mode=6;p->header.step=0;p->sub.sub_step=0;p->pick.vars=0;
    Battle_SetSlotPending(slot);
}
static Bof3RtTiming attack_timing(unsigned slot) {
    Bof3RtTiming t;
    /* Initial native-step tuning; all animation markers still come from the game. */
    t.recovery=(uint16_t)Bof3Rt_RecoveryTicks(20,stats(slot).agility,8);
    t.cooldown=slot<3?24:75;
    t.link_delay=1;t.link_window=23;t.interrupt_recovery=8;
    return t;
}
static int submit_attack(unsigned slot,unsigned target) {
    if(slot>=COMBATANT_COUNT || target>=COMBATANT_COUNT || !ids[slot] || !ids[target])
        return 0;
    {enum Bof3RtResult r=Bof3Rt_Submit(&rt,ids[slot],ids[target],BOF3_RT_ATTACK,attack_timing(slot));return r==RT_ACCEPTED||r==RT_CHAIN_BUFFERED;}
}
int OnlineRt_NativeRecoveryKind(unsigned action_type,unsigned id);
static int revival_action(unsigned action_type,unsigned id) {
    return OnlineRt_NativeRecoveryKind(action_type,id)==2;
}
static int skill_ready(unsigned slot,unsigned id,unsigned selector) {
    unsigned cost,ap,status,flags;
    if(slot>=COMBATANT_COUNT||id>=ABILITY_COUNT||!ids[slot]||
       id==ABILITY_ACCESSION)return 0;
    flags=g_Abilities[id].targeting_flags;
    if(!(flags&ABILITY_USABLE_IN_BATTLE)||representative(selector)>=COMBATANT_COUNT)return 0;
    if(selector<COMBATANT_COUNT&&(!!Battle_SlotIsBlocked(selector)!=revival_action(BATTLE_ACTION_ABILITY,id)))return 0;
    ap=slot<3?g_Game.members[slot].chr.ap:ENEMY_COMBATANT(slot).ap;
    status=slot<3?g_Game.members[slot].chr.status:ENEMY_COMBATANT(slot).status;
    if((status&STATUS_SILENCED)&&(g_Abilities[id].ability_flags&ABILITY_SILENCEABLE))return 0;
    cost=Char_AbilityGetCost((u8)slot,(u8)id,1);
    if(cost>ap||cost>255u)return 0;
    skill_selector[slot]=selector;skill_cost[slot]=cost;
    return 1;
}
static int submit_skill(unsigned slot,unsigned id,unsigned selector) {
    Bof3RtTiming timing;
    Bof3RtId target=selector<COMBATANT_COUNT?ids[selector]:0;
    if(!skill_ready(slot,id,selector))return 0;
    timing.recovery=(uint16_t)Bof3Rt_RecoveryTicks(30,stats(slot).agility,12);
    /* First tuning pass derived from the native AP cost; the actual native
     * release marker, animation and target behavior still own combat. */
    timing.cooldown=(uint16_t)(90u+skill_cost[slot]*10u);
    timing.link_delay=timing.link_window=0;timing.interrupt_recovery=10;
    return Bof3Rt_Submit(&rt,ids[slot],target,BOF3_RT_ABILITY(id),timing)==RT_ACCEPTED;
}
static unsigned item_category_count(unsigned category) {
    static const unsigned counts[4]={ITEM_COUNT,WEAPON_COUNT,ARMOR_COUNT,ACCESSORY_COUNT};
    return category<4?counts[category]:0;
}
static int item_available(unsigned id) {
    unsigned category=id>>8,item=id&255u;
    return item && item<item_category_count(category) &&
       Item_Count((u8)category,item,0)>0 &&
       Item_PassesTest(ITEM_TEST_SELECTABLE,CHAR_ID_RYU_YOUNG,category,id) &&
       !(Item_GetFlags(category,item)&ITEM_STORY_ITEM);
}
static int submit_item(unsigned slot,unsigned id,unsigned selector) {
    Bof3RtTiming timing;
    Bof3RtId target=selector<COMBATANT_COUNT?ids[selector]:0;
    if(slot>=3||!ids[slot]||!item_available(id)||representative(selector)>=COMBATANT_COUNT)return 0;
    if(selector<COMBATANT_COUNT&&(!!Battle_SlotIsBlocked(selector)!=revival_action(BATTLE_ACTION_ITEM,id)))return 0;
    skill_selector[slot]=selector;skill_cost[slot]=0;
    timing.recovery=(uint16_t)Bof3Rt_RecoveryTicks(25,stats(slot).agility,10);
    timing.cooldown=90;timing.link_delay=timing.link_window=0;timing.interrupt_recovery=10;
    return Bof3Rt_Submit(&rt,ids[slot],target,BOF3_RT_ITEM(id),timing)==RT_ACCEPTED;
}
static void skill_tick(void) {
    RtNativeContext *c;
    const Bof3RtActor *a;
    unsigned i;
    if(!skill_phase){acquire_skill();if(!skill_phase)return;}
    if(skill_phase==3){if(EMI_IsReady()){skill_phase=0;skill_owner=COMBATANT_COUNT;acquire_skill();}return;}
    c=&attacks[skill_owner];a=Bof3Rt_Find(&rt,ids[skill_owner]);
    if(!skill_committed&&(!a||a->state!=RT_STARTUP)) {
        c->valid=0;
        if(actor(skill_owner)->header.mode==7||actor(skill_owner)->header.mode==8||actor(skill_owner)->header.mode==12)set_stance(skill_owner);
    }
    if(skill_phase==1){
        if(!EMI_IsReady())return;
        if(c->valid&&a&&a->state==RT_STARTUP){
            take_context(&ambient);current=c;apply_context(c);
            actor(skill_owner)->header.mode=c->state.action_type==BATTLE_ACTION_ITEM?12:7;actor(skill_owner)->header.step=0;
            actor(skill_owner)->sub.sub_step=0;
            Battle_SetSlotPending(skill_owner);
            if(c->state.action_type==BATTLE_ACTION_ITEM)Battle_AllocActionEffect(c->state.action_id,actor(skill_owner));
            else Battle_StartActionEffect(c->state.action_id,actor(skill_owner));
            take_context(c);apply_context(&ambient);current=0;
            skill_phase=2;return;
        }
        skill_phase=2;
    }
    if(c->valid)return;
    for(i=0;i<BATTLE_EFFECT_COUNT;++i)
        if(effects[i].valid&&effects[i].owner==skill_owner&&effects[i].sequence==skill_sequence)return;
    if(a)Bof3Rt_NativeDone(&rt,a->id,skill_sequence,1);
    if(skill_reload){EMI_ArchiveLoad(EMI_SLOT_BATL_RET);skill_phase=3;}
    else {skill_phase=0;skill_owner=COMBATANT_COUNT;acquire_skill();}
}
static void focus_candidates(Bof3RtCandidate candidates[COMBATANT_COUNT]) {
    unsigned i;
    for(i=0;i<COMBATANT_COUNT;++i) {
        Bof3RtCandidate *c=&candidates[i];
        c->id=ids[i]; c->side=i<3?RT_SIDE_PARTY:RT_SIDE_ENEMY;
        c->present=ids[i]!=0;
        c->living=c->present&&!Battle_SlotIsBlocked(i);
        c->defeated=c->present&&i<3&&g_Game.members[i].chr.hp==0;
    }
}
static int actor_knows(unsigned slot,unsigned id,int field) {
    unsigned group,i;const u8 *list;
    for(group=0;group<4;++group){
        list=Party_GetAbilities(slot,group,field?0:1);
        for(i=0;i<CHARACTER_ABILITY_COUNT;++i)if(list[i]==id)return 1;
    }
    return 0;
}
static unsigned actor_selector(unsigned slot,const Bof3RtFocus *selected,uint32_t key,const Bof3RtCandidate candidates[COMBATANT_COUNT]) {
    unsigned id=key&0xffffu,flags;
    Bof3RtId caster=ids[slot],target=0;
    if(key==BOF3_RT_ATTACK||key==BOF3_RT_EXAMINE)target=Bof3RtFocus_Resolve(selected,candidates,COMBATANT_COUNT,caster,RT_TARGET_HOSTILE);
    else if(key==BOF3_RT_DEFEND||key==BOF3_RT_ESCAPE)target=caster;
    else if((key&0xffff0000u)==0x10000u&&id<ABILITY_COUNT){
        if(random_ability(id))return slot;
        flags=g_Abilities[id].targeting_flags;
        if(flags&ABILITY_TARGET_FLAG_ALL){
            if((flags&ABILITY_TARGET_FLAG_BOTH_SIDES)&&!(flags&ABILITY_TARGET_FLAG_SELECT))return BATTLE_TARGET_BOTH_SIDES;
            if((flags&ABILITY_TARGET_FLAG_BOTH_SIDES)&&(flags&ABILITY_TARGET_FLAG_SELECT))
                return selected->side==RT_SIDE_PARTY?BATTLE_TARGET_PARTY_SIDE:BATTLE_TARGET_ENEMY_SIDE;
            return flags&ABILITY_TARGET_FLAG_OPPONENT?BATTLE_TARGET_ENEMY_SIDE:BATTLE_TARGET_PARTY_SIDE;
        }
        if(!(flags&ABILITY_TARGET_FLAG_SELECT))target=caster;
        else if(revival_action(BATTLE_ACTION_ABILITY,id))target=Bof3RtFocus_Resolve(selected,candidates,COMBATANT_COUNT,caster,RT_TARGET_REVIVE);
        else if(OnlineRt_NativeRecoveryKind(BATTLE_ACTION_ABILITY,id)==1)target=Bof3RtFocus_Resolve(selected,candidates,COMBATANT_COUNT,caster,RT_TARGET_FRIENDLY);
        else if(flags&ABILITY_TARGET_FLAG_BOTH_SIDES)target=selected->selected;
        else target=Bof3RtFocus_Resolve(selected,candidates,COMBATANT_COUNT,caster,
                  flags&ABILITY_TARGET_FLAG_OPPONENT?RT_TARGET_HOSTILE:RT_TARGET_FRIENDLY);
    }else if((key&0xffff0000u)==0x20000u&&id>>8<4&&(id&255u)<item_category_count(id>>8)&&(id&255u)){
        flags=Item_GetFlags(id>>8,id&255u);
        if(revival_action(BATTLE_ACTION_ITEM,id))target=Bof3RtFocus_Resolve(selected,candidates,COMBATANT_COUNT,caster,RT_TARGET_REVIVE);
        else if(OnlineRt_NativeRecoveryKind(BATTLE_ACTION_ITEM,id)==1)target=Bof3RtFocus_Resolve(selected,candidates,COMBATANT_COUNT,caster,RT_TARGET_FRIENDLY);
        else if(flags&ITEM_SHOW_ANIMATION) {
            if((flags&ITEM_USABLE_MENU)&&selected->side==RT_SIDE_ENEMY&&(flags&ITEM_SHOW_NAME))target=selected->selected;
            else target=Bof3RtFocus_Resolve(selected,candidates,COMBATANT_COUNT,caster,
                flags&ITEM_TARGET_ENEMY_DEFAULT?RT_TARGET_HOSTILE:RT_TARGET_FRIENDLY);
        }else if(flags&ITEM_USABLE_MENU)return BATTLE_TARGET_BOTH_SIDES;
        else target=caster;
    }
    return slot_of(target);
}
static int player_knows(unsigned id){return actor_knows(player_slot,id,field_mapping);}
static unsigned player_selector(uint32_t key,const Bof3RtCandidate candidates[COMBATANT_COUNT]){
    return actor_selector(player_slot,&focus,key,candidates);
}
static int item_available_for(unsigned slot,unsigned id){
    int result;
    HOOK_ONLINE_ITEM_BEGIN(slot);
    result=item_available(id);
    HOOK_ONLINE_ITEM_END(slot);
    return result;
}
/* Replicated input is actor-owned, not an injected global pad. Reconstruct
 * the requested focus and run the same native selection rules that the HUD
 * uses. A packet cannot turn a heal into a hostile spell or invent an item. */
static int forced_party_action(unsigned slot);
MOD_HELPER int OnlineRt_ApplyIntent(u32 actor_id,u32 key,u32 target_id,u32 selector){
    Bof3RtCandidate candidates[COMBATANT_COUNT];
    Bof3RtFocus request;
    unsigned slot=slot_of(actor_id),target=slot_of(target_id),id=key&0xffffu;
    const Bof3RtActor *a=Bof3Rt_Find(&rt,actor_id);
    int result=0;
    if(!enabled||waiting_sounds||escape_phase||slot>=3||!a||!a->can_act||tick<player_ready_at||forced_party_action(slot))return 0;
    Bof3RtFocus_Init(&request);
    if(target<COMBATANT_COUNT){
        if(selector!=target)return 0;
        request.selected=target_id;request.side=target<3?RT_SIDE_PARTY:RT_SIDE_ENEMY;
    }else{
        if(target_id||!(selector&BATTLE_TARGET_BOTH_SIDES))return 0;
        request.side=selector==BATTLE_TARGET_PARTY_SIDE?RT_SIDE_PARTY:RT_SIDE_ENEMY;
    }
    focus_candidates(candidates);
    if(actor_selector(slot,&request,key,candidates)!=selector)return 0;
    if(key==BOF3_RT_ATTACK)return submit_attack(slot,selector);
    if(key==BOF3_RT_DEFEND||key==BOF3_RT_EXAMINE||key==BOF3_RT_ESCAPE){
        Bof3RtTiming timing;
        timing.recovery=(u16)Bof3Rt_RecoveryTicks(30,stats(slot).agility,12);
        timing.cooldown=key==BOF3_RT_ESCAPE?RT_STATUS_INTERVAL:40;
        timing.link_delay=timing.link_window=0;timing.interrupt_recovery=8;
        return Bof3Rt_Submit(&rt,actor_id,target_id,key,timing)==RT_ACCEPTED;
    }
    if((key&0xffff0000u)==0x10000u&&actor_knows(slot,id,0))return submit_skill(slot,id,selector);
    if((key&0xffff0000u)==0x20000u&&item_available_for(slot,id)){
        HOOK_ONLINE_ITEM_BEGIN(slot);
        result=submit_item(slot,id,selector);
        HOOK_ONLINE_ITEM_END(slot);
    }
    return result;
}
static void notice_action(const char *msg){
    snprintf(hud_notice,sizeof(hud_notice),"%s",msg);hud_notice_until=tick+28;
    if(menu_mode)snprintf(menu_message,sizeof(menu_message),"%s",msg);
}
int Online_BattleRealtimeRequest(u32 actor_id,u32 key,u32 target_id,u32 selector,u32 estimated_tick);
void Online_BattleRealtimeInputs(void);
int Online_BattleRealtimeEnemyChoice(unsigned slot,unsigned *action,unsigned *id,unsigned *target);
void Online_BattleRealtimeEnemyRecord(unsigned slot,unsigned action,unsigned id,unsigned target);
MOD_HELPER u32 OnlineRt_ActorId(unsigned slot){return slot<COMBATANT_COUNT?ids[slot]:0;}
MOD_HELPER u32 OnlineRt_Tick(void){return tick;}
MOD_HELPER int OnlineRt_BindRemote(u32 epoch,u32 peer){
    Bof3RtIntent_Init(&network_intents,epoch);
    return Bof3RtIntent_Bind(&network_intents,ids[1],peer);
}
MOD_HELPER int OnlineRt_RemoteIntent(u32 peer,const u32 words[7]){
    Bof3RtIntent intent;
    unsigned selector;
    memcpy(&intent,words,sizeof(intent));
    if(Bof3RtIntent_Receive(&network_intents,peer,&intent,&rt,240,8)!=RT_INTENT_ACCEPT)return 0;
    selector=intent.target?slot_of(intent.target):intent.selector;
    return OnlineRt_ApplyIntent(intent.actor,intent.key,intent.target,selector);
}
static int player_action(uint32_t key,const Bof3RtCandidate candidates[COMBATANT_COUNT]) {
    unsigned target=player_selector(key,candidates),id=key&0xffffu;
    int result=0;
    const Bof3RtActor *a=Bof3Rt_Find(&rt,ids[player_slot]);
    if(!key)return 0;
    if(boundary_requested){notice_action("Syncing party");return 0;}
    if(key==BOF3_RT_ABILITY(ABILITY_ACCESSION)){notice_action("Accession: native turns only");return 0;}
    if(tick<player_ready_at||!a||!a->can_act){
        static uint32_t last_report;
        if(tick-last_report>=60u||tick<last_report){
            PartyMember *p=actor(player_slot);last_report=tick;
            printf("BOF3_RT_BLOCKED tick=%u state=%u can=%u mode=%u step=%u sub=%u flags=%x status=%x lock=%u reaction=%u queue=%u pending=%x timer=%u native_done=%u skill=%u owner=%u attack=%u until=%u\n",
                tick,a?a->state:255u,a?a->can_act:0u,p->header.mode,p->header.step,p->sub.sub_step,
                p->header.flags,p->chr.status,g_Battle.action_lock,reactions[player_slot].valid,
                write_hit[player_slot]-read_hit[player_slot],g_Battle.pending_slot_flags,p->timer,a?a->native_done:0,skill_phase,skill_owner,attacks[player_slot].valid,a?a->recovery_until:0);fflush(stdout);
        }
        notice_action("Unable to act");return 0;
    }
    if(key==BOF3_RT_ATTACK&&target>=COMBATANT_COUNT&&focus.side==RT_SIDE_ENEMY){
        Bof3RtFocus_Cycle(&focus,candidates,COMBATANT_COUNT,1);target=player_selector(key,candidates);
    }
    if(target<COMBATANT_COUNT||(target&BATTLE_TARGET_BOTH_SIDES))
        result=Online_BattleRealtimeRequest(ids[player_slot],key,target<COMBATANT_COUNT?ids[target]:0,target,tick);
    if(!result){
        if(target>=COMBATANT_COUNT&&!(target&BATTLE_TARGET_BOTH_SIDES))notice_action("No valid target");
        else if(Bof3Rt_CooldownRemaining(&rt,ids[player_slot],key))notice_action("Cooling down");
        else if((key&0xffff0000u)==0x10000u&&id<ABILITY_COUNT&&
                Char_AbilityGetCost((u8)player_slot,(u8)id,1)>g_Game.members[player_slot].chr.ap)notice_action("Not enough AP");
        else if((key&0xffff0000u)==0x20000u&&!item_available_for(player_slot,id))notice_action("No item stock");
        else if(a->state!=RT_READY)notice_action("Recovery");
        else if(key!=BOF3_RT_ATTACK&&skill_phase)notice_action("Effect loading");
        else notice_action("Action unavailable");
    }else {if(key!=BOF3_RT_ESCAPE||escape_phase)hud_notice[0]=0;menu_message[0]=0;}
    return result;
}
static void menu_refresh(void){
    unsigned i;menu_count=0;
    if(menu_mode==RT_MENU_COMMANDS){menu_count=field_mapping?7:6;return;}
    if(menu_mode==RT_MENU_ABILITIES){
        const u8 *list=Party_GetAbilities(player_slot,menu_tab,field_mapping?0:1);
        for(i=0;i<CHARACTER_ABILITY_COUNT;++i){
            unsigned id=list[i];if(id<ABILITY_COUNT&&(g_Abilities[id].targeting_flags&ABILITY_USABLE_IN_BATTLE))
                menu_entries[menu_count++]=BOF3_RT_ABILITY(id);
        }
    }else if(menu_mode==RT_MENU_ITEMS){
        for(i=1;i<item_category_count(menu_tab);++i){
            unsigned id=(menu_tab<<8)|i;
            if(item_available_for(player_slot,id))menu_entries[menu_count++]=BOF3_RT_ITEM(id);
        }
    }
    if(menu_count){if(menu_index>=menu_count)menu_index=menu_count-1;}
    else menu_index=0;
}
static void menu_sound(unsigned cue){SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON,cue));}
static int menu_control(unsigned pressed,const Bof3RtCandidate candidates[COMBATANT_COUNT]){
    static const unsigned buttons[3]={PADRdown,PADRleft,PADRup};
    unsigned i,old=menu_index;
    if(pressed&PADR1){
        menu_mode=menu_mode?RT_MENU_CLOSED:RT_MENU_COMMANDS;
        menu_index=menu_tab=0;menu_message[0]=0;menu_sound(menu_mode?3:6);
        printf("BOF3_RT_MENU tick=%u mode=%u\n",tick,menu_mode);fflush(stdout);return 1;
    }
    if(!menu_mode)return 0;
    if(pressed&PADRright){
        if(menu_mode==RT_MENU_ASSIGN)menu_mode=menu_parent;
        else if(menu_mode==RT_MENU_COMMANDS)menu_mode=RT_MENU_CLOSED;
        else {menu_mode=RT_MENU_COMMANDS;menu_index=0;}
        menu_message[0]=0;menu_sound(6);return 1;
    }
    if(menu_mode==RT_MENU_ASSIGN){
        if(pressed&PADL1)Bof3RtShortcuts_Switch(&shortcuts);
        for(i=0;i<3;++i)if(pressed&buttons[i]){
            Bof3RtShortcuts old_profile=shortcuts;
            if(Bof3RtShortcuts_Assign(&shortcuts,shortcuts.bank,i,menu_assignment)){
                if(!Bof3RtProfile_Save(profile_character,&shortcuts)){
                    shortcuts=old_profile;strcpy(menu_message,"Mapping save failed");menu_sound(7);return 1;
                }
                printf("BOF3_RT_ASSIGN tick=%u bank=%u slot=%u key=%u\n",tick,shortcuts.bank,i,menu_assignment);fflush(stdout);
                menu_mode=RT_MENU_CLOSED;menu_sound(4);
            }
            return 1;
        }
        return 1;
    }
    if(pressed&(PADLleft|PADLright)){
        if(menu_mode==RT_MENU_ABILITIES||menu_mode==RT_MENU_ITEMS){
            menu_tab=(menu_tab+(pressed&PADLleft?3:1))%4;menu_index=0;menu_sound(1);
        }
    }
    menu_refresh();
    if(menu_count){
        if(pressed&PADLup)menu_index=(menu_index+menu_count-1)%menu_count;
        if(pressed&PADLdown)menu_index=(menu_index+1)%menu_count;
        if(menu_index!=old)menu_sound(0);
    }
    if(field_mapping&&menu_mode==RT_MENU_COMMANDS&&menu_index==6&&(pressed&PADRdown)){
        Bof3RtShortcuts previous=shortcuts;
        shortcuts.legacy_turns=!shortcuts.legacy_turns;
        if(!Bof3RtProfile_Save(profile_character,&shortcuts)){
            shortcuts=previous;strcpy(menu_message,"Mode save failed");menu_sound(7);return 1;
        }
        printf("BOF3_RT_FIELD_STYLE char=%u legacy=%u\n",profile_character,shortcuts.legacy_turns);
        strcpy(menu_message,shortcuts.legacy_turns?"Next: Native turns":"Next: Real time");
        menu_sound(4);return 1;
    }
    if(pressed&PADRleft){
        if((menu_mode==RT_MENU_COMMANDS&&root_actions[menu_index])||(menu_mode!=RT_MENU_COMMANDS&&menu_count)){
            menu_assignment=menu_mode==RT_MENU_COMMANDS?root_actions[menu_index]:menu_entries[menu_index];
            menu_parent=menu_mode;menu_mode=RT_MENU_ASSIGN;menu_sound(3);
        }
    }else if(pressed&PADRdown){
        if(menu_mode==RT_MENU_COMMANDS&&(menu_index==1||menu_index==2)){
            menu_mode=menu_index==1?RT_MENU_ABILITIES:RT_MENU_ITEMS;
            menu_index=menu_tab=0;menu_sound(3);
        }else if(menu_count){
            if(field_mapping&&menu_index==6&&menu_mode==RT_MENU_COMMANDS)return 1;
            if(field_mapping){
                menu_assignment=menu_mode==RT_MENU_COMMANDS?root_actions[menu_index]:menu_entries[menu_index];
                menu_parent=menu_mode;menu_mode=RT_MENU_ASSIGN;menu_sound(3);return 1;
            }
            if(player_action(menu_mode==RT_MENU_COMMANDS?root_actions[menu_index]:menu_entries[menu_index],candidates)){
                menu_mode=RT_MENU_CLOSED;menu_sound(4);menu_message[0]=0;
            }else {if(!menu_message[0])strcpy(menu_message,"Action not ready");menu_sound(7);}
        }
    }
    return 1;
}
static void control_player(void) {
    Bof3RtCandidate candidates[COMBATANT_COUNT];
    Bof3RtId previous=focus.selected;
    unsigned slot,pressed=g_PadStates[0].pressed;
    static const unsigned shortcut_buttons[3]={PADRdown,PADRleft,PADRup};
    focus_candidates(candidates);
    if(menu_control(pressed,candidates))return;
    if(pressed&PADLup)Bof3RtFocus_SelectSide(&focus,candidates,COMBATANT_COUNT,RT_SIDE_PARTY);
    else if(pressed&PADLdown)Bof3RtFocus_SelectSide(&focus,candidates,COMBATANT_COUNT,RT_SIDE_ENEMY);
    else if(pressed&PADLleft)Bof3RtFocus_Cycle(&focus,candidates,COMBATANT_COUNT,-1);
    else if(pressed&PADLright)Bof3RtFocus_Cycle(&focus,candidates,COMBATANT_COUNT,1);
    if(pressed&PADL1)Bof3RtShortcuts_Switch(&shortcuts);
    for(slot=0;slot<3;++slot)if(pressed&shortcut_buttons[slot])player_action(Bof3RtShortcuts_Get(&shortcuts,slot),candidates);
    focus_slot=slot_of(focus.selected);
    if(previous!=focus.selected) {
        printf("BOF3_RT_FOCUS tick=%u identity=%u slot=%u side=%u\n",tick,focus.selected,focus_slot,focus.side);
        fflush(stdout);
    }
}
static int queue_empty(void) {
    unsigned i;
    if(skill_phase)return 0;
    for(i=0;i<COMBATANT_COUNT;++i)
        if(attacks[i].valid||reactions[i].valid||status_passive[i]||reprisal_target[i]||read_hit[i]!=write_hit[i])return 0;
    return 1;
}
/* Native action/effect records contain pointers into local overlay memory.
 * Capture only at a quiescent insertion boundary; the scheduler retains
 * cooldowns and recovery deadlines independently of those records. */
MOD_HELPER int OnlineRt_CanSnapshot(void){
    unsigned i;
    if(!enabled||waiting_sounds||escape_phase||!EMI_IsReady()||!queue_empty()||g_Battle.pending_slot_flags||g_Battle.outcome.result)return 0;
    for(i=0;i<COMBATANT_COUNT;++i)if(ids[i]){
        const Bof3RtActor *a=Bof3Rt_Find(&rt,ids[i]);
        if(!a||a->state==RT_STARTUP||(a->state==RT_RECOVERY&&!a->native_done))return 0;
    }
    return 1;
}
MOD_HELPER unsigned OnlineRt_ExportState(u32 *words,unsigned capacity){
    unsigned i,n,header=4u+3u*COMBATANT_COUNT;
    if(!words||capacity<header||!OnlineRt_CanSnapshot())return 0;
    n=(unsigned)Bof3RtSync_Encode(&rt,words+header,capacity-header);
    if(!n)return 0;
    words[0]=0x31544e52u;words[1]=tick;words[2]=player_ready_at;words[3]=lock_ready;
    for(i=0;i<COMBATANT_COUNT;++i){words[4+i]=enemy_ready[i];words[4+COMBATANT_COUNT+i]=status_ready[i];words[4+2u*COMBATANT_COUNT+i]=stance_until[i];}
    return header+n;
}
MOD_HELPER int OnlineRt_ImportState(const u32 *words,unsigned count,unsigned local_slot){
    Bof3RtBattle snapshot;
    unsigned i,header=4u+3u*COMBATANT_COUNT;
    Bof3RtCandidate candidates[COMBATANT_COUNT];
    if(!enabled||!words||count<=header||local_slot>=3||words[0]!=0x31544e52u)return 0;
    if(!Bof3RtSync_Decode(&snapshot,words+header,count-header,native_event,0)||snapshot.tick!=words[1])return 0;
    if(!snapshot.actor[local_slot].present)return 0;
    for(i=0;i<COMBATANT_COUNT;++i)if(snapshot.actor[i].present&&
        (snapshot.actor[i].state==RT_STARTUP||(snapshot.actor[i].state==RT_RECOVERY&&!snapshot.actor[i].native_done)))return 0;
    rt=snapshot;tick=words[1];player_ready_at=words[2];lock_ready=words[3];player_slot=local_slot;
    for(i=0;i<COMBATANT_COUNT;++i){ids[i]=rt.actor[i].present?rt.actor[i].id:0;enemy_ready[i]=words[4+i];status_ready[i]=words[4+COMBATANT_COUNT+i];stance_until[i]=words[4+2u*COMBATANT_COUNT+i];}
    Bof3RtFocus_Init(&focus);focus_candidates(candidates);
    Bof3RtFocus_Cycle(&focus,candidates,COMBATANT_COUNT,1);focus_slot=slot_of(focus.selected);
    profile_character=g_Game.members[local_slot].chr.character_id;
    Bof3RtProfile_Load(profile_character,&shortcuts);
    menu_mode=RT_MENU_CLOSED;
    return 1;
}
MOD_HELPER int OnlineRt_AddParticipant(unsigned slot){
    if(!OnlineRt_CanSnapshot()||slot>=3||ids[slot]||Battle_SlotIsBlocked(slot))return 0;
    ids[slot]=Bof3Rt_AddActor(&rt,slot);
    if(!ids[slot])return 0;
    status_ready[slot]=tick+RT_STATUS_INTERVAL;set_stance(slot);
    return 1;
}
MOD_HELPER int OnlineRt_RemoveParticipant(unsigned slot){
    if(!OnlineRt_CanSnapshot()||slot>=3||!ids[slot])return 0;
    Bof3Rt_RemoveActor(&rt,ids[slot]);ids[slot]=0;
    return 1;
}
MOD_HELPER int OnlineRt_Active(void){return enabled!=0;}
MOD_HELPER void OnlineRt_SetBoundaryRequested(int pending){boundary_requested=pending!=0;}
MOD_HELPER void OnlineRt_Reset(void){enabled=waiting_sounds=escape_phase=boundary_requested=0;current=0;}
MOD_HELPER int OnlineRt_TryBegin(int host_selected) {
    unsigned i;
    if(enabled)return 1;
    if((!host_selected&&OnlineRt_LegacyTurnsRequested()) ||
       g_Battle.phase.mode!=BATTLE_MODE_COMMANDS || g_Battle.phase.step!=0)return 0;
    if(!BATTLE_IS_RANDOM() || g_Battle.living_party_count!=1 || (!host_selected&&g_Battle.action_lock) || g_Battle.dragon_form){
        printf("BOF3_RT_NOT_ADMITTED encounter=%u party=%u surprise=%u lock=%u dragon=%u\n",
               g_Battle.encounter,g_Battle.living_party_count,g_Battle.outcome.surprise,g_Battle.action_lock,g_Battle.dragon_form);
        fflush(stdout);return 0;
    }
    /* The native intro announces surprise normally; translate initial initiative
     * into an initial readiness offset for the physical-only prototype. */
    player_ready_at=g_Battle.outcome.surprise==2?60u:0u;
    memset(ids,0,sizeof(ids));memset(attacks,0,sizeof(attacks));memset(reactions,0,sizeof(reactions));
    memset(effects,0,sizeof(effects));memset(read_hit,0,sizeof(read_hit));memset(write_hit,0,sizeof(write_hit));
    memset(enemy_ready,0,sizeof(enemy_ready));memset(status_ready,0,sizeof(status_ready));memset(status_passive,0,sizeof(status_passive));memset(stance_until,0,sizeof(stance_until));memset(reprisal_target,0,sizeof(reprisal_target));escape_phase=0;memset(incoming,0,sizeof(incoming));
    memset(skill_waiting,0,sizeof(skill_waiting));
    skill_owner=COMBATANT_COUNT;skill_phase=skill_reload=skill_committed=0;skill_sequence=skill_handshake=0;
    tick=starts=releases=overlaps=lock_ready=0;current=0;player_slot=0;focus_slot=COMBATANT_COUNT;
    Bof3Rt_Init(&rt,0,native_event,0);
    for(i=0;i<COMBATANT_COUNT;++i)if(!Battle_SlotIsBlocked(i)){
        ids[i]=Bof3Rt_AddActor(&rt,i);status_ready[i]=RT_STATUS_INTERVAL;
        if(i<3)player_slot=i;else if(focus_slot==COMBATANT_COUNT)focus_slot=i;
        if(i>=3){enemy_ready[i]=12+(i-3)*4+(g_Battle.outcome.surprise==1?35:0);printf("BOF3_RT_ENEMY slot=%u flags=%x ai=%u hp=%u\n",i,ENEMY_COMBATANT(i).event_flags,ENEMY_COMBATANT(i).choice_ai,ENEMY_COMBATANT(i).hp);}
    }
        if(focus_slot>=COMBATANT_COUNT)return 0;
    Bof3RtFocus_Init(&focus);profile_character=g_Game.members[player_slot].chr.character_id;
    Bof3RtProfile_Load(profile_character,&shortcuts);
    field_mapping=field_hint=menu_mode=menu_index=menu_tab=0;menu_message[0]=hud_notice[0]=0;hud_notice_until=0;
    {
        Bof3RtCandidate candidates[COMBATANT_COUNT];
        focus_candidates(candidates);
        Bof3RtFocus_Cycle(&focus,candidates,COMBATANT_COUNT,1);
        focus_slot=slot_of(focus.selected);
    }
    enabled=1;waiting_sounds=1;g_Battle.outcome.surprise=0;
    Battle_ClearMenuPanels();
    g_UIPanelTasks[2].state=2;g_UIPanelTasks[3].state=2;g_UIPanelTasks[4].state=0; Battle_ClearEventSlots();
    g_Battle.selection=0;g_Battle.selection_latch=0;
    g_Battle.flags&=~(RT_ACTION_FLAGS|BATTLE_STATE_COMMAND_ARMED);
    g_Battle.phase.mode=BATTLE_MODE_TURNS;g_Battle.phase.step=2;g_Battle.phase.sub_step=0;
    EMI_ArchiveLoad(EMI_SLOT_BATL_SE);
    printf("BOF3_RT_BEGIN player=%u focus=%u enemies=%u\n",player_slot,focus_slot,g_Battle.living_enemy_count);fflush(stdout);
    return 1;
}
int OnlineRt_NativePeriodic(unsigned slot,unsigned passive);
static void periodic_tick(unsigned slot){
    PartyMember *p=actor(slot);
    unsigned before=slot<3?g_Game.members[slot].chr.status:ENEMY_COMBATANT(slot).status;
    int delta;
    if(Battle_SlotIsBlocked(slot)){status_passive[slot]=0;return;}
    if((!status_passive[slot]&&(int32_t)(tick-status_ready[slot])<0)||attacks[slot].valid||
        reactions[slot].valid||read_hit[slot]!=write_hit[slot]||(p->header.mode!=2&&p->header.mode!=3))return;
    if(status_passive[slot]){
        status_passive[slot]=0;delta=OnlineRt_NativePeriodic(slot,1);
    }else{
        status_ready[slot]+=RT_STATUS_INTERVAL;
        if((int32_t)(tick-status_ready[slot])>=0)status_ready[slot]=tick+RT_STATUS_INTERVAL;
        delta=OnlineRt_NativePeriodic(slot,0);
        /* Retail applies poison before passive equipment healing/drain,
         * then skips defeated actors. Preserve that order rather than netting
         * the two values, which could incorrectly prevent a knockout. */
        if(delta)status_passive[slot]=1;
        else delta=OnlineRt_NativePeriodic(slot,1);
    }
    if(delta){
        /* The retail HP-change step owns clamping, sounds, numbers, defeat
         * and native HP/AP updates. Do not fake or re-roll the periodic hit. */
        build_attack(&reactions[slot],slot,slot);
        p->header.mode=6;p->header.step=5;p->sub.sub_step=0;p->pick.vars=0;
        turn(slot)->hp_change=(s16)delta;turn(slot)->ap_change=0;
        turn(slot)->target_flags=BATTLE_HIT_HP|BATTLE_HIT_HP_LANDED;
        Battle_SetSlotPending(slot);
        Bof3Rt_SetEligibility(&rt,ids[slot],0,1);
        printf("BOF3_RT_PERIODIC tick=%u actor=%u delta=%d status=%x\n",tick,slot,delta,before);
    }else if(before!=(slot<3?g_Game.members[slot].chr.status:ENEMY_COMBATANT(slot).status)){
        printf("BOF3_RT_STATUS_RECOVER tick=%u actor=%u status=%x\n",tick,slot,before);
    }
}
unsigned OnlineRt_NativeForcedTarget(unsigned slot);
static int forced_party_action(unsigned slot){
    return (g_Game.members[slot].chr.status&STATUS_CONFUSED)||
        (turn(slot)->action_flags.value&(BATTLER_ACTION_CHARGING|BATTLER_ACTION_DRAGON_FORM_BERSERK));
}
static void forced_party_tick(void){
    unsigned slot;
    for(slot=0;slot<3;++slot)if(ids[slot]&&forced_party_action(slot)&&tick>=enemy_ready[slot]){
        const Bof3RtActor *a=Bof3Rt_Find(&rt,ids[slot]);
        RtNativeContext scratch;
        unsigned target;
        if(!a||!a->can_act||a->state!=RT_READY)continue;
        memset(&scratch,0,sizeof(scratch));take_context(&scratch);
        turn(slot)->command.type=BATTLE_COMMAND_ATTACK;
        target=OnlineRt_NativeForcedTarget(slot);apply_context(&scratch);
        if(target<COMBATANT_COUNT&&target!=slot&&ids[target]&&!Battle_SlotIsBlocked(target)){
            submit_attack(slot,target);printf("BOF3_RT_FORCED_ATTACK actor=%u target=%u\n",slot,target);
        }
        enemy_ready[slot]=tick+30;
    }
}
static void reprisal_tick(void){
    unsigned i;
    for(i=0;i<COMBATANT_COUNT;++i)if(reprisal_target[i]){
        const Bof3RtActor *a=Bof3Rt_Find(&rt,ids[i]);
        unsigned target=slot_of(reprisal_target[i]);
        if(!a||Battle_SlotIsBlocked(i)||target>=COMBATANT_COUNT||Battle_SlotIsBlocked(target)){reprisal_target[i]=0;continue;}
        if(a->state==RT_READY&&a->can_act){
            Bof3RtTiming timing=attack_timing(i);
            timing.link_window=timing.link_delay=0;timing.cooldown=1;
            if(Bof3Rt_Submit(&rt,a->id,reprisal_target[i],BOF3_RT_REPRISAL,timing)==RT_ACCEPTED){
                printf("BOF3_RT_REPRISAL tick=%u actor=%u target=%u\n",tick,i,target);reprisal_target[i]=0;
            }
        }
    }
}
MOD_HELPER void OnlineRt_Frame(void) {
    unsigned i;
    if(!enabled)return;
    if(waiting_sounds){if(!EMI_IsReady())return;waiting_sounds=0;printf("BOF3_RT_INPUT_READY\n");fflush(stdout);}
    ++tick;
    /* Hourglass uses the original four-count suppression window, but elapsed
     * native ticks, not a nonexistent global turn, now advance the count. */
    if(g_Battle.action_lock){
        if(!lock_ready)lock_ready=tick+RT_STATUS_INTERVAL;
        if((int32_t)(tick-lock_ready)>=0){
            lock_ready+=RT_STATUS_INTERVAL;
            if(!--g_Battle.action_lock){
                for(i=0;i<COMBATANT_COUNT;++i)if(ids[i])
                    turn(i)->action_flags.value&=~BATTLER_ACTION_SUPPRESSION_EXEMPT;
                lock_ready=0;printf("BOF3_RT_SUPPRESSION_EXPIRED tick=%u\n",tick);
            }
        }
    }else lock_ready=0;
    if(escape_phase==2){
        OnlineRt_NativeEscapePresentation();
        if(g_Battle.phase.mode==BATTLE_MODE_RESULT){printf("BOF3_RT_ESCAPE_NATIVE_RESULT tick=%u\n",tick);OnlineRt_Reset();}
        return;
    }
    for(i=0;i<COMBATANT_COUNT;++i)if(ids[i]){
        int living=!Battle_SlotIsBlocked(i);
        if(stance_until[i]&&(int32_t)(tick-stance_until[i])>=0){
            turn(i)->damage_flags.value&=~(BATTLER_DAMAGE_DEFENDING|BATTLER_DAMAGE_EXAMINING);stance_until[i]=0;
        }
        if(reactions[i].valid&&actor(i)->header.mode!=6){
            printf("BOF3_RT_REACTION_TRANSITION tick=%u actor=%u mode=%u\n",tick,i,actor(i)->header.mode);
            reactions[i].valid=0;
        }
        int ready=living&&Battle_CanBattlerAct(i)&&!reactions[i].valid&&!(i<3&&actor(i)->header.mode==10);
        Bof3Rt_SetEligibility(&rt,ids[i],ready,living||(i<3&&g_Game.members[i].chr.hp==0));
        begin_hit(i);
    }
    if(!g_Battle.outcome.result&&!escape_phase){for(i=0;i<COMBATANT_COUNT;++i)if(ids[i])periodic_tick(i);}
    else memset(status_passive,0,sizeof(status_passive));
    Bof3Rt_Update(&rt,tick);
    skill_tick();
    if(g_Battle.outcome.result){
        for(i=0;i<COMBATANT_COUNT;++i)if(attacks[i].valid)abort_motion(i);
        if(queue_empty()&&!g_Battle.pending_slot_flags){
            printf("BOF3_RT_RESULT tick=%u starts=%u releases=%u concurrent=%u result=%u\n",tick,starts,releases,overlaps,g_Battle.outcome.result);fflush(stdout);
            OnlineRt_Reset();
            g_Battle.phase.mode=BATTLE_MODE_ROUND_END;g_Battle.phase.step=2;g_Battle.phase.sub_step=0;
        }
        return;
    }
    if(escape_phase==1){
        memset(reprisal_target,0,sizeof(reprisal_target));
        for(i=0;i<COMBATANT_COUNT;++i)if(attacks[i].valid){
            const Bof3RtActor *a=Bof3Rt_Find(&rt,ids[i]);
            if(a&&!a->committed)abort_motion(i);
        }
        if(queue_empty()&&!g_Battle.pending_slot_flags){
            for(i=0;i<3;++i)if(ids[i])set_stance(i);
            g_Battle.ui_step=2;g_Battle.ui_mode=0;escape_phase=2;
        }
        return;
    }
    reprisal_tick();
    if(ids[player_slot])control_player();
    Online_BattleRealtimeInputs();
    if(escape_phase||boundary_requested)return;
    forced_party_tick();
    for(i=3;i<COMBATANT_COUNT;++i)if(ids[i]&&tick>=enemy_ready[i]&&!Battle_SlotIsBlocked(i)){
        const Bof3RtActor *a=Bof3Rt_Find(&rt,ids[i]);
        RtNativeContext scratch;
        unsigned target=GAME_NONE,action=BATTLE_ACTION_NONE,id=0;
        int authority;
        if(!a||a->state!=RT_READY||!a->can_act)continue;
        authority=Online_BattleRealtimeEnemyChoice(i,&action,&id,&target);
        if(authority<0)continue;
        if(!authority){
            memset(&scratch,0,sizeof(scratch));take_context(&scratch);
            srand(tick*0x9e3779b9u^(i+1u)*0xc2b2ae35u^0x6b49a521u);
            Battle_ChooseEnemyAction((u8)(i-3));
            target=g_Battle.target_selector;action=g_Battle.action_type;
            id=action==BATTLE_ACTION_ABILITY?turn(i)->command.id:0;
            apply_context(&scratch);
            Online_BattleRealtimeEnemyRecord(i,action,id,target);
        }
        /* Keep RNG consumption for the following effect/actor callbacks
         * independent of the authoritative AI's selection internals. */
        srand(tick*0x9e3779b9u^(i+1u)*0xc2b2ae35u^0x1af39e77u);
        turn(i)->command.type=action==BATTLE_ACTION_NONE?BATTLE_COMMAND_EXAMINE:(u8)action;
        turn(i)->command.target=(u8)target;
        if(action==BATTLE_ACTION_ABILITY)turn(i)->command.id=(u16)id;
        if(action==BATTLE_ACTION_ATTACK && target<COMBATANT_COUNT&&target!=i&&ids[target]){turn(i)->damage_flags.value &= ~BATTLER_DAMAGE_DEFENDING;submit_attack(i,target);}
        else if(action==BATTLE_ACTION_ABILITY){submit_skill(i,id,target);}
        else if(action==BATTLE_ACTION_DEFEND){set_stance(i);turn(i)->damage_flags.value|=BATTLER_DAMAGE_DEFENDING;stance_until[i]=tick+RT_STATUS_INTERVAL;printf("BOF3_RT_AI_DEFEND actor=%u\n",i);}
        else printf("BOF3_RT_AI_DEFERRED actor=%u native_action=%u (Phase C/E)\n",i,action);
        enemy_ready[i]=tick+(action==BATTLE_ACTION_ATTACK?15u:60u);
    }
}
MOD_HELPER void OnlineRt_ActorBegin(unsigned slot) {
    if(!enabled||slot>=COMBATANT_COUNT||waiting_sounds)return;
    if(reactions[slot].valid && actor(slot)->header.mode==6){current=&reactions[slot];reaction_hp[slot]=slot<3?g_Game.members[slot].chr.hp:ENEMY_COMBATANT(slot).hp;}
    else if(attacks[slot].valid && (actor(slot)->header.mode==4||actor(slot)->header.mode==5||actor(slot)->header.mode==7||actor(slot)->header.mode==8||actor(slot)->header.mode==12))current=&attacks[slot];
    else return;
    take_context(&ambient);apply_context(current);
}
MOD_HELPER int OnlineRt_MarkDamaged(unsigned selector) {
    unsigned slot,i;
    RtNativeContext hit;
    if(!enabled||!current)return 0;
    slot=g_Battle.active_battler;
    if(slot>=COMBATANT_COUNT)return 0;
    if(g_Battle.action_type==BATTLE_ACTION_ATTACK){
        if(current!=&attacks[slot]||selector!=current->state.target_selector)return 0;
        current->release=1;return 1;
    }
    if((g_Battle.action_type!=BATTLE_ACTION_ABILITY&&g_Battle.action_type!=BATTLE_ACTION_ITEM)||current->owner!=skill_owner||
       current->sequence!=skill_sequence)return 0;
    if(!skill_committed)return 1;
    /* Native effect callbacks own the actual marks. The scheduler already
     * committed that cast at its native AP-paid marker; each native target
     * mark still uses the existing per-target reaction and damage rules. */
    hit=*current;take_context(&hit);
    if(selector<COMBATANT_COUNT){
        if(ids[selector]&&(!Battle_SlotIsBlocked(selector)||revival_action(hit.state.action_type,hit.state.action_id)))enqueue_hit(selector,slot,&hit);
    }else if(selector&BATTLE_TARGET_BOTH_SIDES){
        for(i=0;i<COMBATANT_COUNT;++i)if(ids[i]&&!Battle_SlotIsBlocked(i)&&
            ((i<3&&(selector&BATTLE_TARGET_PARTY_SIDE))||(i>=3&&(selector&BATTLE_TARGET_ENEMY_SIDE))))enqueue_hit(i,slot,&hit);
    }
    printf("BOF3_RT_SKILL_MARK tick=%u actor=%u id=%u selector=%u seq=%u\n",tick,slot,hit.state.action_id,selector,skill_sequence);fflush(stdout);
    return 1;
}
static void learn_from_cast(RtNativeContext *c,unsigned source){
    unsigned slot;
    if(source<3||c->state.action_type!=BATTLE_ACTION_ABILITY)return;
    take_context(&ambient);current=c;apply_context(c);
    for(slot=0;slot<3;++slot)if(ids[slot]&&(turn(slot)->damage_flags.value&BATTLER_DAMAGE_EXAMINING)&&turn(slot)->command.target==source){
        int learned;
        HOOK_ONLINE_ITEM_BEGIN(slot);
        learned=OnlineRt_NativeTryLearn(slot);
        HOOK_ONLINE_ITEM_END(slot);
        printf("BOF3_RT_EXAMINE_ATTEMPT tick=%u actor=%u source=%u skill=%u result=%d\n",tick,slot,source,c->state.action_id,learned);
        if(learned){
            printf("BOF3_RT_EXAMINE_RESULT tick=%u actor=%u skill=%u result=%d\n",tick,slot,c->state.action_id,learned);
            /* The original star borrows the mutable effect archive. Use the live HUD notice instead; do not launch a foreign effect during an active cast. */
            if(slot==player_slot){
                if(learned>0){
                    char msg[32]="Learned ";unsigned n=8,i;const volatile u8 *name=g_Abilities[c->state.action_id].name;
                    for(i=0;i<ABILITY_NAME_LENGTH&&n<sizeof(msg)-1&&name[i]&&name[i]!=0xff;++i)
                        if(name[i]>=32&&name[i]<127)msg[n++]=(char)name[i];
                    msg[n]=0;notice_action(msg);
                }else notice_action("Cannot learn");
            }
        }
    }
    take_context(c);apply_context(&ambient);current=0;
}
MOD_HELPER void OnlineRt_ActorEnd(unsigned slot) {
    RtNativeContext *c=current;
    unsigned target;
    if(!enabled||!c||slot>=COMBATANT_COUNT)return;
    if(c!=&attacks[slot]&&c!=&reactions[slot])return;
    take_context(c);apply_context(&ambient);current=0;
    if(c==&attacks[slot]){
        const Bof3RtActor *a=Bof3Rt_Find(&rt,ids[slot]);
        if(c->owns_action && c->owner==skill_owner && c->sequence==skill_sequence &&
           (c->state.flags&BATTLE_STATE_AP_PAID) && !skill_committed && a){
            if(Bof3Rt_Release(&rt,a->id,a->sequence,a->strike)){
                if(c->state.action_type==BATTLE_ACTION_ITEM && (c->state.action_id>>8)==ITEM_CATEGORY_ITEM){
                    int removed,remaining;
                    HOOK_ONLINE_ITEM_BEGIN(slot);
                    removed=Item_Remove(ITEM_CATEGORY_ITEM,(u8)c->state.action_id,1,0);
                    remaining=Item_Count(ITEM_CATEGORY_ITEM,(u8)c->state.action_id,0);
                    HOOK_ONLINE_ITEM_END(slot);
                    if(!removed){
                        printf("BOF3_RT_ITEM_COMMIT_FAILED actor=%u id=%u\n",slot,c->state.action_id);
                        c->valid=0;set_stance(slot);Bof3Rt_Interrupt(&rt,a->id);return;
                    }
                    printf("BOF3_RT_ITEM_SPENT actor=%u id=%u count=%d\n",slot,c->state.action_id,remaining);
                }
                skill_committed=1;
                learn_from_cast(c,slot);
                printf("BOF3_RT_SKILL_COMMIT tick=%u actor=%u id=%u ap=%u\n",tick,slot,c->state.action_id,slot<3?g_Game.members[slot].chr.ap:ENEMY_COMBATANT(slot).ap);fflush(stdout);
            }
        }
        if(c->release && a){
            target=c->state.target_selector;
            if(target<COMBATANT_COUNT&&Bof3Rt_Release(&rt,a->id,a->sequence,a->strike))
                enqueue_hit(target,slot,c);
            c->release=0;
        }
        if(actor(slot)->header.mode!=4&&actor(slot)->header.mode!=5&&actor(slot)->header.mode!=7&&actor(slot)->header.mode!=8&&actor(slot)->header.mode!=12){
            if(a&&!c->owns_action)Bof3Rt_NativeDone(&rt,a->id,a->sequence,a->strike);
            c->valid=0;
        }
    }else { unsigned hp=slot<3?g_Game.members[slot].chr.hp:ENEMY_COMBATANT(slot).hp; if(hp!=reaction_hp[slot]) {printf("BOF3_RT_NATIVE_HIT tick=%u source=%u target=%u hp=%u->%u\n",tick,c->state.active_battler,slot,reaction_hp[slot],hp);fflush(stdout);} if(actor(slot)->header.mode!=6){
            if((c->state.flags&BATTLE_STATE_REPRISAL_PENDING)&&!Battle_SlotIsBlocked(slot)&&c->state.active_battler<COMBATANT_COUNT&&ids[c->state.active_battler])
                reprisal_target[slot]=ids[c->state.active_battler];
            c->valid=0;
        } }
}
MOD_HELPER void OnlineRt_EffectAlloc(unsigned slot) {
    if(!enabled||slot>=BATTLE_EFFECT_COUNT)return;
    memset(&effects[slot],0,sizeof(effects[slot]));
    if(current){
        effects[slot].owner=current->owner;effects[slot].sequence=current->sequence;
        effects[slot].owns_action=current->owns_action;
        take_context(&effects[slot]);effects[slot].release=0;
    }
}
MOD_HELPER int OnlineRt_EffectBegin(unsigned slot) {
    RtNativeContext *c;
    if(!enabled||slot>=BATTLE_EFFECT_COUNT||!effects[slot].valid)return 1;
    c=&effects[slot];
    if(c->owns_action&&c->owner==skill_owner&&c->sequence==skill_sequence){
        /* If the actor was interrupted before paying AP, the allocated effect
         * is abandoned, not allowed to emit a late committed hit. */
        if(!skill_committed&&!attacks[skill_owner].valid){c->valid=0;return 0;}
        if(skill_committed)c->state.flags|=skill_handshake|BATTLE_STATE_AP_PAID;
    }
    current=c;take_context(&ambient);apply_context(current);
    return 1;
}
MOD_HELPER void OnlineRt_EffectEnd(unsigned slot,unsigned live) {
    RtNativeContext *c;
    if(!enabled||slot>=BATTLE_EFFECT_COUNT)return;
    if(current!=&effects[slot]){if(!live)effects[slot].valid=0;return;}
    c=current;take_context(c);apply_context(&ambient);current=0;
    if(c->owns_action&&c->owner==skill_owner&&c->sequence==skill_sequence&&
       attacks[skill_owner].valid&&attacks[skill_owner].sequence==skill_sequence){
        /* AP-paid and effect completion are the two native handshakes shared
         * by the caster and its effect; keep the rest of their state isolated. */
        attacks[skill_owner].state.flags|=c->state.flags&(BATTLE_STATE_EFFECT_PLAYING|BATTLE_STATE_AP_PAID);
        attacks[skill_owner].action_data=c->action_data;
    }
    if(!live)c->valid=0;
}

/* Native 320x240 HUD, drawn with the original panel box, font and primitives.
 * New layout only: no imported PSO graphic or new actor assets. */
static void hud_ascii(int x,int y,int color,const char *text) {
    u8 glyphs[40]; unsigned i,n=(unsigned)strlen(text);
    if(n>sizeof(glyphs))n=sizeof(glyphs);
    for(i=0;i<n;++i) {
        unsigned c=(u8)text[i];
        if(c==' ')c=0xff;else if(c==':')c=0x8f;else if(c=='-')c=0x3d;
        else if(c=='.')c=0x3e;
        glyphs[i]=(u8)c;
    }
    UI_TextDraw((s16)x,(s16)y,color,n,glyphs);
}
static void hud_line(s16 x0,s16 y0,s16 x1,s16 y1,u8 r,u8 g,u8 b) {
    LINE_F2 *prim=GFX_CURSOR(LINE_F2);
    SetLineF2(prim);setRGB0(prim,r,g,b);setXY0(prim,x0,y0);
    prim->x1=x1;prim->y1=y1;
    GFX_AddPrim(GFX_LAYER_UI,sizeof(LINE_F2));
}
/* Original small-scale BOF3-style artwork. These UI tiles are authored
 * here (no borrowed PSO UI/sprite assets) and rendered in native 320x240. */
static void hud_tile(int x,int y,int w,int h,u8 r,u8 g,u8 b){
    TILE *prim=GFX_CURSOR(TILE);
    if(w<=0||h<=0)return;
    SetTile(prim);setXY0(prim,(s16)x,(s16)y);setWH(prim,(s16)w,(s16)h);setRGB0(prim,r,g,b);
    GFX_AddPrim(GFX_LAYER_UI,sizeof(TILE));
}
static const u8 hud_glyph[45][7] = {
    {14,17,17,31,17,17,17}, /* A */
    {30,17,17,30,17,17,30}, /* B */
    {14,17,16,16,16,17,14}, /* C */
    {30,17,17,17,17,17,30}, /* D */
    {31,16,16,30,16,16,31}, /* E */
    {31,16,16,30,16,16,16}, /* F */
    {14,17,16,23,17,17,15}, /* G */
    {17,17,17,31,17,17,17}, /* H */
    {14,4,4,4,4,4,14}, /* I */
    {7,2,2,2,18,18,12}, /* J */
    {17,18,20,24,20,18,17}, /* K */
    {16,16,16,16,16,16,31}, /* L */
    {17,27,21,21,17,17,17}, /* M */
    {17,25,21,19,17,17,17}, /* N */
    {14,17,17,17,17,17,14}, /* O */
    {30,17,17,30,16,16,16}, /* P */
    {14,17,17,17,21,18,13}, /* Q */
    {30,17,17,30,20,18,17}, /* R */
    {15,16,16,14,1,1,30}, /* S */
    {31,4,4,4,4,4,4}, /* T */
    {17,17,17,17,17,17,14}, /* U */
    {17,17,17,17,17,10,4}, /* V */
    {17,17,17,21,21,27,17}, /* W */
    {17,17,10,4,10,17,17}, /* X */
    {17,17,10,4,4,4,4}, /* Y */
    {31,1,2,4,8,16,31}, /* Z */
    {14,17,19,21,25,17,14}, /* 0 */
    {4,12,4,4,4,4,14}, /* 1 */
    {14,17,1,2,4,8,31}, /* 2 */
    {30,1,1,14,1,1,30}, /* 3 */
    {2,6,10,18,31,2,2}, /* 4 */
    {31,16,16,30,1,1,30}, /* 5 */
    {14,16,16,30,17,17,14}, /* 6 */
    {31,1,2,4,8,8,8}, /* 7 */
    {14,17,17,14,17,17,14}, /* 8 */
    {14,17,17,15,1,1,14}, /* 9 */
    {1,1,2,4,8,16,16}, /* / */
    {0,0,0,0,0,4,4}, /* . */
    {0,4,4,0,4,4,0}, /* : */
    {0,0,0,31,0,0,0}, /* - */
    {2,4,8,8,8,4,2}, /* ( */
    {8,4,2,2,2,4,8}, /* ) */
    {14,17,1,6,4,0,4}, /* ? */
    {4,4,4,4,4,0,4}, /* ! */
    {4,4,0,0,0,0,0}, /* ' */
};
static const char hud_symbols[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789/.:-()?!'";
static void hud_print(int x,int y,const u8 *str,unsigned count,unsigned tracking,unsigned dim){
    unsigned i,row;
    for(i=0;i<count&&str[i];++i){
        unsigned c=str[i];const char *symbol;
        if(c==0xff||c==' '){x+=(int)tracking;continue;}
        if(c>='a'&&c<='z')c-=32;
        symbol=strchr(hud_symbols,(int)c);
        if(!symbol)symbol=strchr(hud_symbols,'?');
        if(symbol)for(row=0;row<7;++row){
            unsigned bits=hud_glyph[symbol-hud_symbols][row],col=0;
            while(col<5){
                unsigned start=col;
                if(!(bits&(16u>>col))){++col;continue;}
                do{++col;}while(col<5&&(bits&(16u>>col)));
                hud_tile(x+(int)start,y+(int)row,(int)(col-start),1,dim?137:239,dim?128:222,dim?99:174);
            }
        }
        x+=(int)tracking;
    }
}
static void hud_word(int x,int y,const char *str,unsigned dim){hud_print(x,y,(const u8*)str,(unsigned)strlen(str),6,dim);}
static void hud_compact(int x,int y,const char *str,unsigned dim){hud_print(x,y,(const u8*)str,(unsigned)strlen(str),5,dim);}
static void hud_value(int x,int y,unsigned now,unsigned max){
    char buf[24];snprintf(buf,sizeof(buf),"%u/%u",now,max);hud_word(x,y,buf,0);
}
static void hud_print_name(unsigned slot,int x,int y){
    if(slot<3)hud_print(x,y,g_Game.members[slot].chr.name,CHARACTER_NAME_LENGTH,6,0);
    else hud_print(x,y,ENEMY_COMBATANT(slot).name,ENEMY_NAME_LENGTH,6,0);
}
static void hud_panel(int x,int y,int w,int h){
    int r=x+w-1,b=y+h-1;
    hud_tile(x+3,y,w-6,h,42,37,26);
    hud_tile(x,y+3,w,h-6,42,37,26);
    hud_line(x+3,y,r-3,y,199,175,111);hud_line(x+3,b,r-3,b,146,119,65);
    hud_line(x,y+3,x,b-3,199,175,111);hud_line(r,y+3,r,b-3,146,119,65);
    hud_line(x,y+3,x+3,y,219,192,120);hud_line(r-3,y,r,y+3,219,192,120);
    hud_line(x,b-3,x+3,b,146,119,65);hud_line(r-3,b,r,b-3,146,119,65);
    hud_line(x+3,y+1,r-3,y+1,84,73,47);hud_line(x+1,y+3,x+1,b-3,84,73,47);
}
static void hud_gauge(int x,int y,int width,unsigned now,unsigned max,unsigned ap){
    int fill=max?(int)((uint32_t)(width-2)*now/max):0;
    if(fill>width-2)fill=width-2;
    hud_tile(x,y,width,6,117,100,61);hud_tile(x+1,y+1,width-2,4,19,18,17);
    if(fill>0){
        hud_tile(x+1,y+1,fill,4,ap?28:19,ap?80:141,ap?210:25);
        hud_tile(x+1,y+1,fill,1,ap?107:88,ap?185:226,ap?255:79);
        hud_tile(x+1,y+4,fill,1,ap?18:13,ap?46:93,ap?143:17);
    }
}
static void hud_face(int x,int y,unsigned i){
    if(i==0){
        hud_line(x,y,x+5,y+5,108,164,249);hud_line(x+5,y,x,y+5,108,164,249);
    }else if(i==1){
        hud_line(x,y,x+5,y,241,120,194);hud_line(x,y,x,y+5,241,120,194);
        hud_line(x+5,y,x+5,y+5,241,120,194);hud_line(x,y+5,x+5,y+5,241,120,194);
    }else{
        hud_line(x+3,y-1,x,y+5,96,225,103);hud_line(x+3,y-1,x+6,y+5,96,225,103);
        hud_line(x,y+5,x+6,y+5,96,225,103);
    }
}
static void hud_icon(int x,int y,uint32_t key){
    static const char *const sword[10]={"......ab..",".....abc..","....abc...","...abc....","..abc.....",".abc..d...","..c..dd...","..eddd....",".ee.d.....","ef........"};
    static const char *const flask[10]={"...dd.....","..deed....","...aa.....","...aa.....","..aaaa....",".abbbba...",".abggba...",".agggga...","..agga....","...aaa...."};
    static const char *const flame[10]={".....d....","....de....","....ded...","...deed...",".d.deedd..",".ddeeed...","ddeeeed...","deeffed...",".deeed....","..ddd....."};
    static const char *const magic[10]={"....a.....","....ab....","...abc....","..abcba...",".abcccba..","..abcba...","...abc....","....a.....","...f.f....",".........."};
    static const u8 colors[7][3]={{231,224,181},{157,191,235},{84,111,178},{166,101,31},{238,182,62},{255,238,135},{59,205,68}};
    const char *const *icon=magic;unsigned id=key&0xffffu,row,col;
    if(key==BOF3_RT_ATTACK)icon=sword;
    else if((key&0xffff0000u)==0x20000u||((key&0xffff0000u)==0x10000u&&OnlineRt_NativeRecoveryKind(BATTLE_ACTION_ABILITY,id)))icon=flask;
    else if((key&0xffff0000u)==0x10000u&&id<ABILITY_COUNT&&(g_Abilities[id].element&ELEM_FIRE))icon=flame;
    for(row=0;row<10;++row)for(col=0;col<10;){
        unsigned start=col;char c=icon[row][col++];
        while(col<10&&icon[row][col]==c)++col;
        if(c>='a'&&c<='g')hud_tile(x+(int)start,y+(int)row,(int)(col-start),1,colors[c-'a'][0],colors[c-'a'][1],colors[c-'a'][2]);
    }
}
static void hud_pip(int x,int y,int lit,int link){
    u8 r=lit?245:132,g=lit?(link?236:184):104,b=lit?68:56;
    hud_tile(x+1,y,3,5,r,g,b);hud_tile(x,y+1,5,3,r,g,b);
    if(!lit)hud_tile(x+1,y+1,3,3,42,37,26);
    else hud_tile(x+1,y+1,2,1,255,245,148);
}
static void hud_numbers(int x,int y,unsigned now,unsigned max) {
    char s[24];snprintf(s,sizeof(s),"%u/%u",now,max);UI_TextDrawGlyphString((s16)x,(s16)y,UI_TEXT_NORMAL,(const u8*)s);
}
static void hud_name(unsigned slot,int x,int y) {
    if(slot<3)UI_TextDrawString((s16)x,(s16)y,UI_TEXT_NORMAL,CHARACTER_NAME_LENGTH,g_Game.members[slot].chr.name);
    else UI_TextDrawString((s16)x,(s16)y,UI_TEXT_NORMAL,ENEMY_NAME_LENGTH,ENEMY_COMBATANT(slot).name);
}
static void hud_target_marker(unsigned slot) {
    PartyMember *p=actor(slot);
    int x=p->screen_x.value,y=p->screen_y.value;
    if(slot<3) {x+=g_BattlePanelOffsets[p->chr.character_id][p->facing].x;y+=g_BattlePanelOffsets[p->chr.character_id][p->facing].y;}
    else{x+=ENEMY_COMBATANT(slot).panel_offset_x;y+=ENEMY_COMBATANT(slot).panel_offset_y;}
    y-=8;
    if(x<6||x>313||y<5||y>228)return;
    { int j; for(j=0;j<6;++j){
        int half=(5-j);
        hud_line(x-half,y-6+j,x+half,y-6+j,47,34,10);
        if(half>0)hud_line(x-half+1,y-6+j,x+half-1,y-6+j,255,221,44);
    }}
}
static const u8 *action_name(uint32_t key){
    unsigned id=key&0xffffu;
    if((key&0xffff0000u)==0x10000u&&id<ABILITY_COUNT)return (const u8*)g_Abilities[id].name;
    if((key&0xffff0000u)==0x20000u&&(id&255u)<item_category_count(id>>8))return (const u8*)Item_GetRecord(id>>8,id&255u);
    return 0;
}
static void hud_action_name(int x,int y,int palette,uint32_t key,unsigned length){
    const u8 *name=action_name(key);
    if(key>=BOF3_RT_ATTACK&&key<=BOF3_RT_REPRISAL)hud_ascii(x,y,palette,command_names[key]);
    else if(name){
        /* Use the last meaningful native item word when a narrow shortcut
         * cannot fit the entire label, e.g. Healing Herb -> Herb. */
        if(length<=6&&(key&0xffff0000u)==0x20000u){
            unsigned end=ITEM_NAME_LENGTH,start;
            while(end&&(name[end-1]==0||name[end-1]==0xff||name[end-1]==' '))--end;
            start=end;
            while(start&&name[start-1]!=0xff&&name[start-1]!=' '&&name[start-1]!=0)--start;
            if(end>start&&end-start<=length){name+=start;length=end-start;}
        }
        UI_TextDrawString((s16)x,(s16)y,palette,(u8)length,name);
    }
    else hud_ascii(x,y,palette,"Empty");
}
static unsigned action_quantity(uint32_t key){
    unsigned id=key&0xffffu;
    if((key&0xffff0000u)==0x10000u&&id<ABILITY_COUNT)return Char_AbilityGetCost((u8)player_slot,(u8)id,field_mapping?0:1);
    if((key&0xffff0000u)==0x20000u&&(id&255u)<item_category_count(id>>8)){
        unsigned count;HOOK_ONLINE_ITEM_BEGIN(player_slot);count=Item_Count((u8)(id>>8),id&255u,0);HOOK_ONLINE_ITEM_END(player_slot);return count;
    }
    return 0;
}
static const char *action_scope(uint32_t key){
    unsigned id=key&0xffffu,flags;
    if(key==BOF3_RT_ATTACK)return "Enemy";
    if((key&0xffff0000u)==0x10000u&&id<ABILITY_COUNT){
        flags=g_Abilities[id].targeting_flags;
        if(revival_action(BATTLE_ACTION_ABILITY,id))return "Defeated ally";
        if(flags&ABILITY_TARGET_FLAG_ALL)return flags&ABILITY_TARGET_FLAG_BOTH_SIDES?"All selected":flags&ABILITY_TARGET_FLAG_OPPONENT?"All enemies":"All allies";
        if(!(flags&ABILITY_TARGET_FLAG_SELECT))return "Self";
        if(OnlineRt_NativeRecoveryKind(BATTLE_ACTION_ABILITY,id)==1)return "Ally or self";
        return flags&ABILITY_TARGET_FLAG_BOTH_SIDES?"Ally or enemy":flags&ABILITY_TARGET_FLAG_OPPONENT?"Enemy":"Ally or self";
    }
    if((key&0xffff0000u)==0x20000u)return revival_action(BATTLE_ACTION_ITEM,id)?"Defeated ally":OnlineRt_NativeRecoveryKind(BATTLE_ACTION_ITEM,id)==1?"Ally or self":Item_GetFlags(id>>8,id&255u)&ITEM_TARGET_ENEMY_DEFAULT?"Enemy":"Ally or self";
    return "";
}
static void hud_native_description(uint32_t key,int x,int y) {
    unsigned id=key&0xffffu,n=0,row=0,i=0;
    u8 line[21];const u8 *text=0;
    if((key&0xffff0000u)==0x10000u&&id<ABILITY_COUNT)
        text=UI_MessageGetText(g_Abilities[id].description);
    else if((key&0xffff0000u)==0x20000u&&(id&255u)<item_category_count(id>>8))
        text=UI_MessageGetText(Item_GetDescription(id>>8,id&255u)&HALF_MASK);
    if(!text)return;
    while(i<80&&row<2&&text[i]!=STRING_END){
        u8 c=text[i++];
        if(c==STRING_COLOR||c==STRING_NUM||c==STRING_VAR){if(text[i]!=STRING_END)++i;continue;}
        if(c==STRING_NOCOLOR)continue;
        if(c==STRING_NEWLINE||n==20){
            if(n)UI_TextDraw((s16)x,(s16)(y+row*10),UI_TEXT_NORMAL,n,line);
            n=0;++row;if(row>=2)break;
            if(c==STRING_NEWLINE)continue;
        }
        line[n++]=c;
    }
    if(row<2&&n)UI_TextDraw((s16)x,(s16)(y+row*10),UI_TEXT_NORMAL,n,line);
}
static void draw_live_menu(void){
    unsigned j,first,count,palette;uint32_t key;
    const char *const root_names[]={"Attack","Spells and skills","Items","Defend","Examine","Escape"};
    const char *const ability_names[]={"Healing","Assist","Attack","Skill"};
    const char *const item_names[]={"Items","Weapons","Armor","Accessories"};
    char details[32];
    if(!menu_mode)return;
    hud_panel(142,49,170,138);
    if(menu_mode==RT_MENU_ASSIGN){
        hud_ascii(149,53,UI_TEXT_NORMAL,"Assign shortcut");
        hud_action_name(149,67,UI_TEXT_NORMAL,menu_assignment,12);
        snprintf(details,sizeof(details),"L1 BANK %u",shortcuts.bank+1);hud_ascii(149,81,UI_TEXT_NORMAL,details);
        hud_ascii(149,98,UI_TEXT_NORMAL,"Cross");hud_action_name(221,98,UI_TEXT_NORMAL,shortcuts.action[shortcuts.bank][0],10);
        hud_ascii(149,111,UI_TEXT_NORMAL,"Square");hud_action_name(221,111,UI_TEXT_NORMAL,shortcuts.action[shortcuts.bank][1],10);
        hud_ascii(149,124,UI_TEXT_NORMAL,"Triangle");hud_action_name(221,124,UI_TEXT_NORMAL,shortcuts.action[shortcuts.bank][2],10);
        hud_ascii(149,153,UI_TEXT_DIM,menu_message[0]?menu_message:"Press destination");
        hud_ascii(149,168,UI_TEXT_DIM,"Circle: Back");return;
    }
    menu_refresh();
    if(menu_mode==RT_MENU_COMMANDS){
        hud_ascii(149,53,UI_TEXT_NORMAL,field_mapping?"Combat mapping":"Battle command");
        for(j=0;j<menu_count;++j){
            int y=field_mapping?64+j*12:70+j*14;
            hud_ascii(157,y,UI_TEXT_NORMAL,j==6?(shortcuts.legacy_turns?"Style: Native turns":"Style: Real time"):root_names[j]);
            if(menu_index==j)UI_CursorDraw(146,y,0);
        }
        hud_ascii(149,153,UI_TEXT_DIM,field_mapping?"Cross: Select":"Cross: Select");
        hud_ascii(149,168,UI_TEXT_DIM,"Square: Assign");
        if(menu_message[0])hud_ascii(149,178,UI_TEXT_DIM,menu_message);return;
    }
    hud_ascii(149,53,UI_TEXT_NORMAL,menu_mode==RT_MENU_ABILITIES?ability_names[menu_tab]:item_names[menu_tab]);
    hud_ascii(251,53,UI_TEXT_DIM,"L/R Tab");
    if(!menu_count){hud_ascii(149,76,UI_TEXT_DIM,"No usable actions");hud_ascii(149,168,UI_TEXT_DIM,"Circle: Back");return;}
    first=menu_index>=5?menu_index-4:0;
    count=menu_count-first;if(count>5)count=5;
    for(j=0;j<count;++j){
        key=menu_entries[first+j];
        palette=UI_TEXT_NORMAL;
        if(!field_mapping&&menu_mode==RT_MENU_ABILITIES&&action_quantity(key)>g_Game.members[player_slot].chr.ap)palette=UI_TEXT_DIM;
        hud_action_name(157,67+11*j,palette,key,12);
        snprintf(details,sizeof(details),menu_mode==RT_MENU_ABILITIES?"AP %u":"x%u",action_quantity(key));
        hud_ascii(266,67+11*j,palette,details);
        if(first+j==menu_index)UI_CursorDraw(146,67+11*j,0);
    }
    key=menu_entries[menu_index];hud_native_description(key,149,123);hud_ascii(149,147,UI_TEXT_DIM,action_scope(key));
    hud_ascii(149,160,UI_TEXT_NORMAL,field_mapping?"Cross: Assign":"X: Use");
    if(!field_mapping)hud_ascii(230,160,UI_TEXT_NORMAL,"Sq: Assign");
    if(menu_message[0])hud_ascii(149,174,UI_TEXT_DIM,menu_message);
    else hud_ascii(149,174,UI_TEXT_DIM,"Circle: Back");
}
MOD_HELPER void OnlineRt_DrawHud(void){
    unsigned i,hp,maxhp,sy=37;
    const Character *p;
    const Bof3RtActor *a;
    char s[32];
    if(!enabled||waiting_sounds||!ids[player_slot])return;
    p=&g_Game.members[player_slot].chr;
    /* Match the approved composition: local HP/AP upper left, compact
     * ally cards below, focused target lower left, staggered action rows
     * lower right, and two separate controller footer buttons. */
    hud_panel(6,5,108,30);
    hud_print_name(player_slot,11,7);hud_line(9,15,110,15,107,90,53);
    hud_word(11,17,"HP",0);hud_value(27,17,p->hp,p->stats.max_hp);hud_gauge(72,17,37,p->hp,p->stats.max_hp,0);
    hud_word(11,25,"AP",0);hud_value(27,25,p->ap,p->stats.max_ap);hud_gauge(72,25,37,p->ap,p->stats.max_ap,1);
    for(i=0;i<3;++i)if(ids[i]&&i!=player_slot){
        const Character *q=&g_Game.members[i].chr;
        hud_panel(6,sy,79,28);
        hud_print_name(i,11,sy+3);hud_compact(50,sy+3,"(ALLY)",0);
        hud_line(9,sy+11,81,sy+11,107,90,53);
        hud_word(11,sy+13,"HP",0);hud_gauge(29,sy+13,50,q->hp,q->stats.max_hp,0);
        hud_word(11,sy+21,"AP",0);hud_gauge(29,sy+21,50,q->ap,q->stats.max_ap,1);sy+=31;
    }
    if(focus_slot<COMBATANT_COUNT&&ids[focus_slot]){
        hp=focus_slot<3?g_Game.members[focus_slot].chr.hp:ENEMY_COMBATANT(focus_slot).hp;
        maxhp=stats(focus_slot).max_hp;
        if(focus_slot<3||hp){
            hud_panel(6,205,108,24);hud_print_name(focus_slot,11,208);
            hud_line(9,216,110,216,107,90,53);
            hud_word(11,218,"HP",0);hud_value(27,218,hp,maxhp);
            hud_gauge(72,218,37,hp,maxhp,0);hud_target_marker(focus_slot);
        }
    }
    a=Bof3Rt_Find(&rt,ids[player_slot]);
    for(i=0;i<3;++i){
        int y=202-19*(int)i,w=i==1?103:i==0?87:70,x;
        uint32_t key=Bof3RtShortcuts_Get(&shortcuts,i);
        unsigned remain=key?Bof3Rt_CooldownRemaining(&rt,ids[player_slot],key):0;
        unsigned quantity=key?action_quantity(key):0;
        int palette=UI_TEXT_NORMAL;
        if(i==2&&key&&key!=BOF3_RT_ATTACK)w=81;
        if(remain)w=107;
        x=312-w;
        hud_panel(x,y,w,17);
        hud_face(x+5,y+5,i);
        if(key)hud_icon(x+14,y+3,key);
        if(key==BOF3_RT_ATTACK){
            unsigned j;
            hud_word(x+27,y+5,"ATTACK",0);
            for(j=0;j<3;++j){
                int active=a&&a->action==key&&a->state!=RT_READY;
                hud_pip(x+w-19+j*6,y+6,active&&a->strike>j,active&&a->committed&&tick>=a->link_open&&tick<=a->link_close);
            }
        }else if(key>=BOF3_RT_DEFEND&&key<=BOF3_RT_ESCAPE){
            hud_word(x+27,y+5,command_names[key],0);
        }else if(key){
            if(remain||((key&0xffff0000u)==0x10000u&&quantity>p->ap)||((key&0xffff0000u)==0x20000u&&!quantity))palette=UI_TEXT_DIM;
            {const u8 *name=action_name(key);unsigned n=(unsigned)((w-29)/6);
                if(name)hud_print(x+27,y+1,name,n,6,palette==UI_TEXT_DIM);
            }
            snprintf(s,sizeof(s),(key&0xffff0000u)==0x10000u?"AP %u":"x%u",quantity);
            hud_word(x+27,y+9,s,palette==UI_TEXT_DIM);
            if(a&&a->action==key&&a->state==RT_STARTUP&&w>=80)
                hud_compact(x+w-23,y+9,skill_waiting[player_slot]?"WAIT":"CAST",0);
        }else hud_word(x+27,y+5,"EMPTY",1);
        if(remain){
            unsigned total=key==BOF3_RT_ATTACK?attack_timing(player_slot).cooldown:
              (key&0xffff0000u)==0x10000u?90+quantity*10:90;
            int gx=x+w-38,gy=y+9,fill=total>remain?(int)((total-remain)*35u/total):0;
            hud_tile(gx,gy,35,7,117,100,61);hud_tile(gx+1,gy+1,33,5,19,18,17);
            if(fill>0)hud_tile(gx+1,gy+1,fill>33?33:fill,5,173,118,42);
            snprintf(s,sizeof(s),"%u.%uS",remain/30,(remain%30)/3);hud_compact(gx+7,gy,s,0);
        }
    }
    hud_panel(196,223,66,12);hud_panel(266,223,46,12);
    snprintf(s,sizeof(s),"L1 BANK %u/2",shortcuts.bank+1);hud_compact(201,225,s,0);
    hud_compact(271,225,"R1 MENU",0);
    if(hud_notice[0]&&tick<hud_notice_until&&!menu_mode)hud_compact(207,150,hud_notice,1);
    draw_live_menu();
}

/* ONLINE field MENU owns input normally. Its root exposes Combat Mapping as
 * an explicit R1 submenu. This uses the same lists and bank assignment logic,
 * but no action can be executed and no inventory/AP is changed. */
int OnlineRt_FieldMappingAllowed(void);
MOD_HELPER int OnlineRt_FieldMapMenu(void){
    Bof3RtCandidate candidates[COMBATANT_COUNT];
    if(!OnlineRt_FieldMappingAllowed()||!Bof3RtProfile_HasAccount()){field_mapping=field_hint=0;return 0;}
    field_hint=1;
    if(!field_mapping){
        if(!(g_PadStates[0].pressed&PADR1))return 0;
        if(g_SaveData.party.order[PARTY_ORDER_FIELD][0]==GAME_NONE)return 0;
        player_slot=0;profile_character=g_SaveData.party.order[PARTY_ORDER_FIELD][0];
        Bof3RtProfile_Load(profile_character,&shortcuts);
        menu_mode=RT_MENU_COMMANDS;menu_tab=menu_index=0;menu_message[0]=0;field_mapping=1;
        menu_sound(3);printf("BOF3_RT_FIELD_MAPPING_OPEN char=%u\n",profile_character);fflush(stdout);return 1;
    }
    memset(candidates,0,sizeof(candidates));
    menu_control(g_PadStates[0].pressed,candidates);
    if(!menu_mode)field_mapping=0;
    return 1;
}
MOD_HELPER void OnlineRt_DrawFieldMapping(void){
    if(!field_hint)return;
    if(field_mapping)draw_live_menu();
    else {UI_WindowDrawPanelBox(87,211,146,13);hud_ascii(94,214,UI_TEXT_NORMAL,"R1 Combat Mapping");}
    field_hint=0;
}
