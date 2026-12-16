#ifndef OVERLAY_SCENARIO_SCENA16_00_H
#define OVERLAY_SCENARIO_SCENA16_00_H

/* The scena16 scenario overlay's local declarations. */
#include "overlays/scenario/scenario.h"

enum {
    SCENA16_EVENT_HANDLERS_COUNT = 1,
    SCENA16_FRAME_HANDLERS_COUNT = 3,
    SCENA16_STATE_HANDLERS_COUNT = 5,
};

#define SCENA16_PALETTE_SRC g_AreaPaletteArena[0]
#define SCENA16_VRAM_BASE   (0x80010000u)

/* D_801448FC */
/* D_801448FF */
/* D_80144900 */
/* D_80144904 */
/* PSX_ARENA_TEXT message-offset cells read via MEM() in scene_setup.c. */

/* Functions, in address order. */
extern ScenarioHandlers g_Scenario16Handlers;
/* D_801F8570 */
extern PORT(const) Callback g_Scenario16RunHandlers[SCENARIO_16_RUN_HANDLER_COUNT];
/* D_801F8574 */
extern PORT(const) Callback g_Scenario16DispatchHandlers[SCENARIO_16_DISPATCH_HANDLER_COUNT];

#endif
