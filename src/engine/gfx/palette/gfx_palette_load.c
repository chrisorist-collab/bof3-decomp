#include "engine/slus/slus.h"

/* An actor palette goes to GAME_PALETTE_STAGE + slot * 0x40 (arena row 15), so slot n's CLUT is VRAM (32 n mod 256, 495 + 32 n / 256); the second copy is the working copy. */
/* func_80166C48 */
MATCH void GFX_PaletteLoad(u8* dest, s32 field) {
    CharacterSpritesSection* section;
    u8*                      table;
    u8*                      src;
    u8*                      second;
    s32                      index;
    u16                      color;

    section = (CharacterSpritesSection*)SELF(Actor)->sprite_section;
    table   = (u8*)section + section->palette_offset;
    src     = table + *(u32*)(table + (field & BYTE_MASK) * 4);
    second  = dest + 0x4000;
    for (index = 0; index < 32; index++) {
        color       = *(u16*)src;
        *(u16*)dest = color;
        src += 2;
        dest += 2;
        *(u16*)second = color;
        second += 2;
    }
    g_GfxPalettePending = 1;
}
