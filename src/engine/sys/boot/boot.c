/* The boot: the main loop, the hardware and display init, the threads and the exception screen. */
#include "engine/slus/slus.h"
#include "hooks/runtime.h"
#include "hooks/online.h"
#include "slus/exports.h"

#define EXCEPTION_REG_COUNT         40
#define EXCEPTION_SYSTEM_WORD_COUNT 6

/* Guest stack addresses stored in the executable header and scheduler. */
#define SYS_LOGO_STACK              0x801FF000
#define SYS_THREAD_STACK_BASE       0x801FF400
#define SYS_THREAD_STACK_SIZE       0x200

static void SYS_UpdateKeyState(void);

static void SYS_ThreadRun(void);

static void SYS_ThreadStopAll(void);

static void SYS_ThreadInit(void);

static void SYS_ThreadClose(s32 thread_index);

static void SYS_StartLogo(void);

static void SYS_ShowException(void);

static void SYS_ResetDisplayFrame(struct GfxFrame* frame);

static void SYS_PrepareFrame(void);

static void SYS_LinkOT(void);

static void SYS_InitRuntime(void);

static void SYS_InitHardware(void);

static void SYS_InitDisplay(void);

static void SYS_InitCard(void);

static void SYS_CaptureDrawTime(void);

/* Initializes the game runtime, then runs the permanent frame loop, including the guarded EMI service/reset path. */
/* func_8014AAC8 */
MATCH void SYS_Main(void) {
    GfxFrame* work;
#ifdef BOF3_GODOT_ONLINE
    int present;
#endif

    __main();
    g_SysHardwareInitialized = 0;
    SYS_InitRuntime();
    SYS_StartLogo();
    DrawSyncCallback(SYS_CaptureDrawTime);
    SYS_ThreadRegister(0, SYS_StartFrontend);

    for (;;) {
        HOOK_RESUME_SITE(HOOK_RESUME_MAIN_LOOP);
        VSync(2);
        rand();
#ifdef BOF3_GODOT_ONLINE
        /* The game thread can be waiting for an authoritative replay frame
         * or local EMI. Its ordering table is then empty; submitting it would
         * clear the back buffer and expose black on the following swap.
         * Hold the last complete display and reuse the same build buffer. */
        present = !HOOK_ONLINE_HOLD_PRESENTATION();
        if (present) {
#endif
        PutDispEnv(&g_GfxCurrentBuffer->disp);
        PutDrawEnv(&g_GfxCurrentBuffer->draw);
#ifdef BOF3_GODOT_ONLINE
        }
#endif
        GFX_PaletteUpload();
        GFX_UpdateTransferQueue();
#ifdef BOF3_GODOT_ONLINE
        if (present)
#endif
        DrawOTag(g_GfxCurrentBuffer->ot + 7);
        SYS_UpdateKeyState();
        SND_VoiceUpdateStatus();

#ifdef BOF3_GODOT_ONLINE
        if (present)
#endif
        g_GfxBufferIndex ^= 1;
        work               = &g_GfxBuffers[g_GfxBufferIndex];
        g_GfxCurrentBuffer = work;
        ClearOTagR(work->ot, GFX_LAYER_COUNT);
        SYS_PrepareFrame();

        if (SEAM_EXPR((g_PadStates[0].held & (PADselect | PADstart)) == (PADselect | PADstart),
                      HOOK_ONLINE_RESET() || (g_PadStates[0].held & (PADselect | PADstart)) == (PADselect | PADstart))) {
            if (SEAM_EXPR(g_SysResetHoldFrames == 60, HOOK_ONLINE_RESET() || g_SysResetHoldFrames == 60)) {
                if (EMI_IsReady() != 0) {
                    g_SysResetHoldFrames = 0;
                    SND_Exit();
                    SYS_ThreadStopAll();
                    SYS_ThreadRegister(0, SYS_StartFrontend);
                }
            } else {
                g_SysResetHoldFrames++;
            }
        } else {
            g_SysResetHoldFrames = 0;
        }

        SYS_ThreadRun();
        EMI_Update();
        g_SysLastVSync = VSync(1);
        DrawSync(0);
        SYS_LinkOT();
        g_FrameCount++;
        HOOK_FRAME_BOUNDARY();
    }
}

