#ifndef PLATFORM_NATIVE_MEM_H
#define PLATFORM_NATIVE_MEM_H

#include "platform/types.h"

/* The native slot runtime or a port supplies the guest address map.
 * Compile-only probes use the identity mapping. */
#ifndef PSX_ADDR
#  define PSX_ADDR(address) ((uptr)(address))
#endif

#ifndef PSX_GUEST_ADDR
#  define PSX_GUEST_ADDR(ptr) ((u32)(uptr)(ptr))
#endif

#define g_Self (g_ScratchPad.self)

#endif
