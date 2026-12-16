#ifndef OVERLAY_WORLD04_AREA192_13_H
#define OVERLAY_WORLD04_AREA192_13_H

/* The world04/area192/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The selection record and its two step tables. */
extern u8 D_801F380C[];
extern u8 D_801F380D[];
extern u8 D_801F3890[];
/* The neighbour tables the cell lookup reads. */
extern u8 D_801F38C0[];
/* Area_CampTalkMessage: the table of character ids has five entries; each message table
 * holds a row of nine entries per character, one per area column 0 to 8. */
#define CAMP_MESSAGE_CHARACTER_COUNT 5
#define CAMP_MESSAGE_ROW_SIZE        9
#define CAMP_MESSAGE_AREA_LAST       (CAMP_MESSAGE_ROW_SIZE - 1)
extern u8 D_801F3818[];
extern u8 D_801F3848[];

/* The five character ids, the per-area row offsets and the two result rows
 * Area_CampTalkMessage picks between. */
extern u8  D_801F3878[];
extern u8  D_801F3880[];
/* The spawn-row table the selection pass walks, one row set per mode. */
extern u8* g_AreaDesertCamp2SpawnRows[];

/* The area flag word, the cue timer and the three scene bytes. */

/* The game-overlay state bytes the request paths write. */

/* The published field work row and the state byte the reset writes. */

/* The cell lookup the selection pass runs. */

void Area_BreakCampEvent(void);
u16  Area_CampTalkMessage(u8 character_id);
void Area_DesertCampResetClockOnFlag(void);

#endif
