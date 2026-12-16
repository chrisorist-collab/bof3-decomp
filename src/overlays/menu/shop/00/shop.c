/* The shop screen steps: buying, selling, price percent and equipping a bought item. */
#include "shop_00.h"
#include "hooks/mods.h"
#include "platform/seams.h"

static void Shop_InitMainPanels(void);
static void Shop_PickPricePercent(u16* result_code);
static void Shop_Equip(u8 character_id, u8 slot, u8 item_id);

/* D_801D0C00 */
u32 g_EmiOverlayHeader = 19;

/* Step table dispatched by the shop state counter. */

/* func_801D0EA0 */
MATCH void Menu_DispatchScreen(void) {
    SYS_DISPATCH_BYTE(g_MenuScreenStepHandlers, g_MenuStep.step);
}

/* Globals the shop target's include chain does not reach; the etc/game/00 overlay owns them (src/engine/game/00/game_00.h). */

/* func_801D0EDC */
MATCH void Menu_SelectScreen(void) {
    s32        index;
    Actor*     pond;
    Character* character;
    u16        flags;
    s32        count;
    u32        have;
    u32        need;

    index = g_MenuFontParam;
    if (index < 0) {
        g_MenuStep.step = g_ShopScreenType + 2;
    } else {
        pond             = &g_Actors[index];
        g_MenuStep.step  = pond->args[0] + 2;
        g_ShopStockParam = pond->args[1];
        SELF_SET(pond);
    }
    count = 0;

    /* retail walks the records from the status halfword: +0x8 is current_hp, +0x10 is max_hp */
    character = &g_SaveData.characters[0];
    do {
        need = character->stats.max_hp >> 2;
        have = character->hp;
        if (have < need) {
            flags = character->status | STATUS_LOW_HP;
        } else {
            flags = character->status & ~STATUS_LOW_HP;
        }
        character->status = flags;
        count++;
        character++;
    } while ((u8)count < CHAR_INDEX_COUNT);

    g_MenuStep.sub_step = 0;
    g_MenuStep.state    = 0;
    g_MenuSelectValue   = 6;
    g_MenuStateSlot4    = 0;
    g_ShopActiveStock   = (u8*)&g_GameShopStock[g_ShopStockParam];
}

/* ACTOR_SIZE-byte work-area slots; the full record type belongs to emi/etc/game/00. */

/* Staged work-area pointer cell; a symbol-backed access keeps the store and the reload on their own address load. */

/* FAKE: retail reads g_Actors as bytes. */
/* func_801D1000 */
MATCH void Menu_ScreenStep1(void) {
    Actor* slot;
    s8     index;
    u16*   counter;

    index = g_MenuFontParam;
    if (index >= 0) {
        slot = &g_Actors[index];
        SELF_SET(slot);
        if ((slot->option_flags & 0x8) == 0) {
            slot->direction = slot->target_direction;
            Script_DispatchSelector(SELF(Actor)->direction);
            slot->interaction_flags |= 8;
        }
        slot->interaction_flags &= 0xDF;
        g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
    }
    UI_PanelResetTasks();
    /* Pointer form: retail keeps one base register across the counter load and the store, which a symbol access would re-materialize. */
    counter = &g_GameEntrySubstate;
    *counter += 1;
}

/* func_801D10E4 */
MATCH void Shop_RunScreen(void) {
    SYS_DISPATCH_BYTE(g_ShopScreenStepHandlers, g_MenuStep.sub_step);
}

/* Step table dispatched by the shop state counter. */

/* func_801D1120 */
MATCH void Shop_RunOpen(void) {
    SYS_DISPATCH_BYTE(g_ShopOpenStepHandlers, g_MenuStep.state);
}

/* func_801D115C */
MATCH void Shop_OpenSlideIn(void) {
    u8  index;
    s32 offset;
    s32 result;

    Shop_InitMainPanels();
    g_MenuSelectValue  = 6;
    g_ShopHasEquipment = 0;
    g_MenuPhaseState += 1;
    for (index = 0; index < g_ShopActiveStock[0]; index++) {
        offset = index * 2;
        result =
            Item_GetIcon(*(g_ShopActiveStock + offset + 1), *(g_ShopActiveStock + offset + 2)) - ITEM_TYPE_FISHING_LURE;
        if ((*(g_ShopActiveStock + offset + 1) != 0) && ((result & BYTE_MASK) >= ITEM_FISHING_GEAR_COUNT)) {
            g_ShopHasEquipment = 1;
            break;
        }
    }
    Shop_PickPricePercent(&g_ShopPricePercent);
}

/* func_801D1254 */
MATCH void Shop_OpenWait(void) {
    /* Pointer form: retail keeps one base register across the count load and the store, which a symbol access would re-materialize. */
    volatile u8* p   = &g_MenuSelectValue;
    u8           val = *p - 1;

    *p = val;
    if (val == 0) {
        g_ShopSellOnlyMode  = 0;
        g_ShopOpenResetFlag = 0;
        g_ShopCommandCursor = 0;
        *p                  = 0;
        g_MenuSelectRow     = 0;
        g_MenuStep.state    = 0;
        g_MenuStep.sub_step += 1;
    }
}

/* Step table dispatched by the shop state counter. */

/* func_801D12C0 */
MATCH void Shop_RunCommandChoice(void) {
    SYS_DISPATCH_BYTE(g_ShopCommandChoiceStepHandlers, g_MenuStep.state);
}

