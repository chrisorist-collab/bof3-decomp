#ifndef OVERLAY_WORLD01_AREA052_13_H
#define OVERLAY_WORLD01_AREA052_13_H

/* The world01/area052/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"
#include "platform/platform.h"

/* The work-window byte offset and row stride this overlay scans. */
#define SCRATCH_ROW_OFFSET           0x15
#define SCRATCH_ROW_STRIDE           0x18

#define AREA052_DEF_ROW_COUNT        2
#define AREA052_MODE_HANDLER_COUNT   3
#define AREA052_PROJ_SIZE_COUNT      2
#define AREA052_HAZARD_RECT_COUNT    2
#define AREA052_SWITCH_TRIGGER_COUNT 4
#define AREA052_UNUSED_SETUP_BYTES   36
/* Retail writes -1 as a signed byte to setup[1] (addiu -1 + sb). */
#define AREA052_SETUP_FLAG(row)      (((s8*)(row).setup)[1])

/* D_801F44B8 */
extern PORT(const) Callback g_AreaModeHandlers[AREA052_MODE_HANDLER_COUNT];
extern AreaDefRow g_AreaDefRows[AREA052_DEF_ROW_COUNT];

/* One of the sixteen effect rows at the area work window: a rising, fading
 * textured quad. */
typedef struct AreaEffectRow {
    WorldPos pos;     /* 0x00 */
    s32      pad_0C;  /* 0x0C */
    u32      z_depth; /* 0x10 */
    u8       shade;   /* 0x14 */
    u8       active;  /* 0x15 nonzero while the row is in use */
    u8       life;    /* 0x16 */
    u8       pad_17;  /* 0x17 */
} AreaEffectRow;

ASSERT_OFFSET(AreaEffectRow, pos, 0x00);
ASSERT_OFFSET(AreaEffectRow, active, 0x15);
ASSERT_SIZE(AreaEffectRow, 0x18);

/* A rectangle of world cells that a scene event step tests the party against. */
extern AreaCellRect g_AreaDumpHazardRects[AREA052_HAZARD_RECT_COUNT];

/* A cell and facing that starts a scene event at the given step and toggles the scene flag. */
typedef struct AreaFlagTrigger {
    u8 x;
    u8 y;
    u8 facing;
    u8 flag;
    u8 step;
} AreaFlagTrigger;

ASSERT_SIZE(AreaFlagTrigger, 0x05);

extern AreaFlagTrigger g_AreaDumpSwitchTriggers[AREA052_SWITCH_TRIGGER_COUNT];
/* func_801F3A14 */
void                   Area_BlockShiftX(Coord x, Coord y);

/* Step the party along the bridge route while the scene event runs: walk it at
 * the lane the event byte names and advance the script cursor once it stops at
 * `stop_x`. Every change must verify Area_StepPartyToBridge and Area_StepBridge102. A
 * statement macro, not a static inline: the stop x is read after the first
 * branch, and an inline argument would keep it in a saved register. */
#define AREA_STEP_PARTY_TO_BRIDGE(stop_x)                                    \
    do {                                                                     \
        Coord x;                                                             \
        Coord y;                                                             \
        u8    ok;                                                            \
                                                                             \
        ok = Area_GetCursor(&x.fixed, &y.fixed);                             \
        if (ok != 0) {                                                       \
            if (g_ScriptVars[3] == 10) {                                     \
                if (SELF(Actor)->pos.x.fixed != (stop_x)) {                  \
                    Area_BlockDropColumn(x.fixed, y.fixed);                  \
                    g_ScriptState->cursor += 6;                              \
                }                                                            \
            } else if (g_ScriptVars[3] == 20) {                              \
                Area_BlockShiftX(x, y);                                      \
                if (SELF(Actor)->pos.x.fixed == TO_COORD_HALF(133)) {        \
                    g_ScriptState->cursor += 3;                              \
                    /* FAKE: keeps the step store after the cursor store. */ \
                    FAKE_BARRIER();                                          \
                    g_SaveData.scene_event.step = 45;                        \
                }                                                            \
            }                                                                \
        }                                                                    \
    } while (0)

/* func_801F3E14 */
u8 Area_DumpSwitchHook(u8 x, u8 y);

#endif
