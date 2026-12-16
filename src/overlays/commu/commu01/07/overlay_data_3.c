#include "commu01_07.h"

/* D_801D4C04 */
u8              g_FairyListOptionTypes[FAIRY_ROOM_ICON_COUNT] ALIGNED(4)  = {0x00, 0x02, 0xFF, 0xFF, 0xFF, 0x01,
                                                                             0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00};
/* D_801D4C10 */
u16             g_FairyOptionMessages[FAIRY_OPTION_MENU_COUNT] ALIGNED(4) = {0x0049, 0x004D, 0x0045, 0x0000};
/* D_801D4C18 */
FairyOptionLine g_FairyOptionLines[FAIRY_OPTION_MENU_COUNT] ALIGNED(4)    = {
    {0x02, 0xFF},
    {0x03, 0xFF},
    {0x03, 0x03},
    {0x00, 0x00}
};
/* D_801D4C20 */
u8 g_FairyBlinkChannels[FAIRY_BLINK_CHANNEL_COUNT] ALIGNED(4)       = {0xFF, 0x00, 0x01, 0x01, 0x03, 0x02, 0x02, 0xFF,
                                                                       0x03, 0x00, 0x02, 0xFF, 0xFF, 0x03, 0x00, 0x00};
/* D_801D4C30 */
u8 g_FairyCultureLabel[FAIRY_CULTURE_LABEL_LENGTH] ALIGNED(4)       = "Culture";
/* D_801D4C38 */
u8 g_FairyRoomIconIds[FAIRY_ROOM_ICON_COUNT] ALIGNED(4)             = {0x00, 0x08, 0x0B, 0x06, 0x07, 0x02,
                                                                       0x05, 0x03, 0x04, 0x01, 0x00, 0x00};
/* D_801D4C44 */
CommuCellFrame g_FairyCellFrames[COMMU_CELL_FRAME_TOTAL] ALIGNED(4) = {
    {{{32, 56}, {32, 56}, {200, 72}}},      {{{54, 107}, {32, 128}, {72, 147}}},
    {{{106, 107}, {84, 128}, {124, 147}}},  {{{158, 107}, {136, 128}, {176, 147}}},
    {{{210, 107}, {188, 128}, {228, 147}}}, {{{54, 168}, {32, 189}, {72, 208}}},
    {{{106, 168}, {84, 189}, {124, 208}}},  {{{158, 168}, {136, 189}, {176, 208}}},
    {{{210, 168}, {188, 189}, {228, 208}}}, {{{278, 54}, {242, 66}, {290, 102}}},
    {{{278, 108}, {242, 120}, {290, 156}}}, {{{278, 162}, {242, 174}, {290, 210}}}};
/* D_801D4CD4 */
u8         g_FairyIconCluts[FAIRY_ROOM_ICON_COUNT] ALIGNED(4) = {0xA0, 0xA0, 0x90, 0x90, 0x90, 0xA0,
                                                                 0x90, 0x90, 0x90, 0x90, 0x90, 0x90};
