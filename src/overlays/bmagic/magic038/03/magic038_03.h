#ifndef OVERLAY_BMAGIC_MAGIC038_03_H
#define OVERLAY_BMAGIC_MAGIC038_03_H

/* The bmagic/magic038/03 overlay. Only this image includes the file. */

#define BMAGIC_WAR_SHOUT_MODE_COUNT 2
#define BMAGIC_EFFECT_MODE_COUNT    BMAGIC_WAR_SHOUT_MODE_COUNT

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_WAR_SHOUT_MOTE_SCRIPT_COUNT 16

/* The script each piece of the effect runs, indexed by its ticker (param 0x0B). */
extern u8 g_BMagicWarShoutMoteScripts[BMAGIC_WAR_SHOUT_MOTE_SCRIPT_COUNT];

void BMagic_WarShoutMoteUpdate(void);
void BMagic_WarShoutSlotUpdate(void);
void BMagic_WarShoutMoteAppear(void);
void BMagic_WarShoutMoteRise(void);
void BMagic_WarShoutMoteCircle(void);
void BMagic_WarShoutMoteFade(void);
void Effect_TickDownAndClear(void);
void Effect_QueueEntry(void);
void Effect_TickOnZeroTick(void);

#define BMAGIC_WAR_SHOUT_MOTE_STEP_COUNT 5
/* D_801EF9AC */
extern Callback g_BMagicWarShoutMoteStepHandlers[BMAGIC_WAR_SHOUT_MOTE_STEP_COUNT];

#define BMAGIC_WAR_SHOUT_SLOT_STEP_COUNT 2
/* D_801EF9D0 */
extern Callback g_BMagicWarShoutSlotStepHandlers[BMAGIC_WAR_SHOUT_SLOT_STEP_COUNT];

#endif
