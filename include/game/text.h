#ifndef GAME_TEXT_H
#define GAME_TEXT_H

/* The 16 variable text slots (g_TextVariables) and the shared sprintf scratch buffer. */
#define TEXT_VARIABLE_SLOTS       16
#define TEXT_VARIABLE_LENGTH      0x20
#define TEXT_VARIABLE_MAX_LENGTH  (TEXT_VARIABLE_LENGTH - 1)
#define TEXT_VARIABLE_SHIFT       5 /* log2(TEXT_VARIABLE_LENGTH) */
#define TEXT_FORMAT_BUFFER_SIZE   32
#define TEXT_FORMAT_BUFFER_WORDS  (TEXT_FORMAT_BUFFER_SIZE / sizeof(u32))
#define TEXT_LINK_MAX_LENGTH      16  /* max bytes expanded from a STRING_LINK target */
#define TEXT_NAME_MAX_LENGTH      12U /* max encoded bytes scanned by Game_ReadCommand */
#define TEXT_NUMBER_SHADE_BYTES   32  /* g_NumberRowShades: 16 (top_crop, height_trim) pairs */
#define TEXT_SMALL_SHADE_BYTES    20  /* g_TextRowShades: 10 (top_crop, height_trim) pairs */
#define TEXT_ROW_OFFSET_COUNT     8   /* g_TextRowOffsets entries for animated dialogue glyphs */

/* Font texture-sheet geometry (all glyphs advance horizontally by 8 pixels). */
#define TEXT_GLYPH_WIDTH          8
#define TEXT_GLYPH_HEIGHT         12
#define TEXT_SMALL_HEIGHT         8
#define TEXT_LINE_HEIGHT          12
#define TEXT_SMALL_LINE_HEIGHT    9
#define TEXT_CHOICE_LINE_HEIGHT   13
#define TEXT_DIALOGUE_LINE_HEIGHT 14
#define TEXT_FONT_FIRST_CHAR      '0'
#define TEXT_FONT_COLS            31 /* glyphs per row in the normal 8x12 and small 8x8 sheets */
#define TEXT_FONT_ALT_COLS        32 /* glyphs per row in the STRING_NUM alternate small sheet */
#define TEXT_FONT_DIGIT_COLS      21 /* glyphs per row in the STRING_NUM 12x12 sheet */
#define TEXT_FONT_DIGIT_WIDTH     12
#define TEXT_FONT_DIGIT_BIAS      91  /* index bias for STRING_NUM on the normal sheet */
#define TEXT_FONT_ALT_BIAS        64  /* index bias for STRING_NUM on the small sheet */
#define TEXT_FONT_V_OFFSET        72  /* V origin (0x48) of the normal 8x12 font sheet */
#define TEXT_SMALL_V_OFFSET       120 /* V origin (0x78) of the small 8x8 font sheet */

/* Palette argument packing passed to UI_TextDraw* helpers. */
#define TEXT_PALETTE_COLOR_MASK   0x0F /* low nibble: stage palette row 0 color cell (UITextColor) */
#define TEXT_PALETTE_SHADE_MASK   0xF0 /* high nibble: shade/trim row index (shifted >> 3 into byte pairs) */
#define TEXT_PALETTE_CLUT_MASK    0x3F /* 6-bit CLUT index used by ASCII and 8x8 glyph drawers */

/* The string piece that writes each control code into a text record. */
#define T_END                     "\x00"
/* The terminator repeated three times: the zero fill a short label field needs. */
#define T_END3                    T_END T_END T_END
#define T_NEWLINE                 "\x01"
#define T_PAGE                    "\x02"
#define T_GOTO                    "\x03"
#define T_INSERT                  "\x04"
#define T_COLOR                   "\x05"
#define T_NOCOLOR                 "\x06"
#define T_VAR                     "\x07"
#define T_LINK                    "\x08"
#define T_NOP                     "\x09"
#define T_SE                      "\x0A"
#define T_GAP                     "\x0B"
#define T_BOX                     "\x0C"
#define T_OFFSET                  "\x0D"
#define T_CURSOR                  "\x0E"
#define T_STYLE                   "\x0F"
#define T_STYLE_ALT               "\x10"
#define T_WAIT                    "\x11"
#define T_SKIP                    "\x12"
#define T_SKIP_ALT                "\x13"
#define T_CHOICE                  "\x14"
#define T_NUM                     "\x15"
#define T_BOXEND                  "\x16"
#define T_BACKSPACE               "\x90"

/* The operand a STRING_COLOR code loads. */
#define STRING_COLOR_RED          0x02
#define T_RED                     "\x02"
#define STRING_COLOR_BLUE         0x03
#define T_BLUE                    "\x03"

