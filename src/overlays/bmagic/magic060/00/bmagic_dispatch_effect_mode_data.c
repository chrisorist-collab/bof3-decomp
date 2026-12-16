#include "magic060_00.h"

/* D_801F0B64 */
u8 g_BMagicIdentifyWeakText[BMAGIC_IDENTIFY_WEAK_TEXT_COUNT] = {0x57, 0x45, 0x41, 0x4B, 0x00, 0x00, 0x00, 0x00};

/* D_801F0B6C */
u8 g_BMagicIdentifyExpText[BMAGIC_IDENTIFY_EXP_TEXT_COUNT] = {0x45, 0x58, 0x50, 0x00};

/* D_801F0B70 */
u8 g_BMagicIdentifyZennyText[BMAGIC_IDENTIFY_ZENNY_TEXT_COUNT] = {0x60, 0x00, 0x00, 0x00};

/* D_801F0B74 */
u8 g_BMagicIdentifyItemText[BMAGIC_IDENTIFY_ITEM_TEXT_COUNT] = {0x49, 0x54, 0x45, 0x4D, 0x00, 0x00, 0x00, 0x00};

/* D_801F0B7C */
u8 g_BMagicIdentifyPointText[BMAGIC_IDENTIFY_POINT_TEXT_COUNT] = {0x50, 0x4F, 0x49, 0x4E, 0x54, 0x00,
                                                                  0x00, 0x00, 0x47, 0x45, 0x54, 0x00};

/* D_801F0B88 */
u8 g_BMagicIdentifyMaskGlyph[BMAGIC_IDENTIFY_MASK_GLYPH_COUNT] = {0x5C, 0x00, 0x00, 0x00};

/* D_801F0B8C */
u8 g_BMagicIdentifyMaskBar[BMAGIC_IDENTIFY_MASK_BAR_COUNT] = {0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C,
                                                              0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C};

/* D_801F0B98 */
Vec2U16 g_BMagicIdentifyResistanceCells[BMAGIC_IDENTIFY_RESISTANCE_CELL_COUNT] = {
    {0x00B4, 0x006C},
    {0x0048, 0x0078},
    {0x0078, 0x0078},
    {0x0054, 0x0078},
    {0x0018, 0x003C},
    {0x00F0, 0x006C}
};
