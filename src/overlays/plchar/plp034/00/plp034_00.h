#ifndef OVERLAY_PLCHAR_PLP034_00_H
#define OVERLAY_PLCHAR_PLP034_00_H

/* The plchar/plp034/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The image's map-cell probe, and whether its personal action plays the character's cue. */
#define CHAR_CELL_PROBE              PlChar_SpawnLinkedFromCell
#define CHAR_PERSONAL_ACTION_HAS_CUE 0

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE         10

/* D_801D030C */
extern Callback g_PlCharTeepoRouteStepHandlers[PLCHAR_ROUTE_STEPS];

/* func_801CF940 */
s32 PlChar_SpawnLinkedFromCell(s16 x, s16 y);

void func_801CFB4C(s32 type, s32 x, s32 y, s32 code);

void PlChar_AdvanceScript(void);
void PlChar_RunFacingInteract(void);
/* func_801CE770 */
void PlChar_StartFacingInteract(void);
void PlChar_AdvancePaletteScript(void);
void PlChar_ClearPanelModeIfUnused(void);
void PlChar_ClearSlotRefIfUnused(void);
void PlChar_RunFacingTurnSubMode(void);
void PlChar_RunPersonalAction(void);
void PlChar_RunPersonalActionSubMode(void);
void PlChar_StartFacingScript(void);
void PlChar_UpdateLinkedFacing(void);
void func_801CF3C0(void);
void func_801CFC7C(void);
s32  func_801CFEAC(void);
void PlChar_ClearFieldMode(void);
void PlChar_RunPersonalActionMode(void);
void PlChar_UpdateReiRouteMode(void);
void PlChar_UpdateRyuRouteMode(void);
void PlChar_UpdateTeepoRouteMode(void);
void PlChar_RunWalkInteractMode(void);

/* func_801B2D54 */
void Actor_EndRoute(void);

void PlChar_RunStepScriptTeepo(void);
void PlChar_StartTurn(void);
void PlChar_StartTurnRei(void);
/* func_801CE448 */
void PlChar_StartTurnRyu(void);
/* func_801CE628 */
void PlChar_RunStepScriptRyu(void);

#endif
