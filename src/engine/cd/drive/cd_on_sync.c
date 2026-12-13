#include "engine/slus/slus.h"

/* Latches the last CdSync callback result bytes and marks the async sync status. */
/* func_801621E8 */
MATCH void CD_OnSync(CDSyncStatus status, u8* result) {
    s32 i;

    result += (i = 7);

    do {
        /* The folded pair preserves the original GCC setup scheduling. */
        FAKE(i++; i--);
        g_EmiStream.sync_result[i] = *result--;
    } while (i-- != 0);

    if (status == CdlComplete) {
        g_EmiStream.cd_sync_status = 1;
    } else {
        g_EmiStream.cd_sync_status = -1;
    }
}
