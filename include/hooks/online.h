#ifndef HOOKS_ONLINE_H
#define HOOKS_ONLINE_H

#include "platform/config.h"

enum OnlineBattleRandomEvent {
    ONLINE_BATTLE_RANDOM_ACTION,
    ONLINE_BATTLE_RANDOM_CRITICAL,
    ONLINE_BATTLE_RANDOM_DAMAGE,
    ONLINE_BATTLE_RANDOM_EVENT_COUNT
};

#ifdef BOF3_GODOT_ONLINE
  #if MATCHING
    #error "Godot ONLINE hooks require a native build"
  #endif

int Online_MenuPick(void);
int Online_MenuEnd(void);
enum OnlineSetupStage { SETUP_NONE, SETUP_SELECT, SETUP_NAME, SETUP_CONFIG, SETUP_CONNECT, SETUP_RETRY };
int Online_SetupStage(void);
int Online_SetupCharacter(void);
void Online_SetupChoose(int character, int stage);
void Online_SetupInput(void);
void Online_SetupPreviewLoad(int loading);
int Online_SetupPreviewSprite(int character);
void Online_SetupAuditCue(u16 se_id);
int Online_ConfigComplete(void);
int Online_DrawMenu(int prompt);
int Online_InField(void);
void Online_FieldRequest(void);
int Online_SelectSpawn(u32* x, u32* y, u8* facing);
int Online_ForceCarrierReload(u16 physical);
int Online_BlankActive(void);
void Online_SourceEffectReceipt(const u8* record);
int Online_CameraTarget(s32* x,s32* y,int init);
int Online_CameraHeight(s16* height);
void Online_CameraReceipt(void);
int Online_BlankEncounterRate(s32 x,s32 y);
int Online_BlankEncounterChanged(s32 rate);
int Online_BlankMusic(s32 area);
int Online_BlankLink(s32 x,s32 y);
int Online_CheckSpawn(u32* x, u32* y, u8 facing);
int Online_SpawnFailed(void);
int Online_ResetRequested(void);
void Online_Frontend(void);
void Online_FieldFrame(void);
void Online_FieldMutation(void);
void Online_BeforeField(void);
void Online_DebugTravelBoundary(void);
int Online_DebugScenarioEntry(void);
void Online_LoadingFrame(void);
int Online_EncountersBlocked(void);
struct BattleEffect;
int Online_BattleDispatch(struct BattleEffect* effects);
int OnlineRt_Active(void);
int OnlineRt_HideNativeHud(void);
int OnlineRt_TryBegin(int host_selected);
int OnlineRt_LegacyTurnsRequested(void);
int OnlineRt_CanSnapshot(void);
void OnlineRt_SetBoundaryRequested(int pending);
unsigned OnlineRt_ExportState(u32 *words,unsigned capacity);
int OnlineRt_ImportState(const u32 *words,unsigned count,unsigned local_slot);
int OnlineRt_AddParticipant(unsigned slot);
int OnlineRt_RemoveParticipant(unsigned slot);
void OnlineRt_Frame(void);
void OnlineRt_Reset(void);
void OnlineRt_ActorBegin(unsigned slot);
void OnlineRt_ActorEnd(unsigned slot);
int OnlineRt_MarkDamaged(unsigned target);
void OnlineRt_EffectAlloc(unsigned slot);
int OnlineRt_EffectBegin(unsigned slot);
void OnlineRt_EffectEnd(unsigned slot,unsigned live);
void OnlineRt_DrawHud(void);
int OnlineRt_FieldMapMenu(void);
void OnlineRt_DrawFieldMapping(void);
int Online_BattlePadBegin(struct BattleEffect* effects);
int Online_BattleHoldPresentation(void);
void Online_BattlePadEnd(void);
void Online_BattleSeedEvent(enum OnlineBattleRandomEvent event);
int Online_BattleEmiReady(int ready);
int Online_BattleCanDispatch(int ready);
int Online_BattleVoiceWait(void);
void Online_BattleTrace(const char* label, int detail, int mode, int step);
void Online_AreaCopyReceipt(void);
int Online_BorrowedFloor(s32 column, s32 row, void* prim,s32* flags);
int Online_BorrowedWall(s32 column,s32 row,s32 side,void* prim,s32* word);
int Online_BorrowedQuad(const u32* word, void* prim);
int Online_BorrowedPlant(const u32* word, void* prim);
void Online_OverrideAreaExit(int row,int choice);
void Online_SetupStreamBegin(const u8* script);
void Online_SetupStreamEnd(void);
u8* Online_OverrideSetupRecord(u8* script,u8* scratch);
void Online_SetupRecordDone(const u8* original,const u8* actual,int slot);
int Online_CustomSolidAt(s32 x,s32 y);
int Online_CustomReachBlocked(s32 x,s32 y,s32 reach);
int Online_CustomStepBlocked(s32 x0,s32 y0,s32 x1,s32 y1);
void Online_ApplyBattleGenes(int slot);
int Online_BattleRestoreField(void);
int Online_BattleDefeat(void);
int Online_BattleRewardOwner(void);
int Online_BattleUsedGuest(void);
int Online_BattleSoundSection(int section);
int Online_BattleRecordSlot(int battler, int fallback);
int Online_BattleGrowthSlot(int record);
void Online_BattleRestoreSave(void);
void Online_ItemOwnerBegin(int slot);
void Online_ItemOwnerEnd(int slot);
void Online_BattleReturn(void);
void Online_DrawFieldSprite(void);

  #define HOOK_ONLINE_PICK()              Online_MenuPick()
  #define HOOK_ONLINE_MENU_END()          Online_MenuEnd()
  #define HOOK_ONLINE_DRAW_MENU(prompt)   Online_DrawMenu(prompt)
  #define HOOK_ONLINE_ACTIVE()            Online_InField()
  #define HOOK_ONLINE_FIELD_REQUEST()     Online_FieldRequest()
  #define HOOK_ONLINE_SELECT_SPAWN(x, y, f)  Online_SelectSpawn(x, y, f)
  #define HOOK_ONLINE_BLANK_ACTIVE() Online_BlankActive()
  #define HOOK_ONLINE_SOURCE_EFFECT(record) Online_SourceEffectReceipt(record)
  #define HOOK_ONLINE_FORCE_CARRIER_RELOAD(area) Online_ForceCarrierReload(area)
  #define HOOK_ONLINE_CHECK_SPAWN(x, y, f) Online_CheckSpawn(x, y, f)
  #define HOOK_ONLINE_SPAWN_FAILED()      Online_SpawnFailed()
  #define HOOK_ONLINE_RESET()             Online_ResetRequested()
  #define HOOK_ONLINE_FRONTEND()          Online_Frontend()
  #define HOOK_ONLINE_FIELD_FRAME()       Online_FieldFrame()
  #define HOOK_ONLINE_FIELD_MUTATION() Online_FieldMutation()
  #define HOOK_ONLINE_BEFORE_FIELD()      Online_BeforeField()
  #define HOOK_ONLINE_DEBUG_TRAVEL_BOUNDARY() Online_DebugTravelBoundary()
  #define HOOK_ONLINE_DEBUG_SCENARIO_ENTRY() Online_DebugScenarioEntry()
  #define HOOK_ONLINE_LOADING_FRAME()     Online_LoadingFrame()
  #define HOOK_ONLINE_ENCOUNTERS_BLOCKED() Online_EncountersBlocked()
  #define HOOK_ONLINE_RT_DRAW_HUD() OnlineRt_DrawHud()
  #define HOOK_ONLINE_RT_FIELD_MENU() OnlineRt_FieldMapMenu()
  #define HOOK_ONLINE_RT_DRAW_FIELD_MAPPING() OnlineRt_DrawFieldMapping()
  #define HOOK_ONLINE_RT_ACTOR_BEGIN(slot) OnlineRt_ActorBegin(slot)
  #define HOOK_ONLINE_RT_ACTOR_END(slot) OnlineRt_ActorEnd(slot)
  #define HOOK_ONLINE_RT_MARK_DAMAGED(target) OnlineRt_MarkDamaged(target)
  #define HOOK_ONLINE_RT_EFFECT_ALLOC(slot) OnlineRt_EffectAlloc(slot)
  #define HOOK_ONLINE_RT_EFFECT_BEGIN(slot) OnlineRt_EffectBegin(slot)
  #define HOOK_ONLINE_RT_EFFECT_END(slot,live) OnlineRt_EffectEnd(slot,live)
  #define HOOK_ONLINE_BATTLE_DISPATCH(effects) Online_BattleDispatch(effects)
  #define HOOK_ONLINE_BATTLE_PAD_BEGIN(effects)   Online_BattlePadBegin(effects)
  #define HOOK_ONLINE_HOLD_PRESENTATION()  Online_BattleHoldPresentation()
  #define HOOK_ONLINE_BATTLE_PAD_END()     Online_BattlePadEnd()
  #define HOOK_ONLINE_BATTLE_SEED_EVENT(event) Online_BattleSeedEvent(event)
  #define HOOK_ONLINE_BATTLE_EMI_READY(ready) Online_BattleEmiReady(ready)
  #define HOOK_ONLINE_BATTLE_CAN_DISPATCH(ready) Online_BattleCanDispatch(ready)
  #define HOOK_ONLINE_BATTLE_VOICE_WAIT() Online_BattleVoiceWait()
  #define HOOK_ONLINE_BATTLE_GENES(slot)   Online_ApplyBattleGenes(slot)
  #define HOOK_ONLINE_BATTLE_RESTORE_FIELD() Online_BattleRestoreField()
  #define HOOK_ONLINE_BATTLE_DEFEAT()     Online_BattleDefeat()
  #define HOOK_ONLINE_REWARD_OWNER() Online_BattleRewardOwner()
  #define HOOK_ONLINE_RESTORE_SAVE()      Online_BattleRestoreSave()
  #define HOOK_ONLINE_ITEM_BEGIN(slot) Online_ItemOwnerBegin(slot)
  #define HOOK_ONLINE_ITEM_END(slot) Online_ItemOwnerEnd(slot)
  #define HOOK_ONLINE_BATTLE_USED_GUEST() Online_BattleUsedGuest()
  #define HOOK_ONLINE_SOUND_SECTION(section) Online_BattleSoundSection(section)
  #define HOOK_ONLINE_RECORD_SLOT(battler, fallback) Online_BattleRecordSlot(battler, fallback)
  #define HOOK_ONLINE_GROWTH_SLOT(record) Online_BattleGrowthSlot(record)
  #define HOOK_ONLINE_BATTLE_RETURN()     Online_BattleReturn()
  #define HOOK_ONLINE_DRAW_FIELD_SPRITE() Online_DrawFieldSprite()
