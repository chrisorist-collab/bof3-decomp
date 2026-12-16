#include "engine/game/00/game_00.h"

/* Makes the current actor semi-transparent. */
/* func_801C2438 */
MATCH void Actor_SetSemiTransparent(void) {
    Actor* actor;
    u16*   entry;
    u16    color;
    s32    i;
    uptr   base;
    u8     field;

    i     = 0;
    base  = (uptr)GAME_PALETTE_MIRROR;
    actor = SELF(Actor);
    do {
        entry = (u16*)(i * 2 + ((actor->vars[2] << 6) + base));
        color = *entry;
        i += 1;
        *entry = (color | PSX_COLOR_STP_BIT);
    } while (i < 31);
    SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    field                                        = SELF(Actor)->vars[2];
    g_GfxPalettePending                          = 1;
    GAME_PALETTE_MIRROR_U16[(field << 5) + 0x1F] = 0;
}
