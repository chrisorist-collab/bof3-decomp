#ifndef OVERLAY_WORLD04_AREA189_13_H
#define OVERLAY_WORLD04_AREA189_13_H

/* The world04/area189/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"
/* The scratchpad work row the entry paths read. */
/* D_1F800010 declared in sys/scratchpad.h. */
/* ScratchPad.vectors[1], the second corner the cell draw projects, as its own symbol. */
FAKE_ALIAS_DECL(SVECTOR D_1F80001C);
/* The cell ordering-table rows: six 8-byte lists per grid row, head then tail. */
/* The per-buffer ordering-table heads, one 8-byte entry per slot. */
/* D_80143534: g_AreaCellPacketLists row 45 tail. */
#define AREA_RESERVE_PACKET_ROW 45

/* The character work record, viewed as bytes here. */

/* The area-flag bit store and the global flag byte. */
/* Steps until the next encounter, rolled by Area_EncounterRollThreshold. */
/* D_80145FB8 declared in game/state.h. */
/* The sorted object pointer list and its count. */
/* D_8014828C */
extern sptr g_AreaGridActors[];

/* The party row table and the row field the drain pass reads. */

/* The game-overlay state bytes the cancel paths reset. */

FAKE_ALIAS_DECL(u16 D_801492DC);

/* The camera view rotation the refresh compares against. */
/* The number of words in the cell packet list. */
extern u8       g_AreaCellPacketCount;
/* The eight facing rows of the band scan: origin, column and row steps. */
extern u8       D_801F6108[];
/* The 16 x 16 block table the height query maps a cell to. */
extern u8       D_801F6138[];
/* The key-state word and its mask partner (gameui.h names it g_PadStates[0].pressed). */
/* The state handler banks the step dispatchers index. */
/* D_801F6238 */
extern Callback g_AreaDesertMapSkyStepHandlers[];
/* The x of the five edges between the four marker quads, and the bottom y at each edge. */
extern u16      D_801F6240[];
extern u8       D_801F624C[];
/* The palette tint triple per phase that Area_DesertMapSkyDraw applies past phase 0x390. */
extern s8       D_801F6254[][3];
extern s8       D_801F6284[];
extern s8       D_801F6285[];
extern u8       g_AreaReturnFacingJitters[];

/* D_801F62F4 */
extern Callback g_AreaDesertMapLeaderStepHandlers[];
/* The eight-direction unit step table: the x and y words of the entry, 1/16 of a tile per unit. */
extern Offset2  g_AreaDirectionOffsets[];

/* The per-facing entry seeds: the area id and the entry tile's x and y high
 * halves, one byte each, plus the four facing jitters Area_DesertMapExitButton adds. */
extern u8 D_801F6388[];
extern u8 D_801F6389[];
extern u8 D_801F638A[];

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
void func_801F8850(void);

void Area_StartEvent32(void);
void Area_StartEvent32Step1(void);
void Area_DesertMapInit(void);

extern void* g_AreaScripts[];

#endif
