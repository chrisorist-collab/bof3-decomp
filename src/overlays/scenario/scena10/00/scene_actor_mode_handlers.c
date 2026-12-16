#include "scena10_00.h"

/* D_801FE80C */
PORT(const)
Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] = {Scene_PartsWindowsStart, Scene_PartsWindowsGrow,
                                                               Scene_PartsWindowsShow, Scene_PartsWindowsShrink,
                                                               Scene_ClearActor};

/* D_801FE820 */
PORT(const)
Callback g_SceneActorModeHandlers[SCENE_ACTOR_MODE_HANDLER_COUNT] = {Scene_PartsBoardStart, Scene_PartsBoardSelect,
                                                                     Scene_PartsBoardShow, Scene_ClearActor};
