#ifndef GAME_FUNCTIONS_H
#define GAME_FUNCTIONS_H

#include "types.h"
#include "sys/actor.h"
#include "gfx/palette.h"
#include "engine/state/battle/battle.h"
#include "engine/state/mode/mode.h"
#include "engine/state/scene/scene.h"
#include "engine/worldmap/worldmap.h"
#include "engine/sys/math/math.h"
#include "engine/actor/motion/motion.h"
#include "engine/actor/task/task.h"
#include "engine/party/party/party.h"
#include "engine/party/character/character.h"
#include "engine/party/item/item.h"
#include "engine/ui/text/text.h"
#include "engine/ui/menu/menu.h"
#include "engine/area/map/map.h"
#include "engine/camera/camera.h"

/* The resident game overlay's functions the other images call, in address order. */

/* UI_WindowDraw frame_flags: the low nibble is the frame style, bits 4-7 cut one corner each.
 * UI_WindowDrawOutline uses its own corner order (see UI_WINDOW_OUTLINE_* below). */
#define UI_WINDOW_OPEN_TOP_LEFT             0x80
#define UI_WINDOW_OPEN_BOTTOM_LEFT          0x20
#define UI_WINDOW_OPEN_TOP_RIGHT            0x40
#define UI_WINDOW_OPEN_BOTTOM_RIGHT         0x10
#define UI_WINDOW_OPEN_ALL                  0xF0
#define UI_WINDOW_STYLE_MASK                0x0F
#define UI_WINDOW_STYLE_PLAIN               0
#define UI_WINDOW_STYLE_DARK                1
#define UI_WINDOW_STYLE_TRANSLUCENT         2

/* UI_WindowDrawOutline flags: bit 0 blends the edge pieces, bits 4-7 cut the corners in this order. */
#define UI_WINDOW_OUTLINE_OPEN_TOP_LEFT     0x10
#define UI_WINDOW_OUTLINE_OPEN_TOP_RIGHT    0x20
#define UI_WINDOW_OUTLINE_OPEN_BOTTOM_LEFT  0x40
#define UI_WINDOW_OUTLINE_OPEN_BOTTOM_RIGHT 0x80
#define UI_WINDOW_OUTLINE_OPEN_ALL          0xF0
#define UI_WINDOW_OUTLINE_PLAIN             0x00
#define UI_WINDOW_OUTLINE_BLEND             0x01

/* UI_WindowDrawFrame mode_pair_flag: bit 0 swaps the border line blend modes. */
#define UI_WINDOW_FRAME_PLAIN               0
#define UI_WINDOW_FRAME_INSET               1

/* UI_SpriteDraw and UI_SpriteDrawRun flags: bit 0 picks the second sprite page, bit 1 the second CLUT row. */
#define UI_SPRITE_ALT_PAGE                  0x01
#define UI_SPRITE_ALT_CLUT                  0x02

/* The sprite ids UI_SpriteDraw takes: the frame pieces by the edge they sit on, and the row marks. */
#define UI_SPRITE_FRAME_TOP_LEFT            0
#define UI_SPRITE_FRAME_TOP_EDGE            1
#define UI_SPRITE_FRAME_TOP_RIGHT_INNER     2
#define UI_SPRITE_FRAME_TOP_RIGHT           3
#define UI_SPRITE_FRAME_LEFT_EDGE           4
#define UI_SPRITE_FRAME_BOTTOM_LEFT         5
#define UI_SPRITE_FRAME_BOTTOM_EDGE         6
#define UI_SPRITE_FRAME_CORNER_BOTTOM_RIGHT 7
#define UI_SPRITE_FRAME_RIGHT_SIDE          8
#define UI_SPRITE_COMPARE_DIVIDER_LEFT      0x0D
#define UI_SPRITE_COMPARE_DIVIDER_EDGE      0x0E
#define UI_SPRITE_COMPARE_DIVIDER_RIGHT     0x0F
#define UI_SPRITE_COMPARE_BOTTOM_LEFT       0x10
#define UI_SPRITE_COMPARE_BOTTOM_EDGE       0x11
#define UI_SPRITE_COMPARE_BOTTOM_RIGHT      0x12
#define UI_SPRITE_LIST_RIGHT_TOP            0x16
#define UI_SPRITE_LIST_RIGHT_EDGE           0x17
#define UI_SPRITE_LIST_BOTTOM_RIGHT         0x18
#define UI_SPRITE_LIST_BOTTOM_LEFT          0x19
#define UI_SPRITE_LIST_BOTTOM_EDGE          0x1A
#define UI_SPRITE_LIST_BOTTOM_JOIN          0x1B
#define UI_SPRITE_LIST_COUNT_EDGE           0x1C
#define UI_SPRITE_LIST_COUNT_RIGHT          0x1D
#define UI_SPRITE_FRAME_RIGHT_TOP           0x20
#define UI_SPRITE_FRAME_RIGHT_EDGE          0x21
#define UI_SPRITE_FRAME_BOTTOM_RIGHT        0x22
#define UI_SPRITE_BOX_TOP_LEFT              0x23
#define UI_SPRITE_BOX_TOP_EDGE              0x24
#define UI_SPRITE_BOX_FILL                  0x25
#define UI_SPRITE_BOX_TOP_RIGHT             0x26
#define UI_SPRITE_BOX_BOTTOM_LEFT           0x27
#define UI_SPRITE_BOX_BOTTOM_EDGE           0x28
#define UI_SPRITE_BOX_BOTTOM_RIGHT          0x29
#define UI_SPRITE_BOX_LEFT_EDGE             0x2A
#define UI_SPRITE_BOX_RIGHT_EDGE            0x2B
#define UI_SPRITE_MARK_LEFT                 0x32
#define UI_SPRITE_MARK_TOP_RIGHT            0x33
#define UI_SPRITE_MARK_RIGHT                0x34

