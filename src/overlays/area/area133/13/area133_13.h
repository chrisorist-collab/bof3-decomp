#ifndef OVERLAY_WORLD03_AREA133_13_H
#define OVERLAY_WORLD03_AREA133_13_H

/* The world03/area133/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

#define AREA133_BOAT_ACTOR_SELECTIONS_BYTES 12
#define AREA133_BOAT_ROUTE_CHOICES_COUNT    6

/* The per-choice script entry bytes the confirm step copies into the work record. */
typedef struct MessageChoiceEntry {
    u8 route_id;   /* 0x0 */
    u8 route_flag; /* 0x1 */
} MessageChoiceEntry;

ASSERT_SIZE(MessageChoiceEntry, 2);

extern u8                 g_AreaBoatActorSelections[AREA133_BOAT_ACTOR_SELECTIONS_BYTES];
extern MessageChoiceEntry g_AreaBoatRouteChoices[AREA133_BOAT_ROUTE_CHOICES_COUNT];

#endif
