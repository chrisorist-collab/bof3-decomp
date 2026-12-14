#ifndef MENU_SAVE_H
#define MENU_SAVE_H

#include "types.h"
#include "platform/mem.h"
#include "menu/save_data.h"

/*
 * Save-image frame and its checksum.
 *
 * The record frame is the RAM image of a save file: `&g_SaveData.zenny - SAVE_ZENNY`, which is
 * `&g_SaveData - SAVE_CHECKSUM_FIRST`, so the notes' `+0x878` zenny is frame-relative. The card driver proves the frame
 * by writing the "SC" magic into it, and START.EMI's checksum routine
 * (0x801E5A00) closes the loop by treating `frame + 0x8E8` as the play clock,
 * which is exactly g_PlayClock at 0x80144FC0.
 *
 * Checksum: zero the halfword at `frame + 0x270`, sum
 * `SAVE_CHECKSUM_LENGTH` bytes from `frame + 0x200` in a 32-bit accumulator,
 * and compare the low halfword against the stored value.
 */

#define SAVE_CHECKSUM_FIRST  0x200u
#define SAVE_CHECKSUM_LENGTH SAVE_BLOCK_SIZE
/* The file the card calls open and transfer on: the payload ends at 0x12B0 (frame + 0x200 + 0x10B0). */
#define SAVE_FILE_SIZE       0x12B0
#define SAVE_CHECKSUM_SLOT   0x270u
#define SAVE_CHECKSUM_MASK   0xFFFFu

/* The resident save image the card driver writes from and reads into: a SaveData from its start, zero-filled to
 * SAVE_IMAGE_SIZE, which ends where the battle-magic script table starts. */
#define SAVE_IMAGE_SIZE      0x1E00
#define SAVE_IMAGE           MEM(SaveData, PSX_ARENA_SAVE_IMAGE)
DECOMP_STATIC_ASSERT(save_image_end, PSX_ARENA_SAVE_IMAGE + SAVE_IMAGE_SIZE == PSX_ARENA_BMAGIC_SCRIPTS);

/* Frame-relative fields from @source: wiki:data/records#save-layout. */
#define SAVE_ZENNY           0x878
#define SAVE_FORMATION       0x880
#define SAVE_FIELD_ORDER     0x882
#define SAVE_BATTLE_ORDER    0x885
#define SAVE_CLOCK           0x8E8
#define SAVE_FISHING_RECORD  0x90C
#define SAVE_CELERITY_TIMER  0xE7C
#define SAVE_BONEBREAK_TIMER 0xE80
#define SAVE_FAIRY_JOB       0xEF0

/* The frame offsets agree with SaveData, which the frame holds from SAVE_CHECKSUM_FIRST on. */
DECOMP_STATIC_ASSERT(save_frame_checksum,
                     DECOMP_OFFSETOF(SaveData, checksum) + SAVE_CHECKSUM_FIRST == SAVE_CHECKSUM_SLOT);
DECOMP_STATIC_ASSERT(save_frame_zenny, DECOMP_OFFSETOF(SaveData, zenny) + SAVE_CHECKSUM_FIRST == SAVE_ZENNY);
DECOMP_STATIC_ASSERT(save_frame_party_formation,
                     DECOMP_OFFSETOF(SaveData, party.formation) + SAVE_CHECKSUM_FIRST == SAVE_FORMATION);
#define SAVE_ORDER_OFFSET(row) (DECOMP_OFFSETOF(SaveData, party.order) + (row) * sizeof(g_SaveData.party.order[0]))
DECOMP_STATIC_ASSERT(save_frame_field_order,
                     SAVE_ORDER_OFFSET(PARTY_ORDER_FIELD) + SAVE_CHECKSUM_FIRST == SAVE_FIELD_ORDER);
DECOMP_STATIC_ASSERT(save_frame_battle_order,
                     SAVE_ORDER_OFFSET(PARTY_ORDER_BATTLE) + SAVE_CHECKSUM_FIRST == SAVE_BATTLE_ORDER);
#undef SAVE_ORDER_OFFSET
DECOMP_STATIC_ASSERT(save_frame_play_clock, DECOMP_OFFSETOF(SaveData, play_clock) + SAVE_CHECKSUM_FIRST == SAVE_CLOCK);
DECOMP_STATIC_ASSERT(save_frame_fish_best_catch,
                     DECOMP_OFFSETOF(SaveData, fish_best_catch) + SAVE_CHECKSUM_FIRST == SAVE_FISHING_RECORD);
DECOMP_STATIC_ASSERT(save_frame_celerity_timer,
                     DECOMP_OFFSETOF(SaveData, celerity_timer) + SAVE_CHECKSUM_FIRST == SAVE_CELERITY_TIMER);
DECOMP_STATIC_ASSERT(save_frame_bonebreak_timer,
                     DECOMP_OFFSETOF(SaveData, bonebreak_timer) + SAVE_CHECKSUM_FIRST == SAVE_BONEBREAK_TIMER);
DECOMP_STATIC_ASSERT(save_frame_fairy_jobs,
                     DECOMP_OFFSETOF(SaveData, fairy_jobs) + SAVE_CHECKSUM_FIRST == SAVE_FAIRY_JOB);
DECOMP_STATIC_ASSERT(save_frame_menu_flags, DECOMP_OFFSETOF(SaveData, party.menu_flags) + SAVE_CHECKSUM_FIRST == 0x881);
DECOMP_STATIC_ASSERT(save_frame_found_genes, DECOMP_OFFSETOF(SaveData, found_genes) + SAVE_CHECKSUM_FIRST == 0xE70);
DECOMP_STATIC_ASSERT(save_frame_summary, DECOMP_OFFSETOF(SaveData, summary) + SAVE_CHECKSUM_FIRST == 0xEA0);
DECOMP_STATIC_ASSERT(save_frame_summary_clock,
                     DECOMP_OFFSETOF(SaveData, summary.play_clock) + SAVE_CHECKSUM_FIRST == 0xEAC);
DECOMP_STATIC_ASSERT(save_frame_block, sizeof(SaveData) == SAVE_BLOCK_SIZE);

#endif
