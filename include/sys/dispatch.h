#ifndef SYS_DISPATCH_H
#define SYS_DISPATCH_H

#include "sys/task.h"

/* Run the handler that the byte `member` of a task record (mode, step, sub_step or variant) selects. */
#define SYS_DISPATCH_TASK(handlers, member, work)                                     \
    PORT(if ((handlers)[((u8*)(work))[DECOMP_OFFSETOF(TaskBytes, member)]] != NULL))( \
        handlers)[((u8*)(work))[DECOMP_OFFSETOF(TaskBytes, member)]]()

/* Run the handler a byte value selects out of a callback table. The index keeps
 * its own type: a signed scenario mode byte loads with lb, an unsigned step
 * byte with lbu. Native builds skip a NULL handler instead of calling through
 * address 0 (retail leaves reserved steps empty). */
#define SYS_DISPATCH_BYTE(handlers, byte) PORT(if ((handlers)[(byte)] != NULL))(handlers)[(byte)]()

#endif
