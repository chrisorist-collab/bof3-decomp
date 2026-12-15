#ifndef PLATFORM_MEM_H
#define PLATFORM_MEM_H

#include "platform/config.h"
#include "platform/types.h"

/* PS1 scratchpad RAM: 0x1F800000-0x1F8003FF. Offsets are byte offsets. */
#define SCRATCH_PAD              0x1F800000u
#define SCRATCH_PAD_SIZE         0x400u

/* Fixed PS1 RAM arenas in the main 2 MiB address space. Under TARGET_PSX == 1
 * PSX_ADDR is the identity so every MEM_PTR(..., PSX_ARENA_*) compiles to the
 * exact retail 0x80xxxxxx constant; a 64-bit host port can map PSX_ADDR(addr)
 * onto host-allocated buffers without changing game code. */
#define PSX_ARENA_TEXT           0x80010000u /* loaded area/UI text offset table */
#define PSX_ARENA_GFX_PRIM       0x80020000u /* double-buffered GPU primitive ring */
#define PSX_ARENA_AREA_HEIGHT    0x80032000u /* area heightmap nibble table */
#define PSX_ARENA_PALETTE        0x80033800u /* master CLUT palette arena */
#define PSX_ARENA_PALETTE_WORK   0x80037800u /* working CLUT palette copy */
#define PSX_ARENA_PARTY_SPRITES  0x8003B800u /* loaded party character sprite directory */
#define PSX_ARENA_SAVE_IMAGE     0x800C1A00u /* resident save image, the memory-card file payload */
#define PSX_ARENA_SAVE_SLOT_ROW  0x800C26A0u /* memory-card save slot read buffer */
#define PSX_ARENA_BMAGIC_SCRIPTS 0x800C3800u /* battle-magic script table */
#define PSX_ARENA_AREA_SCRIPTS   0x800D3800u /* area script table */
#define PSX_ARENA_SCENES         0x800E3800u /* area scene/actor record table */
#define PSX_ARENA_ENCOUNTER      0x800E4000u /* area encounter formations & enemy records */
#define PSX_ARENA_AREA_WORK      0x800E4800u /* per-area overlay effect scratch arena */
#define PSX_ARENA_BATTLE_SCRIPTS 0x800F0800u /* battle script table */
#define PSX_ARENA_AREA_CODE      0x800F5000u /* area overlay code arena */
#define PSX_ARENA_MAP_BUNDLE     0x80104000u /* loaded area map bundle */
#define PSX_ARENA_AREA_PANEL     (PSX_ARENA_MAP_BUNDLE + 0x13004u) /* loaded area EMI panel block quad data */
#define PSX_ARENA_SND_HEAP       0x8011A000u                       /* sound VAB header & sequence buffer heap */

#if TARGET_PSX
#  include "platform/psx/mem.h"
#else
#  include "platform/native/mem.h"
#endif

/* Records whose only addresses are PsxAddress cells keep their PS1 layout
 * in the port. Standalone native builds store pointers in those cells. */
#ifdef BOF3_PORT
typedef u32 PsxAddress;
#  define ASSERT_GUEST_OFFSET          ASSERT_OFFSET
#  define ASSERT_GUEST_SIZE            ASSERT_SIZE
#  define PSX_PACK_ADDR(host)          PSX_GUEST_ADDR(host)
#  define PSX_UNPACK_ADDR(type, guest) MEM_PTR(type, (guest))
#else
typedef u8* PsxAddress;
#  define ASSERT_GUEST_OFFSET          ASSERT_PSX_OFFSET
#  define ASSERT_GUEST_SIZE            ASSERT_PSX_SIZE
#  define PSX_PACK_ADDR(host)          ((u8*)(host))
#  define PSX_UNPACK_ADDR(type, guest) ((type*)(guest))
#endif

/* Address conversion: no memory access occurs. The address is a PS1 absolute
 * address; for a pointer the program already holds use typed struct or array
 * members. Add const and volatile to the type directly, e.g.
 * MEM_PTR(const volatile u32, address). */
#define MEM_PTR(type, address)    ((type*)PSX_ADDR(address))

/* Direct object access: an lvalue for an object stored at an address.
 *
 *     MEM(u32, address) = value;
 *     value = MEM(volatile u16, address);
 */
#define MEM(type, address)        (*MEM_PTR(type, address))

/* BIOS kernel RAM starts at physical address 0x100; offsets are byte offsets from 0x100. */
#define KERNEL_RAM(offset)        MEM_PTR(u8, 0x00000100u + (u32)(offset))

/* Scratchpad. SP(off) is the absolute address of a byte offset; SP_PTR is a
 * typed pointer to it (no read occurs); SP_REF is an lvalue.
 *
 *     SP_PTR(u8, 0x20u)
 *     SP_REF(u32, 0x20u) = value;
 *
 * Pointer cells: SP_REF(Entity *, 0x44u) is the `Entity *` stored at that
 * offset. It is intentionally NOT volatile: the constant-address codegen
 * (lui + offset load, e.g. `lw v1,68(v1)` for 0x1F800044) matches the original
 * binary, while a volatile cell forces `lui + ori + lw 0`. For a reload on
 * every evaluation, qualify the type (SP_REF(volatile Entity *, ...)) or use
 * MEM directly.
 *
 * A table of cells at the scratchpad base, indexed by cell number (a zero base
 * lets the compiler use an offset load rather than materialize an address):
 *
 *     SP_PTR(Entity *, 0u)[0x11]
 */
#define SP(byte_offset)           (SCRATCH_PAD + (u32)(byte_offset))
#define SP_PTR(type, byte_offset) MEM_PTR(type, SP(byte_offset))
#define SP_REF(type, byte_offset) MEM(type, SP(byte_offset))

/* The running record viewed as a Type record. */
#define SELF(type)                ((type*)g_Self)

/* Point the cell at a record of any type: the cell holds the record as an untyped pointer. */
#define SELF_SET(record)          (g_Self = (void*)(record))

#endif
