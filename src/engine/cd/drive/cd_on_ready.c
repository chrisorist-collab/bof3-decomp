#include "engine/slus/slus.h"

/* Services the active EMI CD-ready callback, validates the sector source, dispatches the current loader phase, and advances the streaming ring. */
/* func_80162230 */
MATCH void CD_OnReady(u8 status, u8* result) {
    u8*           read_progress;
    CdlLOC*       current_pos;
    s32           callback_ready;
    u32           transfer_size;
    u32           pending;
    u16           state;
    s32           slot;
    u8            next;
    s8*           cursor;
    volatile u32* counter;

    read_progress  = &g_EmiStream.state;
    callback_ready = *read_progress;
    if (callback_ready != 1) {
        return;
    }

    if (CdReady(1, NULL) == callback_ready) {
        current_pos = &g_EmiSectorPosition.loc;
        CdGetSector(current_pos, 3);
        if (g_EmiSectorCursor != CdPosToInt(current_pos)) {
            goto fail;
        }
    } else {
        goto fail;
    }

    state = g_EmiEntryType;
    if ((state == 0) || (state == 4) || (state == 6) || ((u16)(state - 8) < 2) || (state == 10)) {
        g_EmiEntryTypes[g_EmiEntryType]();
    } else {
        slot = g_EmiRingSlot;
        if ((g_EmiRingStates[slot] & 0x80) == 0) {
        fail:
            g_EmiReadStatus = 1;
            *read_progress  = 0;
            return;
        }

        transfer_size = g_EmiBytesLeft;
        if (transfer_size > EMI_SECTOR_SIZE) {
            pending                      = transfer_size - EMI_SECTOR_SIZE;
            g_EmiBytesLeft               = pending;
            g_EmiStream.ring_sizes[slot] = EMI_SECTOR_SIZE;
        } else {
            g_EmiStream.ring_sizes[slot] = transfer_size;
            g_EmiBytesLeft               = 0;
        }

        CdGetSector(MEM_PTR(void, g_EmiRingBase + (g_EmiRingSlot << 11)), 0x200);
        if ((g_EmiStream.step == 0) && ((g_EmiFirstWord != *MEM_PTR(u32, (g_EmiRingSlot << 11) + g_EmiRingBase)) ||
                                        (g_EmiStartSector != g_EmiSectorCursor))) {
            g_EmiReadStatus   = 1;
            g_EmiStream.state = 0;
            return;
        }

        g_EmiEntryTypes[g_EmiEntryType]();
        cursor = &g_EmiRingSlot;
        (*cursor)++;
        if (*cursor == 0x18) {
            *cursor = 1;
        }
    }

    if (g_EmiReadStatus == 0) {
        if (g_EmiBytesLeft == 0) {
            next          = g_EmiNextSlot;
            g_EmiNextSlot = next + 1;
            if (EMI_NextEntry(next) == 0) {
                EMI_ArchiveEnd();
            }
        }

        counter = &g_EmiSectorCursor;
        *counter += 1;
    }
}
