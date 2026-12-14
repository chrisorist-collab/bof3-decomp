#ifndef OVERLAY_PLCHAR_PLP27A_00_H
#define OVERLAY_PLCHAR_PLP27A_00_H

/* The plchar/plp27a/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

extern Callback D_801CF90C[PLCHAR_GARR_FIELD_STEPS];

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE 20

void PlChar_AdvanceScript(void);
void PlChar_ClearFieldMode(void);
void PlChar_RunFacingInteract(void);
void PlChar_UpdateGarrFieldTaskMode(void);
void PlChar_UpdateGarrRouteMode(void);
void PlChar_UpdateRyuAdultRouteMode(void);
void PlChar_RunWalkInteractMode(void);
void PlChar_WalkStep(void);

void PlChar_RunGarrFieldTask(void);
void PlChar_TickPauseTimer(void);

/* func_801B2D54 */
void Actor_EndRoute(void);

void PlChar_RunStepScript(void);
void PlChar_RunStepScriptGarr(void);
void PlChar_StartFacingTurn(void);
void PlChar_StartTurn(void);

#endif
