/* magic114: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic114_03.h"

#define BMAGIC_MAGIC114_VALUE_COUNT 8

static void BMagic_FireWhipDrawRing(void);

/* func_801EEC44 */
MATCH void BMagic_FireWhipTask(void) {
    Callback handlers[BMAGIC_BATTLER_MODE_COUNT];
    s32      tpage;

    memcpy(handlers, g_BMagicFireWhipModeHandlers, sizeof(handlers));
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.mode != 0) {
        BMagic_FireWhipDrawRing();
    }
    SYS_DISPATCH_BYTE(handlers, SELF(PartyMember)->header.mode);
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

/* func_801EEDA0 */
MATCH void BMagic_FireWhipStart(void) {
    PartyMember* work;
    PartyMember* battler;
    u16*         dest;
    u16*         src;
    u16*         row_dest;
    u16*         row_src;
    u32          i;

    i        = 0;
    dest     = g_AreaPaletteCopy[26];
    src      = g_AreaPaletteArena[26];
    row_dest = g_AreaPaletteCopy[2];
    row_src  = g_AreaPaletteArena[2];
    for (; i < AREA_PALETTE_COLORS; i++) {
        *row_dest = *row_src++ | PSX_COLOR_STP_BIT;
        *dest     = *src++;
        row_dest += 1;
        dest += 1;
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    work                      = SELF(PartyMember);
    battler                   = g_BattleEffectBattler;
    work->pos.x.fixed         = battler->pos.x.fixed;
    work->pos.y.fixed         = battler->pos.y.fixed;
    work->pos.z.fixed         = battler->pos.z.fixed;
    work->timer               = 0;
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EEE84 */
MATCH void BMagic_FireWhipWaitTimer(void) {
    u8 count;

    count                    = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer = count;
    if ((count & BYTE_MASK) >= 0x21U) {
        SELF(PartyMember)->header.mode += 1;
        SELF(PartyMember)->arg.count = 0;
    }
}

/* func_801EEEE4 */
MATCH void BMagic_FireWhipWaitCount(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) >= 0x21U) {
        SELF(PartyMember)->header.mode += 1;
        SELF(PartyMember)->arg.count = 0;
    }
}

/* func_801EEF44 */
MATCH void BMagic_FireWhipLaunch(void) {
    u8  count;
    u32 slot;

    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) < 0x20U) {
        return;
    }
    SELF(PartyMember)->header.mode += 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x01));
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 7) & BYTE_MASK;
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].facing       = g_BattleEffectBattler->facing;
    g_BattleEffects[slot].target.party = g_BattleEffectBattler;
}

/* func_801EEFFC */
MATCH void BMagic_FireWhipRaysHold(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->header.mode += 1;
        return;
    }
    BMagic_FireWhipDrawRays();
}

/* func_801EF060 */
MATCH void BMagic_FireWhipCountdown(void) {
    u8 count;

    count                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->header.mode += 1;
        SELF(PartyMember)->arg.count = 0x40;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_WaitThenDamage.inc.c"

/* func_801EF128 */
MATCH static void BMagic_FireWhipDrawRing(void) {
    s32 values[BMAGIC_MAGIC114_VALUE_COUNT];
    s32 pos_x;
    s32 pos_y;
    u8* prim;
    u32 i;
    u32 row;

    BMagic_FireWhipSetModelMatrix();
    prim = g_GfxPrimCursor;
    i    = 0;
    do {
        row                        = i & 3;
        SELF(PartyMember)->vars[0] = g_BMagicFireWhipDirs[row].x * SELF(PartyMember)->timer;
        SELF(PartyMember)->vars[1] = g_BMagicFireWhipDirs[row].y * SELF(PartyMember)->timer;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->pos.x.fixed = SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = SELF(PartyMember)->vars[1];
        SELF(PartyMember)->vars[0]     = g_BMagicFireWhipDirs[row + 1].x * SELF(PartyMember)->timer;
        SELF(PartyMember)->vars[1]     = g_BMagicFireWhipDirs[row + 1].y * SELF(PartyMember)->timer;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->param.timer = i;
        BMagic_FireWhipDrawTriangle(values);
        i++;
    } while (i < 8);
    pos_x = g_BattleEffectBattler->pos.x.fixed;
    pos_y = g_BattleEffectBattler->pos.y.fixed;
    Battle_CellAddPrims(pos_x, pos_y, values, prim, 8, sizeof(POLY_G3), 2);
    PopMatrix();
}
