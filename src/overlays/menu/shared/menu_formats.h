#ifndef SHARED_MENU_FORMATS_H
#define SHARED_MENU_FORMATS_H

/* Format strings shared across the char-typed menu overlays (bate, shisu, shop, start). */

#define MENU_FORMAT_SHORT_SIZE 4
#define MENU_FORMAT_PAIR_SIZE  8
#define MENU_FORMAT_BLANK_SIZE 12

extern char g_MenuStatFormat[MENU_FORMAT_SHORT_SIZE];
extern char g_MenuCurrentValueFormat[MENU_FORMAT_PAIR_SIZE];
extern char g_MenuMaxValueFormat[MENU_FORMAT_PAIR_SIZE];
extern char g_MenuExperienceFormat[MENU_FORMAT_SHORT_SIZE];
extern char g_MenuExperienceBlank[MENU_FORMAT_BLANK_SIZE];
extern char g_MenuZennyFormat[MENU_FORMAT_SHORT_SIZE];

#endif /* SHARED_MENU_FORMATS_H */
