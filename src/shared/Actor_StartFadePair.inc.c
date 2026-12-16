/* Takes two free actors, passes each to Actor_SpawnFromRecord with DATA, moves them one unit apart diagonally, makes both semi-transparent and starts palette fades (15, 0, 0) on the first and (0, 0, 15) on the second; sets the timer to 4 and mode 1. Returns if no actor is free. */
/* ACTOR_START_FADE_PAIR (area032 0x801F30EC, scena03 0x801F754C) */
#define ACTOR_START_FADE_PAIR(DATA)                                             \
    Actor* work;                                                                \
    u8*    data;                                                                \
    Actor* cell;                                                                \
    u8     cell4;                                                               \
    u32    cell3;                                                               \
    s16*   scratch;                                                             \
    SELF(Actor)->vars[0] = Actor_FindFreeField();                               \
    if (SELF(Actor)->vars[0] == GAME_NONE) {                                    \
        return;                                                                 \
    }                                                                           \
    g_Actors[SELF(Actor)->vars[0]].header.flags = 1;                            \
    SELF(Actor)->vars[1]                        = Actor_FindFreeField();        \
    if (SELF(Actor)->vars[1] == GAME_NONE) {                                    \
        g_Actors[SELF(Actor)->vars[0]].header.flags = 0;                        \
        return;                                                                 \
    }                                                                           \
    scratch                                     = g_ScratchPad.cells.halves;    \
    data                                        = (u8*)DATA;                    \
    g_Actors[SELF(Actor)->vars[1]].header.flags = 1;                            \
    work                                        = SELF(Actor);                  \
    *scratch                                    = work->vars[0];                \
    Actor_SpawnFromRecord(data);                                                \
    *scratch = work->vars[1];                                                   \
    Actor_SpawnFromRecord(data);                                                \
    SELF_SET(work);                                                             \
    g_Actors[work->vars[0]].pos.x.fixed -= ONE;                                 \
    g_Actors[work->vars[0]].pos.y.fixed += ONE;                                 \
    g_Actors[work->vars[1]].pos.x.fixed += ONE;                                 \
    g_Actors[work->vars[1]].pos.y.fixed -= ONE;                                 \
    g_Actors[work->vars[0]].header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;        \
    g_Actors[SELF(Actor)->vars[1]].header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT; \
    cell                                    = SELF(Actor);                      \
    cell4                                   = cell->vars[1];                    \
    cell3                                   = cell->vars[0];                    \
    g_ActorTintFlags[cell4 * sizeof(Actor)] = 0;                                \
    g_ActorTintFlags[cell3 * sizeof(Actor)] = 0;                                \
    GFX_PaletteAllocFade(&g_Actors[work->vars[0]], 15, 0, 0, 1);                \
    GFX_PaletteAllocFade(&g_Actors[work->vars[1]], 0, 0, 15, 1);                \
    SELF(Actor)->timer       = 4;                                               \
    SELF(Actor)->header.mode = 1;
