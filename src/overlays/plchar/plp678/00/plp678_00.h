#ifndef OVERLAY_PLCHAR_PLP678_00_H
#define OVERLAY_PLCHAR_PLP678_00_H

/* The plchar/plp678/00 overlay's local declarations. */

#include "overlays/plchar/plchar.h"

/* The image's map-cell probe, and whether its personal action plays the character's cue. */
#define CHAR_CELL_PROBE              PlChar_SpawnLinkedFromCell
#define CHAR_PERSONAL_ACTION_HAS_CUE 1

/* The SE id multiplier of this image's rare spawn cue. */
#define CHAR_SPAWN_CUE_SCALE         20

/* func_801B2D54 */
void Actor_EndRoute(void);

void PlChar_UpdatePecoRouteMode(void);
void PlChar_StartTurn(void);
void PlChar_RunStepScript(void);
void PlChar_RunAnimation(void);
void PlChar_RunPersonalActionMode(void);
void PlChar_RunPersonalActionSubMode(void);
void PlChar_FaceFreeDirection(void);
void PlChar_RunPersonalAction(void);
void PlChar_AdvancePaletteScript(void);
void PlChar_StartFacingScript(void);
void PlChar_ClearSlotRefIfUnused(void);
/* func_801CEC28 */
s32  PlChar_SpawnLinkedFromCell(s16 x, s16 y);
void PlChar_RunFacingTurnSubMode(void);
/* func_801CEF64 */
void PlChar_StartLinkedFacingTurn(void);
void PlChar_ReleaseSpawnedActor(void);
void PlChar_ClearModeIfUnused(void);
/* func_801CF348 */
void PlChar_CheckFacingClearance(void);
void PlChar_UpdateRyuAdultRouteMode(void);
void PlChar_StartFacingTurn(void);
void PlChar_RunStepScriptRyuAdult(void);
void PlChar_RunWalkInteractMode(void);
void PlChar_WalkStep(void);
void PlChar_RunFacingInteract(void);
void PlChar_AdvanceScript(void);
void PlChar_UpdateNinaAdultRouteMode(void);
void PlChar_StartTurnNinaAdult(void);
void PlChar_RunSpawnedActorTurnMode(void);
void PlChar_StartSpawnedActorTurn(void);
void PlChar_ClearModeIfSlotFree(void);

#endif
