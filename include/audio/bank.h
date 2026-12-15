#ifndef AUDIO_BANK_H
#define AUDIO_BANK_H

#include "platform/mem.h"
#include "platform/types.h"

#define EMI_BANK_RECORD_SIZE 0x14

/* One audio bank record of the main executable's EMI loader (seven records at 0x8014677C). */
typedef struct EMIBank {
    u32        spu_address;     /* 0x00 SPU sound-buffer address, SsVabOpenHeadSticky argument 3 */
    u32        vab_header;      /* 0x04 VAB header address, argument 1; also the next-record link of a free record */
    PsxAddress se_records;      /* 0x08 SE table chunk (the bank's row of g_SndBankSE) */
    u32        sequence_buffer; /* 0x0C sequence package buffer */
    s16        vab_id;          /* 0x10 VAB id, argument 2 */
    u16        flags;           /* 0x12 bit 1: sequence loaded */
} EMIBank;

ASSERT_OFFSET(EMIBank, vab_header, 0x04);
ASSERT_GUEST_OFFSET(EMIBank, vab_id, 0x10);
ASSERT_GUEST_SIZE(EMIBank, EMI_BANK_RECORD_SIZE);

#endif
