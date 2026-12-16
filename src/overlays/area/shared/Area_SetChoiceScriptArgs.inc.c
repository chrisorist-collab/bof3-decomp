/* func_801F2C04 */
MATCH void Area_SetChoiceScriptArgs(void) {
    Actor* record;

    record = g_ScriptActor;
    MESSAGE_REQUEST_CLEAR();
#ifdef AREA_SELECTION_SPEC
    record->args[0] = AREA_SELECTION_SPEC[g_UIMessageChoice].script_id;
#else
    record->args[0] = AREA_SELECTION_FIRST[g_UIMessageChoice * 2];
#endif
    /* FAKE: retail reloads the selection after the 0x18 store. */
    FAKE_BARRIER();
#ifdef AREA_SELECTION_SPEC
    record->args[1] = AREA_SELECTION_SPEC[g_UIMessageChoice].mirror;
#else
    record->args[1] = AREA_SELECTION_SECOND[g_UIMessageChoice * 2];
#endif
}