/* func_801D12FC */
MATCH void Shop_SelectBuyOrSell(void) {
    u16* pad  = &g_PadStates[0].pressed;
    s8*  mode = (s8*)&g_ShopCommandCursor;

    g_UICursorPanelActive = 1;
    g_ShopHeaderMessageId = (s8)g_ShopCommandCursor + 0x46;
    g_UICursorPanelX      = g_MenuCommandPanelX + ((s8)g_ShopCommandCursor * 0x30) + 4;
    g_UICursorPanelY      = g_MenuCommandPanelY + 4;
    if (INPUT_REPEATED(*pad, (PADLright | PADLleft)) & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_ShopCommandCursor ^= 1;
    }
    if (*pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        g_MenuSelectValue = 5;
        /* signed byte load is required here: retail uses lb, not lbu */
        if (*mode == 0) {
            g_MenuPhaseSubStep += 1;
        } else {
            g_MenuPhaseSubStep += 2;
        }
        g_MenuPhaseState = 0;
    } else if (*pad & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[0].state        = 1;
        g_MenuCommandPanelState        = 1;
        g_ShopSubPanelState            = 1;
        g_UICursorPanelActive          = 0;
        g_UISecondaryCursorFrameActive = 0;
        g_MenuSelectValue              = 5;
        g_MenuPhaseSubStep += 3;
    }
}

/* Step table dispatched by the shop state counter. */

/* func_801D14B0 */
MATCH void Shop_RunBuy(void) {
    SYS_DISPATCH_BYTE(g_ShopBuyStepHandlers, g_MenuStep.state);
}

/* func_801D14EC */
MATCH void Shop_BuyOpen(void) {
    u8  i;
    u8* step;

    if (g_ShopHasEquipment != 0) {
        MenuPanelTask* panel;

        /* FAKE: an unset panel live at the loop head fixes retail's temp registers; pure C best 73 differing rows. */
        FAKE_USE(panel);
        i = 0;
        while (i < (u8)Party_CountOrder(PARTY_ORDER_FIELD)) {
            panel                         = &g_UIPanelTasks[i + 3];
            panel->v.equip_stat.order     = i;
            panel->pos.vx                 = MENU_PANEL_HIDDEN_X;
            panel->pos.vy                 = i * 54 + 62;
            panel->active                 = 1;
            panel->panel                  = 7;
            panel->mode                   = 5;
            panel->state                  = 2;
            panel->v.equip_stat.item_type = 0;
            panel->v.equip_stat.item_id   = 0;
            i++;
        }
    }
    g_UIPanelTasks[8].pos.vx                = SCREEN_WIDTH;
    g_UIPanelTasks[8].pos.vy                = 0x3E;
    g_UIPanelTasks[8].active                = 1;
    g_UIPanelTasks[8].panel                 = 7;
    g_UIPanelTasks[8].mode                  = 7;
    g_UIPanelTasks[8].state                 = g_ShopHasEquipment != 0 ? 2 : 3;
    g_UIPanelTasks[8].v.stock.dimmed        = 0;
    g_ShopStockIndex                        = 0;
    g_UIPanelTasks[8].v.stock.price_percent = g_ShopPricePercent;
    g_ShopStockPanelItems                   = g_ShopActiveStock;
    step                                    = &g_MenuStep.state;
    (*step)++;
}

/* func_801D163C */
MATCH void Shop_BuyChooseItem(void) {
    u8*            entry;
    u8*            pick;
    s32            input;
    s32            held;
    u8             old;
    u8             i;
    u8             choice;
    MenuPanelTask* panel;
    MenuPanelTask* panels;

    entry                            = g_ShopActiveStock + g_ShopStockIndex * 2;
    g_ShopItemCategory               = entry[1];
    i                                = 0;
    choice                           = entry[2];
    g_UIPanelTasks[8].v.stock.dimmed = 0;
    g_ShopItemId                     = choice;
    panels                           = &g_UIPanelTasks[3];
    for (; i < (u8)Party_CountOrder(PARTY_ORDER_FIELD); i++) {
        panel                         = (MenuPanelTask*)(i * sizeof(MenuPanelTask) + (uptr)panels);
        panel->v.equip_stat.item_type = Item_GetIcon(g_ShopItemCategory, g_ShopItemId);
        panel->v.equip_stat.item_id   = g_ShopItemId;
    }
    g_UIPanelTasks[0].u.message.id = Item_GetDescription(g_ShopItemCategory, g_ShopItemId);
    g_UIPanelTasks[9].active       = 0;
    if (g_UIPanelTasks[8].state == 0) {
        /* FAKE: block boundary keeps the panel-task stores base-relative off one la. */
        FAKE_ORDER_FENCE();
        g_UIPanelTasks[21].active = 1;
        g_UIPanelTasks[21].pos.vx = (u16)g_UIPanelTasks[8].pos.vx + 4;
        g_UIPanelTasks[21].pos.vy = (u16)g_UIPanelTasks[8].pos.vy + g_ShopStockIndex * 0xD + 0xA;
        g_UICursorPanelItems      = g_ShopActiveStock;
    }
    input = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    old   = g_ShopStockIndex;
    if (input & PADLup) {
        if ((g_ShopStockIndex = old - 1) < 0) {
            g_ShopStockIndex = *g_ShopActiveStock - 1;
        }
    } else if (input & PADLdown) {
        if ((g_ShopStockIndex = old + 1) > (s8)*g_ShopActiveStock - 1) {
            g_ShopStockIndex = 0;
        }
    }
    if ((s8)old != g_ShopStockIndex) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    g_UIPanelTasks[8].v.stock.cursor = g_ShopStockIndex;
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        pick               = g_ShopActiveStock + g_ShopStockIndex * 2;
        g_ShopItemCategory = pick[1];
        g_ShopItemId       = pick[2];
        g_ShopItemCount    = 1;
        g_ShopItemPrice    = HOOK_VALUE(
            HOOK_PRICE_BUY, Shop_ApplyPercent(Item_GetPrice(g_ShopItemCategory, g_ShopItemId), g_ShopPricePercent),
            g_ShopItemCategory, g_ShopItemId);
        g_ShopItemCountMax = Psx_SafeShopCountMax(g_SaveData.zenny, g_ShopItemPrice, ITEM_STACK_MAX);
        held = Item_Count(g_ShopItemCategory, g_ShopItemId, 0) + Item_Count(g_ShopItemCategory, g_ShopItemId, 1);
        if ((u8)held >= 100) {
            g_ShopItemCount    = 0;
            g_ShopItemCountMax = 0;
        } else if ((u8)(99 - held) < (u32)g_ShopItemCountMax) {
            g_ShopItemCountMax = (u8)(99 - held);
            if (g_ShopItemCountMax != 0) {
                g_ShopItemCount = 1;
            } else {
                g_ShopItemCount = 0;
            }
        }
        if (g_SaveData.zenny >= (u32)g_ShopItemPrice) {
            g_MenuYesNoCursor = 1;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            g_MenuPhaseState += 1;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        }
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        for (i = 0; i < (u8)Party_CountOrder(PARTY_ORDER_FIELD); i++) {
            g_UIPanelTasks[i + 3].state = 1;
        }
        g_UIPanelTasks[8].state = 1;
        g_MenuPhaseSubStep      = 1;
        g_MenuPhaseState        = 0;
    }
}

