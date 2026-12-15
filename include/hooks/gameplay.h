#ifndef HOOKS_GAMEPLAY_H
#define HOOKS_GAMEPLAY_H

#include "platform/config.h"

#if MATCHING && defined(HOOK_FIX_BATTLE_ITEM_ROLLBACK)
#  error "Host gameplay hooks are invalid in a matching build"
#endif

/* Preserve a different item placed in the queued item's row before cancellation. */
#ifndef HOOK_FIX_BATTLE_ITEM_ROLLBACK
#  define HOOK_FIX_BATTLE_ITEM_ROLLBACK() (0)
#endif

/* GCC 2.7.2 reserves stack space even for a call in an unreachable branch. */
#if MATCHING
#  define DECOMP_RESTORE_DISPLACED_ITEM(category, item) (1u)
#else
#  define DECOMP_RESTORE_DISPLACED_ITEM(category, item) (Item_Add((category), (item), 1, 0) ? 0u : 1u)
#endif

#endif /* HOOKS_GAMEPLAY_H */
