#ifndef PLATFORM_TYPES_H
#define PLATFORM_TYPES_H

#include <stddef.h>
#include "platform/config.h"
#include "platform/attributes.h"
#include "platform/assert.h"

#if PSX_ABI
/* PsyQ has no boolean type; the game returns flags as an int. */
#if !defined(__cplusplus) && !defined(__bool_true_false_are_defined) && !defined(bool)
enum {
    false,
    true
};

typedef signed int bool;
#endif

/* clang-format off */
/* PS1 MIPS GCC 2.7.2 / PsyQ 3.7 ABI: 32-bit SDK integers and pointer-sized integers are long. */
typedef signed char        s8;
typedef signed short       s16;
typedef signed long        s32;
typedef signed long long   s64;

typedef unsigned char      u8;
typedef unsigned short     u16;
typedef unsigned long      u32;
typedef unsigned long long u64;

typedef signed long        sptr;
typedef unsigned long      uptr;
/* clang-format on */
#else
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

/* clang-format off */
typedef uptr               psx_uptr;
typedef sptr               psx_sptr;
/* clang-format on */

/* clang-format off */
typedef float              f32;
typedef double             f64;

/* A halfword or word read or written through another object's storage (the LO and HI macros of common/util.h), and
 * a pointer cell read as an address (uptr_alias) or as a byte cursor (s8_cursor_alias). */
typedef s16  MAY_ALIAS s16_alias;
typedef u16  MAY_ALIAS u16_alias;
typedef s32  MAY_ALIAS s32_alias;
typedef u32  MAY_ALIAS u32_alias;
typedef uptr MAY_ALIAS uptr_alias;
typedef s8*  MAY_ALIAS s8_cursor_alias;
/* clang-format on */

/* The low bytes of a scalar follow its native byte order. An aggregate
 * names storage instead and always uses the original field offsets.
 * GCC and Clang classify integer expressions as 1. */
#if !TARGET_PSX && defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) && (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define SCALAR_OFFSET(x, width, fallback)                                                          \
    ((__builtin_classify_type(x) == 1 && sizeof(x) >= (width)) ? sizeof(x) - (width) : (fallback))
#define LOW_PART(type, x) (*(type*)((u8*)&(x) + SCALAR_OFFSET(x, sizeof(type), 0U)))
#define HIGH_HALF(x)      (*(s16_alias*)((u8*)&(x) + SCALAR_OFFSET(x, sizeof(u32), sizeof(u16))))
#else
#define LOW_PART(type, x) (*(type*)&(x))
#define HIGH_HALF(x)      (((s16_alias*)&(x))[1])
#endif

DECOMP_STATIC_ASSERT(s8_width, sizeof(s8) == 1);
DECOMP_STATIC_ASSERT(s16_width, sizeof(s16) == 2);
DECOMP_STATIC_ASSERT(s32_width, sizeof(s32) == 4);
DECOMP_STATIC_ASSERT(s64_width, sizeof(s64) == 8);
DECOMP_STATIC_ASSERT(u8_width, sizeof(u8) == 1);
DECOMP_STATIC_ASSERT(u16_width, sizeof(u16) == 2);
DECOMP_STATIC_ASSERT(u32_width, sizeof(u32) == 4);
DECOMP_STATIC_ASSERT(u64_width, sizeof(u64) == 8);
DECOMP_STATIC_ASSERT(sptr_width, sizeof(sptr) == sizeof(void*));
DECOMP_STATIC_ASSERT(uptr_width, sizeof(uptr) == sizeof(void*));
DECOMP_STATIC_ASSERT(psx_uptr_width, sizeof(psx_uptr) == sizeof(void*));
DECOMP_STATIC_ASSERT(psx_sptr_width, sizeof(psx_sptr) == sizeof(void*));

#endif
