#ifndef SYS_INTR_H
#define SYS_INTR_H

#include "types.h"
#include "common/callback.h"

/* The libetc interrupt dispatch table behind D_80185690. */
typedef struct IntrDispatch {
    u32 reserved_00;
    s32 (*dma_callback)(s32 index, Callback func);     /* 0x04: DMACallback */
    s32 (*interrupt_callback)(s32 irq, Callback func); /* 0x08: InterruptCallback */
    s32 (*reset_callback)(void);                       /* 0x0C: ResetCallback */
    s32 (*stop_callback)(void);                        /* 0x10: StopCallback */
    s32 (*vsync_callback)(Callback func);              /* 0x14: VSyncCallback */
} IntrDispatch;

ASSERT_OFFSET(IntrDispatch, reserved_00, 0x00);
ASSERT_PSX_OFFSET(IntrDispatch, dma_callback, 0x04);
ASSERT_PSX_OFFSET(IntrDispatch, interrupt_callback, 0x08);
ASSERT_PSX_OFFSET(IntrDispatch, reset_callback, 0x0C);
ASSERT_PSX_OFFSET(IntrDispatch, stop_callback, 0x10);
ASSERT_PSX_OFFSET(IntrDispatch, vsync_callback, 0x14);
ASSERT_PSX_SIZE(IntrDispatch, 0x18);

#endif