/* D_801D4CE0 */
FairyPiece g_FairyPieces[FAIRY_PIECE_COUNT] ALIGNED(4)        = {
    {{0, 216, 32, 40},   128, 1},
    {{240, 224, 8, 16},  160, 1},
    {{64, 240, 24, 16},  144, 1},
    {{32, 224, 40, 16},  144, 1},
    {{88, 240, 40, 16},  144, 1},
    {{128, 240, 40, 16}, 144, 1},
    {{0, 192, 8, 8},     112, 2},
    {{8, 192, 8, 8},     112, 2},
    {{16, 192, 8, 8},    112, 2},
    {{0, 200, 8, 8},     112, 2},
    {{16, 200, 8, 8},    112, 2},
    {{0, 208, 8, 8},     112, 2},
    {{8, 208, 8, 8},     112, 2},
    {{16, 208, 8, 8},    112, 2}
};
/* D_801D4D34 */
u8 g_FairyMenuText[FAIRY_MENU_TEXT_COUNT][FAIRY_MENU_TEXT_LENGTH] ALIGNED(4) = {
    {0x53, 0x63, 0x68, 0x6F, 0x6C, 0x61, 0x72, 0x00},
    {0x4D, 0x65, 0x72, 0x63, 0x68, 0x61, 0x6E, 0x74},
    {0x49, 0x6E, 0x6E, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x47, 0x69, 0x66, 0x74, 0x00, 0x00, 0x00, 0x00},
    {0x46, 0x6F, 0x72, 0x74, 0x75, 0x6E, 0x65, 0x00},
    {0x45, 0x78, 0x70, 0x6C, 0x6F, 0x72, 0x65, 0x72},
    {0x41, 0x6E, 0x74, 0x69, 0x71, 0x75, 0x65, 0x73},
    {0x4D, 0x75, 0x73, 0x69, 0x63, 0x00, 0x00, 0x00},
    {0x43, 0x61, 0x73, 0x69, 0x6E, 0x6F, 0x00, 0x00},
    {0x43, 0x6F, 0x70, 0x79, 0x00, 0x00, 0x00, 0x00},
    {0x57, 0x65, 0x61, 0x70, 0x6F, 0x6E, 0x73, 0x00},
    {0x49, 0x74, 0x65, 0x6D, 0x73, 0x00, 0x00, 0x00},
    {0x48, 0x61, 0x6E, 0x64, 0x79, 0x6D, 0x61, 0x6E},
    {0x53, 0x70, 0x65, 0x65, 0x64, 0x00, 0x00, 0x00},
    {0x41, 0x62, 0x69, 0x6C, 0x69, 0x74, 0x79, 0x00},
    {0x4A, 0x6F, 0x62, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x43, 0x75, 0x6C, 0x74, 0x75, 0x72, 0x65, 0x00},
    {0x44, 0x61, 0x79, 0x74, 0x72, 0x69, 0x70, 0x00},
    {0x4E, 0x65, 0x61, 0x72, 0x62, 0x79, 0x00, 0x00},
    {0x44, 0x69, 0x73, 0x74, 0x61, 0x6E, 0x74, 0x00}
};
/* D_801D4DD4 */
CommuTypeRows g_FairyOptionRows[FAIRY_OPTION_MENU_COUNT] ALIGNED(4) = {
    {5, 2},
    {7, 3},
    {0, 3},
    {3, 2}
};
/* D_801D4DDC */
Vec2U16 g_FairyJobSlots[FAIRY_JOB_SLOT_COUNT] ALIGNED(4) = {
    {16, 24},
    {28, 6 },
    {8,  24},
    {26, 24}
};
/* D_801D4DEC */
u16       g_FairyJobMessageIds[FAIRY_JOB_MESSAGE_COUNT] ALIGNED(4) = {60, 63, 65, 0};
/* D_801D4DF4 */
u8        g_FairyCursorColumn                                      = 0x00;
static u8 s_gap_801D4DF5                                           = 0x00;
static u8 s_gap_801D4DF6                                           = 0x00;
static u8 s_gap_801D4DF7                                           = 0x00;
/* D_801D4DF8 */
u8        g_FairyCursorGridRow                                     = 0x00;
static u8 s_gap_801D4DF9                                           = 0x00;
static u8 s_gap_801D4DFA                                           = 0x00;
static u8 s_gap_801D4DFB                                           = 0x00;
/* D_801D4DFC */
u8        g_FairyCursorZone                                        = 0x00;
static u8 s_gap_801D4DFD                                           = 0x00;
static u8 s_gap_801D4DFE                                           = 0x00;
static u8 s_gap_801D4DFF                                           = 0x00;
/* D_801D4E00 */
u8        g_FairySavedCursorColumn                                 = 0x00;
static u8 s_gap_801D4E01                                           = 0x00;
static u8 s_gap_801D4E02                                           = 0x00;
static u8 s_gap_801D4E03                                           = 0x00;
/* D_801D4E04 */
u8        g_FairySavedCursorGridRow                                = 0x00;
static u8 s_gap_801D4E05                                           = 0x00;
static u8 s_gap_801D4E06                                           = 0x00;
static u8 s_gap_801D4E07                                           = 0x00;
/* D_801D4E08 */
u8        g_FairySavedCursorZone                                   = 0x00;
static u8 s_gap_801D4E09                                           = 0x00;
static u8 s_gap_801D4E0A                                           = 0x00;
static u8 s_gap_801D4E0B                                           = 0x00;
/* D_801D4E0C */
u16       g_FairyMessage                                           = 0x0000;
static u8 s_gap_801D4E0E                                           = 0x00;
static u8 s_gap_801D4E0F                                           = 0x00;
/* D_801D4E10 */
u8        g_FairyReturnStep                                        = 0x00;
static u8 s_gap_801D4E11                                           = 0x00;
static u8 s_gap_801D4E12                                           = 0x00;
static u8 s_gap_801D4E13                                           = 0x00;
/* D_801D4E14 */
u16       g_FairyReturnMessage                                     = 0x0000;
static u8 s_gap_801D4E16                                           = 0x00;
static u8 s_gap_801D4E17                                           = 0x00;
/* D_801D4E18 */
u8        g_FairyConfirmChoice                                     = 0x00;
static u8 s_gap_801D4E19                                           = 0x00;
static u8 s_gap_801D4E1A                                           = 0x00;
static u8 s_gap_801D4E1B                                           = 0x00;
/* D_801D4E1C */
u8        g_FairyOptionMenu                                        = 0x00;
static u8 s_gap_801D4E1D                                           = 0x00;
static u8 s_gap_801D4E1E                                           = 0x00;
static u8 s_gap_801D4E1F                                           = 0x00;
/* D_801D4E20 */
u8        g_FairySubOptionMenu                                     = 0x00;
static u8 s_gap_801D4E21                                           = 0x00;
static u8 s_gap_801D4E22                                           = 0x00;
static u8 s_gap_801D4E23                                           = 0x00;
/* D_801D4E24 */
u8        g_FairyJobOrdinal                                        = 0x00;
static u8 s_gap_801D4E25                                           = 0x00;
static u8 s_gap_801D4E26                                           = 0x00;
static u8 s_gap_801D4E27                                           = 0x00;
/* D_801D4E28 */
u8        g_FairySelectedIndex                                     = 0x00;
static u8 s_gap_801D4E29                                           = 0x00;
static u8 s_gap_801D4E2A                                           = 0x00;
static u8 s_gap_801D4E2B                                           = 0x00;
/* D_801D4E2C */
u8        g_FairySelectedSubtype                                   = 0x00;
static u8 s_gap_801D4E2D                                           = 0x00;
static u8 s_gap_801D4E2E                                           = 0x00;
static u8 s_gap_801D4E2F                                           = 0x00;
/* D_801D4E30 */
u8        g_FairySelectedStyle                                     = 0x00;
