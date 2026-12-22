#include "commu05_07.h"

static void Fairy_DrawDeathPage(s16 x, s16 y, u8 group);

/* The overlay entry: the commu state byte selects the step handler. */
/* func_801D0C10 */
MATCH void Fairy_UpdateVillageReport(void) {
    SYS_DISPATCH_BYTE(g_Commu05StepHandlers, g_CommuStep);
}

/* func_801D0C4C */
MATCH void Fairy_CountReportPages(void) {
    if (g_FairyDeathCount != 0) {
        g_FairyReportPages.pages[0] = ((g_FairyDeathCount - 1) / 7) + 1;
    } else {
        g_FairyReportPages.pages[0] = 0;
    }
    if (g_FairyVillagePendingQueueCount != 0) {
        g_FairyReportPages.pages[1] = ((g_FairyVillagePendingQueueCount - 1) / 20) + 1;
    } else {
        g_FairyReportPages.pages[1] = 0;
    }
    if (g_FairyVillageUpdateCount != 0) {
        g_FairyReportPages.pages[2] = ((g_FairyVillageUpdateCount - 1) / 8) + 1;
    } else {
        g_FairyReportPages.pages[2] = 0;
    }
    g_FairyReportPageIndex = 0;
    g_CommuStep += 1;
}

/* func_801D0D4C */
MATCH void Fairy_BrowseReport(void) {
    u8 page;
    u8 remaining;
    u8 count;

    remaining = g_FairyReportPageIndex;
    page      = 0;
    while (1) {
        count = g_FairyReportPages.pages[page];
        if (remaining < count) {
            break;
        }
        remaining -= count;
        page++;
    }
    Fairy_DrawReportFrame(0x20, 0x18);
    switch (page) {
        case 0:
            Fairy_DrawDeathPage(0x28, 0x28, remaining);
            break;
        case 1:
            Fairy_DrawBirthPage(0x28, 0x28, remaining);
            break;
        case 2:
        default:
            Fairy_DrawUpdatePage(0x28, 0x28, remaining);
            break;
    }
    remaining = g_FairyReportPages.pages[0] + g_FairyReportPages.pages[1] + g_FairyReportPages.pages[2];
    if (g_PadStates[0].pressed & PADLright) {
        g_FairyReportPageIndex++;
        if (g_FairyReportPageIndex >= remaining) {
            g_FairyReportPageIndex = 0;
        }
    }
    if (g_PadStates[0].pressed & PADLleft) {
        g_FairyReportPageIndex--;
        if (g_FairyReportPageIndex < 0) {
            g_FairyReportPageIndex = remaining - 1;
        }
    }
    TEXT_Format(g_UITextFormatBuffer, g_FairyReportPageFormat, g_FairyReportPageIndex + 1, remaining);
    UI_TextDrawGlyphString(238, 44, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    if (g_PadStates[0].pressed & (g_InputMasks[INPUT_SLOT_CANCEL] | g_InputMasks[INPUT_SLOT_CONFIRM])) {
        g_CommuStep += 1;
    }
}

/* func_801D0F34 */
MATCH void Fairy_EndVillageReport(void) {
    COMMU_STEP_SCENE_EVENT();
}

/* func_801D0F50 */
MATCH void Fairy_DrawReportIcon(s16 x, s16 y, u8 row) {
    SPRT* sprite;
    s32   tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 896, 256);
    GFX_ADD_DRAW_MODE(tpage);
    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    setXY0(sprite, x, y);
    setUV0(sprite, row * 12 - 0x38, 0xF0);
    setWH(sprite, 0xC, 0xC);
    sprite->clut = getClut(144, 481);
    PSX_SET_NEUTRAL_RGB(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801D1048 */
MATCH static void Fairy_DrawDeathPage(s16 x, s16 y, u8 group) {
    s32 i;
    s16 row_y;
    u8* buffer;

    UI_TextDraw(x + 40, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, MSG_AREA175_POPULATION_CHANGE));
    row_y = y + 0x14;
    Fairy_DrawReportIcon(x + 8, row_y, 1);
    UI_TextDraw(x + 24, row_y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, MSG_AREA175_DEATH));
    buffer = g_UITextFormatBuffer;
    TEXT_Format(buffer, g_FairyReportCountFormat, g_FairyDeathCount);
    UI_TextDrawASCII(x + FAIRY_POPULATION_COUNT_X, row_y, UI_TEXT_NORMAL, buffer);
    if (g_FairyDeathCount == 1) {
        UI_TextDraw(x + 132, row_y, UI_TEXT_NORMAL, 7, g_FairyDeathSingularLabel);
    } else {
        UI_TextDraw(x + 132, row_y, UI_TEXT_NORMAL, 7, g_FairyDeathPluralLabel);
    }
    for (i = 0; i < 7; i++) {
        if (i + group * 7 >= g_FairyDeathCount) {
            break;
        }
        row_y = y + 0x2C + (i * 0x10);
        UI_TextDraw(x + 20, row_y, UI_TEXT_NORMAL, 5, g_FairySavedNames[g_FairyDeathList[i + group * 7] & 0x7F]);
        /* kept: the shared message macro hoists the table base out of the loop. */
        if (g_FairyDeathList[i + group * 7] & 0x80) {
            UI_TextDraw(x + 72, row_y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                        FAIRY_DEATH_CAUSE_TEXT(MSG_AREA175_CAUSE_EXPEDITION_FAIL));
        } else {
            UI_TextDraw(x + 72, row_y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                        FAIRY_DEATH_CAUSE_TEXT(MSG_AREA175_CAUSE_FOOD_SHORTAGE));
        }
    }
}

