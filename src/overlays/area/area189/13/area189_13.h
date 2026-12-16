#ifndef OVERLAY_WORLD04_AREA189_13_H
#define OVERLAY_WORLD04_AREA189_13_H

/* The world04/area189/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"
/* The scratchpad work row the entry paths read. */
/* D_1F800010 declared in sys/scratchpad.h. */
/* ScratchPad.vectors[1], the second corner the cell draw projects, as its own symbol. */
FAKE_ALIAS_DECL(SVECTOR g_ScratchPadVector1);
/* The cell ordering-table rows: six 8-byte lists per grid row, head then tail. */
/* The per-buffer ordering-table heads, one 8-byte entry per slot. */
/* D_80143534: g_AreaCellPacketLists row 45 tail. */
#define AREA_RESERVE_PACKET_ROW     45

/* The character work record, viewed as bytes here. */

/* The area-flag bit store and the global flag byte. */
/* Steps until the next encounter, rolled by Area_EncounterRollThreshold. */
/* D_80145FB8 declared in game/state.h. */
/* The sorted object pointer list and its count. */
#define AREA189_GRID_ACTOR_CAPACITY 40
/* D_8014828C */
extern sptr g_AreaGridActors[AREA189_GRID_ACTOR_CAPACITY];

/* The party row table and the row field the drain pass reads. */

/* The game-overlay state bytes the cancel paths reset. */

FAKE_ALIAS_DECL(s16 g_AreaCameraAngleZ);

/* The camera view rotation the refresh compares against. */
/* The number of words in the cell packet list. */
extern u8 g_AreaCellPacketCount;

enum {
    AREA189_SCAN_BYTES       = 48,
    AREA189_BLOCK_GRID_BYTES = 256,
    AREA189_SKY_EDGE_COUNT   = 5,
    AREA189_SKY_TINT_COUNT   = 16,
    AREA189_SKY_TINT_CHANS   = 3,
    AREA189_TWINKLE_COUNT    = 4,
    AREA189_EXIT_BYTES       = 12,
    AREA189_SETUP_BYTES      = 8
};

#define AREA189_SKY_STEP_COUNT         2
#define AREA189_RETURN_JITTER_COUNT    4
#define AREA189_LEADER_STEP_COUNT      5
#define AREA189_DIRECTION_OFFSET_COUNT 16
#define AREA189_CAMP_EXIT_RECORD_BYTES 3
#define AREA189_CAMP_EXIT_BYTES        6
#define AREA189_SCRIPT_COUNT           1
#define AREA189_STEP_COUNT             2

/* The eight facing rows of the band scan: origin, column and row steps. */
/* D_801F6108 */
extern s8 g_AreaDesertMapScanRows[AREA189_SCAN_BYTES];
/* The 16 x 16 block table the height query maps a cell to. */
/* D_801F6138 */
extern u8 g_AreaDesertMapBlockGrid[AREA189_BLOCK_GRID_BYTES];
/* The key-state word and its mask partner (gameui.h names it g_PadStates[0].pressed). */
/* The state handler banks the step dispatchers index. */
/* D_801F6238 */
extern PORT(const) Callback g_AreaDesertMapSkyStepHandlers[AREA189_SKY_STEP_COUNT];
/* The x of the five edges between the four marker quads, and the bottom y at each edge. */
/* D_801F6240 */
extern u16   g_AreaDesertMapSkyEdgesX[AREA189_SKY_EDGE_COUNT];
/* D_801F624C */
extern u8    g_AreaDesertMapSkyEdgesY[AREA189_SKY_EDGE_COUNT];
/* The palette tint triple per phase that Area_DesertMapSkyDraw applies past phase 0x390. */
/* D_801F6254 */
extern s8    g_AreaDesertMapSkyTints[AREA189_SKY_TINT_COUNT][AREA189_SKY_TINT_CHANS];
/* D_801F6284 */
extern Step2 g_AreaDesertMapTwinkleOffsets[AREA189_TWINKLE_COUNT];
extern u8    g_AreaReturnFacingJitters[AREA189_RETURN_JITTER_COUNT];

/* D_801F62F4 */
extern PORT(const) Callback g_AreaDesertMapLeaderStepHandlers[AREA189_LEADER_STEP_COUNT];
/* The eight-direction unit step table: the x and y words of the entry, 1/16 of a tile per unit. */
extern Offset2 g_AreaDirectionOffsets[AREA189_DIRECTION_OFFSET_COUNT];

/* Desert camp exit records (area_id, x, y for night/active and day/inactive) read by Area_DesertMapExitButton. */
/* D_801F6388 */
extern u8 g_AreaDesertMapCampExits[AREA189_CAMP_EXIT_BYTES];

void Area_DesertMapSkyStep(void);
/* func_801F3480 */
void Area_DesertMapSkyStart(void);
void Area_DesertMapLeaderControl(void);
void Area_DesertMapLeaderProject(void);
void Area_DesertMapLeaderStart(void);
void Area_DesertMapLeaderTurn(void);
/* sig-kept: the retail caller tests the word result without the s8 extension. */
s32  Area_TestStepHooks(s32 handler_x, s32 handler_y);
/* func_801F53E4 */
void Area_DesertMapLeaderMove(void);

void Area_StartEvent32(void);
void Area_StartEvent32Step1(void);
void Area_DesertMapInit(void);

extern void* g_AreaScripts[AREA189_SCRIPT_COUNT];

void Area_DesertMapDrawCells(void);

#endif
