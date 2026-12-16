#ifndef OVERLAY_WORLD01_AREA049_14_H
#define OVERLAY_WORLD01_AREA049_14_H

/* The world01/area049/14 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

#define AREA049_PLANT_ACTOR_SELECTIONS_BYTES 12

enum {
    AREA049_ROUTE_BYTES        = 8,
    AREA049_CONVEYOR_BOX_COUNT = 7,
    AREA049_CHOICE_MSG_COUNT   = 2,
    AREA049_SWITCH_COUNT       = 9,
};

extern u8 g_AreaPlantActorSelections[AREA049_PLANT_ACTOR_SELECTIONS_BYTES];

extern u8                g_AreaRoutePoints[AREA049_ROUTE_BYTES];
/* D_801F5C08 */
extern FlaggedTriggerBox g_AreaPlantConveyorBoxes[AREA049_CONVEYOR_BOX_COUNT];
extern u16               g_AreaPlantChoiceMessages[AREA049_CHOICE_MSG_COUNT];
/* D_801F5CDC */
extern AreaSwitchTrigger g_AreaPlantSwitchTriggers[AREA049_SWITCH_COUNT];

/* A bare statement macro, used as a member's whole body. Clear the interaction bit; when the party confirmed
 * (the leader is character 6), run the script and store the two step bytes. */
#define AREA_INTERACT_CONFIRM(step_next)                                 \
    if (g_Game.members[0].chr.character_id == 6) {                       \
        g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING; \
        Game_SetScriptActive();                                          \
        g_ScenarioState.step     = 4;                                    \
        g_ScenarioState.sub_step = (step_next);                          \
    } else {                                                             \
        g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING; \
    }

/* The area-change flag handover; the trigger box containing a party member, or 0xFF. */

extern u16 g_AreaAnswerMessages[AREA049_CHOICE_MSG_COUNT];

#endif
