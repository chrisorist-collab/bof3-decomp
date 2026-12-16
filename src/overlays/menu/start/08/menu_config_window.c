/* The config window: frame, option rows, labels, the button rows and their captions. */
#include "start_08.h"

#define MENU_CONFIG_LABEL_PAD_MED_BYTES   6
#define MENU_CONFIG_LABEL_PAD_LONG_BYTES  5
#define MENU_CONFIG_LABEL_PAD_SHORT_BYTES 2
#define MENU_CONFIG_ROW_WORDS             32
#define MENU_CONFIG_BUTTON_CAPTION_COUNT  8
#define MENU_CONFIG_BUTTON_CAPTION_BYTES  3

static void Menu_DrawButtonConfigRow(s32 x, s32 y, s32 row_index);

static void Menu_DrawConfigRow(s32 raw_x, s32 raw_y, s32 raw_option_index, s32 select_step);
static void Menu_DrawConfigLabels(u16 x, s32 y, s32 group, s32 selected, s32 mode);
static void Menu_DrawButtonCaption(u16 caption_x, u16 caption_y, s32 flags);

/* func_801E2668 */
MATCH void Menu_DrawConfigCommandRow(s32 icon_type, s32 icon_x, s32 icon_y) {
    Menu_DrawCommandRow(icon_x, icon_y, 6, icon_type & BYTE_MASK, g_SaveData.window_style);
}

/* One config row's option and its current value. */
typedef struct {
    u8 option;
    u8 value;
} ConfigPair;

/* Draws the config window: the frame and six option rows, the selected row with its value. */
/* func_801E26A8 */
MATCH void Menu_DrawConfigWindow(s32 x, s32 y) {
    ConfigPair pairs[MENU_CONFIG_ROW_COUNT] = {
        {0, g_SaveData.message_speed},
        {1, g_SaveData.window_style },
        {2, g_SaveData.window_clut  },
        {3, g_SndMono               },
        {4, g_SaveData.auto_run     },
        {5, 0                       }
    };
    u16 left;
    s32 row;
    s16 i;

    Menu_DrawWindowFrame((s16)x, (s16)y, 0x21, 0xD);
    left = x + 5;
    row  = y + 9;
    for (i = 0; i < 6; i++, row += 0xF) {
        Menu_DrawConfigRow(left, (u16)row, i & BYTE_MASK, (s8)g_ConfigSelect[1] - 2 == i ? g_ConfigSelect[0] : 0);
        Menu_DrawConfigLabels(left, (u16)row, pairs[i].option, pairs[i].value,
                              (s8)g_ConfigSelect[1] - 2 == i ? g_ConfigSelect[0] : 0);
    }
}

typedef struct {
    MenuConfigMediumLabel  msg_speed;
    u8                     pad_0A[MENU_CONFIG_LABEL_PAD_MED_BYTES];
    MenuConfigLongLabel    window_color;
    u8                     pad_1B[MENU_CONFIG_LABEL_PAD_LONG_BYTES];
    MenuConfigLongLabel    background;
    u8                     pad_2B[MENU_CONFIG_LABEL_PAD_LONG_BYTES];
    MenuConfigShortLabel   sound;
    u8                     pad_36[MENU_CONFIG_LABEL_PAD_SHORT_BYTES];
    MenuConfigAutorunLabel autorun;
    MenuConfigLongLabel    controller;
    u8                     pad_4B[MENU_CONFIG_LABEL_PAD_LONG_BYTES];

    struct ConfigText {
        char* text[MENU_CONFIG_ROW_COUNT];
    } chosen;

    struct ConfigText all;
} ConfigRowLabels;

typedef union {
    ConfigRowLabels fields;
    s32             words[MENU_CONFIG_ROW_WORDS];
} ConfigRow;

