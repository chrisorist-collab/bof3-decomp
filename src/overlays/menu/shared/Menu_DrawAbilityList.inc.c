/* The ability list panel of the shop and bate overlays. */
/* The bate and shop headers keep their s16 and volatile Ability* shape because that shape is what the callers' bytes need, and shisu passes the stream as (u8*)ability. */

/* Layout in pixels: the window and the frame cells around it. */
#define MENU_ABILITY_LIST_WINDOW_WIDTH  154
#define MENU_ABILITY_LIST_WINDOW_HEIGHT 160
#define MENU_ABILITY_LIST_ROW_COUNT     10
#define MENU_ABILITY_LIST_ROW_HEIGHT    13
#define MENU_ABILITY_LIST_ICON_X        7
#define MENU_ABILITY_LIST_ROW_Y         24
#define MENU_ABILITY_LIST_SHADOW_DY     2
#define MENU_ABILITY_LIST_TITLE_X       78
#define MENU_ABILITY_LIST_TITLE_Y       7
#define MENU_ABILITY_LIST_RIGHT_X       144
#define MENU_ABILITY_LIST_CELL          8
#define MENU_ABILITY_LIST_TOP_CELLS     10
#define MENU_ABILITY_LIST_SIDE_CELLS    17
#define MENU_ABILITY_LIST_RIGHT_CELLS   15
#define MENU_ABILITY_LIST_SHADOW_OFFSET 3
#define MENU_ABILITY_LIST_TOP_FIRST     5
#define MENU_ABILITY_LIST_SIDE_FIRST    3
#define MENU_ABILITY_LIST_RIGHT_FIRST   4
#define MENU_ABILITY_LIST_GLYPH_HALF    4

/* The flags argument of UI_SpriteDraw and UI_SpriteDrawRun, and the dim-icon flag of UI_ListDrawAbilityRow. */
#define MENU_ABILITY_LIST_SPRITE_FLAGS  1
#define MENU_ABILITY_LIST_ICON_DIMMED   1

