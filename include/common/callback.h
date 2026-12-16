#ifndef COMMON_CALLBACK_H
#define COMMON_CALLBACK_H

#include "types.h"

/* Callback is the plain void(void) entry used by dispatch tables and engine registrations. */
typedef void (*Callback)(void);

#define STEPS_DISPATCH_3_COUNT     3
#define STEPS_DISPATCH_4_COUNT     4
#define STEPS_DISPATCH_5_COUNT     5
#define STEPS_DISPATCH_6_COUNT     6
#define STEPS_DISPATCH_7_COUNT     7
#define STEPS_DISPATCH_8_COUNT     8
#define STEPS_DISPATCH_9_COUNT     9
#define STEPS_DISPATCH_10_COUNT    10
#define STEPS_DISPATCH_11_COUNT    11
#define STEPS_DISPATCH_12_COUNT    12
#define STEPS_DISPATCH_16_COUNT    16
#define STEPS_DISPATCH_19_COUNT    19
#define STEPS_DISPATCH_110_COUNT   110
#define MODES_DISPATCH_3_COUNT     3
#define MODES_DISPATCH_4_COUNT     4
#define MODES_DISPATCH_5_COUNT     5
#define MODES_DISPATCH_6_COUNT     6
#define MODES_DISPATCH_8_COUNT     8
#define MODES_DISPATCH_10_COUNT    10
#define HANDLERS_DISPATCH_9_COUNT  9
#define HANDLERS_DISPATCH_21_COUNT 21
typedef void (*SceneActorCallback)(void* entity, void* scene_flags);
typedef void (*ActorModeCallback)(void* actor);
ASSERT_PSX_SIZE(Callback, 4);
ASSERT_PSX_SIZE(ActorModeCallback, 4);

/* Fixed-size callback dispatch tables copied onto the stack by retail handlers. */
typedef struct StepHandlers3 {
    Callback steps[STEPS_DISPATCH_3_COUNT];
} StepHandlers3;

ASSERT_PSX_SIZE(StepHandlers3, 0x0C);

typedef struct StepHandlers4 {
    Callback steps[STEPS_DISPATCH_4_COUNT];
} StepHandlers4;

ASSERT_PSX_SIZE(StepHandlers4, 0x10);

typedef struct StepHandlers5 {
    Callback steps[STEPS_DISPATCH_5_COUNT];
} StepHandlers5;

ASSERT_PSX_SIZE(StepHandlers5, 0x14);

typedef struct StepHandlers6 {
    Callback steps[STEPS_DISPATCH_6_COUNT];
} StepHandlers6;

ASSERT_PSX_SIZE(StepHandlers6, 0x18);

typedef struct StepHandlers7 {
    Callback steps[STEPS_DISPATCH_7_COUNT];
} StepHandlers7;

ASSERT_PSX_SIZE(StepHandlers7, 0x1C);

typedef struct StepHandlers8 {
    Callback steps[STEPS_DISPATCH_8_COUNT];
} StepHandlers8;

ASSERT_PSX_SIZE(StepHandlers8, 0x20);

typedef struct StepHandlers9 {
    Callback steps[STEPS_DISPATCH_9_COUNT];
} StepHandlers9;

ASSERT_PSX_SIZE(StepHandlers9, 0x24);

typedef struct StepHandlers10 {
    Callback steps[STEPS_DISPATCH_10_COUNT];
} StepHandlers10;

ASSERT_PSX_SIZE(StepHandlers10, 0x28);

typedef struct StepHandlers11 {
    Callback steps[STEPS_DISPATCH_11_COUNT];
} StepHandlers11;

ASSERT_PSX_SIZE(StepHandlers11, 0x2C);

typedef struct StepHandlers12 {
    Callback steps[STEPS_DISPATCH_12_COUNT];
} StepHandlers12;

ASSERT_PSX_SIZE(StepHandlers12, 0x30);

typedef struct StepHandlers16 {
    Callback steps[STEPS_DISPATCH_16_COUNT];
} StepHandlers16;

ASSERT_PSX_SIZE(StepHandlers16, 0x40);

typedef struct StepHandlers19 {
    Callback steps[STEPS_DISPATCH_19_COUNT];
} StepHandlers19;

ASSERT_PSX_SIZE(StepHandlers19, 0x4C);

typedef struct StepHandlers110 {
    Callback steps[STEPS_DISPATCH_110_COUNT];
} StepHandlers110;

ASSERT_PSX_SIZE(StepHandlers110, 0x1B8);

typedef struct ModeHandlers3 {
    Callback modes[MODES_DISPATCH_3_COUNT];
} ModeHandlers3;

ASSERT_PSX_SIZE(ModeHandlers3, 0x0C);

typedef struct ModeHandlers4 {
    Callback modes[MODES_DISPATCH_4_COUNT];
} ModeHandlers4;

ASSERT_PSX_SIZE(ModeHandlers4, 0x10);

typedef struct ModeHandlers5 {
    Callback modes[MODES_DISPATCH_5_COUNT];
} ModeHandlers5;

ASSERT_PSX_SIZE(ModeHandlers5, 0x14);

typedef struct ModeHandlers6 {
    Callback modes[MODES_DISPATCH_6_COUNT];
} ModeHandlers6;

ASSERT_PSX_SIZE(ModeHandlers6, 0x18);

typedef struct ModeHandlers8 {
    Callback modes[MODES_DISPATCH_8_COUNT];
} ModeHandlers8;

ASSERT_PSX_SIZE(ModeHandlers8, 0x20);

typedef struct ModeHandlers10 {
    Callback modes[MODES_DISPATCH_10_COUNT];
} ModeHandlers10;

ASSERT_PSX_SIZE(ModeHandlers10, 0x28);

typedef struct CallbackHandlers9 {
    Callback handlers[HANDLERS_DISPATCH_9_COUNT];
} CallbackHandlers9;

ASSERT_PSX_SIZE(CallbackHandlers9, 0x24);

typedef struct CallbackHandlers21 {
    Callback handlers[HANDLERS_DISPATCH_21_COUNT];
} CallbackHandlers21;

ASSERT_PSX_SIZE(CallbackHandlers21, 0x54);

#endif
