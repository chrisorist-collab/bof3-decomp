/* The name entry screen: the member, the character grid, the controls and the prompt rows. */
#include "start_08.h"
#include "hooks/online.h"

/* Start-overlay state bytes and the prompt bank this unit walks. */

static NameEntryLabels s_NameEntryLabels                                  = {"Next", "Back", "Quit", "Start"};
/* D_801D0F14 */
char                   g_SaveScanPattern[SAVE_SCAN_PATTERN_SIZE]          = {'*', '\0', '$', 0x01};
/* D_801D0F18 */
char                   g_StartLevelFormat[START_LEVEL_FORMAT_SIZE]        = "%3d";
/* D_801D0F1C */
char                   g_StartRatioCurrentFormat[START_RATIO_FORMAT_SIZE] = "%3d/   ";
/* D_801D0F24 */
char                   g_StartRatioMaxFormat[START_RATIO_FORMAT_SIZE]     = "   /%3d";

/* func_801E6388 */
MATCH static void Menu_DrawCampMember(s32 overlay_x, s32 overlay_y) {
    s32 base_x = overlay_x;
    s32 base_y = overlay_y;

    UI_WindowDraw((base_x + 3) & HALF_MASK, (base_y + 3) & HALF_MASK, 125, 47, UI_WINDOW_STYLE_PLAIN,
                  g_SaveData.window_style);
#ifdef BOF3_GODOT_ONLINE
    Menu_DrawPortrait((base_x + 6) & HALF_MASK, (base_y + 2) & HALF_MASK, Online_SetupCharacter(), 0U);
#else
    Menu_DrawPortrait((base_x + 6) & HALF_MASK, (base_y + 2) & HALF_MASK, 0U, 0U);
#endif
    UI_TextDraw((base_x + 59), (base_y + 25), (g_NameEntryDimmed != 0) * 2, CHARACTER_NAME_LENGTH, g_NameEntryDraft);
    UI_CursorDrawName((s16)(base_x + ((u32)g_NameEntryCharIndex * 8 + 59)), (s16)(base_y + 37), 8, 0);
    base_x <<= 0x10;
    base_y <<= 0x10;
    UI_SpriteDrawRun(base_x >> 0x10, base_y >> 0x10, g_MenuCampMemberFrame, 0);
}

