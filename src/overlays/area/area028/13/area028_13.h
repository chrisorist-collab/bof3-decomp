#ifndef OVERLAY_WORLD00_AREA028_13_H
#define OVERLAY_WORLD00_AREA028_13_H

/* The area028 world overlay's local declarations: the 32-entry position ring,
 * the scratch position view and the work state handler table. Only this image
 * includes the file. */

#include "overlays/area/worlds/world00.h"

#define AREA028_PAD_01_BYTES 3

/* The AREA028 slot row: 0x10 bytes. The program keeps 32 of them at
 * `0x800E4800` (`@0x801F2F5C`, `@0x801F3004`, `@0x801F3060` walk them with
 * that stride) and the ring projection reads the active one. */
typedef struct AreaSlotWork {
    u8               active;
    u8               pad_01[AREA028_PAD_01_BYTES];
    Pos2             offset;
    s16              scale; /* 0x08 - the projection scale */
    s16              pad_0A;
    volatile Vec2U16 screen;
} AreaSlotWork;

ASSERT_OFFSET(AreaSlotWork, screen, 0x0C);
ASSERT_SIZE(AreaSlotWork, WORLD_SLOT_WORK_SIZE);

/* D_800E4A00 declared in area/area.h. */

#endif