/* func_801D1A90 */
MATCH void Shop_BuyChooseCount(void) {
    s32            buttons;
    u8             cursor;
    MenuPanelTask* panel;
    /* FAKE: retail holds the copied x and the price percent in a0; one pinned local keeps the percent store behind the y store. */
    FAKE_REG(u16, value, "a0");
    /* FAKE: retail holds the copied y in v0; the pin keeps its read ahead of the percent read. */
    FAKE_REG(u16, y, "v0");

    panel            = &g_UIPanelTasks[9];
    panel->active    = 1;
    g_ShopBuyPanelId = 7;
    /* FAKE: hides the base from cse so the slot-8 reads stay relative to it, as retail. */
    FAKE_OPAQUE(panel);
    g_ShopBuyItemIndex               = g_ShopStockIndex;
    value                            = panel[-1].pos.vx;
    g_UIPanelTasks[9].pos.vx         = value;
    g_ShopBuyItemCount               = g_ShopItemCount;
    g_ShopBuyPanelItems              = g_ShopActiveStock;
    g_UIPanelTasks[9].mode           = 8;
    g_UIPanelTasks[8].v.stock.dimmed = 1;
    y                                = panel[-1].pos.vy;
    g_UIPanelTasks[9].pos.vy         = y + 0x2D;
    value                            = g_ShopPricePercent;
    g_UIPanelTasks[9].v.buy.percent  = value;
    g_UICursorPanelX                 = panel[-1].pos.vx + 4;
    g_UICursorPanelY                 = panel[-1].pos.vy + 0x33;

    g_ShopHeaderMessageId = g_ShopItemCount != 0 ? 0x48 : 0x4E;
    buttons               = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    cursor                = g_ShopItemCount;
    if (buttons & PADLleft) {
        g_ShopItemCount = cursor - 1;
    } else if (buttons & PADLright) {
        g_ShopItemCount = cursor + 1;
    }
    if ((s8)g_ShopItemCount <= 0) {
        g_ShopItemCount = 1;
    }
    if ((u8)g_ShopItemCountMax < g_ShopItemCount) {
        g_ShopItemCount = g_ShopItemCountMax;
    }
    if (cursor != g_ShopItemCount) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (buttons & PADLdown) {
        g_ShopItemCount -= 0xA;
    } else if (buttons & PADLup) {
        g_ShopItemCount += 0xA;
    }
    if ((s8)g_ShopItemCount <= 0) {
        g_ShopItemCount = 1;
    }
    if ((u8)g_ShopItemCountMax < g_ShopItemCount) {
        g_ShopItemCount = g_ShopItemCountMax;
    }
    if (cursor != g_ShopItemCount) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (g_ShopItemCount != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            g_MenuYesNoCursor = 1;
            g_MenuPhaseState += 1;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        }
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuStep.state -= 1;
    }
}

