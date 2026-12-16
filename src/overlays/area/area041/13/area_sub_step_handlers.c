#include "area041_13.h"

/* D_801F567C */
PORT(const)
Callback g_AreaSubStepHandlers[AREA041_SUB_STEP_HANDLERS_COUNT] = {Area_TintStart, Area_TintRise, Area_TintSlide,
                                                                   Area_TintDown};
