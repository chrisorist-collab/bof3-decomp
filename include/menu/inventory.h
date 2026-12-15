#ifndef MENU_INVENTORY_H
#define MENU_INVENTORY_H

#include "game/item.h"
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

/* The inventory and equip panels' sprite and label tables. */
extern char          g_MenuNextExpBlank[];
extern SpriteRunPart g_MenuInventoryTab1OffSprites[4];
extern SpriteRunPart g_MenuInventoryTab1OnSprites[4];
extern u8            g_MenuEquipStatLabels[20];
extern u8            g_MenuEquipCompareLabels[24];
extern SpriteRunPart g_MenuEquipCompareSprites[14];
extern u8            g_MenuEquipSlotIcons[8];
extern SpriteRunPart g_MenuEquipStatSprites[30];
extern SpriteRunPart g_SaveSlotFrameSprites[73];

#endif