/* func_801D129C */
MATCH void Fairy_DrawBirthPage(s16 x, s16 y, u8 group) {
    s32 i;
    s16 row_y;
    u8* buffer;

    UI_TextDraw(x + 40, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, MSG_AREA175_POPULATION_CHANGE));
    row_y = y + 0x14;
    Fairy_DrawReportIcon(x + 8, row_y, 0);
    UI_TextDraw(x + 24, row_y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, MSG_AREA175_BIRTH));
    buffer = g_UITextFormatBuffer;
    /* The row-count format and its two captions sit in the unit's data. */
    TEXT_Format(buffer, g_FairyReportCountFormat, g_FairyVillagePendingQueueCount);
    UI_TextDrawASCII(x + FAIRY_POPULATION_COUNT_X, row_y, UI_TEXT_NORMAL, buffer);
    if (g_FairyVillagePendingQueueCount == 1) {
        UI_TextDraw(x + 132, row_y, UI_TEXT_NORMAL, 7, g_FairyBirthSingularLabel);
    } else {
        UI_TextDraw(x + 132, row_y, UI_TEXT_NORMAL, 7, g_FairyBirthPluralLabel);
    }
    for (i = 0; i < 20; i++) {
        if (i + group * 20 >= g_FairyVillagePendingQueueCount) {
            break;
        }
        UI_TextDraw(x + 18 + (i % 3) * 72, y + 44 + (i / 3) * 16, UI_TEXT_NORMAL, 5,
                    g_FairySavedNames[g_FairyJoinedList[group * 15 + i]]);
    }
}

/* func_801D14C8 */
MATCH void Fairy_DrawUpdatePage(s16 x, s16 y, u8 group) {
    s32 i;
    s32 j;
    s32 k;
    u8(*names)[5];

    UI_TextDraw((s16)(x + 82), (s16)y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FAIRY_UPDATE_HEADER_MESSAGE));
    i     = (group & BYTE_MASK) * 8;
    j     = 0;
    names = g_FairySavedNames;
next:
    if (i < g_FairyVillageUpdateCount) {
        if (g_FairyUpdateMessages[g_FairyVillageUpdates[i].type][1] != 0) {
            for (k = 0; k < 8; k++) {
                /* FAKE: the loop weight lifts the name table base over x and y in the allocator (s2 above s3/s4). */
                do {
                    g_TextVariables[0][k] = names[g_FairyVillageUpdates[i].fairy][k];
                } while (0);
            }
            g_TextVariables[0][5] = 0;
        }
        UI_TextDraw((s16)(x + 20), (s16)(y + 28 + j * 16), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                    MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, g_FairyUpdateMessages[g_FairyVillageUpdates[i].type][0]));
        i++;
        j++;
        if (j < 8) {
            goto next;
        }
    }
}

