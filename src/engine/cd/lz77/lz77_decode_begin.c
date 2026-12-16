#include "engine/slus/slus.h"
#include "hooks/overlay.h"

/* Retained with the non-ABI decoder, provenance not owner-confirmed. DecodeStep uses the same
 * $t0 context and $t1 scratchpad loads, including ori $t1,$t1,0. The C model compiles to 80 bytes instead of 60. */
#if USE_ASM
INCLUDE_ASM(LZ77_DecodeBegin);
#else
  #define COPY_KERNEL_ENTRY (FAKE((uptr) & D_8016432C) PORT(HOOK_COPY_KERNEL_ENTRY))

/* C model, run by tools/tests/test_lz77_model.py. In: `$a0` destination. Out: the context g_LZ77DecodeContext holds the destination, the input cursor 6 bytes into the scratchpad (past the entry prefix), the window end, the copy entry and a cleared state. */
/* func_80164028 */
void LZ77_DecodeBegin(u8* dest) {
    EMIDecodeContext* ctx;

    ctx             = g_LZ77DecodeContext;
    ctx->dest       = PSX_PACK_ADDR(dest);
    ctx->src        = PSX_PACK_ADDR(SP_PTR(u8, LZ77_HEADER_SIZE));
    ctx->limit      = PSX_PACK_ADDR(SP_PTR(u8, SCRATCH_PAD_SIZE));
    ctx->copy_entry = PSX_PACK_ADDR((u8*)COPY_KERNEL_ENTRY);
    ctx->state      = 0;
    ctx->unk_0C     = 0;
}
#endif
