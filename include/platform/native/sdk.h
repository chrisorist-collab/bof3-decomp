#ifndef PLATFORM_NATIVE_SDK_H
#define PLATFORM_NATIVE_SDK_H

#include "platform/psx/gpu_types.h"

/* The native target supplies compatible headers on its system include path. */
/* clang-format off */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <kernel.h>
#include <libcd.h>
#include <libetc.h>
#include <libsnd.h>
#include <libspu.h>
#include <libpress.h>
#include <inline_c.h>
#include <abs.h>
#include <memory.h>
#include <rand.h>
#include <stdio.h>
#include <strings.h>
/* clang-format on */

#endif
