#ifndef OVERLAY_PLCHAR_PLP349_00_H
#define OVERLAY_PLCHAR_PLP349_00_H

/* The plchar/plp349/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The image's map-cell probe, and whether its personal action plays the character's cue. */
#define CHAR_CELL_PROBE              PlChar_SpawnLinkedFromCell
#define CHAR_PERSONAL_ACTION_HAS_CUE 0

/* D_801CF5EC */
extern PORT(const) Callback g_PlCharTeepoRouteStepHandlers[PLCHAR_ROUTE_STEPS];

/* func_801CEC18 */
s32 PlChar_SpawnLinkedFromCell(s16 x, s16 y);

void PlChar_AdvancePaletteScript(void);
void PlChar_ClearPanelModeIfUnused(void);
void PlChar_ClearSlotRefIfUnused(void);
void PlChar_RunFacingTurnSubMode(void);
void PlChar_RunPersonalAction(void);
void PlChar_RunPersonalActionSubMode(void);
void PlChar_StartFacingScript(void);
void PlChar_UpdateLinkedFacing(void);
/* func_801CE698 */
void PlChar_FaceFreeDirection(void);
/* func_801CEF54 */
void PlChar_StartFacingTurn(void);
void PlChar_ClearFieldMode(void);
void PlChar_RunPersonalActionMode(void);
void PlChar_UpdateReiRouteMode(void);
void PlChar_UpdateTeepoRouteMode(void);

/* func_801B2D54 */
void Actor_EndRoute(void);

void PlChar_RunStepScriptTeepo(void);
void PlChar_StartTurn(void);
void PlChar_StartTurnTeepo(void);

#endif
