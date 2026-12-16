/* area057: one source file; the bytes show no boundary inside this image. */
#include "area057_13.h"

/* func_801F2C04 */
#include "overlays/area/shared/UI_MessageAnswerSetFromAnswerMessages.inc.c"

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(57);

/* Area_ClaimPartySlot0Type2 */
/* Area_ClaimPartySlot0Type2 */
/* func_801F2C30 */
MATCH void Area_ClaimPartySlot0Type2(void) {
    Area_ClaimPartyActor(0, g_AreaRhapalaEntranceActorSlot0Selections, 2);
}

/* Area_ClaimPartySlot0Type4 */
/* Area_ClaimPartySlot0Type4 */
/* func_801F2CB0 */
MATCH void Area_ClaimPartySlot0Type4(void) {
    Area_ClaimPartyActor(0, g_AreaRhapalaEntranceActorSlot0AltSelections, 4);
}

/* func_801F2D30 */
MATCH void Area_PauseBGM(void) {
    SND_BGMPause(g_SaveData.snd_bgm_id);
}

/* func_801F2D58 */
MATCH void Area_ResumeBGM(void) {
    SND_BGMResume(g_SaveData.snd_bgm_id);
}
