/* The flag tests and sets. */
#include "engine/slus/slus.h"

/* Sets bit bit_index in the byte array at bits. */
/* func_8015B580 */
MATCH void SYS_SetFlag(void* bits, u32 bit_index) {
    u8* p;

    p = (u8*)bits + ((bit_index & BYTE_MASK) >> 3);
    *p |= 1 << (bit_index & 0x7);
}

/* Clears bit bit_index in the byte array at bits. */
/* func_8015B5A8 */
MATCH void SYS_ClearFlag(void* bits, u32 bit_index) {
    u8* p;

    p = (u8*)bits + ((bit_index & BYTE_MASK) >> 3);
    *p &= ~(1 << (bit_index & 0x7));
}

/* Returns bit bit_index of the byte array at bits. */
/* func_8015B5D4 */
MATCH s32 SYS_TestFlag(void* bits, s32 bit_index) {
    return (((u8*)bits)[((u32)bit_index & BYTE_MASK) >> 3] >> (bit_index & 0x7)) & 0x1;
}

/* Toggles bit bit_index in the byte array at bits. */
/* func_8015B5F4 */
MATCH void SYS_ToggleFlag(void* bits, u8 bit_index) {
    u8* p;

    p = (u8*)bits + ((bit_index & BYTE_MASK) >> 3);
    *p ^= 1 << (bit_index & 0x7);
}