/* func_801D1D60 */
MATCH void Shop_BuyConfirm(void) {
    s32  stock;
    s8*  toggle;
    u16* pad;

    UI_MessageSetVariable(0, 12, Item_GetRecord(g_ShopItemCategory, g_ShopItemId));
    toggle                    = &g_MenuYesNoCursor;
    pad                       = &g_PadStates[0].pressed;
    g_ShopHeaderMessageId     = 0x49;
    g_UIPanelTasks[21].active = 1;
    g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[0].pos.vx + ((1 - *toggle) * 32) + 0xDE;
    g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[0].pos.vy + 5;
    if (*pad & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        *toggle ^= 1;
    }
    if (*pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (*toggle != 0) {
            u32* zenny;

            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            zenny = &g_SaveData.zenny;
            *zenny -= g_ShopItemPrice * g_ShopItemCount;
            Item_Add(g_ShopItemCategory, g_ShopItemId, g_ShopItemCount, 0);
            stock = Item_GetIcon(g_ShopItemCategory, g_ShopItemId);
            if (g_ShopHasEquipment != 0 && g_ShopItemCategory != 0 && ((u32)((stock - 0xA) & BYTE_MASK) >= 2)) {
                *toggle          = 1;
                g_MenuPhaseState = g_MenuPhaseState + 1;
            } else {
                u8* mode;

                mode  = &g_MenuPhaseState;
                *mode = *mode - 2;
            }
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuPhaseState -= 2;
        return;
    }
    if (*pad & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuPhaseState -= 2;
    }
}

/* func_801D1F74 */
MATCH void Shop_BuyAskEquip(void) {
    u8*  block;
    s8*  mode;
    u16* pad;
    u16  pad_state;
    s16  count;

    block = Item_GetRecord(g_ShopItemCategory, g_ShopItemId);
    mode  = &g_MenuYesNoCursor;
    pad   = &g_PadStates[0].pressed;
    UI_MessageSetVariable(0, 0xC, block);
    g_ShopHeaderMessageId     = 0x4A;
    g_UIPanelTasks[21].active = 1;
    g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[0].pos.vx + (1 - *mode) * 32 + 0xDE;
    g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[0].pos.vy + 5;
    if (*pad & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        *mode = *mode ^ 0x1;
    }
    pad_state = *pad;
    if ((pad_state & g_InputMasks[MENU_INPUT_CONFIRM]) == 0) {
        if ((pad_state & g_InputMasks[MENU_INPUT_CANCEL]) == 0) {
            return;
        }
    } else if (*mode != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_InoculationCursor = 0;
        count               = g_MenuStep.state + 1;
        goto store;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    count = g_MenuStep.state - 3;
store:
    g_MenuStep.state = count;
}

/* func_801D20D0 */
MATCH void Shop_BuyChooseMember(void) {
    s32 buttons;
    u8  count;
    u8  old;
    u8* cursor;
    u8* pick;
    s8  i;
    s32 index;

    UI_MessageSetVariable(0, 0xC, Item_GetRecord(g_ShopItemCategory, g_ShopItemId));
    g_UIPanelTasks[0].u.addr.cells[0] = 0x4B;
    cursor                            = &g_InoculationCursor;
    /* FAKE: block boundary keeps the panel base for the cursor panel store. Pure C: 22 rows. */
    FAKE_ORDER_FENCE();
    g_UICursorPanelActive     = 0;
    index                     = (s8)*cursor + 3;
    g_UIPanelTasks[20].active = 1;
    g_UIPanelTasks[20].pos.vx = g_UIPanelTasks[index].pos.vx;
    g_UIPanelTasks[20].pos.vy = g_UIPanelTasks[index].pos.vy;
    count                     = Party_CountOrder(PARTY_ORDER_FIELD);
    buttons                   = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    old                       = *cursor;
    if (buttons & PADLup) {
        if ((s8)(*cursor = old - 1) < 0) {
            *cursor = count - 1;
        }
    } else if (buttons & PADLdown) {
        if ((s8)(*cursor = old + 1) > (s8)count - 1) {
            *cursor = 0;
        }
    }
    pick = &g_InoculationCursor;
    if ((s8)old != (s8)*pick) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if ((Item_GetEquipability(g_ShopItemCategory, g_ShopItemId) >>
             g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][(s8)*pick]]) &
            1) {
            for (i = 0; i < (u8)Party_CountOrder(PARTY_ORDER_FIELD); i++) {
                if (i == (s8)g_InoculationCursor) {
                    g_UIPanelTasks[i + 3].state = 3;
                } else {
                    g_UIPanelTasks[i + 3].state = 1;
                }
            }
            g_UIPanelTasks[6].active         = 1;
            g_UIPanelTasks[6].panel          = 7;
            g_UIPanelTasks[6].mode           = 6;
            g_UIPanelTasks[6].state          = 2;
            g_UIPanelTasks[6].pos.vx         = -0x96;
            g_UIPanelTasks[6].pos.vy         = 0x74;
            g_UIPanelTasks[6].v.member.order = g_InoculationCursor;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            g_UIPanelTasks[20].active = 0;
            g_ShopAccessorySlotCursor = 0;
            g_MenuSelectValue         = 5;
            g_MenuPhaseState += 1;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        }
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[20].active = 0;
        g_MenuPhaseState -= 4;
    }
}

