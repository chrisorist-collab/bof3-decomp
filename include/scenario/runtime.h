#ifndef SCENARIO_RUNTIME_H
#define SCENARIO_RUNTIME_H

#include "types.h"

/* GAME.EMI runtime functions called by scenario overlays. */
/* The party-selection command returns a status: the retail returns 1 on its three early exits (addiu $v0,$zero,0x1 in
 * the delay slots at 0x801BE22C, 0x801BE2F4 and 0x801BE4C0) and 0 on the normal path (addu $v0,$zero,$zero at
 * 0x801BE51C). */

/* Plain braces, not do { } while (0): with GCC 2.7.2 the do-while moves the `sw ra` save in scena04 and breaks the
   match. */
/* Stream in the family, empty the party, join the three members in stream order and restage the party palettes. */
#define SCENE_SET_PARTY(a, b, c)           \
    {                                      \
        EMI_PartyLoadArchives(a, b, c, 0); \
        g_Game.party_size = 0;             \
        Party_MemberJoin(a);               \
        Party_MemberJoin(b);               \
        Party_MemberJoin(c);               \
        Party_LoadPalettes();              \
    }

/* As SCENE_SET_PARTY, without the palette restage. */
#define SCENE_SET_PARTY_NO_RESTAGE(a, b, c) \
    {                                       \
        EMI_PartyLoadArchives(a, b, c, 0);  \
        g_Game.party_size = 0;              \
        Party_MemberJoin(a);                \
        Party_MemberJoin(b);                \
        Party_MemberJoin(c);                \
    }

/* Cross-overlay scenario routines called from paired area overlays. */
/* func_801F8850 */
void Scene_BeginManmoFight(void);
/* func_801FD34C */
s8   Scene_StepJumpMove(void* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags);
/* func_801FD734 */
void Scene_SelectPickupScript(void);
/* func_801FD814 */
void Scene_SpawnPartsWindows(void);

#endif
