#ifndef OVERLAY_WORLD02_AREA108_14_H
#define OVERLAY_WORLD02_AREA108_14_H

/* The world02/area108/14 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"
#include "scenario/effect.h"
#include "shared/AreaSprite.h"

#define AREA108_ZOMBIE_DRAGON_SHARDS_MODE_HANDLERS_COUNT 3
#define AREA108_ZOMBIE_DRAGON_SHARD_STEP_HANDLERS_COUNT  2
#define AREA108_ZOMBIE_DRAGON_DISC_MODE_HANDLERS_COUNT   7

/* The vertex rows and the per-row transform state the stage animates. */
#define AREA_ZOMBIE_DRAGON_SHARDS                        16
#define AREA_ZOMBIE_DRAGON_PIECES                        55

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

#define AREA108_FACING_CELL_COUNT 5
#define AREA108_POS_ENTRY_COUNT   9
#define AREA108_SUB_STEP_COUNT    2
#define AREA108_TRIGGER_COUNT     4
#define AREA108_RAISED_CELL_COUNT 4

extern AreaFacingCell g_AreaZombieDragonFacingCells[AREA108_FACING_CELL_COUNT];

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
extern PORT(const) Callback g_AreaZombieDragonShardsModeHandlers[AREA108_ZOMBIE_DRAGON_SHARDS_MODE_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaZombieDragonShardStepHandlers[AREA108_ZOMBIE_DRAGON_SHARD_STEP_HANDLERS_COUNT];
/* D_801F56FC */
extern PORT(const) Callback g_AreaZombieDragonDiscModeHandlers[AREA108_ZOMBIE_DRAGON_DISC_MODE_HANDLERS_COUNT];
/* D_801F637C */
extern AreaPosEntry g_AreaZombieDragonActorPositions[AREA108_POS_ENTRY_COUNT];
/* D_801F63A0 */
extern AreaPosEntry g_AreaZombieDragonBossPositions[AREA108_POS_ENTRY_COUNT];
/* D_801F63C4 */
extern PORT(const) Callback g_AreaSubStepHandlers[AREA108_SUB_STEP_COUNT];
/* D_801F63CC */
extern SceneTrigger g_AreaZombieDragonTriggers[AREA108_TRIGGER_COUNT];
/* D_801F63DC */
extern Pos2         g_AreaZombieDragonRaisedCells[AREA108_RAISED_CELL_COUNT];
/* D_801F63EC */
extern u8*          g_AreaZombieDragonShardCursor;

/* The stage quad's tile, palette and luminance word: the timer's top bits raise its luminance. */
#define AREA108_QUAD_WORD ((0x2510u << 16) | 0x0100u)

enum {
    AREA_ZOMBIE_DRAGON_ROW_COUNT = 3
};

extern SceneSampleSet g_AreaZombieDragonShatterSamples[AREA_ZOMBIE_DRAGON_ROW_COUNT];

/* func_801F36E8 */
void Area_ZombieDragonDiscStart(void);

void Area_AdvanceActorStepOp(void);
void Area_ExpandQuadRun(void);
void Area_ExpandQuadAdvance(void);
/* func_801F4128 */
void Area_ExpandQuadEnd(void);
void Area_ChoiceSetStoryFlag(void);
void UI_MessageClearRequest(void);
void UI_MessageClear(void);
void Area_ClearScriptVar1Pair0(void);
void Area_ClearScriptVar1Pair1(void);
void Area_ClearScriptVar1Pair2(void);
void Area_ClearScriptVar1Pair3(void);
void Area_ZombieDragonPlaceScene(void);
void Area_PlaceActor(void);
void Area_ZombieDragonPlaceActor(void);
void Area_PickScriptByFlags(void);
void Area_SetFlagForSlot5Leader(void);
void Area_RunSubStep(void);
void Area_FadeActorInit(void);
/* func_801F4C28 */
void Area_FadeActorStep(void);
void Area_ReserveActorSlot(void);
/* func_801F4DC8 */
void Area_ZombieDragonSpawnEffect(void);
/* func_801F4E9C */
void Area_PinActorDrawLayer(void);
void Area_PauseBGM(void);
void Area_ResumeBGM(void);
void Area_ScriptWaitLowerCells(void);
void Area_DoNothing(void);

#define AREA108_STEP_HANDLER_COUNT 4
extern PORT(const) Callback g_AreaStepHandlers[AREA108_STEP_HANDLER_COUNT];

#endif