/* func_801D23E4 */
MATCH void Shop_BuyEquip(void) {
    s32 selection;
    s32 input;
    s32 paged;
    u8  index;
    u16 row_y;
    u8* cursor;
    u8* step;

    selection                 = Item_GetIcon(g_ShopItemCategory, g_ShopItemId);
    index                     = selection;
    g_UIPanelTasks[21].active = 1;
    g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[6].pos.vx + 6;
    paged                     = g_ShopAccessorySlotCursor - 1;
    row_y                     = (index + paged) * 0xD + 0x1A;
    g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[6].pos.vy + row_y;
    input                     = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    if (index - 1 == 4) {
        g_ShopHeaderMessageId = 0x4C;
        if (input & (PADLup | PADLdown)) {
            g_ShopAccessorySlotCursor ^= 1;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        }
    } else {
        UI_MessageSetVariable(0, 0xC, Item_GetRecord(g_ShopItemCategory, g_ShopItemId));
        g_ShopHeaderMessageId = 0x3A;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        cursor = &g_InoculationCursor;
        Shop_Equip(g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][(s8)*cursor]],
                   (selection + (g_ShopAccessorySlotCursor + 0xFF)) & BYTE_MASK, g_ShopItemId);
        Char_RebuildStats(&g_SaveData.characters[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][(s8)*cursor]]]);
        g_MenuPhaseState += 1;
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        for (index = 0; index < Party_CountOrder(PARTY_ORDER_FIELD); index++) {
            if (index == (s8)g_InoculationCursor) {
                g_UIPanelTasks[index + 3].state = 4;
            } else {
                g_UIPanelTasks[index + 3].state = 2;
            }
        }
        g_UIPanelTasks[6].state = 1;
        step                    = &g_MenuPhaseState;
        (*step)--;
    }
}

/* func_801D26A8 */
MATCH void Shop_BuyEquipMessage(void) {
    u8* block;
    u8  i;
    u8* state;

    block = Item_GetRecord(g_ShopItemCategory, g_ShopItemId);
    UI_MessageSetVariable(0, 0xC, block);
    g_ShopHeaderMessageId     = 0x4D;
    g_UIPanelTasks[21].active = 0;
    if (g_PadStates[0].pressed != 0) {
        i = 0;
        while (i < Party_CountOrder(PARTY_ORDER_FIELD)) {
            if (i == LOB(g_InoculationCursor)) {
                g_UIPanelTasks[i + 3].state = 4;
            } else {
                g_UIPanelTasks[i + 3].state = 2;
            }
            i++;
        }
        g_UIPanelTasks[6].state = 1;
        if ((Item_Count(g_ShopItemCategory, g_ShopItemId, 0) & HALF_MASK) != 0) {
            state = &g_MenuStep.state;
            *state -= 2;
        } else {
            state = &g_MenuStep.state;
            *state -= 6;
        }
    }
}

/* Step table dispatched by the shop state counter. */

/* func_801D27EC */
MATCH void Shop_RunSell(void) {
    SYS_DISPATCH_BYTE(g_ShopSellStepHandlers, g_MenuStep.state);
}

/* File-local declarations: shop panel configuration bytes and halfwords. */

/* func_801D2828 */
MATCH void Shop_SellOpen(void) {
    u8* state;

    g_UIPanelTasks[7].pos.vx         = SCREEN_WIDTH;
    g_UIPanelTasks[7].pos.vy         = 0x3E;
    g_UIPanelTasks[7].active         = 1;
    g_UIPanelTasks[7].panel          = 7;
    g_UIPanelTasks[7].mode           = 9;
    g_UIPanelTasks[7].state          = 2;
    /* Pointer form: retail keeps one base register across the counter load and the store, which a symbol access would re-materialize. */
    state                            = &g_MenuStep.state;
    g_UIPanelTasks[7].v.items.group  = ITEM_CATEGORY_ITEM;
    g_UIPanelTasks[7].v.items.first  = 0;
    g_UIPanelTasks[7].v.items.cursor = 0;
    g_UIPanelTasks[7].flags          = 0xFF;
    g_UIPanelTasks[7].v.items.type   = 3;
    g_UIPanelTasks[7].v.items.dimmed = 0;
    g_UIPanelTasks[7].u.grow.w       = 0;
    g_UIPanelTasks[7].u.grow.h       = 0;
    *state += 1;
}

