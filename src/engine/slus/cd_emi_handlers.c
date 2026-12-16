#include "engine/slus/slus.h"

const Callback g_CDStateHandlers[CD_STATE_COUNT] = {
    CD_Idle, CD_SetSpeed, CD_Seek, CD_OnSeek, CD_Read, CD_OnRead, CD_Pause, CD_OnPause, CD_Idle,
};

const EmiRingSteps g_EmiRingSteps = {
    {
     (uptr)EMI_SectorIdle,
     (uptr)EMI_SectorCopyToScratchpad,
     (uptr)EMI_SectorDecompress,
     (uptr)EMI_SectorUploadImage,
     (uptr)EMI_VABUploadBody,
     (uptr)EMI_DoNothing,
     }
};

/* D_80149C78 */
const u8 g_UIIconClutColumns[UI_ICON_CLUT_COLUMN_BYTES] = {
    0x08, 0x09, 0x08, 0x09, 0x08, 0x08, 0x08, 0x08, 0x08, 0x09, 0x09, 0x09,
    0x08, 0x08, 0x09, 0x09, 0x08, 0x09, 0x09, 0x09, 0x09, 0x00, 0x00, 0x00,
};
