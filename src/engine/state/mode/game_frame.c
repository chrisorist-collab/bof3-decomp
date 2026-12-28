/* The frame run of the scene, menu, ability menu and shisu modes. */
#include "engine/game/00/game_00.h"
#include "hooks/online.h"

/* func_80199308 */
MATCH void Game_RunSceneFrame(void) {
    Party_RunFrame();
    Camera_Update();
    Area_DrawIndicator();
    Area_UpdateParty();
    Area_QueuePartyDraw();
    Area_AssignDrawLayers();
    Actor_DispatchAll();
    Actor_PaletteFadesApply();
    Area_SceneDraw();
}

/* func_80199368 */
MATCH void Game_MenuUpdateFrame(void) {
    Game_ScenarioUpdate();
    Menu_DispatchStep();
    UI_PanelUpdateTasks();
    PORT(HOOK_ONLINE_RT_DRAW_FIELD_MAPPING();)
}

/* func_80199398 */
MATCH void Game_RunFieldFrame(void) {
    Camera_Update();
    Area_UpdateParty();
    Area_QueuePartyDraw();
    Area_QueueActors();
    Actor_DispatchAll();
    Area_SceneDraw();
    UI_PanelUpdateTasks();
    Menu_DispatchScreen();
}

/* func_801993F0 */
MATCH void Game_AbilityMenuUpdateFrame(void) {
    Menu_UpdateBateStep();
    UI_PanelUpdateTasks();
}

/* func_80199418 */
MATCH void Game_ShisuUpdateFrame(void) {
    func_801D0D80();
    UI_PanelUpdateTasks();
}