/* Character grid of the name entry window. */
/* func_801E6490 */
MATCH static void Menu_DrawNameEntryGrid(u8 page, s16 grid_x, s32 grid_y) {
    NameEntryLabels labels;
    u16             base_y;
    s16             x;
    s16             y;
    u16             row;
    u16             col;
    u8*             cell;
    u16             cursor_x;
    const u8*       src;

    src = (const u8*)&s_NameEntryLabels;
    memcpy(&labels, src, sizeof(labels));
    base_y = grid_y;
    UI_WindowDraw(grid_x & HALF_MASK, base_y, 272, 123, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    cell = g_NameEntryGrid[page & BYTE_MASK][0];
    y    = base_y + 6;
    for (row = 0; row < 8; row++) {
        x = grid_x + 4;
        for (col = 0; col < 12; col++) {
            if (col == 10 && row >= 3) {
                switch (*cell) {
                    case NAME_ENTRY_NEXT:
                        UI_TextDraw(x, y, UI_TEXT_CAUTION, 5, labels.next);
                        break;
                    case NAME_ENTRY_BACK:
                        UI_TextDraw(x, y, UI_TEXT_CAUTION, 5, labels.back);
                        break;
                    case NAME_ENTRY_QUIT:
                        UI_TextDraw(x, y, UI_TEXT_HIGHLIGHT, 5, labels.quit);
                        break;
                    case NAME_ENTRY_START:
                        UI_TextDraw(x, y, UI_TEXT_HIGHLIGHT, 5, labels.start);
                        break;
                }
            } else if (col != 11 || row < 3) {
                UI_TextDraw(x, y, UI_TEXT_NORMAL, 1, cell);
            }
            if (col == 4 || col == 9) {
                x += 0x1C;
            } else {
                x += 0x14;
            }
            cell++;
        }
        y += 0xE;
    }
    x = (s16)(grid_x + 6) + g_NameEntryGridCol * 0x14;
    y = base_y + 8 + g_NameEntryGridRow * 0xE;
    if (g_NameEntryGridCol >= 5) {
        x += 8;
    }
    if (g_NameEntryGridCol >= 10) {
        x += 8;
    }
    if (g_NameEntryGridCol == 11 && g_NameEntryGridRow >= 3) {
        x -= 0x14;
    }
    cursor_x = x;
    UI_CursorDraw(cursor_x, y & HALF_MASK, 0);
}

/* The commands the name entry screen labels, in g_NameEntryCommandLabels order. */
#define NAME_ENTRY_COMMAND_COUNT  4

/* The control window, relative to its (x, y). */
#define CONTROLS_WINDOW_INSET     3
#define CONTROLS_WINDOW_WIDTH     0x78
#define CONTROLS_WINDOW_HEIGHT    0x2F

/* The panel sprite at the window's right: sprite id, position, texture page and CLUT. */
#define CONTROLS_SPRITE_ID        0x2C
#define CONTROLS_SPRITE_X         0x50
#define CONTROLS_SPRITE_Y         5
#define CONTROLS_SPRITE_TPAGE_X   0x340
#define CONTROLS_SPRITE_TPAGE_Y   0x100
#define CONTROLS_SPRITE_CLUT_X    0xC0
#define CONTROLS_SPRITE_CLUT_Y    (STAGE_PALETTE_Y + 1)

/* One row per command label; the footer icons take the row after them. */
#define CONTROLS_ROW_Y            6
#define CONTROLS_ROW_HEIGHT       8
#define CONTROLS_FOOTER_Y         (CONTROLS_ROW_Y + NAME_ENTRY_COMMAND_COUNT * CONTROLS_ROW_HEIGHT)

/* Columns: the button icon beside each label, the dot grid, the labels and the footer icons. */
#define CONTROLS_BUTTON_X         0xE
#define CONTROLS_PAIR_X           0xA
#define CONTROLS_DOT_X            0x1A
#define CONTROLS_DOT_STEP         4
#define CONTROLS_LABEL_X          0x2A
#define CONTROLS_ICON_STEP        8
#define CONTROLS_LABEL_LENGTH     0x10

/* The dot grid beside the labels. */
#define CONTROLS_DOT_ROWS         5
#define CONTROLS_DOT_COLUMNS      3

/* Menu_DrawPanelIcon cells: the button beside each command, the footer row and the pair at the footer's left. */
#define CONTROLS_ICON_OK          0x1D
#define CONTROLS_ICON_DEL         0x1C
#define CONTROLS_ICON_NEXT        0x1B
#define CONTROLS_ICON_BACK        0x1E
#define CONTROLS_ICON_BUTTONS_V   0
#define CONTROLS_ICON_FOOTER_V    0x13
#define CONTROLS_ICON_PAIR_FIRST  4
#define CONTROLS_ICON_PAIR_SECOND 5
#define CONTROLS_ICON_PAIR_V      2

/* The icon palettes on the menu CLUT row, and the icon and sprite brightness. */
#define MENU_ICON_CLUT_Y          STAGE_PALETTE_Y
#define CONTROLS_BUTTON_CLUT_X    0x30
#define CONTROLS_ICON_SHADE       0x7F
#define CONTROLS_SPRITE_SHADE     0x80

/* func_801E6784 */
MATCH static void Menu_DrawNameEntryControls(u8 page, s32 x, s32 y) {
    SPRT*   sprite;
    UvRect* rect;
    u16     left;
    u16     top;
    u16     row;
    u16     column;

    left = x;
    top  = y;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    UI_WindowDraw(x + CONTROLS_WINDOW_INSET, y + CONTROLS_WINDOW_INSET, CONTROLS_WINDOW_WIDTH, CONTROLS_WINDOW_HEIGHT,
                  UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, CONTROLS_SPRITE_TPAGE_X, CONTROLS_SPRITE_TPAGE_Y));
    rect   = UI_SpriteGetRect(CONTROLS_SPRITE_ID, 1);
    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    SetSemiTrans(sprite, 0);
    setXY0(sprite, x + CONTROLS_SPRITE_X, y + CONTROLS_SPRITE_Y);
    setUV0(sprite, rect->u, rect->v);
    setWH(sprite, rect->w, rect->h);
    setClut(sprite, CONTROLS_SPRITE_CLUT_X, CONTROLS_SPRITE_CLUT_Y);
    setRGB0(sprite, CONTROLS_SPRITE_SHADE, CONTROLS_SPRITE_SHADE, CONTROLS_SPRITE_SHADE);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));

    for (row = 0; row < NAME_ENTRY_COMMAND_COUNT; row++) {
        UI_TextDrawString(x + CONTROLS_LABEL_X, top + row * CONTROLS_ROW_HEIGHT + CONTROLS_ROW_Y, UI_TEXT_NORMAL,
                          CONTROLS_LABEL_LENGTH, g_NameEntryCommandLabels[row]);
    }

    /* The footer icons, on the row after the last label (row is NAME_ENTRY_COMMAND_COUNT here). */
    Menu_DrawPanelIcon(left + CONTROLS_LABEL_X, top + row * CONTROLS_ROW_HEIGHT + CONTROLS_ROW_Y, 0,
                       CONTROLS_ICON_FOOTER_V, GetClut(0, MENU_ICON_CLUT_Y), CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_LABEL_X + CONTROLS_ICON_STEP, top + row * CONTROLS_ROW_HEIGHT + CONTROLS_ROW_Y,
                       1, CONTROLS_ICON_FOOTER_V, GetClut(0, MENU_ICON_CLUT_Y), CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_LABEL_X + 2 * CONTROLS_ICON_STEP,
                       top + row * CONTROLS_ROW_HEIGHT + CONTROLS_ROW_Y, 2, CONTROLS_ICON_FOOTER_V,
                       GetClut(0, MENU_ICON_CLUT_Y), CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_LABEL_X + 3 * CONTROLS_ICON_STEP,
                       top + row * CONTROLS_ROW_HEIGHT + CONTROLS_ROW_Y, 3, CONTROLS_ICON_FOOTER_V,
                       GetClut(0, MENU_ICON_CLUT_Y), CONTROLS_ICON_SHADE);

    for (row = 0; row < CONTROLS_DOT_ROWS; row++) {
        for (column = 0; column < CONTROLS_DOT_COLUMNS; column++) {
            UI_TextDrawString(left + column * CONTROLS_DOT_STEP + CONTROLS_DOT_X,
                              top + row * CONTROLS_ROW_HEIGHT + CONTROLS_ROW_Y, UI_TEXT_NORMAL, 1, g_NameEntryGridDot);
        }
    }

    GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));

    Menu_DrawPanelIcon(left + CONTROLS_BUTTON_X, top + CONTROLS_ROW_Y, CONTROLS_ICON_OK, CONTROLS_ICON_BUTTONS_V,
                       GetClut(CONTROLS_BUTTON_CLUT_X, MENU_ICON_CLUT_Y), CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_BUTTON_X, top + CONTROLS_ROW_Y + CONTROLS_ROW_HEIGHT, CONTROLS_ICON_DEL,
                       CONTROLS_ICON_BUTTONS_V, GetClut(CONTROLS_BUTTON_CLUT_X, MENU_ICON_CLUT_Y), CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_BUTTON_X, top + CONTROLS_ROW_Y + 2 * CONTROLS_ROW_HEIGHT, CONTROLS_ICON_NEXT,
                       CONTROLS_ICON_BUTTONS_V, GetClut(CONTROLS_BUTTON_CLUT_X, MENU_ICON_CLUT_Y), CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_BUTTON_X, top + CONTROLS_ROW_Y + 3 * CONTROLS_ROW_HEIGHT, CONTROLS_ICON_BACK,
                       CONTROLS_ICON_BUTTONS_V, GetClut(CONTROLS_BUTTON_CLUT_X, MENU_ICON_CLUT_Y), CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_PAIR_X, top + CONTROLS_FOOTER_Y, CONTROLS_ICON_PAIR_FIRST, CONTROLS_ICON_PAIR_V,
                       GetClut(0, MENU_ICON_CLUT_Y), CONTROLS_ICON_SHADE);
    Menu_DrawPanelIcon(left + CONTROLS_PAIR_X + CONTROLS_ICON_STEP, top + CONTROLS_FOOTER_Y, CONTROLS_ICON_PAIR_SECOND,
                       CONTROLS_ICON_PAIR_V, GetClut(0, MENU_ICON_CLUT_Y), CONTROLS_ICON_SHADE);

    UI_SpriteDrawRun(left, top, g_NameEntryControlsFrame, 0);
}

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/SAVE_DrawSlots.inc.c"

