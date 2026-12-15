#ifndef PLATFORM_PSX_MEM_H
#define PLATFORM_PSX_MEM_H

#include "platform/types.h"

#if TARGET_PSX
  /* PS1 pointers already carry the guest address. */
  #define PSX_ADDR(address)   ((uptr)(address))
  #define PSX_GUEST_ADDR(ptr) ((u32)(uptr)(ptr))

  /* retail addresses */
  /* The scratchpad cell at 0x1F800044: the record whose handler is running. The dispatcher sets it before each
 * handler (Actor_DispatchAll, Party_RunFrame, Battle_UpdateEffects); code that runs another record's handler
 * saves it first and restores it after. Its type follows the mode (Actor on the field, PartyMember for a
 * battler, the effect's own record in a spell effect, FishingState while fishing), so `struct Self` is
 * incomplete. Read SELF(Type)->member; set SELF_SET(record); save through a typed local or SELF(void). A
 * unit that must re-read the cell after every store defines FAKE_DECL_SELF_VOLATILE before its first
 * include. */
  #ifdef FAKE_DECL_SELF_VOLATILE
/* D_1F800044 */
extern struct Self* volatile g_Self;
  #else
/* D_1F800044 */
extern struct Self* g_Self;
  #endif
#endif

#endif
