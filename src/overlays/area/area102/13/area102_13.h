#ifndef OVERLAY_WORLD02_AREA102_13_H
#define OVERLAY_WORLD02_AREA102_13_H

/* The world02/area102/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

extern u8       g_AreaMountZubloPillarDelays[];
extern Callback g_AreaMountZubloLeaningPillarStepHandlers[];
/* The countdowns the cell byte pair selects. */
extern u8       g_AreaMountZubloLeaningPillarDelaysAndExits[];

/* func_801F3194 */
s32 Area_IsPillarOnScreen(void);

/* The texture page and colour bits of the cell quads' primitive code. */
#define AREA_CELL_QUAD_CODE ((0xBAu << 24) | 0x9124u)

/* Counts the task timer down while the game is idle; on zero it advances the step
 * and plays the area SE when the gate reports ready. */
#define AREA_TICK_TASK_TIMER()                              \
    if (g_GameRequest == GAME_REQUEST_IDLE) {               \
        SELF(Actor)->timer -= 1;                            \
        if (SELF(Actor)->timer == 0) {                      \
            SELF(Actor)->header.step += 1;                  \
            if (Area_IsPillarOnScreen() != 0) {             \
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00)); \
            }                                               \
        }                                                   \
    }

void Area_DrawTimedStep(void);

#define AREA102_STEP_HANDLER_COUNT 5
extern Callback g_AreaStepHandlers[AREA102_STEP_HANDLER_COUNT];

#endif
