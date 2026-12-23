#ifndef PLATFORM_ATTRIBUTES_H
#define PLATFORM_ATTRIBUTES_H

#include "platform/config.h"

/* Unified prefix alignment (place before the declaration type). */
#if defined(__cplusplus) && __cplusplus >= 201103L
  #define ALIGN(n) alignas(n)
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
  #define ALIGN(n) _Alignas(n)
#elif defined(_MSC_VER)
  #define ALIGN(n) __declspec(align(n))
#elif defined(__GNUC__) || defined(__clang__)
  #define ALIGN(n) __attribute__((aligned(n)))
#else
  #define ALIGN(n)
#endif

/* Legacy suffix alignment for PS1 data-section declarations (GCC/Clang). */
#if defined(__GNUC__) || defined(__clang__)
  #define ALIGNED(n) __attribute__((aligned(n)))
#else
  #define ALIGNED(n)
#endif

/* Strict-aliasing exemption for LO/HI width views on modern GCC/Clang hosts;
 * GCC 2.7.2 predates __may_alias__ and uses plain integer types. */
#if !PSX_ABI && (defined(__GNUC__) || defined(__clang__))
  #define MAY_ALIAS __attribute__((__may_alias__))
#else
  #define MAY_ALIAS
#endif

/* Suppress unused-entity warnings portably. */
#if defined(__GNUC__) || defined(__clang__)
  #define UNUSED __attribute__((unused))
#else
  #define UNUSED
#endif

/* Prevent inlining on compilers that support it (GCC 3.1+, Clang, MSVC). */
#if defined(__clang__) || (defined(__GNUC__) && (__GNUC__ > 3 || (__GNUC__ == 3 && __GNUC_MINOR__ >= 1)))
  #define NOINLINE __attribute__((noinline))
#elif defined(_MSC_VER)
  #define NOINLINE __declspec(noinline)
#else
  #define NOINLINE
#endif

/*
 * Non-retail function provenance qualifiers (zero-cost markers mirroring MATCH):
 *   SEAM_HELPER: canonical qualifier for portability/safety/presentation seam helpers.
 *   PORT_HELPER: 64-bit/host portability helper (retained for compatibility).
 *   FIX_HELPER:  non-retail bugfix helper active only when !MATCHING.
 *   MOD_HELPER:  modding/hook ABI helper (not retail code).
 */
#define PORT_HELPER
#define FIX_HELPER
#define SEAM_HELPER
#define MOD_HELPER

#endif