/* Glyph bytes outside the ASCII letters and digits, and the string form that
 * concatenates them. STRING_SPACE is the message font's space glyph; the plain
 * ASCII space belongs to the interface font. The cells of 0x3A and 0x3B draw
 * parentheses, the cell of 0x8F a colon; the cell of 0x8D is not a comma. */
#define STRING_LPAREN             0x3A
#define T_LPAREN                  "\x3A"
#define STRING_RPAREN             0x3B
#define T_RPAREN                  "\x3B"
#define STRING_COMMA              0x3C
#define T_COMMA                   "\x3C"
#define STRING_HYPHEN             0x3D
#define T_DASH                    "\x3D"
#define STRING_PERIOD             0x3E
#define T_DOT                     "\x3E"
#define STRING_QUESTION           0x5C
#define T_QUESTION                "\x5C"
#define STRING_EXCLAMATION        0x5D
#define T_BANG                    "\x5D"
/* PlayStation face-button glyph bytes in the game font. */
#define STRING_BTN_CIRCLE         0x80
#define T_BTN_CIRCLE              "\x80"
#define STRING_BTN_CROSS          0x81
#define T_BTN_CROSS               "\x81"
#define STRING_BTN_TRIANGLE       0x82
#define T_BTN_TRIANGLE            "\x82"
#define STRING_BTN_SQUARE         0x83
#define T_BTN_SQUARE              "\x83"

#define STRING_PLUS               0x8B
#define T_PLUS                    "\x8B"
#define STRING_FULLWIDTH_COMMA    0x8D
#define T_WIDE_COMMA              "\x8D"
#define STRING_APOSTROPHE         0x8E
#define T_APOS                    "\x8E"
#define STRING_FULLWIDTH_COLON    0x8F
#define T_WIDE_COLON              "\x8F"
#define STRING_SPACE              0xFF
#define T_SP                      "\xFF"

/* The game's text encoding. Letters and digits are ASCII; space and the
 * punctuation below have bytes of their own. Every byte has a value form
 * (STRING_SPACE, for code) and a short string piece (T_SP, for data), so game
 * text is plain C string joining:
 *
 *     "Green" T_SP "Apple"
 *     "Gaea" T_APOS "s" T_SP "Breath"
 *     "Hi" T_NEWLINE "there" T_DOT
 *
 * A fixed-size name field needs no trailing T_END fill; C zero-fills it.
 * The menu, window and scenario code encode and decode through this table
 * (@source: wiki:data/text).
 */

/* Control codes. */
typedef enum TextCommand {
    STRING_END       = 0x00,
    STRING_NEWLINE   = 0x01,
    STRING_PAGE      = 0x02,
    STRING_GOTO      = 0x03,
    STRING_INSERT    = 0x04,
    STRING_COLOR     = 0x05,
    STRING_NOCOLOR   = 0x06,
    STRING_VAR       = 0x07,
    STRING_LINK      = 0x08,
    STRING_NOP       = 0x09,
    STRING_SE        = 0x0A,
    STRING_GAP       = 0x0B,
    STRING_BOX       = 0x0C,
    STRING_OFFSET    = 0x0D,
    STRING_CURSOR    = 0x0E,
    STRING_STYLE     = 0x0F,
    STRING_STYLE_ALT = 0x10,
    STRING_WAIT      = 0x11,
    STRING_SKIP      = 0x12,
    STRING_SKIP_ALT  = 0x13,
    STRING_CHOICE    = 0x14,
    STRING_NUM       = 0x15,
    STRING_BOXEND    = 0x16,
    STRING_BACKSPACE = 0x90,
    STRING_SENTINEL  = 0x100, /* unreachable u8 switch sentinel in UI_MessageRunScript */
} TextCommand;

/* Local cursor state flags used while walking an inline-substituted text stream
 * (UI_TextDrawAt, UI_MessageDrawScript). */
typedef enum TextStreamFlags {
    TEXT_STREAM_IN_SUB   = 1 << 0, /* reading an expanded STRING_VAR / GOTO / INSERT / LINK sub-string */
    TEXT_STREAM_ANIMATED = 1 << 5, /* toggled on by STRING_OFFSET, cleared by STRING_CURSOR */
} TextStreamFlags;

/* Dispatch states of g_UIMessageState.state (g_UIMessageStateStepHandlers). */
typedef enum MessageStateId {
    MESSAGE_STATE_RUN_SCRIPT    = 0, /* UI_MessageRunScript */
    MESSAGE_STATE_WAIT_TIMER    = 1, /* UI_MessageTickChoiceTimer */
    MESSAGE_STATE_END           = 2, /* UI_MessageUpdateEnd */
    MESSAGE_STATE_PAGE          = 3, /* UI_MessageUpdatePage */
    MESSAGE_STATE_CHOICE        = 4, /* UI_MessageRunChoice */
    MESSAGE_STATE_SCROLL_CHOICE = 5, /* UI_MessageUpdateScrollChoice */
    MESSAGE_STATE_RESUME        = 6, /* UI_MessageResumeScript */
    MESSAGE_STATE_BOX_END       = 7, /* UI_MessageUpdateBoxEnd */
    MESSAGE_STATE_COUNT         = 8,
} MessageStateId;

