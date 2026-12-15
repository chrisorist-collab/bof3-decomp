#ifndef PLATFORM_NATIVE_TYPES_H
#define PLATFORM_NATIVE_TYPES_H

#include "platform/config.h"

#if !PSX_ABI
  /* C23 and C++ define bool, true and false themselves; C99+ host builds use <stdbool.h>. */
  #if !defined(__cplusplus) && (!defined(__STDC_VERSION__) || __STDC_VERSION__ < 202311L)
    #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
      #include <stdbool.h>
    #elif !defined(__bool_true_false_are_defined) && !defined(bool)
enum {
    false,
    true
};

typedef signed int bool;
    #endif
  #endif

    /* clang-format off */
#if defined(DECOMP_TYPES_HEADER)
#include DECOMP_TYPES_HEADER
#elif !defined(DECOMP_CUSTOM_TYPES)
#if defined(__INT8_TYPE__) && defined(__UINTPTR_TYPE__)
/* GCC and Clang predefine exact-width types without pulling in glibc <stdint.h> / <gnu/stubs-32.h>. */
typedef __INT8_TYPE__      s8;
typedef __INT16_TYPE__     s16;
typedef __INT32_TYPE__     s32;
typedef __INT64_TYPE__     s64;

typedef __UINT8_TYPE__     u8;
typedef __UINT16_TYPE__    u16;
typedef __UINT32_TYPE__    u32;
typedef __UINT64_TYPE__    u64;

typedef __INTPTR_TYPE__    sptr;
typedef __UINTPTR_TYPE__   uptr;
#else
/* Fallback for compilers without predefined width macros (such as MSVC). */
#include <stdint.h>
typedef int8_t             s8;
typedef int16_t            s16;
typedef int32_t            s32;
typedef int64_t            s64;

typedef uint8_t            u8;
typedef uint16_t           u16;
typedef uint32_t           u32;
typedef uint64_t           u64;

typedef intptr_t           sptr;
typedef uintptr_t          uptr;
#endif
#endif
/* clang-format on */
#endif

#endif
