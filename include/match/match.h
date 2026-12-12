#ifndef MATCH_MATCH_H
#define MATCH_MATCH_H

#include "platform/config.h"
#include "platform/types.h"
#include "platform/attributes.h"
#include "match/bss_aliases.h"

/* Status markers (`tools/checks/markers.py`): MATCH tags byte-matching C; hand asm uses `#if USE_ASM`. */
#ifndef MATCH
#define MATCH
#endif

/*
 * Pre-include declaration switches (define before the first #include when a TU needs a different qualifier):
 *   FAKE_DECL_SELF_VOLATILE                     psx/mem.h
 *   FAKE_DECL_GAME_AREA_ID_VOLATILE             slus/data.h
 *   FAKE_DECL_GRAPHICS_PALETTE_PENDING_VOLATILE slus/data.h
 *   FAKE_DECL_AREA_SCROLL_TARGET_VOLATILE       slus/data.h
 *   FAKE_DECL_AREA_SCROLL_TARGET_Y_VOLATILE     slus/data.h
 *   FAKE_DECL_GAME_REQUEST_FLAGS_VOLATILE       menu/gameui.h
 *   FAKE_DECL_BGM_TRACKS_NONCONST               audio/audio.h
 *   FAKE_DECL_START08_TIMER_VOLATILE            start_08.h
 *   FAKE_DECL_START08_PENDING_CURSOR_VOLATILE   start_08.h
 */

/* GCC 2.7.2 byte-match seam: active ONLY when MATCHING=1; inert portable C when MATCHING=0. */
#if MATCHING

/* These callers read the full return register after passing two signed words. */
#define FAKE_CALL_WORD2(fn)           ((s32 (*)(s32, s32))(fn))

/* Call fn as retail did, without its prototype: arguments get only the default promotions. */
#define FAKE_NO_PROTO(fn)             ((void (*)())(fn))

/* Barrier that constrains scheduling and reloads. */
#define FAKE_BARRIER()                __asm__ __volatile__("" : : : "memory")

/* Last-resort local allocator constraint (`reg` is a GCC MIPS register name). */
#define FAKE_REG(type, name, reg)     register type name asm(reg)

/* Retail frame bytes that no statement, struct, array, spilled argument or
 * local type explains: n unused objects of type in matching builds, inert when !MATCHING. */
#define FAKE_STACK_PADS(type, n)      type stack_pad[n]

/* Force one access through a volatile pointer without declaring a volatile object. */
#define FAKE_VOLATILE_PTR(type, expr) (volatile type*)(expr)
#define FAKE_VOLATILE(type, x)        (*FAKE_VOLATILE_PTR(type, &(x)))

/* Register-level operand constraints. */
#define FAKE_OPAQUE(x)                __asm__ __volatile__("" : "=r"(x) : "0"(x))
#define FAKE_USE(x)                   __asm__ __volatile__("" : : "r"(x))

/* Register-clobber barrier for MIPS delay-slot ordering. */
#ifdef __GNUC__
#define FAKE_CLOBBER(reg) __asm__ __volatile__("" : : : reg)
#else
#define FAKE_CLOBBER(reg)
#endif

/* An empty boundary: splits the schedule at this point without holding any statement. */
#define FAKE_ORDER_FENCE() \
    do {                   \
    } while (0)

/* Code-path seams: FAKE(x) expands only when MATCHING=1; PORT(x) expands only when MATCHING=0. */
#define FAKE(x) x
#define PORT(x)

/* The menu cue bytes of UI_MessageChoiceBob as scalars (slus.h holds their array form). */
extern s8 D_801490BA_byte __asm__("D_801490BA");
extern u8 D_801490BB_byte __asm__("D_801490BB");

/* Parameter list omitted in matching builds so GCC 2.7.2 passes narrow arguments unnarrowed. */
#define FAKE_OMIT_PROTO(params)                     ()

/* Block-scope view of a global whose retail callers redeclare it with conflicting signedness. */
#define FAKE_EXTERN_VIEW_DECL(type, sym, view_tag)  typedef type view_tag
#define FAKE_EXTERN_VIEW(type, sym, view_tag)       extern type sym
#define FAKE_VIEW_REF(sym, view_tag)                sym

/* Call a function with an extra argument in matching builds to pin a register before the call. */
#define FAKE_CALL_EXTRA_ARG(fn, ret, arg_type, arg) (((ret (*)(arg_type))(void*)(fn))(arg))
#define FAKE_CALL_WITH_EXTRA(fn, extra, args...)    FAKE_NO_PROTO(fn)(args, (extra))

#else /* !MATCHING */

#define FAKE_CALL_WORD2(fn) (fn)
#define FAKE_NO_PROTO(fn)   (fn)
#define FAKE_BARRIER()
#define FAKE_REG(type, name, reg)     type name
#define FAKE_STACK_PADS(type, n)      struct decomp_stack_pad
#define FAKE_VOLATILE_PTR(type, expr) (type*)(expr)
#define FAKE_VOLATILE(type, x)        (*(type*)&(x))
#define FAKE_OPAQUE(x)
#define FAKE_USE(x)
#define FAKE_CLOBBER(reg)
#define FAKE_ORDER_FENCE() ((void)0)
#define FAKE(x)
#define PORT(x)                 x

#define D_801490BA_byte         (g_UIMessageState.dx)
#define D_801490BB_byte         (*(u8*)&g_UIMessageState.dy)

#define FAKE_OMIT_PROTO(params) params

#define FAKE_EXTERN_VIEW_DECL(type, sym, view_tag) \
    extern type  sym;                              \
    typedef type view_tag
#define FAKE_EXTERN_VIEW(type, sym, view_tag)       typedef type view_tag
#define FAKE_VIEW_REF(sym, view_tag)                (*(view_tag*)&(sym))

#define FAKE_CALL_EXTRA_ARG(fn, ret, arg_type, arg) ((void)(arg), (fn)())
#if DECOMP_PSX_ABI
#define FAKE_CALL_WITH_EXTRA(fn, extra, args...) ((void)(extra), (fn)(args))
#else
#define FAKE_CALL_WITH_EXTRA(fn, extra, ...) ((void)(extra), (fn)(__VA_ARGS__))
#endif

#endif /* MATCHING */

/* Linker and assembly directives for matching and nonmatching PS1 builds. */
#if TARGET_PSX

/* Unmatched/hand-written assembly inclusion for C source. */
#if !defined(M2CTX)
#ifndef ASM_DIR
#error "INCLUDE_ASM needs -DASM_DIR=\"build/asm/<target>\" from the build"
#endif
#ifndef INCLUDE_ASM
#define INCLUDE_ASM(NAME)                                \
    __asm__(".section .text\n"                           \
            "    .set noat\n"                            \
            "    .set noreorder\n"                       \
            "    .include \"" ASM_DIR "/" #NAME ".s\"\n" \
            "    .set reorder\n"                         \
            "    .set at\n")
#endif
#else
#ifndef INCLUDE_ASM
#define INCLUDE_ASM(NAME)
#endif
#endif

/* Overlapping BSS alias declaration: linker binds the alias symbol to its retail address. */
#define FAKE_ALIAS_DECL(decl) extern decl

#else /* !TARGET_PSX */

#ifndef INCLUDE_ASM
#define INCLUDE_ASM(NAME)
#endif

#define FAKE_ALIAS_DECL(decl) struct decomp_alias_decl

#endif /* TARGET_PSX */

#endif /* MATCH_MATCH_H */
