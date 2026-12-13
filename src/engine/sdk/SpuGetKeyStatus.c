#include "engine/sdk/spu.h"
#include "match/match.h"
#include "platform/psx/psyq/libspu.h"

/* Report key and envelope state for the lowest selected voice, or -1 for no valid voice. */
/* func_801682E0 */
MATCH long SpuGetKeyStatus(unsigned long voice_bit) {
    s32 voice = -1;
    s32 i;
    u16 envelope;

    for (i = 0; i < SPU_VOICE_COUNT; i++) {
        if (voice_bit & SPU_KEYCH(i)) {
            voice = i;
            break;
        }
    }
    if (voice == -1) {
        return -1;
    }

    envelope = _spu_RXX[voice].envelope;
    if (_spu_keystat & SPU_KEYCH(voice)) {
        return envelope ? SPU_ON : SPU_ON_ENV_OFF;
    }
    return envelope ? SPU_OFF_ENV_ON : SPU_OFF;
}
