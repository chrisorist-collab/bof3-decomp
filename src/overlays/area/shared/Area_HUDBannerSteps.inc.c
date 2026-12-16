/* Shared HUD banner slide-in, hold, and slide-out step bodies. */
#ifndef AREA_HUD_BANNER_STEPS_INC_C
#define AREA_HUD_BANNER_STEPS_INC_C

#define AREA_RAISE_HUD_BANNER_BODY(draw_banner)                     \
    Actor* actor;                                                   \
    s16    origin_y;                                                \
    actor           = SELF(Actor);                                  \
    origin_y        = actor->screen_y - 0xA;                        \
    actor->screen_y = origin_y;                                     \
    if (origin_y < 201) {                                           \
        actor->vars[0]++;                                           \
    }                                                               \
    if (g_WorldBannerState != 0 && SELF(Actor)->param.value != 0) { \
        goto force;                                                 \
    }                                                               \
    if (g_GameRequest == GAME_REQUEST_MESSAGE) {                    \
        goto force;                                                 \
    }                                                               \
    if (GAME_SCRIPT_ACTIVE() == 0) {                                \
        goto done;                                                  \
    }                                                               \
force:                                                              \
    SELF(Actor)->vars[0] = 3;                                       \
done:                                                               \
    draw_banner(0x5C, SELF(Actor)->screen_y)

#define AREA_COUNT_HUD_BANNER_HOLD_BODY(draw_banner)                \
    Actor* work;                                                    \
    work = SELF(Actor);                                             \
    if (work->param.value == 0) {                                   \
        work->timer++;                                              \
        work = SELF(Actor);                                         \
        if (work->timer >= 90) {                                    \
            work->param.value++;                                    \
        }                                                           \
    }                                                               \
    if (g_WorldBannerState != 0 && SELF(Actor)->param.value != 0) { \
        goto bump;                                                  \
    }                                                               \
    if (g_GameRequest == GAME_REQUEST_MESSAGE) {                    \
        goto bump;                                                  \
    }                                                               \
    if (GAME_SCRIPT_ACTIVE() == 0) {                                \
        goto done;                                                  \
    }                                                               \
bump:                                                               \
    SELF(Actor)->vars[0]++;                                         \
done:                                                               \
    draw_banner(0x5C, SELF(Actor)->screen_y)

#define AREA_STEP_HUD_BANNER_DOWN_BODY(draw_banner)                                                      \
    Actor* actor;                                                                                        \
    s16    origin_y;                                                                                     \
    actor           = SELF(Actor);                                                                       \
    origin_y        = actor->screen_y + 0xA;                                                             \
    actor->screen_y = origin_y;                                                                          \
    if (origin_y >= SCREEN_HEIGHT) {                                                                     \
        actor->vars[0] = 0;                                                                              \
    }                                                                                                    \
    if (g_WorldBannerState == 0 && g_GameRequest != GAME_REQUEST_MESSAGE && GAME_SCRIPT_ACTIVE() == 0) { \
        actor          = SELF(Actor);                                                                    \
        actor->vars[0] = 1;                                                                              \
    }                                                                                                    \
    draw_banner(0x5C, SELF(Actor)->screen_y)

#endif
