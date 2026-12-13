#ifndef PLATFORM_PSX_TYPES_H
#define PLATFORM_PSX_TYPES_H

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

#endif
