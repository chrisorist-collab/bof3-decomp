#ifndef OVERLAY_WORLD02_AREA111_13_H
#define OVERLAY_WORLD02_AREA111_13_H

/* The world02/area111/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

/* The facing step bytes the cell walk advances by: x and y, one byte per facing. */
/* D_801F4890 */
extern Callback g_AreaModeHandlers[];
/* D_801F489C */
extern Callback g_AreaRelayPlatformSlideStepHandlers[];
/* One byte per cell of the 7x7 cell grid, read by Area_RelayPlatformInit. */
extern u8       g_AreaRelayPlatformCellCodes[7][7];
extern u8       g_AreaRelayPlatformGridNibbles[][4];
/* The cell grid's nibble table: four bytes per row, one nibble per cell. */
extern u8       D_801F5C18[][4];
/* g_SceneEventStep read unsigned: Area_RelayPlatformEvent switches on a byte load. */
FAKE_ALIAS_DECL(u8 g_SceneEventStep_u8[]);

/* func_801F4604 */
void Area_RelayPlatformSetCellBlock(s32 cell_x, s32 cell_y, s32 tile_value);

/* sig-kept: the engine and this overlay share the 12-byte ScriptState record (once the engine's GameCursorState). */
/* func_801AC768 */
void Area_SetActorMode(ScriptState* cursor_state, s32 mode_byte, s32 value_18, s32 value_1C, s32 extra_value);

void Area_ClearActor(void);

void Area_RelayPlatformSlideStart(void);
void Area_RelayPlatformSlideWaitFlag(void);
void Area_RelayPlatformSlideMove(void);
void UI_MessageAnswerSelect(void);
/* func_801F33F8 */
void Area_RelayPlatformConfirmEntry(void);
/* func_801F3448 */
void Area_RelayPlatformSyncLeaderAngle(void);
void Area_RelayPlatformMarkCell(void);
void Area_RelayPlatformAttachAtLeader(void);
void Area_RelayPlatformSetMemberBit(void);
void Area_RelayPlatformWaitMemberBit(void);
void Area_RelayPlatformPlaceMember(void);
void Area_RelayPlatformAttachAhead(void);
void Area_RelayPlatformSlideAhead(void);
/* func_801F3D3C */
void Area_RelayPlatformSlideToTarget(void);
void Area_RelayPlatformInit(void);

s32 Area_RelayPlatformArriveHook(s32 x, s32 y);

#endif