/* func_801D73B4 (bate), func_801DCE5C (shop) */
MATCH static void Menu_DrawAbilityList(MenuListPanel* panel) {
    volatile Ability* ability;
    u8*               list;
    s32               element;
    s32               cost;
    u8                locked;
    u8                shade;
    s32               x;
    u16               y;
    u8                flags;
    u8                n;

    UI_WindowDraw((panel->pos.x + MENU_ABILITY_LIST_SHADOW_OFFSET) & HALF_MASK,
                  (panel->pos.y + MENU_ABILITY_LIST_SHADOW_OFFSET) & HALF_MASK, MENU_ABILITY_LIST_WINDOW_WIDTH,
                  MENU_ABILITY_LIST_WINDOW_HEIGHT, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);

    n    = 0;
    list = Party_GetAbilities(panel->source.abilities.member, panel->source.abilities.type, 0);
    y    = panel->pos.y;
    do {
        if (*list != 0) {
            locked = Char_CanUseAbility(panel->type, g_InoculationState[0], *list) == 0;
            shade  = locked ? UI_TEXT_DIM : UI_TEXT_NORMAL;
            if (n == panel->selected) {
                shade = UI_TEXT_HIGHLIGHT;
            }
            element = Char_AbilityGetElement(*list);
            ability = &g_Abilities[*list];
            /* needs: type: g_InoculationState[0] is read signed here and unsigned above */
            cost = Char_AbilityGetCost(g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][(s8)g_InoculationState[0]]],
                                       *list, 0);
            if (n == panel->selected || n == panel->cursor) {
                if (shade != UI_TEXT_DIM) {
                    UI_ListDrawAbilityRow((s16)(panel->pos.x + MENU_ABILITY_LIST_ICON_X),
                                          (s16)(y + MENU_ABILITY_LIST_ROW_Y + MENU_ABILITY_LIST_SHADOW_DY), UI_TEXT_DIM,
                                          element, (u8*)ability, cost, MENU_ABILITY_LIST_ICON_DIMMED);
                }
                UI_ListDrawAbilityRow((s16)(panel->pos.x + MENU_ABILITY_LIST_ICON_X),
                                      (s16)(y + MENU_ABILITY_LIST_ROW_Y), shade, element, (u8*)ability, cost, locked);
            } else {
                UI_ListDrawAbilityRow((s16)(panel->pos.x + MENU_ABILITY_LIST_ICON_X),
                                      (s16)(y + MENU_ABILITY_LIST_ROW_Y + MENU_ABILITY_LIST_SHADOW_DY), shade, element,
                                      (u8*)ability, cost, locked);
            }
        }
        n++;
        y += MENU_ABILITY_LIST_ROW_HEIGHT;
        list++;
    } while (n < MENU_ABILITY_LIST_ROW_COUNT);

    x = panel->pos.x + MENU_ABILITY_LIST_TITLE_X;
    UI_TextDraw(x - strlen(g_MenuAbilityListNames[panel->source.abilities.type]) * MENU_ABILITY_LIST_GLYPH_HALF,
                panel->pos.y + MENU_ABILITY_LIST_TITLE_Y, UI_TEXT_NORMAL, MENU_LABEL_LENGTH,
                g_MenuAbilityListNames[panel->source.abilities.type]);

    UI_SpriteDrawRun(panel->pos.x, panel->pos.y,
                     (panel->flags & MENU_LIST_FLAG_TAB_2) ? g_MenuListTab2OnSprites : g_MenuListTab2OffSprites,
                     MENU_ABILITY_LIST_SPRITE_FLAGS);
    UI_SpriteDrawRun(panel->pos.x, panel->pos.y,
                     (panel->flags & MENU_LIST_FLAG_TAB_1) ? g_MenuListTab1OnSprites : g_MenuListTab1OffSprites,
                     MENU_ABILITY_LIST_SPRITE_FLAGS);

    flags = panel->flags;
    if (!(flags & MENU_LIST_FRAME_MASK)) {
        panel->flags = 0;
    } else {
        panel->flags = flags - MENU_LIST_FRAME_STEP;
    }

    for (n = 0; n < MENU_ABILITY_LIST_TOP_CELLS; n++) {
        UI_SpriteDraw(panel->pos.x + (n + MENU_ABILITY_LIST_TOP_FIRST) * MENU_ABILITY_LIST_CELL, panel->pos.y,
                      UI_SPRITE_FRAME_TOP_EDGE, MENU_ABILITY_LIST_SPRITE_FLAGS);
    }
    for (n = 0; n < MENU_ABILITY_LIST_SIDE_CELLS; n++) {
        UI_SpriteDraw(panel->pos.x, panel->pos.y + (n + MENU_ABILITY_LIST_SIDE_FIRST) * MENU_ABILITY_LIST_CELL,
                      UI_SPRITE_FRAME_LEFT_EDGE, MENU_ABILITY_LIST_SPRITE_FLAGS);
    }

    UI_SpriteDraw(panel->pos.x + MENU_ABILITY_LIST_RIGHT_X, panel->pos.y + MENU_ABILITY_LIST_ROW_Y,
                  UI_SPRITE_FRAME_RIGHT_TOP, MENU_ABILITY_LIST_SPRITE_FLAGS);
    for (n = 0; n < MENU_ABILITY_LIST_RIGHT_CELLS; n++) {
        UI_SpriteDraw(panel->pos.x + MENU_ABILITY_LIST_RIGHT_X,
                      panel->pos.y + (n + MENU_ABILITY_LIST_RIGHT_FIRST) * MENU_ABILITY_LIST_CELL,
                      UI_SPRITE_FRAME_RIGHT_EDGE, MENU_ABILITY_LIST_SPRITE_FLAGS);
    }

    UI_SpriteDraw(panel->pos.x, panel->pos.y + MENU_ABILITY_LIST_WINDOW_HEIGHT, UI_SPRITE_FRAME_BOTTOM_LEFT,
                  MENU_ABILITY_LIST_SPRITE_FLAGS);
    UI_SpriteDraw(panel->pos.x + MENU_ABILITY_LIST_RIGHT_X,
                  panel->pos.y + MENU_ABILITY_LIST_WINDOW_HEIGHT - MENU_ABILITY_LIST_CELL, UI_SPRITE_FRAME_BOTTOM_RIGHT,
                  MENU_ABILITY_LIST_SPRITE_FLAGS);

    if (panel->tabs != 0) {
        UI_SpriteDraw(panel->pos.x + MENU_ABILITY_LIST_CELL, panel->pos.y, UI_SPRITE_MARK_LEFT,
                      MENU_ABILITY_LIST_SPRITE_FLAGS);
        UI_SpriteDraw(panel->pos.x + MENU_ABILITY_LIST_RIGHT_X, panel->pos.y, UI_SPRITE_MARK_RIGHT,
                      MENU_ABILITY_LIST_SPRITE_FLAGS);
    }

    for (n = 0; n < MENU_ABILITY_LIST_SIDE_CELLS; n++) {
        UI_SpriteDraw(panel->pos.x + (n + 1) * MENU_ABILITY_LIST_CELL, panel->pos.y + MENU_ABILITY_LIST_WINDOW_HEIGHT,
                      UI_SPRITE_FRAME_BOTTOM_EDGE, MENU_ABILITY_LIST_SPRITE_FLAGS);
    }
}
