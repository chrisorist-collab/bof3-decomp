#ifndef OVERLAY_WORLD02_AREA108_14_H
#define OVERLAY_WORLD02_AREA108_14_H

/* The world02/area108/14 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"
#include "scenario/effect.h"
#include "shared/AreaSprite.h"

/* The vertex rows and the per-row transform state the stage animates. */
#define AREA_ZOMBIE_DRAGON_SHARDS 16
#define AREA_ZOMBIE_DRAGON_PIECES 55

/* The zombie dragon's tables: the 16 shards, then the transform state and the split vertex row of each of its 55 model
 * pieces; each table starts where the one before ends. */
typedef struct AreaZombieDragonWork {
    AreaSprite    shards[AREA_ZOMBIE_DRAGON_SHARDS];   /* 0x000, ends at 0x280 */
    AreaTransform states[AREA_ZOMBIE_DRAGON_PIECES];   /* 0x280, ends at 0x7A8 */
    AreaVertex    vertices[AREA_ZOMBIE_DRAGON_PIECES]; /* 0x7A8 */
} AreaZombieDragonWork;

ASSERT_OFFSET(AreaZombieDragonWork, states, 0x280);
ASSERT_OFFSET(AreaZombieDragonWork, vertices, 0x7A8);
ASSERT_SIZE(AreaZombieDragonWork, 0x1040);

#define AREA_ZOMBIE_DRAGON_WORK AREA_WORK_AS(AreaZombieDragonWork)

#define AREA108_VERTEX_DEST     ((u8*)AREA_ZOMBIE_DRAGON_WORK->vertices)
#define AREA108_STATE_BASE      AREA_ZOMBIE_DRAGON_WORK->states
#define AREA108_STATE_OFFSET    ((u16*)&AREA_ZOMBIE_DRAGON_WORK->states[0].base_z)

/* The cell the party leader's choice commits and the bit the event sets. */
/* D_80147B26 declared in sys/actor.h. */

/* A map cell and a facing: the spots the leader stands on to pick a branch (Area_ZombieDragonPlaceScene). */
typedef struct AreaFacingCell {
    u8 x;
    u8 y;
    u8 facing;
} AreaFacingCell;

ASSERT_SIZE(AreaFacingCell, 0x03);

extern AreaFacingCell D_801F636C[];

/* The variant byte the cancel path stores in the game-overlay state. */
#define AREA_RESET_SELECTION 0x04

/* One placement row: a whole coordinate per axis and whether it sits half a cell on. */
typedef struct AreaPosEntry {
    u8 x;
    u8 x_half;
    u8 y;
    u8 y_half;
} AreaPosEntry;

ASSERT_SIZE(AreaPosEntry, 0x04);

/* Place the actor on the row of `table` that the current stage number selects. */
#define AREA_PLACE_ACTOR(table)                                          \
    do {                                                                 \
        u32 i = (u8)(g_PartyActors[1].script_index - 1);                 \
                                                                         \
        COORD_INT(SELF(Actor)->pos.x)  = (table)[i].x;                   \
        COORD_FRAC(SELF(Actor)->pos.x) = ((table)[i].x_half != 0) << 15; \
        COORD_INT(SELF(Actor)->pos.y)  = (table)[i].y;                   \
        COORD_FRAC(SELF(Actor)->pos.y) = ((table)[i].y_half != 0) << 15; \
    } while (0)

/* The game-overlay state bytes the cancel path resets. */
/* D_801F56E8 */
extern Callback g_AreaZombieDragonShardsModeHandlers[];
extern Callback D_801F56F4[];
/* D_801F56FC */
extern Callback g_AreaZombieDragonDiscModeHandlers[];
/* D_801F63C4 */
extern Callback g_AreaSubStepHandlers[];
extern Pos2     D_801F63DC[];

extern u8* D_801F63EC;

/* The stage quad's tile, palette and luminance word: the timer's top bits raise its luminance. */
#define AREA108_QUAD_WORD ((0x2510u << 16) | 0x0100u)

extern AreaPosEntry D_801F637C[];

extern AreaPosEntry D_801F63A0[];

/* The sample rows the event fades: the row count, the event flag byte and the rows. */
typedef struct SceneSampleSet {
    s8           count;
    u8           unk_01[2];
    u8           flags;
    SceneSample* tracks;
} SceneSampleSet;

ASSERT_OFFSET(SceneSampleSet, flags, 0x03);
ASSERT_PSX_OFFSET(SceneSampleSet, tracks, 0x04);
ASSERT_PSX_SIZE(SceneSampleSet, 0x8);

enum {
    AREA_ZOMBIE_DRAGON_ROW_COUNT = 3
};

extern SceneSampleSet D_801F6298[AREA_ZOMBIE_DRAGON_ROW_COUNT];

/* The trigger cell count the stage event walks. */
#define AREA108_TRIGGER_COUNT 4

extern SceneTrigger D_801F63CC[];

void func_801F36E8(void);
void Area_FadeActorInit(void);
void func_801F4C28(void);

void Area_AdvanceActorStepOp(void);
void Area_ExpandQuadRun(void);
void Area_AdvanceActorStepOp_801F4108(void);
void func_801F4128(void);
void Area_ChoiceSetStoryFlag(void);
void UI_MessageClearRequest(void);
void UI_MessageClear(void);
void Area_ClearScriptVar1Pair0(void);
void Area_ClearScriptVar1Pair1(void);
void Area_ClearScriptVar1Pair2(void);
void Area_ClearScriptVar1Pair3(void);
void Area_ZombieDragonPlaceScene(void);
void Area_PlaceActor(void);
void Area_PlaceActor_801F4998(void);
void Area_PickScriptByFlags(void);
void Area_SetFlagForSlot5Leader(void);
void Area_RunSubStep(void);
void Area_ReserveActorSlot(void);
void func_801F4DC8(void);
void func_801F4E9C(void);
void Area_PauseBGM(void);
void Area_ResumeBGM(void);
void Area_ScriptWaitLowerCells(void);
void Area_DoNothing(void);

#endif