/* func_801D28D0 */
MATCH void Shop_SellChooseItem(void) {
    s32              item_index;
    s32              buttons;
    u32              row_limit;
    u32              row_count;
    MenuChoicePanel* panel;
    u8               item_entry;
    u8               new_row;
    u8               old_cursor;
    u16              panel_x;
    u8               initial_cursor;
    u8               initial_first;
    s32              row_offset;
    u8               selected_item;
    u8               selected_cursor;
    u8*              counter;

    panel                            = (MenuChoicePanel*)&g_UIPanelTasks[7].active;
    item_index                       = panel->group & BYTE_MASK;
    item_entry                       = g_ItemCategoryIds[item_index][panel->group_cursor];
    g_ShopItemCategory               = panel->group;
    g_ShopItemId                     = item_entry;
    g_ShopHeaderMessageId            = Item_GetDescription(item_index, item_entry);
    g_UIPanelTasks[7].v.items.dimmed = 0;
    if (g_UIPanelTasks[7].state == 0) {
        g_UIPanelTasks[21].active = 1;
        panel_x                   = panel->pos.vx;
        initial_cursor            = panel->group_cursor;
        initial_first             = panel->group_first;
        g_UIPanelTasks[10].active = 0;
        g_UIPanelTasks[21].pos.vx = panel_x + 7;
        row_offset                = ((initial_cursor - initial_first) * 0xD) + 0x1B;
        g_UIPanelTasks[21].pos.vy = panel->pos.vy + row_offset;
    }
    buttons = INPUT_REPEATED(g_PadStates[0].pressed, (INPUT_DIRECTIONAL | PADL1 | PADR1));
    if (buttons & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIPanelTasks[7].u.grow.w = 0x32;
        panel->group--;
        if ((s8)panel->group < 0) {
            panel->group = 3;
        }
    } else if (buttons & PADLright) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIPanelTasks[7].u.grow.w = 0x31;
        panel->group++;
        if (panel->group >= 4U) {
            panel->group = 0;
        }
    }
    old_cursor = panel->group_cursor;
    if (buttons & PADLup) {
        if (old_cursor != 0) {
            panel->group_cursor = (panel->group_cursor - 1);
        }
        if ((panel->group_cursor) < (panel->group_first)) {
            panel->confirm_timer = MENU_LIST_SCROLL_UP_STEP;
        }
    } else if (buttons & PADLdown) {
        if (old_cursor < 0x7FU) {
            panel->group_cursor = (panel->group_cursor + 1);
        }
        if ((panel->group_cursor) >= (panel->group_first + 9)) {
            panel->confirm_timer = MENU_LIST_SCROLL_DOWN_STEP;
        }
    } else if (buttons & PADL1) {
        row_limit = panel->group_first & BYTE_MASK;
        if (row_limit == 0) {
            panel->group_cursor = 0U;
        } else if (row_limit < 9U) {
            panel->group_cursor = (panel->group_cursor - panel->group_first);
            panel->group_first  = 0U;
        } else {
            panel->group_cursor = (panel->group_cursor - 9);
            new_row             = panel->group_first - 9;
            panel->group_first  = new_row;
        }
    } else if (buttons & PADR1) {
        row_count = panel->group_first & BYTE_MASK;
        if (row_count == 119) {
            panel->group_cursor = 0x7FU;
        } else if (row_count >= 111U) {
            new_row             = panel->group_cursor + 0x77;
            panel->group_cursor = new_row - panel->group_first;
            panel->group_first  = 0x77;
        } else {
            panel->group_cursor = (panel->group_cursor + 9);
            panel->group_first  = panel->group_first + 9;
        }
    }
    if (old_cursor != panel->group_cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (panel->confirm_timer == 0) {
        if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) != 0) {
            selected_item             = (g_ShopItemId = g_ItemCategoryIds[panel->group][panel->group_cursor]);
            g_ShopItemCategory        = panel->group;
            g_UIPanelTasks[21].pos.vx = panel->pos.vx + 7;
            g_UIPanelTasks[21].pos.vy =
                panel->pos.vy + (((panel->group_cursor - panel->group_first) * ((u32)0xD)) + 0x1B);
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            if (Item_PassesTest(panel->type, CHAR_ID_RYU_YOUNG, g_ShopItemCategory, g_ShopItemId) & BYTE_MASK) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                selected_cursor    = panel->group_cursor;
                g_ShopStockIndex   = selected_cursor;
                g_ShopItemCountMax = g_ItemCategoryCounts[g_ShopItemCategory][(s8)selected_cursor];
                g_ShopItemCount    = 1;
                g_ShopItemPrice    = Shop_GetSellPrice(g_ShopItemCategory, g_ShopItemId, g_ShopSellOnlyMode);
                counter            = &g_MenuPhaseState;
                *counter           = *counter + 1;
                return;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            return;
        }
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            g_UIPanelTasks[7].state = 1;
            g_MenuSelectValue       = 7;
            g_MenuPhaseState += 3;
        }
    }
}

/* func_801D2D64 */
MATCH void Shop_SellChooseCount(void) {
    s32 input;
    u8  previous;

    g_ShopHeaderMessageId            = 0x51;
    g_UIPanelTasks[7].v.items.dimmed = 1;
    g_UIPanelTasks[10].active        = 1;
    g_UIPanelTasks[10].panel         = 7;
    g_UIPanelTasks[10].mode          = 0xA;
    g_UIPanelTasks[10].pos.vx        = g_UIPanelTasks[7].pos.vx;
    g_UIPanelTasks[10].pos.vy =
        (g_UIPanelTasks[7].pos.vy + (g_ShopStockIndex - g_UIPanelTasks[7].v.items.first) * 0xD) + 0x14;
    g_UIPanelTasks[10].v.sale.category = g_ShopItemCategory;
    g_UIPanelTasks[10].v.sale.item_id  = g_ShopItemId;
    g_UIPanelTasks[10].v.sale.count    = g_ShopItemCount;
    g_UIPanelTasks[10].flags           = g_ShopSellOnlyMode;
    input                              = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    previous                           = g_ShopItemCount;
    if (input & PADLleft) {
        g_ShopItemCount -= 1;
    } else if (input & PADLright) {
        g_ShopItemCount += 1;
    }
    if ((s8)g_ShopItemCount <= 0) {
        g_ShopItemCount = 1;
    }
    if ((u8)g_ShopItemCountMax < g_ShopItemCount) {
        g_ShopItemCount = g_ShopItemCountMax;
    }
    if (previous != g_ShopItemCount) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if (input & PADLdown) {
        g_ShopItemCount -= 0xA;
    } else if (input & PADLup) {
        g_ShopItemCount += 0xA;
    }
    if ((s8)g_ShopItemCount <= 0) {
        g_ShopItemCount = 1;
    }
    if ((u8)g_ShopItemCountMax < g_ShopItemCount) {
        g_ShopItemCount = g_ShopItemCountMax;
    }
    if (previous != g_ShopItemCount) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_MenuYesNoCursor = 1;
        g_MenuPhaseState += 1;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        (LOB(g_MenuPhaseState))--;
    }
}

