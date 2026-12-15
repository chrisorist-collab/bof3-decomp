/* func_801F2C04 */
MATCH void Area_StartScriptSelectionEvent(void) {
    Scene_StartEvent(0x2C, 0);
    g_SaveData.scene_event.selection = AREA_SCRIPT_SELECTION;
}