/* Battle text record ids (BIN/BATTLE/BATTLE.EMI section 11). */
enum {
    BATTLE_TEXT_GAIN_EXP            = 5,
    BATTLE_TEXT_FOUND_ITEM          = 6,
    BATTLE_TEXT_REWARD_VALUE        = 7,
    BATTLE_TEXT_STAT_RISE_POWER     = 8,
    BATTLE_TEXT_STAT_RISE_DEFENSE   = 9,
    BATTLE_TEXT_STAT_RISE_AGILITY   = 10,
    BATTLE_TEXT_STAT_RISE_INT       = 11,
    BATTLE_TEXT_STAT_RISE_HP        = 12,
    BATTLE_TEXT_STAT_RISE_AP        = 13,
    BATTLE_TEXT_CANT_ESCAPE         = 15,
    BATTLE_TEXT_ESCAPED             = 16,
    BATTLE_TEXT_PARTY_WIPED_OUT     = 17,
    BATTLE_TEXT_LEVEL_UP_HEADER     = 18,
    BATTLE_TEXT_LEVEL_UP_SKILL      = 19,
    BATTLE_TEXT_EXP_TO_NEXT_LEVEL   = 21,
    BATTLE_TEXT_INITIATIVE_PARTY    = 22,
    BATTLE_TEXT_INITIATIVE_OPPONENT = 23,
    BATTLE_TEXT_POISON_DAMAGE       = 24,
    BATTLE_TEXT_CANT_LEARN          = 35,
    BATTLE_TEXT_LEARNED             = 36,
    BATTLE_TEXT_BERSERK_PENALTY     = 45,
    BATTLE_TEXT_USE_EQUIPPED_ITEM   = 47,
    BATTLE_TEXT_CHOOSE_ITEM_EQUIP   = 48,
    BATTLE_TEXT_CHANGE_EQUIP_ITEMS  = 49,
    BATTLE_TEXT_CHOOSE_ITEM_CHANGE  = 50,
    BATTLE_TEXT_NOT_ENOUGH_AP       = 54,
    BATTLE_TEXT_CANT_USE_MAGIC      = 55,
    BATTLE_TEXT_MAX_LEVEL           = 65,
    BATTLE_TEXT_SPLICE_PRESET_BASE  = 66,
    BATTLE_TEXT_SPLICE_ACCEPT       = 89,
    BATTLE_TEXT_SPLICE_SAVE_PICK    = 96,
    BATTLE_TEXT_SPLICE_SAVE_SLOT    = 97,
    BATTLE_TEXT_SPLICE_OVERWRITE    = 98,
    BATTLE_TEXT_SPLICE_SELECT       = 99,
    BATTLE_TEXT_STAT_RISE_ONE_POWER = 120,
    BATTLE_TEXT_STAT_RISE_ONE_DEF   = 121,
    BATTLE_TEXT_STAT_RISE_ONE_AGL   = 122,
    BATTLE_TEXT_STAT_RISE_ONE_INT   = 123,
    BATTLE_TEXT_STAT_RISE_ONE_HP    = 124,
    BATTLE_TEXT_STAT_RISE_ONE_AP    = 125,
    BATTLE_TEXT_TURN_VALUE          = 127,
};

/* Game text record ids (BIN/ETC/FIRST.EMI section 11). */
enum {
    GAME_TEXT_SEARCH_FOUND      = 2,
    GAME_TEXT_SEARCH_NO_ROOM    = 3,
    GAME_TEXT_MEMORY_CARD       = 133,
    GAME_TEXT_CARD_FULL         = 139,
    GAME_TEXT_SAVE_COMPLETE     = 143,
    GAME_TEXT_INIT_COMPLETE     = 149,
    GAME_TEXT_FILE_CREATED      = 150,
    GAME_TEXT_NO_SAVE_FILE      = 151,
    GAME_TEXT_NEW_GAME          = 166,
    GAME_TEXT_CHECKING_CARD     = 168,
    GAME_TEXT_LOAD_WHICH_FILE   = 172,
    GAME_TEXT_LOAD_COMPLETE     = 177,
    GAME_TEXT_CONFIG_WALK_HELD  = 202,
    GAME_TEXT_CONFIG_WHAT_TO_DO = 208,
    GAME_TEXT_INOCULATION_BASE  = 222,
    GAME_TEXT_SHOP_STAT_PREVIEW = 272,
    GAME_TEXT_BLANK             = 0x4000,
    GAME_TEXT_GENE_NAME_BASE    = 0x4171,
};

#endif
