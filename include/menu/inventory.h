#ifndef MENU_INVENTORY_H
#define MENU_INVENTORY_H

#include "game/character.h"
#include "game/item.h"
#include "menu/gameui.h"
#include "gfx/prim.h"
#include "types.h"

/*
 * Flat inventory arrays and the category-indexed pointer tables that hold
 * their bases. 128 slots per category; the item menu reads the ID and quantity
 * arrays through the pointer tables. See
 * @source: wiki:data/records#gameemi-fixed-tables.
 *
 * The base order and the pointer-table contents come from the shipped image:
 * each table holds the five ID arrays and four quantity arrays in the order
 * below. The code confirms the first four category labels; the fifth ID
 * array's vital-item label is inferred from its position and the category-4
 * vital-item code.
 *
 * Category codes match ITEM_CATEGORY_* in game/item.h.
 */

#define INV_SLOTS_PER_CATEGORY 128

#define INV_VITAL_ITEM_SLOTS   32

/* One id row and one count row per ITEM_CATEGORY_ITEM..ITEM_CATEGORY_ACCESSORY. */

/* The five list titles the inventory and equip menus draw. */
extern u8* g_MenuInventoryTitles[ITEM_CATEGORY_COUNT];
extern u8* g_MenuEquipTitles[ITEM_CATEGORY_COUNT];

/* The equip choices each item offers: the ids and how many follow. */
/* D_800B6F70 (battle/15), D_801D8F48 (bate), D_801D9F28 (shisu), D_801E6144 (shop), D_801ED6D8 (start/08) */
extern u8 g_MenuEquipChoiceIds[INV_SLOTS_PER_CATEGORY];
/* D_800B6FF0 (battle/15), D_801D8FC8 (bate), D_801D9FA8 (shisu), D_801E61C4 (shop), D_801ED758 (start/08) */
extern u8 g_MenuEquipChoiceCounts[INV_SLOTS_PER_CATEGORY];

#define MENU_NEXT_EXP_BLANK_SIZE        8
#define MENU_INVENTORY_TAB_SPRITE_COUNT 4
#define MENU_EQUIP_STAT_LABELS_SIZE     20
#define MENU_EQUIP_COMPARE_SPRITE_COUNT 14
#define MENU_EQUIP_SLOT_ICON_BYTES      8
#define MENU_EQUIP_STAT_SPRITE_COUNT    30
#define SAVE_SLOT_FRAME_SPRITE_COUNT    73

/* The inventory and equip panels' sprite and label tables. */
extern char          g_MenuNextExpBlank[MENU_NEXT_EXP_BLANK_SIZE];
extern SpriteRunPart g_MenuInventoryTab1OffSprites[MENU_INVENTORY_TAB_SPRITE_COUNT];
extern SpriteRunPart g_MenuInventoryTab1OnSprites[MENU_INVENTORY_TAB_SPRITE_COUNT];
extern u8            g_MenuEquipStatLabels[MENU_EQUIP_STAT_LABELS_SIZE];
extern u8            g_MenuEquipCompareLabels[EQUIP_PREVIEW_STAT_COUNT * MENU_EQUIP_STAT_LABEL_SIZE];
extern SpriteRunPart g_MenuEquipCompareSprites[MENU_EQUIP_COMPARE_SPRITE_COUNT];
extern u8            g_MenuEquipSlotIcons[MENU_EQUIP_SLOT_ICON_BYTES];
extern SpriteRunPart g_MenuEquipStatSprites[MENU_EQUIP_STAT_SPRITE_COUNT];
extern SpriteRunPart g_SaveSlotFrameSprites[SAVE_SLOT_FRAME_SPRITE_COUNT];

#endif
