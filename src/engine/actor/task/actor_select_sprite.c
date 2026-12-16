#include "engine/slus/slus.h"

/* Selects the sprite bank record `record_index & 0xFF`: a 3-byte (sheet, animation, mirror) triple after header[3] (a bank holds no record count; zero padding ends the list). */
/* func_8014DC08 */
MATCH void Actor_SelectSprite(u32 record_index) {
    /* FAKE: retail reserves 16 bytes of frame that no statement uses. */
    FAKE_STACK_PADS(u8, 16);
    Actor* work;
    u8*    header;
    u8*    entry;
    u8*    base8;
    u8*    base0;
    u8     level;

    work   = SELF(Actor);
    header = (u8*)work->sprite_section;
    base0  = header + ((s32*)header)[0];
    base8  = header + ((s32*)header)[2];
    entry  = header + ((s32*)header)[3] + (record_index & BYTE_MASK) * 3;
    if (!(work->header.flags & ACTOR_FLAG_SKIP_PALETTE_STAGE) PORT(&&g_GfxTransferCount < 20)) {
        level = work->sheet_page;
        if (level > 16) {
            g_GfxTransferDestParams[g_GfxTransferCount] = (level - 0x10) << 6;
            (&g_GfxTransferDestY)[g_GfxTransferCount]   = work->sheet_row + 0x100;
        } else {
            g_GfxTransferDestParams[g_GfxTransferCount] = level << 6;
            (&g_GfxTransferDestY)[g_GfxTransferCount]   = work->sheet_row;
        }
        g_GfxTransferSources[g_GfxTransferCount] = PSX_PACK_ADDR(base0 + ((u32*)base0)[entry[0]]);
        g_GfxTransferCount++;
    }
    SELF(Actor)->mirror = entry[2];
    SELF(Actor)->script = base8 + ((u16*)base8)[entry[1]];
}