#else
  #define HOOK_ONLINE_PICK()              0
  #define HOOK_ONLINE_MENU_END()          0
  #define HOOK_ONLINE_DRAW_MENU(prompt)   0
  #define HOOK_ONLINE_ACTIVE()            0
  #define HOOK_ONLINE_FIELD_REQUEST()     ((void)0)
  #define HOOK_ONLINE_SELECT_SPAWN(x, y, f)  1
  #define HOOK_ONLINE_BLANK_ACTIVE() 0
  #define HOOK_ONLINE_SOURCE_EFFECT(record) ((void)0)
  #define HOOK_ONLINE_FORCE_CARRIER_RELOAD(area) 0
  #define HOOK_ONLINE_CHECK_SPAWN(x, y, f) 1
  #define HOOK_ONLINE_SPAWN_FAILED()      0
  #define HOOK_ONLINE_RESET()             0
  #define HOOK_ONLINE_FRONTEND()          ((void)0)
  #define HOOK_ONLINE_FIELD_FRAME()       ((void)0)
  #define HOOK_ONLINE_FIELD_MUTATION() ((void)0)
  #define HOOK_ONLINE_BEFORE_FIELD()      ((void)0)
  #define HOOK_ONLINE_DEBUG_TRAVEL_BOUNDARY() ((void)0)
  #define HOOK_ONLINE_DEBUG_SCENARIO_ENTRY() 0
  #define HOOK_ONLINE_LOADING_FRAME()     ((void)0)
  #define HOOK_ONLINE_ENCOUNTERS_BLOCKED() 0
  #define HOOK_ONLINE_RT_DRAW_HUD() ((void)0)
  #define HOOK_ONLINE_RT_FIELD_MENU() 0
  #define HOOK_ONLINE_RT_DRAW_FIELD_MAPPING() ((void)0)
  #define HOOK_ONLINE_RT_ACTOR_BEGIN(slot) ((void)0)
  #define HOOK_ONLINE_RT_ACTOR_END(slot) ((void)0)
  #define HOOK_ONLINE_RT_MARK_DAMAGED(target) 0
  #define HOOK_ONLINE_RT_EFFECT_ALLOC(slot) ((void)0)
  #define HOOK_ONLINE_RT_EFFECT_BEGIN(slot) 1
  #define HOOK_ONLINE_RT_EFFECT_END(slot,live) ((void)0)
  #define HOOK_ONLINE_BATTLE_DISPATCH(effects) 1
  #define HOOK_ONLINE_BATTLE_PAD_BEGIN(effects)   1
  #define HOOK_ONLINE_HOLD_PRESENTATION()  0
  #define HOOK_ONLINE_BATTLE_PAD_END()     ((void)0)
  #define HOOK_ONLINE_BATTLE_SEED_EVENT(event) ((void)0)
  #define HOOK_ONLINE_BATTLE_EMI_READY(ready) (ready)
  #define HOOK_ONLINE_BATTLE_CAN_DISPATCH(ready) (ready)
  #define HOOK_ONLINE_BATTLE_VOICE_WAIT() (-1)
  #define HOOK_ONLINE_BATTLE_GENES(slot)   ((void)0)
  #define HOOK_ONLINE_BATTLE_RESTORE_FIELD() 0
  #define HOOK_ONLINE_BATTLE_DEFEAT()     0
  #define HOOK_ONLINE_REWARD_OWNER() 1
  #define HOOK_ONLINE_RESTORE_SAVE()      ((void)0)
  #define HOOK_ONLINE_ITEM_BEGIN(slot) ((void)0)
  #define HOOK_ONLINE_ITEM_END(slot) ((void)0)
  #define HOOK_ONLINE_BATTLE_USED_GUEST() 0
  #define HOOK_ONLINE_SOUND_SECTION(section) (section)
  #define HOOK_ONLINE_RECORD_SLOT(battler, fallback) (fallback)
  #define HOOK_ONLINE_GROWTH_SLOT(record) (record)
  #define HOOK_ONLINE_BATTLE_RETURN()     ((void)0)
  #define HOOK_ONLINE_DRAW_FIELD_SPRITE() Area_DrawObjectSprite()
#endif

#ifdef BOF3_GODOT_ONLINE
  #define HOOK_ONLINE_AREA_COPY_RECEIPT() Online_AreaCopyReceipt()
  #define HOOK_ONLINE_CUSTOM_SOLID(x,y) Online_CustomSolidAt(x,y)
  #define HOOK_ONLINE_CUSTOM_REACH(x,y,r) Online_CustomReachBlocked(x,y,r)
  #define HOOK_ONLINE_CUSTOM_STEP(x0,y0,x1,y1) Online_CustomStepBlocked(x0,y0,x1,y1)
#else
  #define HOOK_ONLINE_AREA_COPY_RECEIPT() ((void)0)
  #define HOOK_ONLINE_CUSTOM_SOLID(x,y) 0
  #define HOOK_ONLINE_CUSTOM_REACH(x,y,r) 0
  #define HOOK_ONLINE_CUSTOM_STEP(x0,y0,x1,y1) 0
#endif
#endif
