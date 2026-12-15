#ifndef PLATFORM_EMI_H
#define PLATFORM_EMI_H

#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"

/*
 * Native 64-bit SE bank loading seam for EMI_LoadSE.
 *
 * Retail PS1 writes the 32-bit guest address of g_EmiBanks[bank].se_records
 * into g_EmiStream.load_arg and copies each 2048-byte sector through
 * EMI_SectorCopy(). On 64-bit hosts se_records holds an unpacked host/arena
 * PsxAddress that may lie outside the 32-bit guest arena, so native builds
 * read sectors directly into the unpacked destination buffer.
 *
 * Under MATCHING=1 these seams expand to retail code so EMI_LoadSE compiles
 * byte-identically to retail PS1.
 */
#if MATCHING

  #define Psx_EmiLoadSEOrContinue(se_dest, step, bytes_left, ring_slot, get_sector) ((void)0)
  #define Psx_EmiLoadSESetArg(load_arg, se_records)                                 ((load_arg) = (u32)(se_records))

#else

  #define PSX_EMI_SECTOR_BYTES 0x800u
  #define PSX_EMI_SECTOR_WORDS 0x200u

PORT_HELPER static inline void Psx_EmiLoadSE(u8* se_dest, u32* step, volatile u32* bytes_left, void* ring_slot,
                                             int (*get_sector)(void*, int)) {
    u8* dest          = se_dest + (*step * PSX_EMI_SECTOR_BYTES);
    u32 transfer_size = *bytes_left;

    if (transfer_size > PSX_EMI_SECTOR_BYTES) {
        *bytes_left = transfer_size - PSX_EMI_SECTOR_BYTES;
        get_sector(dest, (int)PSX_EMI_SECTOR_WORDS);
    } else {
        u32 transfer_words = (transfer_size + 3u) >> 2;

        get_sector(dest, (int)transfer_words);
        if (transfer_words != PSX_EMI_SECTOR_WORDS) {
            get_sector(ring_slot, (int)(PSX_EMI_SECTOR_WORDS - transfer_words));
        }
        *bytes_left = 0;
    }
    *step += 1;
}

  #define Psx_EmiLoadSEOrContinue(se_dest, step, bytes_left, ring_slot, get_sector)  \
      do {                                                                           \
          Psx_EmiLoadSE((se_dest), (step), (bytes_left), (ring_slot), (get_sector)); \
          return;                                                                    \
      } while (0)
  #define Psx_EmiLoadSESetArg(load_arg, se_records) ((void)(load_arg), (void)(se_records))

#endif

#endif