static void Menu_DrawTitleChoiceSprite(s16 x, s16 y, s32 row, s32 shade, u8 blend);

/* Prompt row/column state bytes and the prompt draw helper. */

/* func_801E6D88 */
MATCH void Menu_DrawTitleChoices(s32 prompt_x) {
    PORT(if (HOOK_ONLINE_DRAW_MENU(prompt_x)) return;)
    if (g_TitleHasSaveFile != 0) {
        prompt_x &= BYTE_MASK;
        Menu_DrawTitleChoiceSprite(96, 80, 0, g_TitleChoiceTopBrightness, prompt_x);
        Menu_DrawTitleChoiceSprite(92, 112, 1, g_TitleChoiceBottomBrightness, prompt_x);
    } else {
        Menu_DrawTitleChoiceSprite(96, 96, 0, g_TitleChoiceTopBrightness, prompt_x & BYTE_MASK);
    }
}

/* Draws one 16-row sprite at (x, y), first as an additive-blend halo when blend is set, then the plain sprite. */
/* func_801E6E18 */
MATCH static void Menu_DrawTitleChoiceSprite(s16 x, s16 y, s32 row, s32 shade, u8 blend) {
    SPRT* sprite;
    u8    widths[PARTY_CHANGE_SIDE_COUNT] = {0x80, 0x90};
    u8    gray;
    u8    col;

    col  = row;
    gray = shade;
    if (blend != 0) {
        GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 896, 0) & HALF_MASK);
        sprite = GFX_CURSOR(SPRT);
        SetSprt(sprite);
        setXY0(sprite, x, y);
        setUV0(sprite, 0, row * 16);
        setWH(sprite, widths[col], 16);
        setClut(sprite, 0, STAGE_PALETTE_Y + 11);
        setRGB0(sprite, shade * 2, shade * 2, shade * 2);
        SetSemiTrans(sprite, blend);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
    }
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 896, 0) & HALF_MASK);
    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    setXY0(sprite, x, y);
    setUV0(sprite, 0, row * 16);
    setWH(sprite, widths[col], 16);
    setClut(sprite, 32, STAGE_PALETTE_Y + 3);
    setRGB0(sprite, gray, gray, gray);
    SetSemiTrans(sprite, blend);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801E7000 */