/* Initializes the runtime work buffers and subsystem state used by the executable's boot loop. */
/* func_8014ACA0 */
MATCH static void SYS_InitRuntime(void) {
    GfxFrame* work;

    SYS_InitHardware();
    SYS_InitDisplay();
    work = g_GfxBuffers;
    SYS_ResetDisplayFrame(work);
    SYS_ResetDisplayFrame(work + 1);
    SYS_ThreadInit();
    g_GfxBufferIndex   = 0;
    g_GfxCurrentBuffer = work;
    GFX_ClearRect(0, 0, GFX_VRAM_WIDTH, GFX_VRAM_HEIGHT);
    DrawSync(0);
    SetDispMask(1);
    SYS_PrepareFrame();
}

/* Initializes the post-logo disc/event path and hands control to the first boot-side callback chain. */
/* func_8014AD28 */
MATCH static void SYS_InitHardware(void) {
    ResetCallback();
    EMI_Init();

    if (g_SysHardwareInitialized == 0) {
        VSync(0);
        ResetGraph(0);
        SetVideoMode(MODE_NTSC);
        g_SysHardwareInitialized = 1;
        EnterCriticalSection();
        EnableEvent(OpenEvent(HwCPU, EvSpTRAP, EvMdINTR, (s32 (*)())SYS_ShowException));
        ExitCriticalSection();
    } else {
        VSync(0);
        ResetGraph(3);
    }

    InitGeom();
    SetGeomScreen(1000);
    SetGeomOffset(SCREEN_HALF_WIDTH, SCREEN_HALF_HEIGHT);
    PadInit(0);
    SYS_InitCard();
    ChangeClearPAD(0);
}

