#ifndef PLATFORM_PSX_GPU_TYPES_H
#define PLATFORM_PSX_GPU_TYPES_H

#include "platform/types.h"

/* PS1 GPU ordering-table link word and primitive tag cell, spelled through
 * psx_uptr so libgpu.h's OT_TYPE detection picks the pointer-sized type on
 * every host. Defined before PsyQ <libgpu.h> so ClearOTag / DrawOTag use it. */
#ifndef OT_TYPE
  #define OT_TYPE psx_uptr
#endif
#ifndef O_TAG
  #define O_TAG psx_uptr
#endif

/* Some effects reserve extra space on the console. Native packet headers and
 * alignment vary, so advance by the actual type on host builds. */
#if PSX_ABI
  #define GFX_PADDED_SIZE(type, bytes) (bytes)
#else
  #define GFX_PADDED_SIZE(type, bytes) sizeof(type)
#endif

#endif
