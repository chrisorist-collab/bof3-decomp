#ifndef PLATFORM_TYPES_H
#define PLATFORM_TYPES_H

#include <stddef.h>
#include "platform/config.h"
#include "platform/attributes.h"
#include "platform/assert.h"

#if PSX_ABI
  #include "platform/psx/types.h"
#else
  #include "platform/native/types.h"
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
  #define FIXED_16_16_PART_FIELDS \
      s16 integer;                \
      u16 fraction;
  #define SCALAR_OFFSET(x, width, fallback)                                                          \
      ((__builtin_classify_type(x) == 1 && sizeof(x) >= (width)) ? sizeof(x) - (width) : (fallback))
  #define LOW_PART(type, x) (*(type*)((u8*)&(x) + SCALAR_OFFSET(x, sizeof(type), 0U)))
  #define HIGH_HALF(x)      (*(s16_alias*)((u8*)&(x) + SCALAR_OFFSET(x, sizeof(u32), sizeof(u16))))
  #define HIGH_HALF_U(x)    (*(u16_alias*)((u8*)&(x) + SCALAR_OFFSET(x, sizeof(u32), sizeof(u16))))
#else
  #define FIXED_16_16_PART_FIELDS \
      u16 fraction;               \
      s16 integer;
  #define LOW_PART(type, x) (*(type*)&(x))
  #define HIGH_HALF(x)      (((s16_alias*)&(x))[1])
  #define HIGH_HALF_U(x)    (((u16_alias*)&(x))[1])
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
