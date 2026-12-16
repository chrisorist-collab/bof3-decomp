#ifndef OVERLAY_WORLD03_AREA148_13_H
#define OVERLAY_WORLD03_AREA148_13_H

/* The world03/area148/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"
#include "platform/platform.h"

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

void Area_Update(s32 arg);

/* The active battle-step selector. */

/* The shared flag word the close path clears a bit of. */
/* The scenario state bytes the hit path sets. */

/* The party position in 16.16 fixed point. */

/* The facing routes the projection reads, one Offset2 per spawn index. */
/* D_80181AC0 */
extern Offset2  g_FacingOffsets[];
/* The state handler tables the dispatchers index. */
extern Callback g_CaerXhanLiftDoorStepHandlers[];
extern u8       g_CaerXhanLiftDoorSpawns[];

/* The part words Area_Update passes to Area_ApplyTileToQuad, one per unk_32 row;
 * the two low bytes of the first word scale the two floor-part quads it draws. */
extern u32 D_801F5018[];
extern u8  g_AreaFloorPartScales[];

/* The three part quads Area_LiftBeamDraw draws: their vertex offsets, the scroll
 * factors of each direction, and the texture word of each mode. */
extern u8                  g_CaerXhanLiftBeamDirections[];
extern u16                 D_801F5038[3][4][3];
extern u32                 D_801F5080[3][3];
extern u8*                 g_CaerXhanLiftScripts[];
extern u8                  g_CaerXhanLiftScript14Stream[];
extern u8*                 g_CaerXhanLiftScripts14[];
extern u8                  g_CaerXhanLiftSetupChain0[];
/* The red, green and blue bytes of each task colour. */
extern u8                  g_CaerXhanLiftBeamColors[][3];
/* D_801F6144 */
extern PartyMemberMessages g_PartyMemberMessages[2];
extern SceneTrigger        g_CaerXhanLiftSceneTriggers[];
/* D_801F6160 */
extern Callback            g_AreaLiftBeamModeHandlers[];
#define PARTY_TRAIL_PHASE_COUNT    10
#define PARTY_TRAIL_FOLLOWER_COUNT 2
#define PARTY_TRAIL_OFFSET_COUNT   32

/* The two follower trail step indices for one walk phase. */
typedef struct PartyTrailStepPair {
    s8 steps[PARTY_TRAIL_FOLLOWER_COUNT];
} PartyTrailStepPair;

ASSERT_SIZE(PartyTrailStepPair, 2);

/* The trail step of each follower per walk phase, and the cell offset of a
 * trail step by facing block: one winding around the walking leader. */
/* D_801F616C */
extern PartyTrailStepPair g_PartyTrailStep[PARTY_TRAIL_PHASE_COUNT];
/* D_801F6180 */
extern Step2              g_PartyTrailOffset[PARTY_TRAIL_OFFSET_COUNT];

/* The setup step the selector enters. */
/* Area_LiftBeamDraw */
/* func_801F2CA0 */
void Area_LiftDoorStart(void);
void Area_WorldMapAdvanceAreaWhenPartyNear(void);
void Area_SlideScreenToEdge(void);
void Area_ActorAdvanceOutsidePartyCell(void);
void Area_AdvanceCountdown(void);

#endif
