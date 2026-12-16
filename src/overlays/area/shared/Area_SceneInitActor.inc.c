/* Marks the work flags, looks up scene record 0x158, loads byte 0x29
 * with 5, clears the tint bytes and moves the handler to state 1.
 */
/* func_801F3124 (area104), func_801F3078 (area121) */
MATCH void Area_SceneInitActor(void) {
    Area_SetupSceneSpriteActor(0x158);
}
