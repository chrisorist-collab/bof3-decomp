/* Runs Area_RunStep and then Area_UpdateSubStepByWork0. */
/* func_801F34A0 */
MATCH void Area_RunStepAndSubStep(void) {
    Area_RunStep();
    Area_UpdateSubStepByWork0();
}
