/* Shared by 10 units; verify every image after a change. */
/* func_801F7288 (scena11), func_801F78D0 (scena09), func_801F7A78 (scena05), func_801F7D14 (scena13), func_801F7F50 (scena10), func_801F7FC4 (scena01), func_801F8DA8 (scena03), func_801F9CAC (scena15), func_801FA294 (scena08), func_801FA65C (scena07) */
MATCH void Scene_RunFrame(void) {
    SYS_DISPATCH_BYTE(g_SceneFrameHandlers, g_ScenarioMode);
}
