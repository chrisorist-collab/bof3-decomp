#ifndef COMMON_UTIL_H
#define COMMON_UTIL_H

#include "types.h"

/* ABS comes from PsyQ <abs.h>. Not abs(): ABS(a - b) recomputes the difference on the
 * negative path, abs() negates the computed value. */
#include "platform/platform.h"

/* The byte value that means no slot, index or result in a byte field. It is
 * compared, never used as a mask. */
#define GAME_NONE                0xFF

/* The low byte and low halfword of a value: `x & BYTE_MASK`. A mask, never a sentinel (GAME_NONE). */
#define BYTE_MASK                0xFF
#define HALF_MASK                0xFFFF

/* The width of a byte in bits, for shifting a byte field of a word. */
#define BYTE_WIDTH               8

/* The number of values a byte id can take. */
#define BYTE_VALUE_COUNT         256

/* Bit arrays of u32 words, one bit per id: bit `i` is bit `i % 32` of word `i / 32`. */
#define BIT_ARRAY_WORDS(bits)    (((bits) + 31) / 32)
#define BIT_ARRAY_MASK(i)        (1u << ((i) & 0x1F))
#define BIT_ARRAY_TEST(words, i) ((words)[(i) >> 5] & BIT_ARRAY_MASK(i))
#define BIT_ARRAY_SET(words, i)  ((words)[(i) >> 5] |= BIT_ARRAY_MASK(i))

/* The element count of an array declared in scope. */
#define ARRAY_COUNT(a)           (sizeof(a) / sizeof((a)[0]))

/* Bits and arithmetic. BIT is a signed int like the open-coded `1 << n`. */
#define BIT(n)                   (1 << (n))
#define MIN(a, b)                (((a) < (b)) ? (a) : (b))
#define MAX(a, b)                (((a) > (b)) ? (a) : (b))

/* A random value below the next power of two: the mask must be 2^n - 1. */
#define RANDOM_MASK(mask)        (rand() & (mask))

/* A random value from 0 to count - 1; rand() % count, which compiles apart from a mask. */
#define RANDOM_MOD(count)        (rand() % (count))

/* One whole as a percent: a value scaled by a rate is value * rate / PERCENT_FULL. */
#define PERCENT_FULL             100

/* A percentage roll from 0 to 99, tested against a chance in percent. */
#define RANDOM_PERCENT()         RANDOM_MOD(100)

/* These stay addressable: callers also write through them. */
#define LOB(x)                   LOW_PART(s8, x)
#define LOBU(x)                  LOW_PART(u8, x)
#define LOH(x)                   LOW_PART(s16_alias, x)
#define LOHU(x)                  LOW_PART(u16_alias, x)
#define HIH(x)                   HIGH_HALF(x)
#define HIHU(x)                  HIGH_HALF_U(x)
#define LOW(x)                   LOW_PART(s32_alias, x)
#define LOWU(x)                  LOW_PART(u32_alias, x)

#endif
