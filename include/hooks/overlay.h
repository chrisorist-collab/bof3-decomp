#ifndef HOOKS_OVERLAY_H
#define HOOKS_OVERLAY_H

#include "platform/config.h"
#include "platform/types.h"

#if MATCHING && (defined(HOOK_EMI_LOAD_ENTRY) || defined(HOOK_AREA_LOAD_REF) || defined(HOOK_WORLD_MAP_REF) || \
                 defined(HOOK_COPY_KERNEL_ENTRY))
  #error "Host overlay hooks are invalid in a matching build"
#endif

#ifndef HOOK_EMI_LOAD_ENTRY
  #if TARGET_PSX
    #define HOOK_EMI_LOAD_ENTRY(load_arg, first_word, sz) (0)
  #else
    #define HOOK_EMI_LOAD_ENTRY(load_arg, first_word, sz) ((void)(load_arg), (void)(first_word), (void)(sz), 0)
  #endif
#endif

#ifndef HOOK_AREA_LOAD_REF
  #define HOOK_AREA_LOAD_REF(id, sym) ((void*)&(sym))
#endif

#ifndef HOOK_WORLD_MAP_REF
  #define HOOK_WORLD_MAP_REF(id, sym) (&(sym))
#endif

#ifndef HOOK_COPY_KERNEL_ENTRY
  #define HOOK_COPY_KERNEL_ENTRY ((uptr)0)
#endif

#endif /* HOOKS_OVERLAY_H */
