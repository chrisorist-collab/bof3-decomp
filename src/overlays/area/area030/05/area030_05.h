#ifndef OVERLAY_WORLD00_FISHING_05_H
#define OVERLAY_WORLD00_FISHING_05_H

/* The world00/area030/05 world overlay's local declarations: the trade rows, the
 * payload prologue and the area data symbols. Only this image includes the
 * file. */

#include "overlays/area/worlds/world00.h"
#include "platform/platform.h"

/* The fishing shop messages: indexes into the message table the pond loads at
 * AREA_MESSAGE_TABLE (the AREA030, AREA089 and AREA129 payload). */
typedef enum FishingShopMessageId {
    FISHING_SHOP_MESSAGE_CONFIRM_ALL      = 69,
    FISHING_SHOP_MESSAGE_CONFIRM_ITEM     = 70,
    FISHING_SHOP_MESSAGE_TRADE_ITEM_LABEL = 71,
    FISHING_SHOP_MESSAGE_NEEDED_LABEL     = 72,
    FISHING_SHOP_MESSAGE_OWNED_LABEL      = 73,
    FISHING_SHOP_MESSAGE_YES_NO           = 74,
    FISHING_SHOP_MESSAGE_NONE_OWNED       = 75,
    FISHING_SHOP_MESSAGE_NONE_EQUIPPED    = 76,
    FISHING_SHOP_MESSAGE_TOO_GREEDY       = 77,
    FISHING_SHOP_MESSAGE_COUNT_PROMPT     = 78,
} FishingShopMessageId;

/* The most of one item the player can hold. */
#define FISHING_SHOP_STACK_MAX     99
/* The shop's list cursor: the row in the low bits, the flags above. CHOSEN while the quantity prompt is open,
 * LOCKED while the too-greedy notice or the confirm-all question holds the list. */
#define FISHING_SHOP_CURSOR_ROW    0x0F
#define FISHING_SHOP_CURSOR_CHOSEN 0x40
#define FISHING_SHOP_CURSOR_LOCKED 0x80
/* The trade ids one pond offers. */
#define FISHING_SHOP_STOCK_COUNT   10

/* Payload prologue: the loader-verified module id and the "*%2d" format the
 * cost printers pass to sprintf. */
typedef struct FishingShopOverlayHeader {
    OverlayHeader overlay;   /* 0x00 */
    char          format[5]; /* 0x04 "*%2d" */
    u8            unk_09[3];
} FishingShopOverlayHeader;

ASSERT_SIZE(FishingShopOverlayHeader, 0xc);

/* Data, in address order. */
/* D_800F5000 */
extern const FishingShopOverlayHeader g_FishingShopHeader;
/* The trades of every pond, indexed by the ids of g_FishingShopStock; the area image owns them. */
/* D_801E2F7C */
extern FishingTrade                   g_FishingTrades[];
/* The trade ids each pond offers, by g_GameEntryFacing, GAME_NONE after the last; the area image owns them. */
extern u8                             g_FishingShopStock[][FISHING_SHOP_STOCK_COUNT];

/* func_800F7094 */
void Fishing_ShopDrawItemIcon(s32 x, s32 y, s32 item_id, s32 category, u8 selected);
/* func_801D799C */
void Fishing_DrawWindowFill(s16 x, s16 y, u8 height, u8 style);
/* func_801D9534 */
s32  Fishing_DrawWindowFrame(s16 frame_x, u16 frame_y, s16 frame_width, s16 frame_height, u8 frame_mode);

#endif
