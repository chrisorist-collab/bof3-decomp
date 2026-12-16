#ifndef OVERLAY_ETC_COMMU05_07_H
#define OVERLAY_ETC_COMMU05_07_H

/* The etc/commu05/07 overlay's local declarations. Only this image
 * includes the file. */

#include "shared/etc.h"

#define FAIRY_UPDATE_HEADER_MESSAGE    0xEC
#define FAIRY_DEATH_CAUSE_TEXT(msg_id) ((u8*)AREA_MESSAGE_TABLE + MEM(u16, PSX_ARENA_TEXT + (msg_id) * 2))

/* The overlay's step table: the handlers the entry stub dispatches, selected
 * by the commu step byte commu00 owns. */
#define COMMU05_STEP_COUNT             3
#define FAIRY_REPORT_LIST_COUNT        3
#define FAIRY_REPORT_PAGE_FMT_LENGTH   8
#define FAIRY_REPORT_COUNT_FMT_LENGTH  4
#define FAIRY_REPORT_LABEL_LENGTH      8
#define FAIRY_UPDATE_MSG_COUNT         8
#define FAIRY_UPDATE_MSG_FIELDS        2
#define FAIRY_REPORT_EDGE_TILE_COUNT   16
#define FAIRY_REPORT_BODY_TILE_COUNT   10
#define FAIRY_REPORT_TILE_COORDS       2

#define FAIRY_POPULATION_COUNT_X       108

/* The page counts of the three lists. */
typedef struct {
    u8 pages[FAIRY_REPORT_LIST_COUNT];
} Commu05State;

ASSERT_SIZE(Commu05State, 0x03);

/* D_801D19F0 */
extern Commu05State g_FairyReportPages;
/* The page shown, counted across the three lists. */
/* D_801D19F4 */
extern s8           g_FairyReportPageIndex;

/* func_801D0F50 */
void        Fairy_DrawReportIcon(s16 x, s16 y, u8 row);
/* func_801D129C */
void        Fairy_DrawBirthPage(s16 x, s16 y, u8 group);
/* func_801D14C8 */
void        Fairy_DrawUpdatePage(s16 x, s16 y, u8 group);
/* func_801D1724 */
void        Fairy_DrawReportFrame(u16 x, u16 y);
/* D_801D0C04 */
extern char g_FairyReportPageFormat[FAIRY_REPORT_PAGE_FMT_LENGTH];
/* D_801D0C0C */
extern u8   g_FairyReportCountFormat[FAIRY_REPORT_COUNT_FMT_LENGTH];

/* g_EmiOverlayHeader */
/* D_801D1950 */
extern Callback g_Commu05StepHandlers[COMMU05_STEP_COUNT];
/* D_801D195C */
extern u8       g_FairyDeathPluralLabel[FAIRY_REPORT_LABEL_LENGTH];
/* D_801D1964 */
extern u8       g_FairyDeathSingularLabel[FAIRY_REPORT_LABEL_LENGTH];
/* D_801D196C */
extern u8       g_FairyBirthPluralLabel[FAIRY_REPORT_LABEL_LENGTH];
/* D_801D1974 */
extern u8       g_FairyBirthSingularLabel[FAIRY_REPORT_LABEL_LENGTH];
/* D_801D197C */
extern u16      g_FairyUpdateMessages[FAIRY_UPDATE_MSG_COUNT][FAIRY_UPDATE_MSG_FIELDS];
/* D_801D199C */
extern u8       g_FairyReportTopTiles[FAIRY_REPORT_EDGE_TILE_COUNT][FAIRY_REPORT_TILE_COORDS];
/* D_801D19BC */
extern u8       g_FairyReportBottomTiles[FAIRY_REPORT_EDGE_TILE_COUNT][FAIRY_REPORT_TILE_COORDS];
/* D_801D19DC */
extern u8       g_FairyReportBodyTiles[FAIRY_REPORT_BODY_TILE_COUNT][FAIRY_REPORT_TILE_COORDS];

/* func_801D0C4C */
void Fairy_CountReportPages(void);

/* func_801D0D4C */
void Fairy_BrowseReport(void);

/* func_801D0F34 */
void Fairy_EndVillageReport(void);

#endif
