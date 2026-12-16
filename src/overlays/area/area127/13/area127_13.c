/* area127: one source file; the bytes show no boundary inside this image. */
#include "area127_13.h"

#define AREA127_EXITS_BYTES        72
#define AREA127_SETUP_STREAM_BYTES 68
#define AREA127_SCRIPT_0_BYTES     8
#define AREA127_SCRIPTS_COUNT      1
#define AREA127_AREA_SCRIPTS_COUNT 1

/* area127's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH void Area_SteelGraveInteractMomo(void) {
    Actor* work;

    work = g_CurrentActor;
    work->interaction_flags &= 0xFE;
    if (g_Game.members[0].chr.character_id == CHAR_ID_MOMO) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 50);
        Area_CellSetPalette(78, 51);
        SELF(Actor)->header.flags = 0;
    }
}

/* Payload data after the last function. */
/* D_801F2C74 */
u8 g_AreaExits[AREA127_EXITS_BYTES] = {
    0x1B, 0x19, 0x7F, 0x00, 0x80, 0x56, 0x00, 0x31, 0x00, 0x02, 0x05, 0x00, 0x56, 0x30, 0x7F, 0x00, 0x80, 0x1B,
    0x00, 0x18, 0x00, 0x02, 0x01, 0x00, 0x4E, 0x33, 0x7F, 0x00, 0x00, 0x59, 0x80, 0x4D, 0x01, 0x02, 0x17, 0x00,
    0x5A, 0x4D, 0x7F, 0x00, 0x00, 0x4F, 0x80, 0x33, 0x01, 0x02, 0x03, 0x00, 0x1E, 0x52, 0x97, 0x00, 0x00, 0x32,
    0x00, 0x31, 0x00, 0x03, 0x04, 0x00, 0x03, 0x06, 0x97, 0x00, 0x00, 0x2F, 0x00, 0x2D, 0x01, 0x03, 0x04, 0x00};
/* D_801F2CBC */
u8 g_AreaSetupStream[AREA127_SETUP_STREAM_BYTES] = {
    0xF0, 0x08, 0x01, 0xF1, 0x0C, 0x32, 0x00, 0x00, 0x14, 0x00, 0x03, 0x03, 0x00, 0x4E, 0x01, 0x33, 0x04,
    0x02, 0x00, 0x09, 0xFF, 0xFF, 0x00, 0xFE, 0xFE, 0x90, 0x00, 0x4B, 0x00, 0x00, 0x4C, 0x00, 0x4A, 0x63,
    0x32, 0x03, 0x00, 0x00, 0x90, 0x01, 0x02, 0x00, 0x00, 0x27, 0x00, 0x23, 0x69, 0x03, 0x03, 0x00, 0x00,
    0x90, 0x01, 0x02, 0x00, 0x00, 0x0D, 0x00, 0x1C, 0x6A, 0x2B, 0x02, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00};
/* D_801F2D00 */
u8  g_AreaScript0[AREA127_SCRIPT_0_BYTES]                          = {0xF4, 0xFA, 0xC0, 0x00, 0xCA, 0x00, 0xFF, 0x00};
/* D_801F2D08 */
u8* g_AreaScripts[AREA127_SCRIPTS_COUNT]                           = {g_AreaScript0};
/* D_801F2D0C */
PORT(const) Callback g_AreaAreaScripts[AREA127_AREA_SCRIPTS_COUNT] = {Area_SteelGraveInteractMomo};
/* g_AreaLoad */
AreaLoad g_AreaLoad                                                = {g_AreaSetupStream,
                                                                      NULL,
                                                                      (u8*)g_AreaAreaScripts,
                                                                      NULL,
                                                                      (u8*)g_AreaScripts,
                                                                      NULL,
                                                                      NULL,
                                                                      NULL,
                                                                      g_AreaExits,
                                                                      NULL,
                                                                      NULL,
                                                                      NULL,
                                                                      5,
                                                                      0,
                                                                      0,
                                                                      0,
                                                                      NULL,
                                                                      NULL,
                                                                      g_AreaAreaScripts,
                                                                      NULL};
