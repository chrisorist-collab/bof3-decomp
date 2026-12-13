#include "overlays/bmagic/shared/module.h"

/* Copy the module head's three state callbacks and run the one the shared spad step byte selects. */
/* func_801EEC10 (magic038), func_801EEC10 (magic048), func_801EEC10 (magic066), func_801EEC10 (magic075), func_801EEC10
   (magic100), func_801EEC10 (magic103), func_801EEC10 (magic120), func_801EEC10 (magic130), func_801EEC10 (magic145),
   func_801EEC10 (magic216), func_801EEC10 (magic222), BMagic_UpdateTaskSteps (magic002), func_801EEC1C (magic052), func_801EEC1C
   (magic111), func_801EEC1C (magic137), BMagic_UpdateBattlerMode (magic040), BMagic_UpdateRingSteps (magic096), BMagic_UpdateRingSteps (magic161),
   BMagic_UpdateEffectSteps (magic138), func_801EEC34 (magic039), func_801EEC34 (magic056), func_801EEC38 (magic017), func_801EEC50
   (magic151), func_801EEC64 (magic001), BMagic_DispatchMode (magic050), BMagic_DispatchMode (magic057), BMagic_DispatchMode (magic064)
*/
/* func_801EEC10 (magic038, magic048, magic050, magic066, magic075, magic100, magic103, magic120, magic130, magic145, magic216, magic222), func_801EEC18 (magic002), func_801EEC1C (magic052, magic111, magic137), func_801EEC20 (magic040), func_801EEC24 (magic096, magic161), func_801EEC28 (magic138), func_801EEC34 (magic039, magic056), func_801EEC38 (magic017), func_801EEC50 (magic057, magic151), func_801EEC64 (magic001), func_801EEC7C (magic064) */
MATCH void BMagic_DispatchMode(void) {
    MagicModuleStepHandlers handlers;

    handlers = g_BMagicModule.steps;
    handlers.steps[SELF(PartyMember)->header.mode]();
}
