#ifndef OVERLAY_WORLD03_AREA130_13_H
#define OVERLAY_WORLD03_AREA130_13_H

/* The world03/area130/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"
#include "platform/platform.h"

#define AREA130_PARCH_SPIN_MODE_HANDLERS_COUNT 3
#define AREA130_PARCH_RING_MODE_HANDLERS_COUNT 4
#define AREA130_PARCH_ACTOR_SELECTIONS_BYTES   36
#define AREA130_PARCH_CHOICE_MESSAGES_COUNT    2

#define AREA_SPIN_RADIUS                       32
#define AREA_SPIN_PITCH                        RANDOM_MASK(0x3FF)
#define AREA_SPIN_SCALE_MASK                   0x7
#define AREA_SPIN_SCALE_BASE                   8
#define AREA_SPIN_FADE                         0

FAKE_ALIAS_DECL(u8 D_80144F5B);
FAKE_ALIAS_DECL(u8 D_80144F5C);
FAKE_ALIAS_DECL(u8 D_80146110);
extern PORT(const) Callback g_AreaParchSpinModeHandlers[AREA130_PARCH_SPIN_MODE_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaParchRingModeHandlers[AREA130_PARCH_RING_MODE_HANDLERS_COUNT];
extern u8  g_AreaParchActorSelections[AREA130_PARCH_ACTOR_SELECTIONS_BYTES];
extern u16 g_AreaParchChoiceMessages[AREA130_PARCH_CHOICE_MESSAGES_COUNT];

/* func_801F2C60 */
void Area_SpinStart(void);
void Area_UpdateSpin(void);
void Area_ClearActor(void);

#endif
