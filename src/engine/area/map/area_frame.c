/* The area frame and the loading frame. */
#include "engine/game/00/game_00.h"
#include "hooks/online.h"

/* func_801991B8 */
MATCH void Area_RunFrame(void) {
    Actor_UpdateScrollMode();
    Area_StepPartyActors();
    Party_RunFrame();
    Actor_RunInteractions();
    Camera_Update();
    Area_UpdateParty();
    Area_QueuePartyDraw();
    Area_QueueActors();
    Actor_DispatchAll();
    GFX_PaletteUpdateAnimations();
    Actor_PaletteFadesApply();
    HOOK_ONLINE_FIELD_FRAME();
    Area_SceneDraw();
}

/* func_80199230 */
MATCH void Area_RunScenarioFrame(void) {
    Game_ScenarioUpdate();
    UI_PanelUpdateTasks();
    Actor_UpdateScrollMode();
    Area_StepPartyActors();
    Party_RunFrame();
    Actor_RunInteractions();
    Camera_Update();
    Area_UpdateParty();
    Area_QueuePartyDraw();
    Area_QueueActors();
    Actor_DispatchAll();
    GFX_PaletteUpdateAnimations();
    Actor_PaletteFadesApply();
    Area_SceneDraw();
}

/* func_801992B8 */
MATCH void Area_RunLoadingFrame(void) {
    Camera_Update();
    Area_UpdateParty();
    Area_QueuePartyDraw();
    Area_QueueActors();
    Actor_DispatchAll();
    Actor_PaletteFadesApply();
    HOOK_ONLINE_LOADING_FRAME();
    Area_SceneDraw();
}