MATCH void Menu_DrawNameEntryScreen(void) {
    s32 resource;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    MENU_DRAW_HEADER();
    resource = 0xBB;
    if (g_FrameCount & 0x40) {
        resource = 0xBA;
    }
#ifdef BOF3_GODOT_ONLINE
    if (Online_SetupStage() == SETUP_NAME && Online_SetupCharacter() != CHAR_ID_RYU_YOUNG) {
        static u8 default_name[] = "Default" T_SP "name" T_SP;
        UI_TextDraw(28, 21, UI_TEXT_NORMAL, sizeof(default_name) - 1, default_name);
        UI_TextDraw(140, 21, UI_TEXT_NORMAL, CHARACTER_NAME_LENGTH,
                    g_SaveData.characters[g_CharSlot[Online_SetupCharacter()]].name);
    } else
#endif
    WinDrawCueText(28, 21, resource);
    Menu_DrawCampMember(0x20, 0x2B);
    Menu_DrawNameEntryControls(g_NameEntryGridPage, 0xA8, 0x2B);
    Menu_DrawWindowFrame(18, 97, 36, 17);
    Menu_DrawNameEntryGrid(g_NameEntryGridPage, 0x18, 0x67);
    SELF(Actor)->timer = SELF(Actor)->timer + 1;
    if (SELF(Actor)->timer >= 10) {
        SELF(Actor)->timer   = 0;
        SELF(Actor)->vars[3] = (SELF(Actor)->vars[3] + 1) & 0x7;
        Script_Select((SELF(Actor)->vars[3] + 8) & BYTE_MASK);
    }
    Area_AddActor();
    Script_AnimStepLoop();
}
