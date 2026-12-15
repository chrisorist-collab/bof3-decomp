#ifndef PLATFORM_ASSERT_H
#define PLATFORM_ASSERT_H

#include <stddef.h>
#include "platform/config.h"

/*
 * Compile-time assertions. The assertion's identifier comes from what it
 * asserts - the type, plus the member for ASSERT_OFFSET - never from __LINE__,
 * so two headers can be included together whatever line their assertions sit
 * on. On C11+/C++11+ this expands to _Static_assert / static_assert; on C89
 * (GCC 2.7.2) it falls back to a typedef array.
 */
#define DECOMP_JOIN_IMPL(a, b) a##b
#define DECOMP_JOIN(a, b)      DECOMP_JOIN_IMPL(a, b)
#define DECOMP_STR_IMPL(x)     #x
#define DECOMP_STR(x)          DECOMP_STR_IMPL(x)

#if defined(__cplusplus) && __cplusplus >= 201103L
  #define DECOMP_STATIC_ASSERT(name, condition) static_assert((condition), DECOMP_STR(name))
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
  #define DECOMP_STATIC_ASSERT(name, condition) _Static_assert((condition), DECOMP_STR(name))
#else
  #define DECOMP_STATIC_ASSERT(name, condition) typedef char DECOMP_JOIN(static_assertion_, name)[(condition) ? 1 : -1]
#endif

#if PSX_ABI
  #define ASSERT_SIZE(type, expected_size)     DECOMP_STATIC_ASSERT(type, sizeof(type) == (expected_size))
  #define ASSERT_PSX_SIZE(type, expected_size) DECOMP_STATIC_ASSERT(type, sizeof(type) == (expected_size))
  #define PSX_SIZEOF(type)                     sizeof(type)

  /* PsyQ 3.7's <stddef.h> shadows the compiler's and does not define offsetof. */
  #define DECOMP_OFFSETOF(type, member)        ((size_t)&((type*)0)->member)

  #define ASSERT_OFFSET(type, member, expected_offset)                         \
      DECOMP_STATIC_ASSERT(DECOMP_JOIN(type, DECOMP_JOIN(_offset_, member)),   \
                           DECOMP_OFFSETOF(type, member) == (expected_offset))
  #define ASSERT_PSX_OFFSET(type, member, expected_offset)                     \
      DECOMP_STATIC_ASSERT(DECOMP_JOIN(type, DECOMP_JOIN(_offset_, member)),   \
                           DECOMP_OFFSETOF(type, member) == (expected_offset))
#else
  /* Fixed-layout records assert identical size and offsets on PS1 and host; pointer-bearing runtime records use
 * ASSERT_PSX_SIZE / ASSERT_PSX_OFFSET and still record PSX_SIZEOF(type) for host row sizing. */
  #ifndef ASSERT_SIZE
    #define ASSERT_SIZE(type, expected_size)                         \
        DECOMP_STATIC_ASSERT(type, sizeof(type) == (expected_size)); \
        enum {                                                       \
            DECOMP_JOIN(psx_sizeof_, type) = (expected_size)         \
        }
  #endif
  #ifndef ASSERT_PSX_SIZE
    #define ASSERT_PSX_SIZE(type, expected_size)                     \
        DECOMP_STATIC_ASSERT(type, sizeof(type) >= (expected_size)); \
        enum {                                                       \
            DECOMP_JOIN(psx_sizeof_, type) = (expected_size)         \
        }
  #endif
  #define PSX_SIZEOF(type) DECOMP_JOIN(psx_sizeof_, type)

  #ifndef DECOMP_OFFSETOF
    #ifdef offsetof
      #define DECOMP_OFFSETOF(type, member) offsetof(type, member)
    #elif defined(__GNUC__) || defined(__clang__)
      #define DECOMP_OFFSETOF(type, member) __builtin_offsetof(type, member)
    #else
      #define DECOMP_OFFSETOF(type, member) ((size_t)&((type*)0)->member)
    #endif
  #endif

  #ifndef ASSERT_OFFSET
    #define ASSERT_OFFSET(type, member, expected_offset)                         \
        DECOMP_STATIC_ASSERT(DECOMP_JOIN(type, DECOMP_JOIN(_offset_, member)),   \
                             DECOMP_OFFSETOF(type, member) == (expected_offset))
  #endif
  #ifndef ASSERT_PSX_OFFSET
    #define ASSERT_PSX_OFFSET(type, member, expected_offset)                      \
        DECOMP_STATIC_ASSERT(DECOMP_JOIN(type, DECOMP_JOIN(_offset_, member)), 1)
  #endif
#endif

#endif
