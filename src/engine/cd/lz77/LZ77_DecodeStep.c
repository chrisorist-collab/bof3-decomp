#include "engine/slus/slus.h"

/* Hand-written assembly: `$t0`/`$t3` stay live across calls, `$ra` is parked in `$s6`, `$s0`-`$s7` are saved in the context and `jr $t4` dispatches through an absolute resume table; C89 cannot express them. */
#if USE_ASM
INCLUDE_ASM(LZ77_DecodeStep);
#else
/* C model, run by tools/tests/test_lz77_model.py. In: the context g_LZ77DecodeContext and the scratchpad window [src, limit). Out: the decoded bytes at ctx->dest, 0 when the window ran out with the resume state saved in the context, 15 at the 0xFF control byte; `$s0`-`$s7` are saved and restored through the context. */
/* Resume states; the original stores state * 4 as a byte offset into the absolute case-address table at 0x801640C0. */
typedef enum Lz77DecoderState {
    LZ77_DECODER_MAIN           = 0,  /* read a fresh control byte */
    LZ77_DECODER_MATCH_OFFSET   = 4,  /* control byte saved; distance byte pending */
    LZ77_DECODER_LITERAL_TAIL   = 8,  /* literal run cut short by the window end */
    LZ77_DECODER_MATCH_LENGTH   = 12, /* long match; length byte pending */
    LZ77_DECODER_LITERAL_LENGTH = 16  /* 16-byte literal; length byte pending */
} Lz77DecoderState;

/* Copy kernel: copies count bytes forward and returns the advanced destination. */

/* func_80164064 */
s32 LZ77_DecodeStep(void) {
    EMIDecodeContext* ctx;
    u8*               dest;
    u8*               src;
    u8*               limit;
    u8*               match;
    u32               ctrl;
    u32               len;

    ctx   = g_LZ77DecodeContext;
    dest  = PSX_UNPACK_ADDR(u8, ctx->dest);
    src   = PSX_UNPACK_ADDR(u8, ctx->src);
    limit = PSX_UNPACK_ADDR(u8, ctx->limit);

    switch (ctx->state) {
        case LZ77_DECODER_MATCH_OFFSET:
            src  = SP_PTR(u8, 0);
            ctrl = ctx->pending;
            goto match_offset; /* resume with the saved control byte */
        case LZ77_DECODER_LITERAL_TAIL:
            /* The remainder of a literal run: retail copies it straight from the refilled window without re-checking the limit. */
            src  = SP_PTR(u8, 0);
            len  = ctx->pending;
            dest = LZ77_CopyBytes(dest, src, len);
            src += len;
            ctx->state = LZ77_DECODER_MAIN;
            goto window_check;
        case LZ77_DECODER_MATCH_LENGTH:
            src   = SP_PTR(u8, 0);
            match = PSX_UNPACK_ADDR(u8, ctx->src);
            len   = 15 + *src++;
            goto copy_match; /* resume with the long match length */
        case LZ77_DECODER_LITERAL_LENGTH:
            src = SP_PTR(u8, 0);
            len = 16 + *src++;
            goto literal_run;
        default:
            break;
    }

main_loop:
    ctrl = *src++;
    if ((ctrl & LZ77_CONTROL_LITERAL_FLAG) != 0) {
        if (ctrl == LZ77_CONTROL_END) {
            ctx->dest  = PSX_PACK_ADDR(dest);
            ctx->state = LZ77_DECODER_MAIN;
            return 15;
        }

        len = 0x20 - (ctrl & LZ77_CONTROL_LITERAL_LENGTH_MASK);
        if (len == 16) {
            if (src == limit) {
                ctx->dest  = PSX_PACK_ADDR(dest);
                ctx->state = LZ77_DECODER_LITERAL_LENGTH;
                return 0;
            }
            len += *src++;
        }
        goto literal_run;
    }

    if (src == limit) {
        ctx->pending = ctrl;
        ctx->dest    = PSX_PACK_ADDR(dest);
        ctx->state   = LZ77_DECODER_MATCH_OFFSET;
        return 0;
    }

match_offset:
    match = dest - (0x800 - (((ctrl & LZ77_CONTROL_MATCH_DISTANCE_MASK) << 3) | *src++));
    len   = ctrl & LZ77_CONTROL_MATCH_LENGTH_MASK;
    if (len == 15) {
        if (src == limit) {
            ctx->src   = PSX_PACK_ADDR(match);
            ctx->dest  = PSX_PACK_ADDR(dest);
            ctx->state = LZ77_DECODER_MATCH_LENGTH;
            return 0;
        }
        len += *src++;
    }

copy_match:
    dest = LZ77_CopyBytes(dest, match, len + 3);
    goto window_check;

literal_run:
    if (len > (u32)(limit - src)) {
        ctx->pending = len - (u32)(limit - src);
        len          = (u32)(limit - src);
        if (src != limit) {
            dest = LZ77_CopyBytes(dest, src, len);
        }
        ctx->dest  = PSX_PACK_ADDR(dest);
        ctx->state = LZ77_DECODER_LITERAL_TAIL;
        return 0;
    }

    dest = LZ77_CopyBytes(dest, src, len);
    src += len;
    ctx->state = LZ77_DECODER_MAIN; /* the original clears the state here, mid-loop */

window_check:
    if (src != limit) {
        goto main_loop;
    }

    ctx->dest  = PSX_PACK_ADDR(dest);
    ctx->state = LZ77_DECODER_MAIN;
    ctx->src   = PSX_PACK_ADDR(SP_PTR(u8, 0));
    return 0;
}
#endif
