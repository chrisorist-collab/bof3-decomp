#ifndef COMMON_CALLBACK_H
#define COMMON_CALLBACK_H

#include "types.h"

/* Callback is the plain void(void) entry used by dispatch tables and engine registrations. */
typedef void (*Callback)(void);
typedef void (*SceneActorCallback)(void* entity, void* scene_flags);
typedef void (*ActorModeCallback)(void* actor);
ASSERT_PSX_SIZE(Callback, 4);
ASSERT_PSX_SIZE(ActorModeCallback, 4);

/* Fixed-size callback dispatch tables copied onto the stack by retail handlers. */
typedef struct StepHandlers3 {
    Callback steps[3];
} StepHandlers3;

ASSERT_PSX_SIZE(StepHandlers3, 0x0C);

typedef struct StepHandlers4 {
    Callback steps[4];
} StepHandlers4;

ASSERT_PSX_SIZE(StepHandlers4, 0x10);

typedef struct StepHandlers5 {
    Callback steps[5];
} StepHandlers5;

ASSERT_PSX_SIZE(StepHandlers5, 0x14);

typedef struct StepHandlers6 {
    Callback steps[6];
} StepHandlers6;

ASSERT_PSX_SIZE(StepHandlers6, 0x18);

typedef struct StepHandlers7 {
    Callback steps[7];
} StepHandlers7;

ASSERT_PSX_SIZE(StepHandlers7, 0x1C);

typedef struct StepHandlers8 {
    Callback steps[8];
} StepHandlers8;

ASSERT_PSX_SIZE(StepHandlers8, 0x20);

typedef struct StepHandlers9 {
    Callback steps[9];
} StepHandlers9;

ASSERT_PSX_SIZE(StepHandlers9, 0x24);

typedef struct StepHandlers10 {
    Callback steps[10];
} StepHandlers10;

ASSERT_PSX_SIZE(StepHandlers10, 0x28);

typedef struct StepHandlers11 {
    Callback steps[11];
} StepHandlers11;

ASSERT_PSX_SIZE(StepHandlers11, 0x2C);

typedef struct StepHandlers12 {
    Callback steps[12];
} StepHandlers12;

ASSERT_PSX_SIZE(StepHandlers12, 0x30);

typedef struct StepHandlers16 {
    Callback steps[16];
} StepHandlers16;

ASSERT_PSX_SIZE(StepHandlers16, 0x40);

typedef struct StepHandlers19 {
    Callback steps[19];
} StepHandlers19;

ASSERT_PSX_SIZE(StepHandlers19, 0x4C);

typedef struct StepHandlers110 {
    Callback steps[110];
} StepHandlers110;

ASSERT_PSX_SIZE(StepHandlers110, 0x1B8);

typedef struct ModeHandlers3 {
    Callback modes[3];
} ModeHandlers3;

ASSERT_PSX_SIZE(ModeHandlers3, 0x0C);

typedef struct ModeHandlers4 {
    Callback modes[4];
} ModeHandlers4;

ASSERT_PSX_SIZE(ModeHandlers4, 0x10);

typedef struct ModeHandlers5 {
    Callback modes[5];
} ModeHandlers5;

ASSERT_PSX_SIZE(ModeHandlers5, 0x14);

typedef struct ModeHandlers6 {
    Callback modes[6];
} ModeHandlers6;

ASSERT_PSX_SIZE(ModeHandlers6, 0x18);

typedef struct ModeHandlers8 {
    Callback modes[8];
} ModeHandlers8;

ASSERT_PSX_SIZE(ModeHandlers8, 0x20);

typedef struct ModeHandlers10 {
    Callback modes[10];
} ModeHandlers10;

ASSERT_PSX_SIZE(ModeHandlers10, 0x28);

typedef struct CallbackHandlers9 {
    Callback handlers[9];
} CallbackHandlers9;

ASSERT_PSX_SIZE(CallbackHandlers9, 0x24);

typedef struct CallbackHandlers21 {
    Callback handlers[21];
} CallbackHandlers21;

ASSERT_PSX_SIZE(CallbackHandlers21, 0x54);

#endif
