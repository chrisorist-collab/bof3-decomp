#ifndef SCENARIO_PARTY_H
#define SCENARIO_PARTY_H

#include "common/geometry.h"
#include "game/character.h"
#include "gfx/prim.h"
#include "types.h"
#include "match/match.h"

#define PARTY_FLAGS                  0x80144F59u

#define PARTY_FIELD_ORDER_BASE       0x80144F5Au
#define PARTY_BATTLE_ORDER_BASE      0x80144F5Du

#define FORMATION_COUNT              10
#define FORMATION_NAME_LENGTH        7
#define FORMATION_ARROW_VERTEX_COUNT 3

/*
 * Party ordering, formation, standby, and zenny.
 *
 * The order arrays hold CHAR_ID_* values, not record slots; resolve one
 * through the map below before indexing the 0xA4 character records. See
 * @source: wiki:data/records#character-and-master-data.
 *
 * The byte at 0x80144F58 has two readings: front-end code uses it as the
 * formation index, battle/battle/15 as a menu mode. The address stays; the two
 * meanings stay separate.
 */

/* Swap the bytes two pointers address, as the menu overlays swap two entries of a party order array or of the standby list. */
static inline void Menu_SwapEntries(u8* first, u8* second) {
    u8 temp;

    temp    = *first;
    *first  = *second;
    *second = temp;
}

/* One party formation: its name as the formation menu prints it (the length is what centres it) and the screen
 * offset of each party member from the formation origin. */
typedef struct FormationLayout {
    char name[FORMATION_NAME_LENGTH];
    u8   name_length;
    Pos2 offsets[PARTY_SLOT_COUNT];
} FormationLayout;

ASSERT_OFFSET(FormationLayout, name_length, 0x07);
ASSERT_OFFSET(FormationLayout, offsets, 0x08);
ASSERT_SIZE(FormationLayout, 0x14);

/* The party members of a formation preview in drawing order, back to front. */
typedef struct FormationOrder {
    u8 members[PARTY_SLOT_COUNT];
} FormationOrder;

ASSERT_SIZE(FormationOrder, 0x3);

/* The party record the save block stores at 0x680: the formation byte, the menu flags and the two
 * order rows. The runtime order rows are the g_PartyOrders table. */
typedef struct PartyOrders {
    /* 0x00 */ u8 formation;
    /* 0x01 */ u8 menu_flags;
    /* 0x02 */ u8 order[PARTY_ORDER_COUNT][PARTY_SLOT_COUNT];
} PartyOrders;

ASSERT_OFFSET(PartyOrders, menu_flags, 0x01);
ASSERT_OFFSET(PartyOrders, order, 0x02);
ASSERT_SIZE(PartyOrders, 0x08);

/* The field and battle party order rows, indexed by PartyOrder; each row holds character ids or
 * FORMATION_SLOT_EMPTY. Party_CountOrder reads a row as base + order * PARTY_SLOT_COUNT. */
/* D_80144F5A */
FAKE_ALIAS_DECL(u8 g_PartyOrders[PARTY_ORDER_COUNT][PARTY_SLOT_COUNT]);
/* Stored character id -> character-record slot (Observed: `sel = map[party_order[slot]]`). */

/* The formation table as one block, so the preview copies all of it to the stack. */
typedef struct Formations {
    FormationLayout layouts[FORMATION_COUNT];
} Formations;

ASSERT_SIZE(Formations, 0xc8);

extern Formations     g_MenuFormations;
extern FormationOrder g_MenuFormationOrder;
/* D_801D8B9C (bate), D_801D9BC0 (shisu), D_801E5898 (shop), D_801EC9B4 (start/08) */
extern Offset2        g_MenuFormationArrow[FORMATION_ARROW_VERTEX_COUNT];
/* D_801D8F18 (bate), D_801D9EF8 (shisu), D_801E6114 (shop), D_801ED6A8 (start/08) */
extern Offset2        g_MenuFormationArrowTurned[FORMATION_ARROW_VERTEX_COUNT];
/* D_801D8F30 (bate), D_801D9F10 (shisu), D_801E612C (shop), D_801ED6C0 (start/08) */
extern Offset2        g_MenuFormationSpots[PARTY_SLOT_COUNT];
#define MENU_FORMATION_FRAME_LEFT_COUNT   11
#define MENU_FORMATION_FRAME_MIDDLE_COUNT 3
#define MENU_FORMATION_FRAME_RIGHT_COUNT  7

extern SpriteRunPart g_MenuFormationFrameLeft[MENU_FORMATION_FRAME_LEFT_COUNT];
extern SpriteRunPart g_MenuFormationFrameMiddle[MENU_FORMATION_FRAME_MIDDLE_COUNT];
extern SpriteRunPart g_MenuFormationFrameRight[MENU_FORMATION_FRAME_RIGHT_COUNT];

#endif