/* Draws one config-menu row: its window, the chosen setting's text, the cursor and a line. */
/* func_801E2898 */
MATCH static void Menu_DrawConfigRow(s32 raw_x, s32 raw_y, s32 raw_option_index, s32 select_step) {
    s16       x            = raw_x;
    s16       y            = raw_y;
    u8        option_index = raw_option_index;
    ConfigRow work;
    s16       line_x;
    LINE_F2*  line;

    work.fields.msg_speed    = *(const MenuConfigMediumLabel*)g_ConfigLabelMsgSpeed;
    work.fields.window_color = *(const MenuConfigLongLabel*)g_ConfigLabelWindowClr;
    work.fields.background   = *(const MenuConfigLongLabel*)g_ConfigLabelBackground;
    work.fields.sound        = *(const MenuConfigShortLabel*)g_ConfigLabelSound;
    work.fields.autorun      = *(const MenuConfigAutorunLabel*)g_ConfigLabelAutorun;
    work.fields.controller   = *(const MenuConfigLongLabel*)g_ConfigLabelPad;
    work.fields.all.text[0]  = (char*)&work.fields.msg_speed;
    work.fields.all.text[1]  = (char*)&work.fields.window_color;
    work.fields.all.text[2]  = (char*)&work.fields.background;
    work.fields.all.text[3]  = (char*)&work.fields.sound;
    work.fields.all.text[4]  = (char*)&work.fields.autorun;
    work.fields.all.text[5]  = (char*)&work.fields.controller;
    work.fields.chosen       = work.fields.all;
    UI_WindowDraw(x & HALF_MASK, (y - (select_step & BYTE_MASK)) & HALF_MASK, 249, ((select_step & BYTE_MASK) * 2) + 11,
                  UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    if ((u8)select_step == 3) {
        UI_TextDraw((s16)(x + 58) - (strlen(work.fields.chosen.text[option_index]) * 4), (s16)(y - 1), UI_TEXT_NORMAL,
                    TEXT_LENGTH_MAX, work.fields.chosen.text[option_index]);
        if (g_MenuStep.state != 1) {
            UI_CursorDraw((x + 4) & HALF_MASK, y & HALF_MASK, 0);
        }
    } else {
        UI_TextDrawString((s16)(x + 58) - (strlen(work.fields.chosen.text[option_index]) * 4), (s16)(y + 2),
                          UI_TEXT_NORMAL, TEXT_LENGTH_MAX, work.fields.chosen.text[option_index]);
    }
    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    line_x   = x + 0x74;
    line->x1 = line_x;
    setXY0(line, line_x, (s16)(y + 1) - (select_step & BYTE_MASK));
    line->y1 = (s16)(y + (select_step & BYTE_MASK) + 9);
    PSX_SET_NEUTRAL_RGB(line);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* Per-group first label row and label count. */

/* func_801E2C00 */
MATCH static void Menu_DrawConfigLabels(u16 x, s32 y, s32 group, s32 selected, s32 mode) {
    StartLabel* label;
    u8          flag;
    s16         i;

    label = &g_MenuConfigLabels[g_MenuConfigGroupFirstLabels[group & BYTE_MASK]];
    for (i = 0; i < g_MenuConfigGroupLabelCounts[group & BYTE_MASK]; label++, i++) {
        flag = ((selected & BYTE_MASK) == i) * 2;
        if ((selected & BYTE_MASK) == i && mode == 3) {
            UI_TextDraw(x + (s8)label->offset_x - label->length * 4 + 116, y - 2, flag, label->length, label->text);
        } else {
            UI_TextDrawString(x + (s8)label->offset_x - label->length * 4 + 116, y + 2, flag, label->length,
                              label->text);
        }
    }
}

/* func_801E2D84 */
MATCH void Menu_DrawButtonConfigWindow(s16 x, s32 y) {
    u8   data[MENU_CONFIG_ROW_COUNT];
    u16* flag_table;
    s32  row_y;
    s32  i;

    memcpy(data, g_ConfigButtonRows, sizeof(data));
    Menu_DrawWindowFrame(x, y, 12, 15);
    i          = 0;
    row_y      = y + 6;
    flag_table = g_InputMasks;
    do {
        u8  cell;
        s32 cell_y;

        cell   = i;
        cell_y = (row_y + cell * 0x12) & HALF_MASK;
        Menu_DrawButtonConfigRow((u16)(x + 5), cell_y, cell);
        Menu_DrawButtonCaption((x + 0x44), cell_y, flag_table[data[cell]]);
        i += 1;
    } while ((i & BYTE_MASK) < 6U);
}

/* func_801E2E90 */
MATCH static void Menu_DrawButtonConfigRow(s32 x, s32 y, s32 row_index) {
    MenuPanelRows table;
    MenuPanelTail tail;
    u8*           row;
    u8*           entry;
    LINE_F2*      line;
    s32           index;
    u8            icon;
    s32           text_left;

    table = *(const MenuPanelRows*)g_ConfigCaptionRows;
    /* Retail copies the unused attribute tail and sizes its frame with it. */
    tail  = *(const MenuPanelTail*)g_ConfigRowFlags;
    index = row_index & BYTE_MASK;
    /* FAKE: a second name for the row pointer reorders the allocator's pseudo numbers. */
    row   = (entry = table.rows[index]);
    /* The window style and auto run read as bytes 2 and 6 of the option block the message speed heads. */
    UI_WindowDraw(x, y, 84, 16, UI_WINDOW_STYLE_PLAIN, ((u8*)&g_SaveData.message_speed)[2]);
    icon = *row;
    row++;
    text_left = x + 32;
    UI_TextDraw(text_left - icon * 4, y + 1, UI_TEXT_NORMAL, 6, row);
    /* FAKE: block boundary keeps the auto-run read relative to the window-style base. */
    FAKE_ORDER_FENCE();
    if (index != 1) {
        UI_MessageGetText((u8)row_index + GAME_TEXT_CONFIG_WALK_HELD);
    } else {
        UI_MessageGetText((u16)(((u8*)&g_SaveData.message_speed)[6] == 0 ? (u8)row_index + GAME_TEXT_CONFIG_WALK_HELD
                                                                         : GAME_TEXT_CONFIG_WHAT_TO_DO));
    }

    line = (LINE_F2*)g_GfxPrimCursor;
    SetLineF2(line);
    /* FAKE: block boundary holds the line's x ahead of the prim link arguments. */
    FAKE_ORDER_FENCE();
    line->x1 = x + 63;
    setXY0(line, x + 63, y + 1);
    line->y1 = y + 14;
    PSX_SET_NEUTRAL_RGB(line);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* func_801E30FC */
MATCH static void Menu_DrawButtonCaption(u16 caption_x, u16 caption_y, s32 flags) {
    char captions[MENU_CONFIG_BUTTON_CAPTION_COUNT][MENU_CONFIG_BUTTON_CAPTION_BYTES] = {
        T_BTN_CIRCLE, T_BTN_CROSS, T_BTN_TRIANGLE, T_BTN_SQUARE, "L", "R", "1", "2"};
    /* FAKE: retail keeps the row y in s0. */
    FAKE_REG(u16, y, "s0");

    y = caption_y;
    if (flags & 0x20) {
        UI_TextDraw(caption_x + 6, y + 1, UI_TEXT_HIGHLIGHT, 3, captions[0]);
    } else if (flags & 0x40) {
        UI_TextDraw(caption_x + 6, y + 1, UI_TEXT_STATUS, 3, captions[1]);
    } else if (flags & 0x10) {
        UI_TextDraw(caption_x + 6, y + 1, UI_TEXT_TRIANGLE, 3, captions[2]);
    } else if (flags & 0x80) {
        UI_TextDraw(caption_x + 6, y + 1, UI_TEXT_SQUARE, 3, captions[3]);
    } else if (flags & 0x4) {
        UI_TextDraw(caption_x + 4, y + 1, UI_TEXT_NORMAL, 3, captions[4]);
        UI_TextDrawString(caption_x + 12, y + 5, UI_TEXT_NORMAL, 1, captions[6]);
    } else if (flags & 0x8) {
        UI_TextDraw(caption_x + 4, y + 1, UI_TEXT_NORMAL, 3, captions[5]);
        UI_TextDrawString(caption_x + 12, y + 5, UI_TEXT_NORMAL, 1, captions[6]);
    } else if (flags & 0x100) {
        GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
        y = (y + 3) & HALF_MASK;
        Menu_DrawPanelIcon(caption_x + 1, y, 6, 2, GetClut(0, STAGE_PALETTE_Y) & HALF_MASK, 128);
        Menu_DrawPanelIcon(caption_x + 9, y, 7, 2, GetClut(0, STAGE_PALETTE_Y) & HALF_MASK, 128);
        Menu_DrawPanelIcon(caption_x + 0x11, y, 8, 2, GetClut(0, STAGE_PALETTE_Y) & HALF_MASK, 128);
    }
}

/* D_801D0DE0 */
char g_ConfigLabelMsgSpeed[MENU_CONFIG_LABEL_BYTES]                        = "Msg" T_SP "Speed";
/* D_801D0DEC */
char g_ConfigLabelWindowClr[MENU_CONFIG_LABEL_BYTES]                       = "Window" T_SP "Clr";
/* D_801D0DF8 */
char g_ConfigLabelBackground[MENU_CONFIG_LABEL_BYTES]                      = "Background";
/* D_801D0E04 */
char g_ConfigLabelSound[MENU_CONFIG_SHORT_LABEL_BYTES]                     = "Sound";
/* D_801D0E0C */
char g_ConfigLabelAutorun[MENU_CONFIG_AUTORUN_COPY_BYTES]                  = "Autorun";
/* D_801D0E14 */
char g_ConfigLabelPad[MENU_CONFIG_LABEL_BYTES]                             = "Controller";
/* D_801D0E20 */
u8   g_ConfigButtonRows[MENU_CONFIG_BUTTON_ROW_COUNT]                      = {0, 1, 6, 2, 3, 4, 0, 0};
/* D_801D0E28 */
char g_ConfigCaptionRows[MENU_CONFIG_ROW_COUNT][MENU_CONFIG_CAPTION_BYTES] = {"\x05"
                                                                              "Speak",
                                                                              "\x04"
                                                                              "Move",
                                                                              "\x06"
                                                                              "Action",
                                                                              "\x04"
                                                                              "Menu",
                                                                              "\x04"
                                                                              "View",
                                                                              "\x06"
                                                                              "Change"};
/* D_801D0EA8 */
u8   g_ConfigRowFlags[MENU_CONFIG_ROW_FLAG_COUNT] = {0x0C, 0x0C, 0x0E, 0x09, 0x08, 0x0C, 0x0C, 0x00};