/* Initializes both display/draw environment pairs used by the boot-side double buffer. */
/* func_8014AE08 */
MATCH static void SYS_InitDisplay(void) {
    DRAWENV* draw;

    draw = &g_GfxBuffers[0].draw;
    SetDefDrawEnv(draw, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    SetDefDispEnv(&g_GfxBuffers[0].disp, 0, SCREEN_HEIGHT, SCREEN_WIDTH, SCREEN_HEIGHT);
    SetDefDrawEnv(&g_GfxBuffers[1].draw, 0, SCREEN_HEIGHT, SCREEN_WIDTH, SCREEN_HEIGHT);
    SetDefDispEnv(&g_GfxBuffers[1].disp, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
}

/* Clears one frame's ordering table and arms its draw environment to clear the background to black. */
/* func_8014AE9C */
MATCH static void SYS_ResetDisplayFrame(struct GfxFrame* frame) {
    DRAWENV* draw;

    ClearOTagR(frame->ot, GFX_LAYER_COUNT);
    draw       = &frame->draw;
    draw->isbg = 1;
    setRGB0(draw, 0, 0, 0);
}

/* Loads and transfers control to LOGO.EXE, then restores the boot rendering path after the loaded executable returns. */
/* func_8014AEE0 */
MATCH static void SYS_StartLogo(void) {
    OT_TYPE* ordering_table;
    u32*     stack_addr;

    if (HOOK_LOGO_MOVIE() == 0) {
        SYS_LoadExe(g_LogoExePath);

        stack_addr               = &g_LogoHeader.exec.s_addr;
        *stack_addr              = SYS_LOGO_STACK;
        g_LogoHeader.exec.s_size = 0;

        StopCallback();
        PadStop();
        StopCARD();
        EnterCriticalSection();
        Exec(&g_LogoHeader.exec, 0, 0);
        ExitCriticalSection();
    }
    SYS_InitHardware();

    ordering_table = g_GfxBuffers[0].ot;
    ClearOTag(ordering_table, GFX_LAYER_COUNT);
    DrawOTag(ordering_table);
    ordering_table = g_GfxBuffers[1].ot;
    ClearOTag(ordering_table, GFX_LAYER_COUNT);
    DrawOTag(ordering_table);

    GFX_ClearRect(0, 0, GFX_VRAM_WIDTH, GFX_VRAM_HEIGHT);
    DrawSync(0);
    SetDispMask(1);
}

/* Publishes the PadRead(0) result into the two pad state records, keeping the previous value and the newly pressed bits. */
/* func_8014AFC0 */
MATCH static void SYS_UpdateKeyState(void) {
    /* FAKE: pins three live values to the retail v0/v1/a1 homes. */
    FAKE_REG(u32, pad, "v0");
    FAKE_REG(u32, high, "v1");
    u16 old_first;
    FAKE_REG(u16, old_second, "a1");
    /* FAKE: the volatile first record keeps the retail access order. */
    volatile u16* first;
    u16*          second;

    pad   = PadRead(0);
    first = &g_PadStates[0].previous;
    /* FAKE: keeps the record base in one register. */
    FAKE_OPAQUE(first);
    old_first = first[-1];
    first[-1] = pad;
    second    = &g_PadStates[1].previous;
    /* FAKE: keeps the record base in one register. */
    FAKE_OPAQUE(second);
    old_second = second[-1];
    high       = pad >> 16;
    second[-1] = high;
    first[0]   = old_first;
    first[1]   = (pad & (pad ^ old_first));
    second[0]  = old_second;
    second[1]  = (high & (high ^ old_second));
}

/* Rebuilds the active boot-frame ordering-table and packet-pointer tables, then restores the two fixed packet arena bounds. */
/* func_8014B020 */
MATCH static void SYS_PrepareFrame(void) {
    u8*       packet;
    OT_TYPE** ordering;
    u8        buffer_index;
    s32       index;

    index           = 0;
    ordering        = g_GfxOTHeads;
    buffer_index    = g_GfxBufferIndex;
    packet          = (u8*)g_GfxLayerLinks;
    g_GfxPrimCursor = MEM_PTR(u8, PSX_ARENA_GFX_PRIM) + ((buffer_index * 9) << 12);
    /* The paired no-op increments keep the counter live across the store; a plain while strength-reduces to a countdown and loses the retail shape. */
    while (index < 8) {
        FAKE(index++; index--);
        *ordering = (OT_TYPE*)((buffer_index * GFX_LAYER_COUNT * sizeof(OT_TYPE)) + (uptr)packet);
        ordering++;
        index++;
        packet += sizeof(OT_TYPE);
    }

    index        = 0;
    buffer_index = g_GfxBufferIndex;
    do {
        g_AreaCellPacketLists[index][buffer_index + 4].head = NULL;
        g_AreaCellPacketLists[index][buffer_index + 4].tail = (P_TAG*)&g_AreaCellPacketLists[index][buffer_index + 4];
        index++;
    } while (index < 56);

    g_SysSectorBuffer = AREA_WORK_AS(void);
    g_GfxUploadCursor = MEM_PTR(u8, AREA_CODE_BASE);
}

/* Links the active frame's eight ordering-table heads to their packet chains with the PsyQ AddPrims helper. */
/* func_8014B0F0 */
MATCH static void SYS_LinkOT(void) {
    s32       index;
    OT_TYPE** ordering_table;
    u8*       packet;
    s32       work_offset;

    index          = 0;
    ordering_table = g_GfxOTHeads;
    packet         = (u8*)g_GfxLayerLinks;
    work_offset    = DECOMP_OFFSETOF(GfxFrame, ot);
    do {
        AddPrims((OT_TYPE*)((u8*)g_GfxCurrentBuffer + work_offset),
                 (void*)((g_GfxBufferIndex * GFX_LAYER_COUNT * sizeof(OT_TYPE)) + (uptr)packet), *ordering_table);
        ordering_table++;
        index++;
        packet += sizeof(OT_TYPE);
        work_offset += sizeof(OT_TYPE);
    } while (index < 8);
}

/* Captures the current vertical-blank counter for the boot frame. */
/* func_8014B17C */
MATCH static void SYS_CaptureDrawTime(void) {
    g_SysDrawTime = VSync(1);
}

/* Opens and enables the boot-side event set used after the logo path hands back to the disc/runtime layer. */
/* func_8014B1A4 */
MATCH static void SYS_InitCard(void) {
    EnterCriticalSection();
    g_SysCardSoftwareIoEvent      = OpenEvent(SwCARD, EvSpIOE, EvMdNOINTR, NULL);
    g_SysCardSoftwareTimeoutEvent = OpenEvent(SwCARD, EvSpTIMOUT, EvMdNOINTR, NULL);
    g_SysCardSoftwareNewEvent     = OpenEvent(SwCARD, EvSpNEW, EvMdNOINTR, NULL);
    g_SysCardSoftwareErrorEvent   = OpenEvent(SwCARD, EvSpERROR, EvMdNOINTR, NULL);
    g_SysCardHardwareIoEvent      = OpenEvent(HwCARD, EvSpIOE, EvMdNOINTR, NULL);
    g_SysCardHardwareTimeoutEvent = OpenEvent(HwCARD, EvSpTIMOUT, EvMdNOINTR, NULL);
    g_SysCardHardwareErrorEvent   = OpenEvent(HwCARD, EvSpERROR, EvMdNOINTR, NULL);
    ExitCriticalSection();
    EnableEvent(g_SysCardSoftwareIoEvent);
    EnableEvent(g_SysCardSoftwareTimeoutEvent);
    EnableEvent(g_SysCardSoftwareNewEvent);
    EnableEvent(g_SysCardSoftwareErrorEvent);
    EnableEvent(g_SysCardHardwareIoEvent);
    EnableEvent(g_SysCardHardwareTimeoutEvent);
    EnableEvent(g_SysCardHardwareErrorEvent);
    InitCARD(1);
    StartCARD();
    _bu_init();
    ChangeClearPAD(0);
}

/* Closes every non-empty thread. */
/* func_8014B33C */
MATCH static void SYS_ThreadStopAll(void) {
    Thread*          thread_end;
    volatile Thread* next_thread;
    s32              thread_index;

    thread_index       = 0;
    g_SysCurrentThread = g_SysThreads;
    thread_end         = g_SysThreads + SYS_THREAD_COUNT;

    do {
        if (g_SysCurrentThread->state != SYS_THREAD_EMPTY) {
            SYS_ThreadClose(thread_index & BYTE_MASK);
        }

        next_thread        = g_SysCurrentThread + 1;
        g_SysCurrentThread = (Thread*)next_thread;
    } while ((thread_index += 1, next_thread < thread_end));
}

/* PS1 kernel TCB layout copied from the exception frame (0xC0 bytes). */
typedef struct ExceptionContext {
    u32 status;
    u32 mode;
    u32 regs[EXCEPTION_REG_COUNT];
    u32 system[EXCEPTION_SYSTEM_WORD_COUNT];
} ExceptionContext;

/* Displays the boot exception register dump and loops forever updating the double-buffered debug screen. */
/* func_8014B3C4 */
MATCH static void SYS_ShowException(void) {
    u32*             exception_frame;
    ExceptionContext saved_context;
    u32              exception_code;
    u32*             exception_pc;
    u32              i;
    s16              y;
    u8               x_value;
    s16              x_label;

    exception_frame = **(u32***)KERNEL_RAM(0x08);
    saved_context   = *(ExceptionContext*)exception_frame;

    exception_code = exception_frame[0x26];
    exception_pc   = MEM_PTR(u32, exception_frame[0x22]);

    ExitCriticalSection();

    while (1) {
        VSync(2);
        x_label = 0x14;
        y       = 60;
        x_value = 0x3C;

        PutDispEnv(&g_GfxCurrentBuffer->disp);
        PutDrawEnv(&g_GfxCurrentBuffer->draw);
        DrawOTag(g_GfxCurrentBuffer->ot + 7);

        g_GfxBufferIndex   = g_GfxBufferIndex ^ 0x1;
        g_GfxCurrentBuffer = &g_GfxBuffers[g_GfxBufferIndex];

        ClearOTagR(g_GfxCurrentBuffer->ot, GFX_LAYER_COUNT);
        SYS_PrepareFrame();

        for (i = 0; i < 18; i++) {
            UI_TextDrawGlyphString(x_label, y, UI_TEXT_NORMAL, (void*)g_ExceptionNames[i]);
            TEXT_Format(g_UITextFormatBuffer, g_ExceptionHexFormat, saved_context.regs[i]);
            UI_TextDrawGlyphString(x_value, y, UI_TEXT_NORMAL, (void*)g_UITextFormatBuffer);
            y += 8;
        }

        x_label = 0xA0;
        y       = 60;
        x_value = 0xC8;

        for (i = 18; i < 37; i++) {
            UI_TextDrawGlyphString(x_label, y, UI_TEXT_NORMAL, (void*)g_ExceptionNames[i]);
            TEXT_Format(g_UITextFormatBuffer, g_ExceptionHexFormat, saved_context.regs[i]);
            UI_TextDrawGlyphString(x_value, y, UI_TEXT_NORMAL, (void*)g_UITextFormatBuffer);
            y += 8;
        }

        UI_TextDrawGlyphString(20, 20, UI_TEXT_NORMAL, (void*)g_ExceptionTitle);
        UI_TextDrawGlyphString(100, 20, UI_TEXT_HIGHLIGHT,
                               *(void* const*)((u8*)g_ExceptionCauseNames + (exception_code & CAUSE_EXCMASK)));

        TEXT_Format(g_UITextFormatBuffer, g_ExceptionHexFormat, exception_pc);
        UI_TextDrawGlyphString(70, 36, UI_TEXT_ACCENT, (void*)g_UITextFormatBuffer);
        TEXT_Format(g_UITextFormatBuffer, g_ExceptionHexFormat, exception_pc[0]);
        UI_TextDrawGlyphString(142, 36, UI_TEXT_CAUTION, (void*)g_UITextFormatBuffer);

        DrawSync(0);
        SYS_LinkOT();
        g_FrameCount += 1;
    }
}

/* The kernel's low-memory block starts at 0x100: its exception handler (the stub that ends _patch_gte) reads the +0x08 pointer from it, and the word at +0x10 is the base of a run of 0xC0-byte work blocks. */

/* Seeds the four scheduler threads: each starts empty with work block i + 1 of the kernel run at +0x0C (its +0x94 word pinned to 0x40000404) and the thread stack 0x801FF400 + 0x200 * (i + 1) at +0x10. */
/* func_8014B6B4 */
MATCH static void SYS_ThreadInit(void) {
    s32 i;
    s32 block_offset;
    u8* kernel;

    kernel = KERNEL_RAM(0u);
    for (i = 0; i < SYS_THREAD_COUNT; i++) {
        g_SysThreads[i].state                = SYS_THREAD_EMPTY;
        /* Product-then-bias keeps the multiply on the pre-increment counter, as retail does; a (i + 1) * 0xC0 spelling moves it onto the incremented counter. */
        block_offset                         = i * 0xC0 + 0xC0;
        g_SysThreads[i].work                 = MEM_PTR(u8, *(u32*)(kernel + 0x10) + block_offset);
        g_SysThreads[i].stack                = SYS_THREAD_STACK_BASE + (i + 1) * SYS_THREAD_STACK_SIZE;
        *(s32*)(g_SysThreads[i].work + 0x94) = 0x40000404;
    }
}

/* Initializes the current thread to the thread table, then walks all four threads once. */
/* func_8014B73C */
MATCH static void SYS_ThreadRun(void) {
    g_SysCurrentThread = g_SysThreads;
    {
        s32 idle_state = SYS_THREAD_IDLE;

        do {
            switch (g_SysCurrentThread->state) {
                case SYS_THREAD_OPEN:
                    EnterCriticalSection();
                    g_SysCurrentThread->thread_id =
                        OpenTh((s32 (*)())g_SysCurrentThread->entry, g_SysCurrentThread->stack, g_SysCurrentThread->gp);
                    ExitCriticalSection();
                    goto dispatch;

                case SYS_THREAD_YIELD:
                    if (--g_SysCurrentThread->countdown != 0) {
                        break;
                    }
                    /* fall through */

                case SYS_THREAD_SWITCH:
                dispatch:
                    g_SysCurrentThread->state = idle_state;
                    ChangeTh(g_SysCurrentThread->thread_id);
                    break;
            }

            g_SysCurrentThread++;
        } while (g_SysCurrentThread < g_SysThreads + SYS_THREAD_COUNT);
    }
}

/* Stores one entry function in the thread at thread_index and marks it open (state `2`). */
/* func_8014B854 */
MATCH void SYS_ThreadRegister(s32 thread_index, Callback callback) {
    g_SysThreads[thread_index].entry = callback;
    g_SysThreads[thread_index].state = SYS_THREAD_OPEN;
}

/* Arms the current thread with a countdown and forces one scheduler switch through thread id `0xFF000000`. */

/* func_8014B87C */
MATCH void SYS_ThreadWait(u16 countdown) {
    Thread* thread;

    thread            = g_SysCurrentThread;
    thread->countdown = countdown;
    thread->state     = SYS_THREAD_YIELD;
    ChangeTh(SYS_THREAD_FORCE_SWITCH);
}

/* Clears the current thread's state, closes the thread inside the scheduler critical section, then forces a scheduler switch away from it. */
/* func_8014B8B0 */
MATCH void SYS_ThreadExit(void) {
    g_SysCurrentThread->state = SYS_THREAD_EMPTY;
    EnterCriticalSection();
    CloseTh(g_SysCurrentThread->thread_id);
    ExitCriticalSection();
    ChangeTh(SYS_THREAD_FORCE_SWITCH);
}

/* Clears one thread and closes its OS thread inside the scheduler critical section. */
/* func_8014B900 */
MATCH static void SYS_ThreadClose(s32 thread_index) {
    g_SysThreads[thread_index].state = SYS_THREAD_EMPTY;
    EnterCriticalSection();
    CloseTh(g_SysThreads[thread_index].thread_id);
    ExitCriticalSection();
}

/* Re-arms the current thread with the entry `entry`: the thread is marked open with that entry point. */
/* func_8014B954 */
MATCH void SYS_ThreadReplace(Callback entry) {
    g_SysCurrentThread->state = SYS_THREAD_OPEN;
    g_SysCurrentThread->entry = entry;
    EnterCriticalSection();
    CloseTh(g_SysCurrentThread->thread_id);
    ExitCriticalSection();
    ChangeTh(SYS_THREAD_FORCE_SWITCH);
}

/* Sets SYS_THREAD_SUSPENDED in the state of thread thread_index, which SYS_ThreadRun then skips. */
/* func_8014B9AC */
MATCH void SYS_ThreadSuspend(s32 thread_index) {
    g_SysThreads[thread_index].state |= SYS_THREAD_SUSPENDED;
}

/* Clears SYS_THREAD_SUSPENDED in the state of thread thread_index. */
/* func_8014B9D8 */
MATCH void SYS_ThreadResume(s32 thread_index) {
    g_SysThreads[thread_index].state &= ~SYS_THREAD_SUSPENDED;
}

/* Clears the eight halfwords ending at offset 0x6E and the 16-byte run at offset 0x70 of the g_SysCurrentThread work area. */
/* func_8014BA04 */
MATCH void SYS_ClearCurrentThread(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        g_SysCurrentThread->tail.clear.halfword[i] = 0;
    }
    for (i = 0; i < 16; i++) {
        g_SysCurrentThread->tail.clear.byte[i] = 0;
    }
}

/* D_80149800 */
const char g_LogoExePath[LOGO_EXE_PATH_SIZE] = "\\LOGO\\LOGO.EXE;1\0\0\0\0";

/* Exception monitor labels and diagnostics. */
/* D_80149814 */
const char g_ExceptionStrings[EXCEPTION_STRINGS_SIZE] =
    /* 0x000 */ "EXCEPTION\0\0\0"
                /* 0x00C */ "CAUS\0\0\0\0"
                /* 0x014 */ "SR\0\0"
                /* 0x018 */ "MDLO\0\0\0\0"
                /* 0x020 */ "MDHI\0\0\0\0"
                /* 0x028 */ "EPC\0"
                /* 0x02C */ "RA\0\0"
                /* 0x030 */ "FP\0\0"
                /* 0x034 */ "SP\0\0"
                /* 0x038 */ "GP\0\0"
                /* 0x03C */ "K1\0\0"
                /* 0x040 */ "K0\0\0"
                /* 0x044 */ "T9\0\0"
                /* 0x048 */ "T8\0\0"
                /* 0x04C */ "S7\0\0"
                /* 0x050 */ "S6\0\0"
                /* 0x054 */ "S5\0\0"
                /* 0x058 */ "S4\0\0"
                /* 0x05C */ "S3\0\0"
                /* 0x060 */ "S2\0\0"
                /* 0x064 */ "S1\0\0"
                /* 0x068 */ "S0\0\0"
                /* 0x06C */ "T7\0\0"
                /* 0x070 */ "T6\0\0"
                /* 0x074 */ "T5\0\0"
                /* 0x078 */ "T4\0\0"
                /* 0x07C */ "T3\0\0"
                /* 0x080 */ "T2\0\0"
                /* 0x084 */ "T1\0\0"
                /* 0x088 */ "T0\0\0"
                /* 0x08C */ "A3\0\0"
                /* 0x090 */ "A2\0\0"
                /* 0x094 */ "A1\0\0"
                /* 0x098 */ "A0\0\0"
                /* 0x09C */ "V1\0\0"
                /* 0x0A0 */ "V0\0\0"
                /* 0x0A4 */ "AT\0\0"
                /* 0x0A8 */ "ZERO\0\0\0\0"
                /* 0x0B0 */ "ARITHMETIC OVERFLOW\0"
                /* 0x0C4 */ "COPROCESSOR UNSABLE\0"
                /* 0x0D8 */ "RESERVED INSTRUCTION\0\0\0\0"
                /* 0x0F0 */ "BREAK INSTRUCTION\0\0\0"
                /* 0x104 */ "SYSCALL\0"
                /* 0x10C */ "BUS ERROR ON DATA\0\0\0"
                /* 0x120 */ "BUS ERROR ON INSTRUCTION\0\0\0\0"
                /* 0x13C */ "ADDRESS ERROR ON STORE\0\0"
                /* 0x154 */ "ADDRESS ERROR ON LOAD\0\0\0"
                /* 0x16C */ "\0\0\0\0"
                /* 0x170 */ "INTERRRUPT\0";

/* D_80149990 */
const char g_ExceptionHexFormat[EXCEPTION_HEX_FORMAT_BYTES] = "%08X\0\0\0";
