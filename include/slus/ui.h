#ifndef SLUS_UI_H
#define SLUS_UI_H

#include "types.h"
#include "engine/ui/text/text.h"
#include "engine/ui/message/message.h"
#include "engine/ui/menu/menu.h"

/* The text colour cells of stage palette row 0: the low nibble of a UI_TextDraw palette, the cell argument of the other drawers. */
typedef enum UITextColor {
    UI_TEXT_NORMAL    = 0,
    UI_TEXT_STATUS    = 1, /* status ailments (Poison/Confusion) and Cross button glyph */
    UI_TEXT_HIGHLIGHT = 2, /* selected/critical text and Circle button glyph (matches STRING_COLOR_RED) */
    UI_TEXT_ACCENT    = 3, /* matches STRING_COLOR_BLUE */
    UI_TEXT_CAUTION   = 4, /* low HP/AP, fatigue, and page-switch labels */
    UI_TEXT_SQUARE    = 5, /* Square button glyph in pad config */
    UI_TEXT_TRIANGLE  = 6, /* Triangle button glyph in pad config */
    UI_TEXT_DIM       = 7,
} UITextColor;

/* The width and height of one UI_IconDrawCell icon. */
#define UI_ICON_CELL_SIZE 16

#endif
