#ifndef OVERLAY_WORLD02_AREA112_13_H
#define OVERLAY_WORLD02_AREA112_13_H

/* The world02/area112/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

#define AREA112_PARTY_MEMBER_MESSAGES_COUNT        1
#define AREA112_MODE_HANDLERS_COUNT                2
#define AREA112_RELAY_PORTAL_ANSWER_CELLS_COUNT    4
#define AREA112_RELAY_PORTAL_DIRECTION_FLAGS_BYTES 4
#define AREA112_RELAY_PORTAL_GATE_BOXES_COUNT      4
#define AREA112_RELAY_PORTAL_SCRIPTS_14_COUNT      12
#define AREA112_RELAY_PORTAL_SETUP_CHAIN_0_BYTES   16
#define AREA112_RELAY_PORTAL_AREA_SCRIPTS_COUNT    6

#define AREA_RELAY_GATE_COUNT                      4
#define AREA_RELAY_SHADE_ROW_COUNT                 2
#define AREA_RELAY_SHADE_COL_COUNT                 11
#define AREA_RELAY_QUAD_SHAPE_COUNT                5
#define AREA_RELAY_QUAD_CORNER_COUNT               4
#define AREA_RELAY_QUAD_AXIS_COUNT                 3
#define AREA_RELAY_GATE_QUAD_COUNT                 89
#define AREA_RELAY_EXITS_BYTES                     216
#define AREA_RELAY_TILE_RUNS_BYTES                 48
#define AREA_RELAY_SETUP_STREAM_BYTES              96
#define AREA_RELAY_SCRIPT_STREAM_BYTES             12

/* The scenario flag byte the answer path tests. */
FAKE_ALIAS_DECL(u8 D_80144EF0[SCENE_FLAG_ROW_BYTES]);

/* The battle record rows whose first byte is the slot tag. */

/* The scene flag id of each cell the step handles, by cell column. */
extern u8  g_AreaRelayPortalGateFlags[AREA_RELAY_GATE_COUNT];
/* The ground height of each cell, by cell column. */
extern u16 g_AreaRelayPortalGateHeights[AREA_RELAY_GATE_COUNT];

/* The gate span of each cell column: first and end cell, the ends exclusive. */
extern AreaCellSpan g_AreaRelayPortalGateSpans[AREA_RELAY_GATE_COUNT];
/* The gate shade bytes, eleven a flag row, one a span cell. */
extern u8           g_AreaRelayPortalGateShades[AREA_RELAY_SHADE_ROW_COUNT][AREA_RELAY_SHADE_COL_COUNT];

#define AREA_RELAY_DEPTH_COUNT 8
/* The two cell depths of each depth row: [1] while the task step is 2, else [0]. */
extern AreaCellDepthPair   g_AreaRelayPortalGateDepths[AREA_RELAY_DEPTH_COUNT];
/* The first and end part of each part range Area_RelayDrawGate draws. */
extern RangeU8             g_AreaRelayPortalGatePartRanges[AREA_RELAY_GATE_COUNT];
/* The four corner offsets (x, y, z) of each quad shape, in 128-unit steps. */
extern s8                  g_AreaRelayPortalGateQuadCorners[AREA_RELAY_QUAD_SHAPE_COUNT][AREA_RELAY_QUAD_CORNER_COUNT]
                                                           [AREA_RELAY_QUAD_AXIS_COUNT];
extern AreaQuadPart        g_AreaRelayPortalGateQuads[AREA_RELAY_GATE_QUAD_COUNT];
/* D_801F48FC */
extern PartyMemberMessages g_PartyMemberMessages[AREA112_PARTY_MEMBER_MESSAGES_COUNT];
/* D_801F493C */
extern Callback            g_AreaModeHandlers[AREA112_MODE_HANDLERS_COUNT];

/* An answer cell: the cell x and y, the flag mask and the flag the answer toggles. */
typedef struct AnswerCell {
    /* 0x0 */ u8 x;
    /* 0x1 */ u8 y;
    /* 0x2 */ u8 flag_mask; /* low four bits clear a direction flag, high four set it */
    /* 0x3 */ u8 flag_id;
} AnswerCell;

ASSERT_SIZE(AnswerCell, 4);

/* The height-table byte offset as the scalar retail reads: one lui per access.
 * Same cell as AreaMapBundle.height_offset. */
/* D_8010402A */
FAKE_ALIAS_DECL(u16 g_AreaMapHeightOffset);
/* The four answer cells of the area. */
extern AnswerCell   g_AreaRelayPortalAnswerCells[AREA112_RELAY_PORTAL_ANSWER_CELLS_COUNT];
/* The first four answer flags, cleared by the low four mask bits and set by the high four. */
extern u8           g_AreaRelayPortalDirectionFlags[AREA112_RELAY_PORTAL_DIRECTION_FLAGS_BYTES];
/* The four zones Area_IsMemberNearBoxes tests the party against: cell (x, y) and reach (w, h). */
extern AreaCellRect g_AreaRelayPortalGateBoxes[AREA112_RELAY_PORTAL_GATE_BOXES_COUNT];

/* func_801F2C5C */
void Area_RelayGateInit(void);
/* func_801F2D18 */
void Area_RelayGateWaitOpen(void);
/* func_801F2DA0 */
void Area_RelayGateMove(void);
void Area_ActorSnapToGround(void);
void Area_DrawActorLightPillar(void);

extern u8*      g_AreaRelayPortalScripts14[AREA112_RELAY_PORTAL_SCRIPTS_14_COUNT];
extern u8       g_AreaRelayPortalSetupChain0[AREA112_RELAY_PORTAL_SETUP_CHAIN_0_BYTES];
extern Callback g_AreaRelayPortalAreaScripts[AREA112_RELAY_PORTAL_AREA_SCRIPTS_COUNT];
s32             Area_RelayStepTrigger(s32 entry_x, s32 entry_y);
u8              Area_RelayCellHook(u8 x, u8 y);

#define AREA112_STEP_HANDLER_COUNT 5
extern Callback g_AreaStepHandlers[AREA112_STEP_HANDLER_COUNT];

#endif
