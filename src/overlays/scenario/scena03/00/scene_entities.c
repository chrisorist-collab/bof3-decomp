/* scena03: entity setup. */
#include "scena03_00.h"

#include "overlays/scenario/shared/Scene_DispatchEntity.inc.c"

/* func_801F6EB4 */
MATCH void Scene_SpawnAfterimages(void) {
    u8*    work;
    u8*    data;
    Actor* cell;
    u8     cell4;
    u32    cell3;
    s16*   scratch;

    SELF(Actor)->vars[0] = Actor_FindFreeField();
    if (SELF(Actor)->vars[0] == GAME_NONE) {
        return;
    }

    g_Actors[SELF(Actor)->vars[0]].header.flags = ACTOR_FLAG_IN_USE;
    SELF(Actor)->vars[1]                        = Actor_FindFreeField();
    if (SELF(Actor)->vars[1] == GAME_NONE) {
        g_Actors[SELF(Actor)->vars[0]].header.flags = 0;
        return;
    }

    scratch                                     = (s16*)g_ScratchPad.cells.bytes;
    data                                        = (u8*)g_SceneAfterimageSetup;
    g_Actors[SELF(Actor)->vars[1]].header.flags = ACTOR_FLAG_IN_USE;
    work                                        = SELF(u8);
    *scratch                                    = work[3];
    Actor_SpawnPartyFromRecord(data);
    Script_Begin(0x61, 0xC);
    *scratch = work[4];
    Actor_SpawnPartyFromRecord(data);
    Script_Begin(0x61, 0xC);
    SELF_SET(work);

    g_Actors[work[3]].pos.x.fixed += ONE;
    g_Actors[work[3]].pos.y.fixed -= ONE;
    g_Actors[work[4]].pos.x.fixed -= ONE;
    g_Actors[work[4]].pos.y.fixed += ONE;
    g_Actors[work[3]].header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    g_Actors[SELF(Actor)->vars[1]].header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    cell                                    = SELF(Actor);
    cell4                                   = cell->vars[1];
    cell3                                   = cell->vars[0];
    g_ActorTintFlags[cell4 * sizeof(Actor)] = 0;
    g_ActorTintFlags[cell3 * sizeof(Actor)] = 0;
    GFX_PaletteAllocFade(&g_Actors[work[3]], 15, 0, 0, 1);
    GFX_PaletteAllocFade(&g_Actors[work[4]], 0, 0, 15, 1);
    SELF(Actor)->timer       = 4;
    SELF(Actor)->header.mode = 1;
}

/* func_801F7260 */
MATCH void Scene_StepAfterimages(void) {
    if (SELF(Actor)->timer != 0) {
        g_Game.members->header.flags |= 0x40;
        SELF(Actor)->timer -= 1;
        return;
    }
    g_Game.members->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
    g_Actors[SELF(Actor)->vars[0]].header.flags = 0;
    g_Actors[SELF(Actor)->vars[1]].header.flags = 0;
    SELF(Actor)->header.mode                    = 2;
}

/* Shared code, placed here for link order. */
#include "shared/Actor_FreePaletteFades.inc.c"

/* func_801F73BC */
MATCH void Scene_BlitGlyphFrame(void) {
    RECT     rect;
    DR_MOVE* prim;

    if (SELF(Actor)->timer == 0) {
        prim = GFX_CURSOR(DR_MOVE);
        setRECT(&rect, g_SceneGlyphBlits[SELF(Actor)->header.mode].vx / 4 + 0x2C0,
                g_SceneGlyphBlits[SELF(Actor)->header.mode].vy + 0x100, 0x10, 0x28);
        SetDrawMove(prim, &rect, g_SceneGlyphBlits[0].vx / 4 + 0x2C0, g_SceneGlyphBlits[0].vy + 0x100);
        SELF(Actor)->header.mode++;
        SELF(Actor)->draw_layer = 0;
        SELF(Actor)->timer      = SELF(Actor)->header.mode;
        GFX_AddPrim(SELF(Actor)->draw_layer, sizeof(DR_MOVE));
        if (SELF(Actor)->header.mode == 4) {
            Actor_Clear();
        }
    } else {
        SELF(Actor)->timer--;
    }
}

/* func_801F7508 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_UpdateActorMode.inc.c"

#include "shared/Actor_StartFadePair.inc.c"

/* func_801F754C */
MATCH void Scene_FadePairStart(void) {
    ACTOR_START_FADE_PAIR(g_SceneFadePairSetup);
}

#include "shared/Actor_Reveal.inc.c"
