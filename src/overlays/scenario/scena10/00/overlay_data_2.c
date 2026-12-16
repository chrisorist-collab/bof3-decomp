#include "scena10_00.h"

/* D_801FE830 */
u8 g_ScenePartSlotGlyphs[SCENE_PART_SLOT_COUNT][SCENE_PART_STOCK_MAX] ALIGNED(4) = {
    {0x00, 0x01, 0x0A},
    {0x0A, 0x0A, 0x0A},
    {0x02, 0x03, 0x04},
    {0x05, 0x06, 0x0A},
    {0x0A, 0x0A, 0x0A},
    {0x07, 0x0A, 0x0A},
    {0x0A, 0x0A, 0x0A},
    {0x08, 0x09, 0x0A}
};
/* D_801FE848 */
Pos2 g_ScenePartGlyphPos[SCENA10_PART_GLYPH_POS_COUNT] ALIGNED(4) = {
    {102, 26},
    {31,  64},
    {103, 4 },
    {103, 48},
    {15,  36},
    {68,  66},
    {68,  82},
    {15,  16},
    {100, 66},
    {12,  56},
    {0,   0 }
};
/* D_801FE874 */
u8 g_ScenePartsTitle[SCENA10_PARTS_TITLE_COUNT] ALIGNED(4) = {0x43, 0x68, 0x6F, 0x6F, 0x73, 0x65,
                                                              0xFF, 0x70, 0x61, 0x72, 0x74, 0x73};
/* D_801FE880 */
ScenarioHandlers g_Scenario10Handlers ALIGNED(4)           = {
    Scene_RunFrame, Scene_DispatchActor, Scene_Scenario10TestStepTrigger, Scene_Scenario10TestArriveTrigger, NULL,
};
/* D_801FE894 */
SceneTriggerRow g_ScenePartPickups[SCENA10_PART_PICKUPS_COUNT] ALIGNED(4) = {
    {0,  0, 20, 19},
    {1,  6, 41, 54},
    {2,  1, 34, 34},
    {3,  7, 42, 18},
    {4,  5, 23, 53},
    {5,  1, 22, 11},
    {6,  0, 52, 30},
    {7,  2, 55, 20},
    {8,  3, 41, 33},
    {9,  2, 31, 21},
    {10, 4, 17, 22},
    {11, 2, 22, 30},
    {12, 5, 25, 21},
    {13, 6, 29, 25},
    {14, 7, 38, 28},
    {15, 3, 46, 5 }
};