/* Actor_PaletteFadesApply */
/* func_8019625C */
void Actor_PaletteFadesApply(void);
/* func_8019ABB0 */
void Scene_StartToggleLock(s32 frames);
/* func_8019F75C */
void Actor_ShatterStart(void);
/* func_8019F818 */
void Actor_ShatterRun(Actor* actor);
/* func_801A0048 */
bool Area_RequestLinkAtCell(s32 cell_x, s32 cell_y);
/* Area_QueueActors */
void Area_QueueActors(void);
/* Area_QueueBattleActors */
void Area_QueueBattleActors(void);
/* Actor_EndInteraction */
/* func_801A18C8 */
void Actor_EndInteraction(Actor* record);
/* func_801A1AE4 */
bool Actor_IsAheadBlocked(Actor* arg);
/* Game_RunAreaAction */
/* func_801A3A08 */
void Game_RunAreaAction(void);
/* func_801A3D1C */
void Actor_TurnRampStep(void* unused);
/* func_801A6C98 */
void Actor_SpawnPartyFromDefRow(u8* record);
/* func_801A7330 */
void Actor_SpawnSearchSpot(const volatile u8* data);
/* Area_GetRoutePointOffset */
/* func_801AC1DC */
void Area_GetRoutePointOffset(s32* out, u8 selector);
/* func_801AE214 */
void UI_CursorDrawName(s32 line_x, s32 line_y, s32 line_length, s32 line_mode);
/* Char_CanUseAbility */
u8   Char_CanUseAbility(s32 item_category, s32 character_index, s32 ability_type);
/* func_801AFD10 */
s32  UI_ScrollList(u8* first_row, u8* scroll_y, u8* extra_rows, u8* scroll);
/* func_801AFF90 */
s32  MATH_TriangleWinding(Pos2* origin, Pos2* first_point, Pos2* second_point);
/* Actor_StepWalk */
/* func_801B0E44 */
u8   Actor_StepWalk(void);
/* Game_IsWorldMapExitBlockedCell */
/* func_801B6610 */
bool Game_IsWorldMapExitBlockedCell(s16 map_x, s16 map_y);
/* Area_QueuePartyDraw */
/* func_801BDAB8 */
void Area_QueuePartyDraw(void);
/* func_801BFE34 */
void Game_BattleStartEncounter(s32 origin_x, s32 origin_y, s32 scroll_mode);
/* func_801C1E3C */
void Game_ScenarioDispatch(s32 handler_index);
/* Area_StepFadeOut */
/* func_801C29A0 */
bool Area_StepFadeOut(s8 tuning_delta);
/* func_801C2BEC */
void Party_FloorDamageUpdate(void);
/* Party_TickPoison */
/* func_801C329C */
void Party_TickPoison(void);
/* Area_CheckWalkStepHeight */
/* func_801C4C48 */
void Area_CheckWalkStepHeight(void);

#endif