/* func_801D1670 */
MATCH static void Fairy_DrawReportStrip(s16 x, s16 y, u16 u, u16 v, u8 width) {
    SPRT* sprite;

    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    setXY0(sprite, x, y);
    setUV0(sprite, u, v);
    setWH(sprite, (width << 4) + 0x10, 0x10);
    sprite->clut = getClut(48, 482);
    PSX_SET_NEUTRAL_RGB(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801D1724 */
MATCH void Fairy_DrawReportFrame(u16 x, u16 y) {
    s32 dy;
    s32 i;
    s32 j;
    s32 tpage;
    s16 row_y;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256);
    GFX_ADD_DRAW_MODE(tpage);
    for (i = 0; i < 16; i++) {
        Fairy_DrawReportStrip(x + i * 0x10, y, g_FairyReportTopTiles[i][0], g_FairyReportTopTiles[i][1], 0);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            dy    = j * 0x10 + 0x10;
            row_y = y + dy;
            Fairy_DrawReportStrip(x + i * 0x40, row_y, (g_FairyReportBodyTiles[j][0] & 1) << 5,
                                  (g_FairyReportBodyTiles[j][0] << 3) & 0xF0, 1);
            Fairy_DrawReportStrip(x + i * 0x40 + 0x20, row_y, (g_FairyReportBodyTiles[j][1] & 1) << 5,
                                  (g_FairyReportBodyTiles[j][1] << 3) & 0xF0, 1);
        }
    }
    for (i = 0; i < 16; i++) {
        Fairy_DrawReportStrip(x + i * 0x10, y + 0xB0, g_FairyReportBottomTiles[i][0], g_FairyReportBottomTiles[i][1],
                              0);
    }
}

/* D_801D1950 */
PORT(const)
Callback g_Commu05StepHandlers[COMMU05_STEP_COUNT]            = {Fairy_CountReportPages, Fairy_BrowseReport,
                                                                 Fairy_EndVillageReport};
/* D_801D195C */
u8       g_FairyDeathPluralLabel[FAIRY_REPORT_LABEL_LENGTH]   = "faeries";
/* D_801D1964 */
u8       g_FairyDeathSingularLabel[FAIRY_REPORT_LABEL_LENGTH] = "faery";
/* D_801D196C */
u8       g_FairyBirthPluralLabel[FAIRY_REPORT_LABEL_LENGTH]   = "faeries";
/* D_801D1974 */
u8       g_FairyBirthSingularLabel[FAIRY_REPORT_LABEL_LENGTH] = "faery";
/* D_801D197C */
u16      g_FairyUpdateMessages[FAIRY_UPDATE_MSG_COUNT][FAIRY_UPDATE_MSG_FIELDS] = {
    {0x00D9, 0x0001},
    {0x00DA, 0x0001},
    {0x00DB, 0x0001},
    {0x00DC, 0x0001},
    {0x00DD, 0x0000},
    {0x00DE, 0x0000},
    {0x00DF, 0x0000},
    {0x00E0, 0x0000},
};
/* D_801D199C */
u8 g_FairyReportTopTiles[FAIRY_REPORT_EDGE_TILE_COUNT][FAIRY_REPORT_TILE_COORDS] = {
    {0xC0, 0xF0},
    {0xD0, 0xD0},
    {0xE0, 0xD0},
    {0xF0, 0xD0},
    {0xC0, 0xD0},
    {0xD0, 0xD0},
    {0xE0, 0xD0},
    {0xF0, 0xD0},
    {0xC0, 0xD0},
    {0xD0, 0xD0},
    {0xE0, 0xD0},
    {0xF0, 0xD0},
    {0xC0, 0xD0},
    {0xD0, 0xD0},
    {0xE0, 0xD0},
    {0xD0, 0xF0},
};
/* D_801D19BC */
u8 g_FairyReportBottomTiles[FAIRY_REPORT_EDGE_TILE_COUNT][FAIRY_REPORT_TILE_COORDS] = {
    {0xE0, 0xF0},
    {0xD0, 0xE0},
    {0xE0, 0xE0},
    {0xF0, 0xE0},
    {0xC0, 0xE0},
    {0xD0, 0xE0},
    {0xE0, 0xE0},
    {0xF0, 0xE0},
    {0xC0, 0xE0},
    {0xD0, 0xE0},
    {0xE0, 0xE0},
    {0xF0, 0xE0},
    {0xC0, 0xE0},
    {0xD0, 0xE0},
    {0xE0, 0xE0},
    {0xF0, 0xF0},
};
/* D_801D19DC */
u8 g_FairyReportBodyTiles[FAIRY_REPORT_BODY_TILE_COUNT][FAIRY_REPORT_TILE_COORDS] = {
    {0x02, 0x0D},
    {0x04, 0x06},
    {0x06, 0x08},
    {0x08, 0x0A},
    {0x0A, 0x0C},
    {0x0C, 0x0E},
    {0x0E, 0x09},
    {0x08, 0x0B},
    {0x0A, 0x0C},
    {0x0C, 0x0E},
};
/* D_801D19F0 */
Commu05State              g_FairyReportPages = {0};
/* D_801D19F4 */
s8 g_FairyReportPageIndex ALIGNED(4)         = 0;
