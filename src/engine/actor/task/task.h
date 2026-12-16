#ifndef OVERLAY_ACTOR_TASK_H
#define OVERLAY_ACTOR_TASK_H

#include "types.h"
#include "platform/platform.h"
#include "sys/actor.h"
/* func_8014DC08 */
extern void Actor_SelectSprite(u32 record_index);
/* func_8015A944 */
void        Actor_ProjectForDraw(void);
/* func_8015B410 */
void        Actor_BuildTransformMatrix(MATRIX* matrix);
/* func_8015C148 */
s32         Actor_GetOwner(void);
/* func_8015C750 */
s8          Actor_StepScroll(void* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags);
/* func_8015C940 */
s8  Actor_RiseToGround(void* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags);
/* func_8015CA48 */
s32 Actor_FindFreeField(void);
/* func_8015CA9C */
u16 Actor_ReadState(void);
/* func_8015CB18 */
s32 Actor_ClaimSlot(s32 raw_id, s32 raw_vx, s32 raw_selection, s32 raw_x, s32 raw_y);
/* func_8015CC00 */
s32 Actor_SpawnAt(s32 raw_id, s32 vx, s32 selection, s32 x, s32 y, s32 z);

/* func_8019601C */
u8   Actor_FindFreeSpawned(void);
/* func_80196070 */
void Actor_Clear(void);
/* func_801960C0 */
void Actor_Free(u8 record_index);
/* func_8019611C */
void Actor_ClearAll(void);
/* func_8019615C */
void Actor_Create(u8* request);
/* func_8019A0E4 */
void Actor_DispatchAll(void);
/* Actor_SpawnFromRecord */
/* func_801A4D54 */
void Actor_SpawnFromRecord(u8* script);
/* func_801A65A0 */
void Actor_SpawnPartyFromRecord(u8* script);
/* func_801B2D00 */
s32  Actor_GetTurnStep(s32 target_facing);
/* Actor_SetSemiTransparent */
/* func_801C2438 */
void Actor_SetSemiTransparent(void);
s32  Actor_DispatchMovement(void* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script,
                            u8 landing_flags);

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_ACTOR_TASK_H_LOCAL)
#define OVERLAY_ACTOR_TASK_H_LOCAL
/* func_8015D820 */
void Actor_PlayCueByDistance(u16 cue_id, u16 index);
/* func_801A06D8 */
u32  Actor_RunInteractions(void);
/* func_801A2C10 */
u8   Actor_TurnRandom(Actor* record);
/* func_801A4990 */
void Actor_SetOptionFlags(u8* script);
void Actor_SpawnSceneActor(s8 actor_slot);
void Actor_ReadValue(void);
/* func_8019ADA4 */
void Actor_TossRun(void);
/* func_8019ADE8 */
void Actor_TossStart(void);
/* func_8019AF1C */
void Actor_TossLaunch(void);
/* func_8019B024 */
void Actor_TossFall(void);
/* func_8019B0EC */
void Actor_ClearSelf(void);

/* func_8019B284 */
void Actor_ApplyLinkedOffset(void);
/* func_8019B364 */
void Actor_RockUpdate(void);
/* func_8019B3A8 */
void Actor_RockStart(void);
/* func_8019B4A0 */
void Actor_RockWait(void);
/* func_8019BBA4 */
void Actor_RockSettle(void);
/* func_8019BE28 */
void Actor_RockEnd(void);
/* func_8019BEFC */
void Actor_RockRest(void);
/* func_8019C244 */
s32  Actor_RockIsBlockedAtEdge(void);
/* func_8019C4F0 */
s32  Actor_RockIsCellBlocked();
/* func_801A4914 */
void Actor_StartFacingScript(void);
/* func_801A4B80 */
void Actor_TurnRampClear(s32 index);
/* func_801A50C0 */
void Actor_SpawnNoRoute(u8* script);
/* func_801A5400 */
void Actor_SpawnBlocker(u8* script);
/* func_801A57F0 */
void Actor_SpawnAttached(u8* script);
/* func_801A5B78 */
void Actor_SpawnVoiced(u8* script);
/* func_801A5EFC */
void Actor_SpawnWithAction(u8* script);
/* func_801A623C */
void Actor_SpawnBattleEntry(u8* script);
/* func_801A68C0 */
void Actor_SpawnFromDefRow(u8* script);
/* func_801A6F58 */
void Actor_SpawnAttachedFixedFlags(u8* script);
/* func_801ADCF4 */
void Actor_SpawnToss(u8 source_slot);

/* One of the 24 shards of a broken model, + n * 0x38. */
typedef struct ShatterShard {
    Vec3S16 pos;
    u16     pad_06;
    SVECTOR vel;
    SVECTOR rotation; /* 0x10 */
    SVECTOR corners[QUAD_VERTEX_COUNT];
} ShatterShard;

ASSERT_OFFSET(ShatterShard, rotation, 0x10);
ASSERT_OFFSET(ShatterShard, corners, 0x18);
ASSERT_SIZE(ShatterShard, 0x38);

/* The dust state: the puffs' brightness and quad size. */
typedef struct ShatterDust {
    s8  brightness;
    s8  pad_01;
    s16 size;
} ShatterDust;

ASSERT_SIZE(ShatterDust, 0x4);

typedef struct ShatterPuff {
    VECTOR pos;
    VECTOR vel;
} ShatterPuff;

ASSERT_SIZE(ShatterPuff, 0x20);

enum {
    SHATTER_SHARD_COUNT = 24,
    SHATTER_PUFF_COUNT  = 8
};

/* The shatter effect's tables in the area work memory: the 24 shards, then the dust state and its eight puffs. */
typedef struct ShatterWork {
    ShatterShard shards[SHATTER_SHARD_COUNT]; /* 0x000, ends at 0x540 */
    ShatterDust  dust;                        /* 0x540 */
    ShatterPuff  puffs[SHATTER_PUFF_COUNT];   /* 0x544 */
} ShatterWork;

ASSERT_OFFSET(ShatterWork, dust, 0x540);
ASSERT_OFFSET(ShatterWork, puffs, 0x544);
ASSERT_SIZE(ShatterWork, 0x644);

#define SHATTER_WORK AREA_WORK_AS(ShatterWork)

/* func_8019CB94 */
void Actor_BlockUpdate(void);
/* func_8019CBD8 */
void Actor_BlockStart(void);
/* func_8019CCB8 */
void Actor_BlockWait(void);
/* func_8019CEDC */
void Actor_BlockSlide(void);
/* func_8019CFCC */
void Actor_BlockShatter(void);
/* func_8019D648 */
void Actor_ShatterBuildShards(void);
/* func_8019D800 */
void Actor_ShatterSpinShards(void);
/* func_8019D9C0 */
void Actor_ShatterStartDust(void);
/* func_8019DC6C */
void Actor_ShatterRunDust(void);
/* func_8019EAF4 */
void Actor_FacingCheckRun(void);
/* func_8019F2CC */
void Actor_ValuePopupRun(void);
/* func_8019F98C */
void Actor_DispatchTaskMode(void);
#endif
