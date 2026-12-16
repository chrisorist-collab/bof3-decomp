#ifndef OVERLAY_WORLD04_AREA175_13_H
#define OVERLAY_WORLD04_AREA175_13_H

/* The world04/area175/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

#define AREA175_FAIRY_DOLPHIN_SPIN_MODE_HANDLERS_COUNT  3
#define AREA175_FAIRY_DOLPHIN_FADE_MODE_HANDLERS_COUNT  5
#define AREA175_FAIRY_DOLPHIN_DISC_MODE_HANDLERS_COUNT  4
#define AREA175_FAIRY_DOLPHIN_FLOAT_OFFSETS_BYTES       16
#define AREA175_FAIRY_DOLPHIN_SHAKE_STEP_HANDLERS_COUNT 2
#define AREA175_FAIRY_DOLPHIN_SHAKE_OFFSETS_BYTES       16
#define AREA175_FAIRY_DOLPHIN_MESSAGES_COUNT            4

#define AREA_SPIN_RADIUS                                32
#define AREA_SPIN_PITCH                                 RANDOM_MASK(0x3FF)
#define AREA_SPIN_SCALE_MASK                            0x7
#define AREA_SPIN_SCALE_BASE                            8
#define AREA_SPIN_FADE                                  0

/* The frame counter and game-overlay record pointer. */

/* The scenario progress byte. */

/* The work-record pointer stored in the scratchpad. */

/* The game-overlay state bytes the request writes. */
/* The selection bytes the request saves. */
/* The payload includes the overlay's per-state handler tables. */
extern PORT(const) Callback g_AreaFairyDolphinSpinModeHandlers[AREA175_FAIRY_DOLPHIN_SPIN_MODE_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaFairyDolphinFadeModeHandlers[AREA175_FAIRY_DOLPHIN_FADE_MODE_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaFairyDolphinDiscModeHandlers[AREA175_FAIRY_DOLPHIN_DISC_MODE_HANDLERS_COUNT];
/* The per-frame movement step table. */
extern s8 g_AreaFairyDolphinFloatOffsets[AREA175_FAIRY_DOLPHIN_FLOAT_OFFSETS_BYTES];
extern PORT(const) Callback g_AreaFairyDolphinShakeStepHandlers[AREA175_FAIRY_DOLPHIN_SHAKE_STEP_HANDLERS_COUNT];
/* The per-count movement step table. */
extern s8  g_AreaFairyDolphinShakeOffsets[AREA175_FAIRY_DOLPHIN_SHAKE_OFFSETS_BYTES];
extern s16 g_AreaFairyDolphinMessages[AREA175_FAIRY_DOLPHIN_MESSAGES_COUNT];

void Area_FairyVillageDolphinInitSpins(void);
void Area_UpdateSpin(void);
void Area_ClearActor(void);

s32  Area_FairyVillageDolphinReturnFromCell(s32 entry_x, s32 entry_y);
void Area_FairyVillageDolphinSpawnSpins(void);
void Area_FairyVillageDolphinShowMessage(void);
s32  Area_FairyVillageCheckEventCell(u16 handler_x, u16 handler_y);
void Area_FairyVillageDolphinSetupScene(Actor* actor);

#endif
