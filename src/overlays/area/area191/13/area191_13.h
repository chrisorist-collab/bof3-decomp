#ifndef OVERLAY_WORLD04_AREA191_13_H
#define OVERLAY_WORLD04_AREA191_13_H

/* The world04/area191/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

#define AREA191_DESERT_CAMP_TINT_MODE_HANDLERS_COUNT  4
#define AREA191_DESERT_CAMP_PULSE_STEP_HANDLERS_COUNT 3

#define CAMP_MESSAGE_CHARACTER_COUNT                  5

enum {
    AREA191_ANSWER_COUNT     = 6,
    AREA191_TALK_MSG_BYTES   = 45,
    AREA191_DAY_OFFSET_COUNT = 13,
    AREA191_SPAWN_SET_COUNT  = 3,
    AREA191_SPAWN_SET_BYTES  = 104
};

/* D_801F3C54 */
extern Callback           g_AreaDesertCampTintModeHandlers[AREA191_DESERT_CAMP_TINT_MODE_HANDLERS_COUNT];
/* D_801F41D0 */
extern ScriptSelectorSpec g_AreaDesertCampFirstAnswerArgs[AREA191_ANSWER_COUNT];
/* D_801F41DC */
extern Callback           g_AreaDesertCampPulseStepHandlers[AREA191_DESERT_CAMP_PULSE_STEP_HANDLERS_COUNT];
/* D_801F41E8 */
extern u8                 g_AreaDesertCampFirstTalkMessages[AREA191_TALK_MSG_BYTES];
/* D_801F4218 */
extern u8                 g_AreaDesertCampFirstAltTalkMessages[AREA191_TALK_MSG_BYTES];
/* D_801F4248 */
extern u8                 g_AreaDesertCampFirstTalkCharIds[CAMP_MESSAGE_CHARACTER_COUNT];
/* D_801F4250 */
extern u8                 g_AreaDesertCampFirstDayOffsets[AREA191_DAY_OFFSET_COUNT];
/* D_801F4260 */
extern u8                 g_AreaDesertCampFirstIndexedMessages[AREA191_TALK_MSG_BYTES];
/* D_801F4290 */
extern u8                 g_AreaDesertCampFirstIndexedRowOffsets[AREA191_DAY_OFFSET_COUNT];
/* D_801F42A0 */
extern u8                 g_AreaDesertCampFirstActorSpawns[AREA191_SPAWN_SET_COUNT][AREA191_SPAWN_SET_BYTES];

/* Area_CampTalkMessage: the table of character ids has five entries; each message table
 * holds a row of nine entries per character, one per area column 0 to 8. */
#define CAMP_MESSAGE_ROW_SIZE  9
#define CAMP_MESSAGE_AREA_LAST (CAMP_MESSAGE_ROW_SIZE - 1)

/* The five character ids, the per-area row offsets and the two result rows
 * Area_DesertCampFirstTalkMessage picks between. */

/* The area counter and the area flag store the selection pass reads. */

/* The neighbour tables the cell lookup reads. */
/* The spawn-row table the selection pass walks, one row set per mode. */
/* D_801F43D8 */
extern u8* g_AreaDesertCampSpawnRows[AREA191_SPAWN_SET_COUNT];

/* The published field work row and the state byte the reset writes. */

/* The draw pass this image's entry runs. */

/* Starts scene event 0x35 when the actor stands on an 0xA6 cell. */
/* The camp message the selection row picks. */

/* func_801F31E4 */
void Area_DesertCampPulseStart(void);
/* func_801F3BE0 */
void Area_DesertCampAdvanceDayOnFlag(void);

#endif
