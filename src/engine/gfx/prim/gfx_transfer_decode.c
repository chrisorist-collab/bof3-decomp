/* The transfer queue, the RGB555 expand and the LZSS decode. */
#include "engine/slus/slus.h"

/* func_8014E6D0 */
MATCH void GFX_UpdateTransferQueue(void) {
    RECT rect;
    u16* table1;
    u16* table2;
    u16* record;
    u8   index;
    s32  type;
    s32  i;

    i = 0;
    if (g_GfxTransferCount != 0) {
        table1 = g_GfxTransferDestParams;
        table2 = &g_GfxTransferDestParams[20];
        do {
            index  = i;
            rect.x = table1[index];
            rect.y = table2[index];
            record = PSX_UNPACK_ADDR(u16, g_GfxTransferSources[index]);
            setWH(&rect, *record++, *record++);
            type = *(s32*)record;
            if (type == 1) {
                GFX_ExpandRGB555((u32*)(record + 2), rect);
            } else if (type == 2) {
                GFX_DecodeLzss((u32*)(record + 2), rect);
            } else {
                LoadImage(&rect, (u32*)(record + 2));
            }
            i++;
        } while ((u8)i < g_GfxTransferCount);
    }
    g_GfxTransferCount = 0;
}

/* Expands packed RGB555 pixel pairs into RGB24 bytes, then uploads the result and advances the shared image cursor past the aligned block. */
/* func_8014E7F8 */
MATCH void GFX_ExpandRGB555(u32* pixels, RECT rect) {
    u8* dest;
    u32 color;
    s32 count;
    s32 remaining;

    count     = rect.w * rect.h * 2;
    dest      = g_GfxUploadCursor;
    remaining = count;
    while (remaining > 0) {
        color   = *pixels++;
        dest[0] = PSX_COLOR_R(color);
        color >>= 5;
        dest[1] = PSX_COLOR_R(color);
        color >>= 5;
        dest[2] = PSX_COLOR_R(color);
        color >>= 6;
        dest[3] = PSX_COLOR_R(color);
        color >>= 5;
        dest[4] = PSX_COLOR_R(color);
        color >>= 5;
        dest[5] = PSX_COLOR_R(color);
        dest += 6;
        remaining -= 6;
    }
    LoadImage(&rect, (u32*)g_GfxUploadCursor);
    if (count & 0x3) {
        count += 4 - count % 4;
    }
    g_GfxUploadCursor += count;
}

/* The decoder's scratchpad ring: 512 bytes, entered LZSS_MAX_MATCH bytes before its end. */
#define LZSS_RING_SIZE  512
#define LZSS_MAX_MATCH  18
#define LZSS_RING_START (LZSS_RING_SIZE - LZSS_MAX_MATCH)
#define LZSS_RING_MASK  (LZSS_RING_SIZE - 1)

/* Decodes the LZSS stream after the packed record's first word (512-byte scratchpad ring starting at 494, 12-bit positions, 3-18 byte copies) into the shared image cursor, then uploads the result and advances the cursor past the aligned block. */
/* func_8014E8FC */
MATCH void GFX_DecodeLzss(u32* packed, RECT rect) {
    u8* src;
    u8* dest;
    u8* ring;
    u32 count;
    u32 written;
    s16 flags;
    s32 r;
    s32 i;
    s32 len;
    s32 k;
    u8  c;

    written = 0;
    src     = (u8*)(packed + 1);
    dest    = g_GfxUploadCursor;
    ring    = SP_PTR(u8, 0);
    count   = rect.w * rect.h * 2;
    for (i = LZSS_RING_START - 1; i >= 0; i--) {
        ring[i] = 0;
    }
    r     = LZSS_RING_START;
    flags = 0;
    while (written < count) {
        flags = (u16)flags >> 1;
        if (!(flags & 0x100)) {
            c     = *src++;
            flags = c;
            flags |= 0xFF00;
        }
        if (flags & 0x1) {
            /* FAKE: the block steers regalloc */
            do {
                c = *src++;
                written++;
                *dest++   = c;
                ring[r++] = c;
                r &= LZSS_RING_MASK;
            } while (0);
        } else {
            i   = *src++;
            len = *src++;
            i |= (len & 0xF0) << 4;
            len = (len & 0xF) + 2;
            for (k = 0; k <= len; k++) {
                written++;
                c         = ring[(i + k) & LZSS_RING_MASK];
                *dest++   = c;
                ring[r++] = c;
                r &= LZSS_RING_MASK;
            }
        }
    }
    LoadImage(&rect, (u32*)g_GfxUploadCursor);
    if (count & 0x3) {
        count += 4 - count % 4;
    }
    g_GfxUploadCursor += count;
}
