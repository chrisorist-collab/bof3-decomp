#ifndef OVERLAY_PLCHAR_PLP457_00_H
#define OVERLAY_PLCHAR_PLP457_00_H

/* The plchar/plp457/00 overlay's local declarations. */

/* Rei and Momo each dispatch one half of the same table. */
#define PLCHAR_REI_ROUTE_STEPS (2 * PLCHAR_ROUTE_STEPS)
#include "overlays/plchar/plchar.h"

extern Callback D_801CF90C[PLCHAR_ROUTE_STEPS];

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE 20

void PlChar_ClaimLinkSlot(void);
void PlChar_PollScriptRequest(void);
void PlChar_StartFreeFacing(void);
void PlChar_AdvanceScript(void);
void PlChar_ClearFieldMode(void);
void PlChar_RunFacingInteract(void);
void PlChar_UpdateLinkSlotMode(void);
void PlChar_UpdateMomoRouteMode(void);
void PlChar_UpdateReiRouteMode(void);
void PlChar_UpdateRyuAdultRouteMode(void);
void PlChar_RunWalkInteractMode(void);
void PlChar_WalkStep(void);

/* func_801B2D54 */
void Actor_EndRoute(void);

void PlChar_RunStepScript(void);
void PlChar_RunStepScriptMomo(void);
void PlChar_RunStepScriptRyuAdult(void);
void PlChar_StartNearestFacingTurn(void);
void PlChar_StartTurn(void);
void PlChar_StartTurnMomo(void);

#endif
