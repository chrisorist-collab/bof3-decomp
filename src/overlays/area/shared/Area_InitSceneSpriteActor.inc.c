/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */

/* func_801F3060 */
MATCH void Area_InitSceneSpriteActor(void) {
    Area_SetupSceneSpriteActor(AREA_SCENE_RECORD);
}
