/* magic117: one source file; the bytes show no boundary inside this image. */
#include "magic117_00.h"

typedef StepHandlers4 BMagicRestFadeStepHandlers;

static const BMagicRestFadeStepHandlers g_BMagicRestTintStepHandlers;

#include "overlays/bmagic/shared/BMagic_UpdateRingSteps.inc.c"

/* func_801EEC90 */
MATCH void BMagic_RestTintSet(void) {
    PartyMember** actor;

    actor = &g_Battle.selected_actor;
    GFX_PaletteFreeFadeTarget(*actor);
    SELF(PartyMember)->param.timer = GFX_PaletteAllocFade(*actor, 0, 0, 0, 1);
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 2;
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EED2C */
MATCH void Effect_BrightenPalette(void) {
    /* kept: a helper taking the step shares func_801EF0F8's body but drops retail's 16-byte frame here, 4 bytes short; the channels need ++ and --. */
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.r++;
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.g++;
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.b++;
    if (++SELF(PartyMember)->arg.count == 0x10) {
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EEE40 */
MATCH void BMagic_RestDim(void) {
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.r--;
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.g--;
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.b--;
    if (--SELF(PartyMember)->arg.count == 0) {
        if (--SELF(PartyMember)->timer != 0) {
            SELF(PartyMember)->header.mode--;
        } else {
            GFX_PaletteFreeFadeTarget(g_Battle.selected_actor);
            Battle_FadePoisonedBattler(g_Battle.target_selector);
            SELF(PartyMember)->header.mode++;
        }
    }
}

/* Shared code, placed here for link order. */
#include "shared/Effect_PlayOnce.inc.c"

/* func_801EF000 */
MATCH static void BMagic_RestTintTask(void) {
    BMagicRestFadeStepHandlers handlers;

    handlers = g_BMagicRestTintStepHandlers;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartPaletteFade.inc.c"

/* func_801EF0F8 */
MATCH static void BMagic_RestDarken(void) {
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.r--;
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.g--;
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.b--;
    if (++SELF(PartyMember)->arg.count == 0x10) {
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EF20C */
MATCH static void BMagic_RestLighten(void) {
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.r++;
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.g++;
    g_PaletteFades[SELF(PartyMember)->param.timer].offset.b++;
    if (--SELF(PartyMember)->arg.count == 0) {
        GFX_PaletteFreeFadeTarget(g_Battle.selected_actor);
        Battle_FadePoisonedBattler(g_Battle.target_selector);
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EF344 */
MATCH static void Effect_PlayOnce_801EF344(void) {
    BATTLE_PLAY_ONCE();
}

/* D_801EEC14 */
static const BMagicRestFadeStepHandlers g_BMagicRestTintStepHandlers = {
    {Effect_StartPaletteFade, BMagic_RestDarken, BMagic_RestLighten, Effect_PlayOnce_801EF344}
};
