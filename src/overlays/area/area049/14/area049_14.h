#ifndef OVERLAY_WORLD01_AREA049_14_H
#define OVERLAY_WORLD01_AREA049_14_H

/* The world01/area049/14 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

extern u8 g_AreaPlantActorSelections[];

extern u8 D_801F5C08[];

/* The facing and event flag of each six-byte trigger-box row. */
extern u8 D_801F5C0C[];
extern u8 D_801F5C0D[];

extern u16 g_AreaPlantChoiceMessages[2];

/* The cell pair, facing and cue id of the nine trigger slots; each row starts at a multiple of 4. */
extern u8 D_801F5CDC[];
extern u8 D_801F5CDD[];
extern u8 D_801F5CDE[];
extern u8 D_801F5CDF[];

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

#endif
