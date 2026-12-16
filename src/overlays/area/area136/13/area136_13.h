#ifndef OVERLAY_WORLD03_AREA136_13_H
#define OVERLAY_WORLD03_AREA136_13_H

/* The world03/area136/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

#define AREA136_BOOST_COUNTER_ACTOR_SELECTIONS_BYTES 24
#define AREA136_ANSWER_SCRIPT_MESSAGES_COUNT         2
#define AREA136_BOOST_COUNTER_CHOICE_MESSAGES_COUNT  2
#define AREA136_BOOST_COUNTER_WALK_LIMITS_BYTES      2

/* The per-scene y limit bytes the walk step reads, in 16.16 units. */
/* The field step bytes the palette path tests. */
/* The request value blob the selection handlers index. */
extern u8  g_AreaBoostCounterActorSelections[AREA136_BOOST_COUNTER_ACTOR_SELECTIONS_BYTES];
/* The request value tables indexed by the selection byte. */
extern u16 g_AreaAnswerScriptMessages[AREA136_ANSWER_SCRIPT_MESSAGES_COUNT];

extern u16 g_AreaBoostCounterChoiceMessages[AREA136_BOOST_COUNTER_CHOICE_MESSAGES_COUNT];
extern u8  g_AreaBoostCounterWalkLimits[AREA136_BOOST_COUNTER_WALK_LIMITS_BYTES];
/* The world slot counter and its active-step byte. */
/* The request selector and the bytes the cancel path sets. */
/* The area type byte the request selector reads. */
extern u8  D_801FD288;

/* The map marker the room layout steps draw. */

void Area_ActorWalkWhileWithinLimit(void);
void Area_AddCameraOffsetY2(void);
void Area_AnswerPickMessageScript(void);
void Area_BoostAnswerMessage(void);
void Area_AnswerStartEvent(void);
void Area_BoostAnswerEvent0(void);
void Area_BoostCounterSetCellCode10(void);
void Area_BoostCounterSetCellCode51(void);
void Area_SpawnLeaderEffect1(void);
void Area_SpawnMember1Effect1(void);
void Area_SpawnMember1Effect2(void);
void Area_SpawnMember1Effect3(void);
void Area_SpawnMember2Effect2(void);
void Area_SubCameraOffsetY2(void);
/* func_801F3018 */
void Area_BoostCounterCheckRange(void);
/* func_801F33BC */
void Area_BoostCounterUpdateCellScript(void);

#endif
