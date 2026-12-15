#ifndef PLATFORM_RUNTIME_H
#define PLATFORM_RUNTIME_H

#include "platform/config.h"
/* The build selects PsyQ 3.7, the generated SDK, or a port's runtime.
 * PsyQ string.h includes strings.h and memory.h. */
#include <stdio.h>
#include <string.h>

/* Text buffers use u8. PsyQ sprintf takes char pointers. GCC 2.7.2 predates
 * standard variadic macros. Calls without arguments use TEXT_FormatLiteral. */
#if PSX_ABI
  #define TEXT_Format(dest, fmt, args...) sprintf((char*)(dest), (char*)(fmt), args)
#else
  #define TEXT_Format(dest, fmt, ...) sprintf((char*)(dest), (char*)(fmt), __VA_ARGS__)
#endif
#define TEXT_FormatLiteral(dest, fmt)     sprintf((char*)(dest), (char*)(fmt))

/* PsyQ declares both read-only arguments as char pointers. */
#define TEXT_CompareN(left, right, count) strncmp((char*)(left), (char*)(right), (count))

#endif