/* func_801D3014 */
MATCH void Shop_SellConfirm(void) {
    u8*  stock;
    s8*  toggle;
    u16* pad;
    u32  price;
    u8*  counter;
    u32* wallet;

    UI_MessageSetVariable(0, 12, Item_GetRecord(g_ShopItemCategory, g_ShopItemId));
    g_ShopHeaderMessageId     = 0x52;
    toggle                    = &g_MenuYesNoCursor;
    g_UIPanelTasks[21].active = 1;
    pad                       = &g_PadStates[0].pressed;
    g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[0].pos.vx + (1 - *toggle) * 32 + 0xDE;
    g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[0].pos.vy + 5;
    if (*pad & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        *toggle ^= 1;
    }
    if (*pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (*toggle != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            wallet  = &g_SaveData.zenny;
            price   = *wallet + g_ShopItemCount * g_ShopItemPrice;
            *wallet = price;
            if (price > HOOK_VALUE(HOOK_LIMIT_ZENNY, 9999999)) {
                *wallet = HOOK_VALUE(HOOK_LIMIT_ZENNY, 9999999);
            }
            stock = g_ItemCategoryCounts[g_ShopItemCategory] + g_ShopStockIndex;
            *stock -= g_ShopItemCount;
            if (g_ItemCategoryCounts[g_ShopItemCategory][g_ShopStockIndex] == 0) {
                g_ItemCategoryIds[g_ShopItemCategory][g_ShopStockIndex]    = 0;
                g_ItemCategoryCounts[g_ShopItemCategory][g_ShopStockIndex] = 0;
            }
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        }
        counter = &g_MenuPhaseState;
        *counter -= 2;
        return;
    }
    if (*pad & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuPhaseState -= 2;
    }
}

/* func_801D3280 */
MATCH void Shop_SellEnd(void) {
    u8* counter_ptr;
    u8  counter;

    counter_ptr               = &g_MenuSelectValue;
    g_UIPanelTasks[21].active = 0;
    counter                   = *counter_ptr - 1;
    *counter_ptr              = counter;
    if (counter == 0) {
        g_MenuStep.sub_step = 1;
        g_MenuStep.state    = 0;
    }
}

/* func_801D32C0 */
MATCH void Shop_WaitClose(void) {
    Menu_TickCountdown();
}

/* Step table dispatched by the shop state counter. */

/* func_801D3310 */
MATCH void Master_PickQuitter(void) {
    SYS_DISPATCH_BYTE(g_ShopSellOnlyStepHandlers, g_MenuStep.sub_step);
}

/* func_801D334C */
MATCH void Shop_SellOnlyOpen(void) {
    u8* p;
    u8* counter;

    p                       = (u8*)g_UIPanelTasks;
    g_UIPanelTasks[0].panel = 7;
    g_UIPanelTasks[0].mode  = 0;
    g_UIPanelTasks[0].state = 2;
    *p                      = 1;
    p += sizeof(MenuPanelTask);
    g_MenuHeaderPanelX        = 0x14;
    /* FAKE: retail reads D_80148336 as s16. */
    (LOH(g_MenuHeaderPanelY)) = -0x14;
    g_ShopHeaderMessageId     = 0;
    g_ShopSubPanelId          = 7;
    g_ShopSubPanelMode        = 1;
    g_ShopSubPanelState       = 2;
    *p                        = 1;
    p += 20 * sizeof(MenuPanelTask);
    g_MenuSubPanelX     = 0x68;
    g_MenuSubPanelY     = -0x14;
    g_UICursorPanelId   = 7;
    g_UICursorPanelMode = 3;
    *p                  = 0;
    g_ShopSellPanelX    = SCREEN_WIDTH;
    g_ShopSellPanelY    = 0x3E;
    p -= 14 * sizeof(MenuPanelTask);
    *p                    = 1;
    g_ShopSellPanelId     = 7;
    g_ShopSellPanelMode   = 9;
    g_ShopSellPanelState  = 2;
    g_ShopSellItemGroup   = 0;
    g_ShopSellItemFirst   = 0;
    g_ShopSellItemCursor  = 0;
    g_ShopSellDrawnCursor = 0xFF;
    g_ShopSellItemType    = 3;
    g_ShopSellItemDimmed  = 0;
    g_ShopSellListTabs    = 0;
    g_ShopSellListScroll  = 0;
    g_ShopHasEquipment    = 0;
    g_ShopSellOnlyMode    = 1;
    counter               = &g_MenuStep.sub_step;
    *counter += 2;
    g_MenuStep.state = 0;
}

/* func_801D349C */
MATCH void Shop_SellOnlySlideIn(void) {
    g_UIPanelTasks[0].state   = 1;
    g_UIPanelTasks[1].state   = 1;
    g_UIPanelTasks[7].state   = 1;
    g_UIPanelTasks[21].active = 0;
    g_MenuSelectValue         = 5;
    g_MenuStep.state          = 0;
    g_MenuStep.sub_step += 2;
}

/* Step table dispatched by the shop state counter. */

/* func_801D34F0 */
MATCH void Shop_RunSellOnlySell(void) {
    SYS_DISPATCH_BYTE(g_ShopSellOnlySellStepHandlers, g_MenuStep.state);
}

/* func_801D352C */
MATCH void Shop_SellOnlyClose(void) {
    volatile u8* timer;
    u8           remaining;

    timer     = &g_MenuSelectValue;
    remaining = *timer - 1;
    *timer    = remaining;
    if (remaining == 0) {
        g_MenuStep.step = 1;
    }
}

/* Stock list (stride 0x140 per entry) and item-name table (stride 0xA4). */

