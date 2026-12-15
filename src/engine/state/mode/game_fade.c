/* The white and black fade dispatch and start. */
#include "engine/game/00/game_00.h"
#include "platform/seams.h"

/* func_801A3594 */
MATCH void Game_FadeDispatchWhite(void) {
    Psx_GameFadeGuardStepOrContinue(SELF(Actor)->vars[1], ARRAY_COUNT(g_GameFadeWhiteStepHandlers),
                                    g_CurrentActor->fade_slot, ARRAY_COUNT(g_PaletteFades),
                                    g_CurrentActor->fade_slot < ARRAY_COUNT(g_PaletteFades) &&
                                        g_PaletteFades[g_CurrentActor->fade_slot].target == PALETTE_OWNER(SELF(Actor)),
                                    GFX_PaletteFreeFade, &g_CurrentActor->interaction_flags,
                                    ACTOR_INTERACTION_FADE_WHITE, &SELF(Actor)->header.mode, SELF(Actor)->vars[0],
                                    &SELF(Actor)->vars[1], GAME_FADE_WHITE_STEP_START);
    g_GameFadeWhiteStepHandlers[SELF(Actor)->vars[1]]();
}

/* func_801A35D8 */
MATCH void Game_FadeStartWhite(void) {
    g_CurrentActor->fade_slot =
        GFX_PaletteAllocFade(SELF(u8), COLOR_CHANNEL_MAX, COLOR_CHANNEL_MAX, COLOR_CHANNEL_MAX, 1);
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    SELF(Actor)->vars[1] = GAME_FADE_WHITE_STEP_UPDATE;
}

/* func_801A3648 */
MATCH void Game_FadeWhiteUpdate(void) {
    u8 index;

    index = g_CurrentActor->fade_slot;
    if (g_PaletteFades[index].offset.r != 0) {
        g_PaletteFades[index].offset.r -= 1;
    }
    index = g_CurrentActor->fade_slot;
    if (g_PaletteFades[index].offset.g != 0) {
        g_PaletteFades[index].offset.g -= 1;
    }
    index = g_CurrentActor->fade_slot;
    if (g_PaletteFades[index].offset.b != 0) {
        g_PaletteFades[index].offset.b -= 1;
    }
    index = g_CurrentActor->fade_slot;
    if ((g_PaletteFades[index].offset.b + g_PaletteFades[index].offset.g + g_PaletteFades[index].offset.r) == 0) {
        GFX_PaletteFreeFade(index);
        g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_FADE_WHITE;
        SELF(Actor)->header.mode = SELF(Actor)->vars[0];
        SELF(Actor)->vars[1]     = GAME_FADE_WHITE_STEP_START;
    }
}

/* func_801A37D4 */
MATCH void Game_FadeDispatchBlack(void) {
    Psx_GameFadeGuardStepOrContinue(SELF(Actor)->vars[1], ARRAY_COUNT(g_GameFadeBlackStepHandlers),
                                    g_CurrentActor->fade_slot, ARRAY_COUNT(g_PaletteFades),
                                    g_CurrentActor->fade_slot < ARRAY_COUNT(g_PaletteFades) &&
                                        g_PaletteFades[g_CurrentActor->fade_slot].target == PALETTE_OWNER(SELF(Actor)),
                                    GFX_PaletteFreeFade, &g_CurrentActor->interaction_flags,
                                    ACTOR_INTERACTION_FADE_BLACK, &SELF(Actor)->header.mode, SELF(Actor)->vars[0],
                                    &SELF(Actor)->vars[1], GAME_FADE_BLACK_STEP_START);
    g_GameFadeBlackStepHandlers[SELF(Actor)->vars[1]]();
}

/* func_801A3818 */
MATCH void Game_FadeStartBlack(void) {
    g_CurrentActor->fade_slot = GFX_PaletteAllocFade(SELF(u8), 0, 0, 0, 1);
    SELF(Actor)->vars[1]      = GAME_FADE_BLACK_STEP_UPDATE;
}

/* func_801A386C */
MATCH void Game_FadeBlackUpdate(void) {
    u8 index;

    if (g_PaletteFades[g_CurrentActor->fade_slot].offset.r < COLOR_CHANNEL_MAX) {
        g_PaletteFades[g_CurrentActor->fade_slot].offset.r = g_PaletteFades[g_CurrentActor->fade_slot].offset.r + 1;
    }
    if (g_PaletteFades[g_CurrentActor->fade_slot].offset.g < COLOR_CHANNEL_MAX) {
        g_PaletteFades[g_CurrentActor->fade_slot].offset.g = g_PaletteFades[g_CurrentActor->fade_slot].offset.g + 1;
    }
    if (g_PaletteFades[g_CurrentActor->fade_slot].offset.b < COLOR_CHANNEL_MAX) {
        g_PaletteFades[g_CurrentActor->fade_slot].offset.b = g_PaletteFades[g_CurrentActor->fade_slot].offset.b + 1;
    }
    index = g_CurrentActor->fade_slot;
    if ((g_PaletteFades[index].offset.b + g_PaletteFades[index].offset.g + g_PaletteFades[index].offset.r) ==
        3 * COLOR_CHANNEL_MAX) {
        GFX_PaletteFreeFade(index);
        GAME_WORK_AREA_PTR->interaction_flags = GAME_WORK_AREA_PTR->interaction_flags & ~ACTOR_INTERACTION_FADE_BLACK;
        SELF(Actor)->header.mode              = SELF(Actor)->vars[0];
        SELF(Actor)->vars[1]                  = GAME_FADE_BLACK_STEP_START;
    }
}

/* func_801A3A08 */
MATCH void Game_RunAreaAction(void) {
    Actor* actor;
    u16    mode;

    actor = SELF(Actor);
    if (!(actor->header.flags & ACTOR_FLAG_HIDDEN)) {
        mode = actor->vars[3];
        /* Retail shares one dispatch tail for both mode tests. */
        if ((u8)mode == 1 || (u32)(mode - 3) < 2)
            goto dispatch;
    } else if (actor->vars[3] == 4) {
        goto dispatch; /* Retail shares one dispatch tail for both mode tests. */
    }
    if (((g_CurrentActor)->action_index & 0x7F) != 0x7F) {
    dispatch:
        AreaAction_Run(g_Game.members[0].chr.character_id);
    } else {
        GAME_WORK_AREA_PTR->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    }
}
