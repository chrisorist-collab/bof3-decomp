#include "magic038_03.h"

/* D_801EF9A4 */
Callback g_BMagicEffectModeHandlers[BMAGIC_WAR_SHOUT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_WarShoutMoteUpdate,
                                                                               (Callback)BMagic_WarShoutSlotUpdate};
/* D_801EF9AC */
Callback g_BMagicWarShoutMoteStepHandlers[BMAGIC_WAR_SHOUT_MOTE_STEP_COUNT] ALIGNED(4) = {
    (Callback)BMagic_WarShoutMoteAppear, (Callback)BMagic_WarShoutMoteRise, (Callback)BMagic_WarShoutMoteCircle,
    (Callback)BMagic_WarShoutMoteFade, (Callback)Effect_TickDownAndClear};
/* D_801EF9C0 */
u8       g_BMagicWarShoutMoteScripts[16] ALIGNED(4) = {0x00, 0x02, 0x04, 0x06, 0x08, 0x04, 0x02, 0x06,
                                                       0x01, 0x03, 0x05, 0x07, 0x09, 0x03, 0x07, 0x07};
/* D_801EF9D0 */
Callback g_BMagicWarShoutSlotStepHandlers[BMAGIC_WAR_SHOUT_SLOT_STEP_COUNT] ALIGNED(4) = {
    (Callback)Effect_QueueEntry, (Callback)Effect_TickOnZeroTick};