/* func_801D3560 */
MATCH static void Shop_PickPricePercent(u16* result_code) {
    u8         i;
    u8         item;
    Character* entry;

    *result_code = 100;
    for (i = 0; i < Party_CountOrder(PARTY_ORDER_FIELD); i++) {
        /* Shift form: it keeps the table symbol in the load's immediate field, which `i * 0x140` does not. */
        item  = g_Game.members[i].character_index;
        entry = &g_SaveData.characters[item];
        if (entry->equip.accessories[0] == ACCESSORY_COUPONS) {
            *result_code = 0x50;
            break;
        }
        if (entry->equip.accessories[1] == ACCESSORY_COUPONS) {
            *result_code = 0x50;
            break;
        }
    }
    if ((Item_VitalHas(VITAL_ITEM_FLIER) & BYTE_MASK) != 0) {
        /* Flier grants a 30% discount at both Genmel shops (equipment and items). */
        if ((u32)(g_ShopStockParam - SHOP_GENMEL_EQUIPMENT) < 2) {
            *result_code = 0x46;
        }
    }
}

/* func_801D3654 */
MATCH s32 Shop_ApplyPercent(s32 value, s32 percent) {
    u32 scaled;

    scaled = (u32)(value * (percent & HALF_MASK)) / PERCENT_FULL;
    if (scaled == 0) {
        scaled = 1;
    }
    return scaled;
}

/* func_801D3688 */
MATCH u32 Shop_GetSellPrice(ItemCategory category, s32 item_id, s32 antique_shop) {
    s32 category_byte;
    u32 value;

    category_byte = category & BYTE_MASK;
    value         = Item_GetPrice(category_byte, item_id & BYTE_MASK) & HALF_MASK;
    if ((antique_shop & BYTE_MASK) && category_byte == ITEM_CATEGORY_ITEM &&
        ((item_id - SHOP_ANTIQUE_FIRST) & BYTE_MASK) < SHOP_ANTIQUE_COUNT) {
        return HOOK_VALUE(HOOK_PRICE_SELL, value * SHOP_ANTIQUE_PRICE_MULTIPLIER, category_byte, item_id);
    }
    return HOOK_VALUE(HOOK_PRICE_SELL, value >> 1, category_byte, item_id);
}

/* File-local declarations: shop panel configuration bytes and halfwords. */

/* func_801D3710 */
MATCH static void Shop_InitMainPanels(void) {
    u8* panel;
    s32 offset;

    panel    = (u8*)g_UIPanelTasks;
    panel[1] = 7;
    panel[2] = 0;
    panel[3] = 2;
    panel[0] = 1;
    panel += sizeof(MenuPanelTask);
    g_MenuHeaderPanelX        = 0x14;
    /* FAKE: retail reads D_80148336 as s16. */
    (LOH(g_MenuHeaderPanelY)) = -0x14;
    g_ShopHeaderMessageId     = 0;
    panel[1]                  = 7;
    panel[2]                  = 1;
    panel[3]                  = 2;
    panel[0]                  = 1;
    panel += sizeof(MenuPanelTask);
    g_MenuSubPanelX               = 0xC6;
    g_MenuSubPanelY               = -0x14;
    panel[1]                      = 7;
    panel[2]                      = 2;
    panel[3]                      = 2;
    panel[0]                      = 1;
    offset                        = sizeof(MenuPanelTask);
    panel                         = panel + 19 * sizeof(MenuPanelTask);
    g_MenuCommandPanelX           = 0x66;
    g_MenuCommandPanelY           = -0x14;
    g_MenuCommandPanelParam       = 3;
    g_ShopCommandSelected         = 0xFF;
    g_UICursorPanelId             = 7;
    g_UICursorPanelMode           = 3;
    panel[0]                      = 0;
    g_UISecondaryCursorFrameId    = 7;
    g_UISecondaryCursorFrameMode  = 4;
    panel[-offset]                = 0;
    g_UISecondaryCursorFrameSize  = 0;
    g_UISecondaryCursorFrameColor = 1;
}

/* Takes the item from the inventory and puts the worn one back in its place. */
#define SHOP_SWAP_EQUIPMENT(category, equip_slot)          \
    Item_Remove(category, item_id, 1, 0);                  \
    Item_Add(category, character->equip.equip_slot, 1, 0); \
    character->equip.equip_slot = item_id

/* func_801D3828 */
MATCH static void Shop_Equip(u8 character_id, u8 slot, u8 item_id) {
    Character* character;

    character = &g_SaveData.characters[character_id];
    switch (slot) {
        default:
        case EQUIP_SLOT_WEAPON:
            SHOP_SWAP_EQUIPMENT(ITEM_CATEGORY_WEAPON, weapon);
            break;
        case EQUIP_SLOT_SHIELD:
            SHOP_SWAP_EQUIPMENT(ITEM_CATEGORY_ARMOR, shield);
            break;
        case EQUIP_SLOT_HELMET:
            SHOP_SWAP_EQUIPMENT(ITEM_CATEGORY_ARMOR, helmet);
            break;
        case EQUIP_SLOT_ARMOR:
            SHOP_SWAP_EQUIPMENT(ITEM_CATEGORY_ARMOR, armor);
            break;
        case EQUIP_SLOT_ACCESSORY_1:
            SHOP_SWAP_EQUIPMENT(ITEM_CATEGORY_ACCESSORY, accessories[0]);
            break;
        case EQUIP_SLOT_ACCESSORY_2:
            SHOP_SWAP_EQUIPMENT(ITEM_CATEGORY_ACCESSORY, accessories[1]);
            break;
    }
}
