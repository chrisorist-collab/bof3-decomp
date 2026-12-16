#ifndef HOOKS_OVERLAY_H
#define HOOKS_OVERLAY_H

#include "platform/config.h"
#include "platform/types.h"

#if MATCHING && (defined(HOOK_EMI_LOAD_ENTRY) || defined(HOOK_EMI_NEXT_ENTRY) || defined(HOOK_EMI_SLOT_LBA) || \
                 defined(HOOK_EMI_ARCHIVE_LOAD) || defined(HOOK_EMI_UPDATE) || defined(HOOK_AREA_LOAD_REF) ||  \
                 defined(HOOK_WORLD_MAP_REF) || defined(HOOK_COPY_KERNEL_ENTRY))
  #error "Host overlay hooks are invalid in a matching build"
#endif

#ifndef HOOK_EMI_ARCHIVE_LOAD
  #if TARGET_PSX
    #define HOOK_EMI_ARCHIVE_LOAD(emi_id) (0)
  #else
    #define HOOK_EMI_ARCHIVE_LOAD(emi_id) ((void)(emi_id), 0)
  #endif
#endif

#ifndef HOOK_EMI_UPDATE
  #define HOOK_EMI_UPDATE() (0)
#endif

#ifndef HOOK_EMI_LOAD_ENTRY
  #if TARGET_PSX
    #define HOOK_EMI_LOAD_ENTRY(load_arg, first_word, sz) (0)
  #else
    #define HOOK_EMI_LOAD_ENTRY(load_arg, first_word, sz) ((void)(load_arg), (void)(first_word), (void)(sz), 0)
  #endif
#endif

#ifndef HOOK_EMI_NEXT_ENTRY
  #if TARGET_PSX
    #define HOOK_EMI_NEXT_ENTRY(emi_slot, entry_slot, type, load_arg, first_word, size) ((void)0)
  #else
    #define HOOK_EMI_NEXT_ENTRY(emi_slot, entry_slot, type, load_arg, first_word, size)                          \
        ((void)(emi_slot), (void)(entry_slot), (void)(type), (void)(load_arg), (void)(first_word), (void)(size))
  #endif
#endif

#ifndef HOOK_EMI_SLOT_LBA
  #define HOOK_EMI_SLOT_LBA(emi_id, default_lba) (default_lba)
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
