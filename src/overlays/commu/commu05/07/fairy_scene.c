#include "commu05_07.h"

static void Fairy_DrawDeathPage(s16 x, s16 y, u8 group);

/* The overlay entry: the commu state byte selects the step handler. */
/* func_801D0C10 */
MATCH static void Fairy_UpdateVillageReport(void) {
    SYS_DISPATCH_BYTE(g_Commu05StepHandlers, g_CommuStep);
}

/* func_801D0C4C */
MATCH void Fairy_CountReportPages(void) {
    if (D_80145E44 != 0) {
        D_801D19F0.pages[0] = ((D_80145E44 - 1) / 7) + 1;
    } else {
        D_801D19F0.pages[0] = 0;
    }
    if (g_FairyVillagePendingQueueCount != 0) {
        D_801D19F0.pages[1] = ((g_FairyVillagePendingQueueCount - 1) / 20) + 1;
    } else {
        D_801D19F0.pages[1] = 0;
    }
    if (g_FairyVillageUpdateCount != 0) {
        D_801D19F0.pages[2] = ((g_FairyVillageUpdateCount - 1) / 8) + 1;
    } else {
        D_801D19F0.pages[2] = 0;
    }
    D_801D19F4 = 0;
    g_CommuStep += 1;
}

/* func_801D0D4C */
MATCH void Fairy_BrowseReport(void) {
    u8 page;
    u8 remaining;
    u8 count;

    remaining = D_801D19F4;
    page      = 0;
    while (1) {
        count = D_801D19F0.pages[page];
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
    remaining = D_801D19F0.pages[0] + D_801D19F0.pages[1] + D_801D19F0.pages[2];
    if (g_PadStates[0].pressed & PADLright) {
        D_801D19F4++;
        if (D_801D19F4 >= remaining) {
            D_801D19F4 = 0;
        }
    }
    if (g_PadStates[0].pressed & PADLleft) {
        D_801D19F4--;
        if (D_801D19F4 < 0) {
            D_801D19F4 = remaining - 1;
        }
    }
    TEXT_Format(g_UITextFormatBuffer, D_801D0C04, D_801D19F4 + 1, remaining);
    UI_TextDrawGlyphString(0xEE, 0x2C, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    if (g_PadStates[0].pressed & (g_InputMasks[INPUT_SLOT_CANCEL] | g_InputMasks[INPUT_SLOT_CONFIRM])) {
        g_CommuStep += 1;
    }
}

/* func_801D0F34 */
MATCH void Fairy_EndVillageReport(void) {
    /* FAKE: retail reads g_SceneEventState.step as u8[]. */
    ((u8*)&g_SaveData.scene_event.step)[0] += 1;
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

    UI_TextDraw(x + 0x28, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, MSG_AREA175_POPULATION_CHANGE));
    row_y = y + 0x14;
    Fairy_DrawReportIcon(x + 8, row_y, 1);
    UI_TextDraw(x + 0x18, row_y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, MSG_AREA175_DEATH));
    buffer = g_UITextFormatBuffer;
    TEXT_Format(buffer, D_801D0C0C, D_80145E44);
    UI_TextDrawASCII(x + FAIRY_POPULATION_COUNT_X, row_y, UI_TEXT_NORMAL, buffer);
    if (D_80145E44 == 1) {
        UI_TextDraw(x + 0x84, row_y, UI_TEXT_NORMAL, 7, D_801D1964);
    } else {
        UI_TextDraw(x + 0x84, row_y, UI_TEXT_NORMAL, 7, D_801D195C);
    }
    for (i = 0; i < 7; i++) {
        if (i + group * 7 >= D_80145E44) {
            break;
        }
        row_y = y + 0x2C + (i * 0x10);
        UI_TextDraw(x + 0x14, row_y, UI_TEXT_NORMAL, 5, D_801457E8[D_80145E30[i + group * 7] & 0x7F]);
        /* kept: the shared message macro hoists the table base out of the loop. */
        if (D_80145E30[i + group * 7] & 0x80) {
            UI_TextDraw(x + 0x48, row_y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                        FAIRY_DEATH_CAUSE_TEXT(MSG_AREA175_CAUSE_EXPEDITION_FAIL));
        } else {
            UI_TextDraw(x + 0x48, row_y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                        FAIRY_DEATH_CAUSE_TEXT(MSG_AREA175_CAUSE_FOOD_SHORTAGE));
        }
    }
}

/* Text strings of the scene, ahead of its code. */
char D_801D0C04[8] = "%d/%d";
u8   D_801D0C0C[]  = "%2d";
