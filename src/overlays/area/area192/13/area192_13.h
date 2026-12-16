#ifndef OVERLAY_WORLD04_AREA192_13_H
#define OVERLAY_WORLD04_AREA192_13_H

/* The world04/area192/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

#define CAMP_MESSAGE_CHARACTER_COUNT 5

enum {
    AREA192_ANSWER_COUNT     = 6,
    AREA192_TALK_MSG_BYTES   = 45,
    AREA192_DAY_OFFSET_COUNT = 13,
    AREA192_SPAWN_SET_COUNT  = 3,
    AREA192_SPAWN_SET_BYTES  = 104
};

/* D_801F380C */
extern ScriptSelectorSpec g_AreaDesertCampSecondAnswerArgs[AREA192_ANSWER_COUNT];
/* D_801F3818 */
extern u8                 g_AreaDesertCampSecondTalkMessages[AREA192_TALK_MSG_BYTES];
/* D_801F3848 */
extern u8                 g_AreaDesertCampSecondAltTalkMessages[AREA192_TALK_MSG_BYTES];
/* D_801F3878 */
extern u8                 g_AreaDesertCampSecondTalkCharIds[CAMP_MESSAGE_CHARACTER_COUNT];
/* D_801F3880 */
extern u8                 g_AreaDesertCampSecondDayOffsets[AREA192_DAY_OFFSET_COUNT];
/* D_801F3890 */
extern u8                 g_AreaDesertCampSecondIndexedMessages[AREA192_TALK_MSG_BYTES];
/* D_801F38C0 */
extern u8                 g_AreaDesertCampSecondIndexedRowOffsets[AREA192_DAY_OFFSET_COUNT];
/* D_801F38D0 */
extern u8                 g_AreaDesertCampSecondActorSpawns[AREA192_SPAWN_SET_COUNT][AREA192_SPAWN_SET_BYTES];

/* The selection record and its two step tables. */
/* The neighbour tables the cell lookup reads. */
/* Area_CampTalkMessage: the table of character ids has five entries; each message table
 * holds a row of nine entries per character, one per area column 0 to 8. */
#define CAMP_MESSAGE_ROW_SIZE  9
#define CAMP_MESSAGE_AREA_LAST (CAMP_MESSAGE_ROW_SIZE - 1)

/* The five character ids, the per-area row offsets and the two result rows
 * Area_CampTalkMessage picks between. */
/* The spawn-row table the selection pass walks, one row set per mode. */
extern u8* g_AreaDesertCamp2SpawnRows[AREA192_SPAWN_SET_COUNT];

/* The area flag word, the cue timer and the three scene bytes. */

/* The game-overlay state bytes the request paths write. */

/* The published field work row and the state byte the reset writes. */

/* The cell lookup the selection pass runs. */

void Area_BreakCampEvent(void);
u16  Area_CampTalkMessage(u8 character_id);
void Area_DesertCampResetClockOnFlag(void);

#endif
