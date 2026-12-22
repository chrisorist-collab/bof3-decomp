#ifndef PLATFORM_ITEM_H
#define PLATFORM_ITEM_H

#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"

/*
 * Retail defect: g_ItemCategoryCounts[ITEM_CATEGORY_VITAL] is NULL in retail
 * PS1 data (on PS1 RAM address 0 is readable/writable, whereas on 64-bit hosts
 * dereferencing NULL faults immediately, and scanning INV_SLOTS_PER_CATEGORY
 * bytes overruns the 32-byte g_SaveData.vital_item_ids row).
 *
 * Under MATCHING=1 these seams expand to nothing so Item_Add, Item_Remove, and
 * Item_Count compile byte-identically to retail PS1. Under !MATCHING they
 * intercept ITEM_CATEGORY_VITAL (or any NULL counts row) and delegate cleanly
 * to Item_VitalAdd / Item_VitalRemove / Item_VitalHas without dereferencing
 * NULL or reading past vital_item_ids.
 */
#if MATCHING

  #define Seam_GuardVitalItemAdd(is_vital, vals, key, scratch_flag, vital_has, vital_add) ((void)0)
  #define Seam_GuardVitalItemRemove(is_vital, qtys, item_id, vital_remove)                ((void)0)
  #define Seam_GuardVitalItemCount(is_vital, qtys, item_id, vital_has)                    ((void)0)

#else

SEAM_HELPER static inline s32 Seam_TryVitalItemAdd(int is_vital, const u8* vals, u8 key, u8* scratch_flag,
                                                   bool (*vital_has)(s32), s32 (*vital_add)(u8)) {
    if (!is_vital && vals != NULL) {
        return -1;
    }
    if (!is_vital || key == 0) {
        return 0;
    }
    if (vital_has((s32)key)) {
        return 1;
    }
    if (vital_add(key) != 0) {
        if (scratch_flag != NULL) {
            *scratch_flag = 1;
        }
        return 1;
    }
    return 0;
}

SEAM_HELPER static inline s32 Seam_TryVitalItemRemove(int is_vital, const u8* qtys, u8 item_id,
                                                      s32 (*vital_remove)(s32)) {
    if (!is_vital && qtys != NULL) {
        return -1;
    }
    if (!is_vital || item_id == 0) {
        return 0;
    }
    return vital_remove((s32)item_id) != 0 ? 1 : 0;
}

SEAM_HELPER static inline s32 Seam_TryVitalItemCount(int is_vital, const u8* qtys, u8 item_id, bool (*vital_has)(s32)) {
    if (!is_vital && qtys != NULL) {
        return -1;
    }
    if (!is_vital || item_id == 0) {
        return 0;
    }
    return vital_has((s32)item_id) ? 1 : 0;
}

  #define Seam_GuardVitalItemAdd(is_vital, vals, key, scratch_flag, vital_has, vital_add)                \
      do {                                                                                               \
          s32 vital_result =                                                                             \
              Seam_TryVitalItemAdd((is_vital), (vals), (key), (scratch_flag), (vital_has), (vital_add)); \
          if (vital_result >= 0) {                                                                       \
              return vital_result != 0;                                                                  \
          }                                                                                              \
      } while (0)

  #define Seam_GuardVitalItemRemove(is_vital, qtys, item_id, vital_remove)                           \
      do {                                                                                           \
          s32 vital_result = Seam_TryVitalItemRemove((is_vital), (qtys), (item_id), (vital_remove)); \
          if (vital_result >= 0) {                                                                   \
              return (u8)vital_result;                                                               \
          }                                                                                          \
      } while (0)

  #define Seam_GuardVitalItemCount(is_vital, qtys, item_id, vital_has)                           \
      do {                                                                                       \
          s32 vital_result = Seam_TryVitalItemCount((is_vital), (qtys), (item_id), (vital_has)); \
          if (vital_result >= 0) {                                                               \
              return vital_result;                                                               \
          }                                                                                      \
      } while (0)

#endif

#endif
