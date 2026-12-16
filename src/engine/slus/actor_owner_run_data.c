#include "engine/slus/slus.h"

/* Build tag text in the loader tail; no reader. */
/* D_8017F44C */
const char g_SlusBuildStamp[SLUS_BUILD_STAMP_BYTES] = "CAPCOMMar 26 199809:43:00CAPCOM0000";

/* Pointer table of the 51 name cells in the g_ExceptionStrings string block (exception names, then register names); SYS_ShowException indexes it. */
#define S(off) ((const void*)(g_ExceptionStrings + ((off) - 0x14)))

const void* const g_ExceptionNames[EXCEPTION_NAME_COUNT] = {
    S(0xBC), S(0xB8), S(0xB4), S(0xB0), S(0xAC), S(0xA8), S(0xA4), S(0xA0), S(0x9C), S(0x98), S(0x94), S(0x90), S(0x8C),
    S(0x88), S(0x84), S(0x80), S(0x7C), S(0x78), S(0x74), S(0x70), S(0x6C), S(0x68), S(0x64), S(0x60), S(0x5C), S(0x58),
    S(0x54), S(0x50), S(0x4C), S(0x48), S(0x44), S(0x40), S(0x3C), S(0x34), S(0x2C), S(0x28), S(0x20),
};

/* D_8017F504 */
const void* const g_ExceptionTitle = S(0x14);

/* D_8017F508 */
const void* const g_ExceptionCauseNames[EXCEPTION_CAUSE_COUNT] = {
    S(0x184), S(0x180), S(0x180), S(0x180), S(0x168), S(0x150), S(0x134),
    S(0x120), S(0x118), S(0x104), S(0xEC),  S(0xD8),  S(0xC4),
};

#undef S
