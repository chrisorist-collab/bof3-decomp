/* The ten formation layouts the party formation menu offers (Menu_DrawFormationPreview copies them to the stack). */
/* D_801D0C34 (shisu), D_801D0C50 (bate), D_801D0C7C (start/08), D_801D0D14 (shop) */
Formations g_MenuFormations = {
    {
     {"Normal", 6, {{0, 0}, {0, 0}, {0, 0}}},
     {"Normal", 6, {{-8, -8}, {8, -8}, {0, 0}}},
     {"Attack", 6, {{0, -8}, {0, 8}, {0, 0}}},
     {"Defense", 7, {{-4, 0}, {4, 0}, {0, 0}}},
     {"Normal", 6, {{-8, -8}, {8, -8}, {0, 8}}},
     {"Attack", 6, {{0, -8}, {-8, 8}, {8, 8}}},
     {"Defense", 7, {{0, 0}, {-8, 0}, {8, 0}}},
     {"Chain", 5, {{-4, -12}, {0, 0}, {4, 12}}},
     {"Magic", 5, {{-12, -4}, {12, -4}, {0, 4}}},
     {"Refuge", 6, {{0, -12}, {-8, 0}, {8, 12}}},
     }
};

/* D_801D0CFC (shisu), D_801D0D18 (bate), D_801D0D44 (start/08), D_801D0DDC (shop) */
FormationOrder g_MenuFormationOrder = {
    {0, 1, 2}
};

/* D_801D0D00 (shisu), D_801D0D1C (bate), D_801D0D48 (start/08), D_801D0DE0 (shop) */
char g_MenuClockFormat[MENU_CLOCK_FORMAT_SIZE] = "%02d";
