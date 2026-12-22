#ifndef HOOKS_VIEWPORT_H
#define HOOKS_VIEWPORT_H

#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"

#if MATCHING && (DECOMP_FEATURE_WIDESCREEN || defined(HOOK_VIEWPORT_LEFT) || defined(HOOK_VIEWPORT_RIGHT) || \
                 defined(DECOMP_WS_RING_INSET))
  #error "Host viewport hooks are invalid in a matching build"
#endif

/* Viewport in retail game coordinates, with exclusive right/bottom edges.
 * Enhanced hosts may extend the horizontal bounds. Retail and feature-disabled
 * builds use the original expressions. Vertical bounds are fixed. */
#if TARGET_PSX || !DECOMP_FEATURE_WIDESCREEN

  #undef HOOK_VIEWPORT_LEFT
  #undef HOOK_VIEWPORT_RIGHT
  #define HOOK_VIEWPORT_LEFT()                             (0)
  #define HOOK_VIEWPORT_RIGHT()                            (SCREEN_WIDTH)
  #define HOOK_VIEWPORT_WIDTH()                            (SCREEN_WIDTH)
  #define DECOMP_WS_RING_INSET(inset)                      (inset)
  #define DECOMP_WS_EXPAND_RING(inset)                     ((void)0)
  #define DECOMP_WS_DRAW_RECORD(data, x, y, index, offset) g_AreaCellDrawHandlers[(data)[3]]((data), (x), (y))
  #define DECOMP_WS_PLUME_JITTER(data, x, y, layer)        RANDOM_MASK(3)
  #define DECOMP_WS_CELL_CULL_X(sx)                        ((u16)((sx) + 0x32) >= 0x1A5U)
  #define DECOMP_WS_PART_VISIBLE_X(sx, pad, limit)         ((u16)((sx) + (pad)) < (limit))
  #define DECOMP_WS_SCENE_CULL_X(sx)                       (((u32)((sx) + 0x3C) & HALF_MASK) >= 0x1B9)
  #define DECOMP_WS_SPRITE_CULL(actor, sx, sy)                            \
      do {                                                                \
          if ((u16)((sx) + 0x40) > 0x1C0 || (u16)((sy) + 0x40) > 0x170) { \
              (actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;              \
              return;                                                     \
          }                                                               \
          (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN;                 \
      } while (0)
  #define DECOMP_WS_ACTOR_CULL(actor, x, sy, pad_r, pad_l, pad_b, pad_t)                                              \
      do {                                                                                                            \
          if ((((pad_r) + SCREEN_WIDTH) < (x)) || ((x) < -(s32)(pad_l)) || (((pad_b) + SCREEN_HEIGHT) < (s16)(sy)) || \
              ((s16)(sy) < -(s32)(pad_t))) {                                                                          \
              SELF(Actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;                                                      \
              return;                                                                                                 \
          }                                                                                                           \
          (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN;                                                             \
      } while (0)
  #define DECOMP_WS_EXPAND_TILE(tile)   ((void)0)
  #define DECOMP_WS_CLOUD_START()       (0)
  #define DECOMP_WS_LEFT_IF(cond, val)  (val)
  #define DECOMP_WS_RIGHT_IF(cond, val) (val)

#else /* native widescreen */

  #ifndef HOOK_VIEWPORT_LEFT
    #define HOOK_VIEWPORT_LEFT() (0)
  #endif
  #ifndef HOOK_VIEWPORT_RIGHT
    #define HOOK_VIEWPORT_RIGHT() (SCREEN_WIDTH)
  #endif
  #define HOOK_VIEWPORT_WIDTH()  ((s32)HOOK_VIEWPORT_RIGHT() - (s32)HOOK_VIEWPORT_LEFT())

/* Screen dimensions and host hooks may only be declared after this header. */
SEAM_HELPER static inline s32 DecompWs_MaxMargin(s32 left, s32 right, s32 width) {
    return -left > right - width ? -left : right - width;
}

  #define DECOMP_WS_MAX_MARGIN() DecompWs_MaxMargin(HOOK_VIEWPORT_LEFT(), HOOK_VIEWPORT_RIGHT(), SCREEN_WIDTH)

  #ifndef DECOMP_WS_RING_INSET
/* The ring expands symmetrically by one cell per 20 pixels of extra margin. */
SEAM_HELPER static inline s32 DecompWs_RingInset(s32 inset, s32 margin) {
    s32 cells;
    if (margin <= 0) {
        return inset;
    }
    cells = (margin + 19) / 20;
    return inset > cells ? inset - cells : 0;
}

    #define DECOMP_WS_RING_INSET(inset) DecompWs_RingInset((inset), DECOMP_WS_MAX_MARGIN())
  #endif

/* The world map skips two fewer record columns on either side of the terrain ring. */
SEAM_HELPER static inline int DecompWs_MarginRecord(s32 index, s32 offset, s32 retail, int world, s32 columns) {
    s32 column = index + offset;
    if (world) {
        retail = retail < 2 ? 0 : retail - 2;
    }
    return column < retail || column >= columns - retail;
}

  #define DECOMP_WS_EXPAND_RING(inset) ((inset) = DECOMP_WS_RING_INSET(inset))

    /* Plumes use no record payload. Pass a null payload only to that handler in the extra columns,
 * so drawing them never consumes the eight rolls used by a retail plume. */
  #define DECOMP_WS_DRAW_RECORD(data, x, y, index, offset)                                                     \
      do {                                                                                                     \
          CellDrawCallback draw_ = g_AreaCellDrawHandlers[(data)[3]];                                          \
          int              margin_ =                                                                           \
              draw_ == Area_DrawCellPlume &&                                                                   \
              DecompWs_MarginRecord((index), (offset), g_AreaRingInset,                                        \
                                    g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP, AREA_CELL_GRID_COLS); \
          draw_(margin_ ? NULL : (data), (x), (y));                                                            \
      } while (0)

  #define DECOMP_WS_PLUME_JITTER(data, x, y, layer)                                                             \
      ((data) ? RANDOM_MASK(3) : (s32)((g_FrameCount / 2 + (layer) * 3 + (u32)(x) / 128 + (u32)(y) / 128) & 3))

SEAM_HELPER static inline int DecompWs_OutsideX(s32 x, s32 pad_l, s32 pad_r, s32 left, s32 right) {
    return x < left - pad_l || x > right + pad_r;
}

/* Allow a projected far corner to cross the edge before its cell anchor.
 * Keep the original inclusive 50-pixel padding at native width. */
SEAM_HELPER static inline int DecompWs_OutsideCell(s32 x, s32 left, s32 right, s32 width) {
    s32 pad = (left < 0 || right > width) ? 97 : 50;
    return DecompWs_OutsideX(x, pad, pad, left, right);
}

  #define DECOMP_WS_CELL_CULL_X(sx)                                                         \
      DecompWs_OutsideCell((sx), HOOK_VIEWPORT_LEFT(), HOOK_VIEWPORT_RIGHT(), SCREEN_WIDTH)

    /* Part anchors retain their retail padding; limit is the retail unsigned-test bound. */
  #define DECOMP_WS_PART_VISIBLE_X(sx, pad, limit)                                               \
      (!DecompWs_OutsideX((s16)(sx), (pad), (pad), HOOK_VIEWPORT_LEFT(), HOOK_VIEWPORT_RIGHT()))

  #define DECOMP_WS_SCENE_CULL_X(sx)                                                        \
      DecompWs_OutsideX((s16)(sx), 0x3C, 0x3C, HOOK_VIEWPORT_LEFT(), HOOK_VIEWPORT_RIGHT())

    /* Keep the gameplay flag tied to retail bounds, even for actors drawn in the margins. */
  #define DECOMP_WS_CULL(actor, off_actor, sx, sy, pad_r, pad_l, pad_b, pad_t)                \
      do {                                                                                    \
          s32 ws_x_     = (sx);                                                               \
          s32 ws_y_     = (s16)(sy);                                                          \
          s32 ws_left_  = HOOK_VIEWPORT_LEFT();                                               \
          s32 ws_right_ = HOOK_VIEWPORT_RIGHT();                                              \
          int ws_out_y_ = ws_y_ < -(s32)(pad_t) || ws_y_ > SCREEN_HEIGHT + (pad_b);           \
          if (ws_out_y_ || DecompWs_OutsideX(ws_x_, (pad_l), (pad_r), 0, SCREEN_WIDTH)) {     \
              (off_actor)->header.flags |= ACTOR_FLAG_OFFSCREEN;                              \
          } else {                                                                            \
              (actor)->header.flags &= ~ACTOR_FLAG_OFFSCREEN;                                 \
          }                                                                                   \
          if (ws_out_y_ || DecompWs_OutsideX(ws_x_, (pad_l), (pad_r), ws_left_, ws_right_)) { \
              return;                                                                         \
          }                                                                                   \
      } while (0)
  #define DECOMP_WS_SPRITE_CULL(actor, sx, sy) DECOMP_WS_CULL(actor, actor, (s16)(sx), sy, 0x40, 0x40, 0x40, 0x40)
  #define DECOMP_WS_ACTOR_CULL(actor, x, sy, pad_r, pad_l, pad_b, pad_t)    \
      DECOMP_WS_CULL(actor, SELF(Actor), x, sy, pad_r, pad_l, pad_b, pad_t)

  #define DECOMP_WS_EXPAND_TILE(tile)                                                     \
      do {                                                                                \
          if ((tile)->x0 == 0 && (tile)->w >= SCREEN_WIDTH) {                             \
              s32 ws_left_ = HOOK_VIEWPORT_LEFT();                                        \
              (tile)->x0   = ws_left_;                                                    \
              (tile)->w    = (tile)->w + HOOK_VIEWPORT_RIGHT() - ws_left_ - SCREEN_WIDTH; \
          }                                                                               \
      } while (0)
  #define DECOMP_WS_CLOUD_START()       (HOOK_VIEWPORT_LEFT() < 0 ? -1 : 0)
  #define DECOMP_WS_LEFT_IF(cond, val)  ((cond) ? HOOK_VIEWPORT_LEFT() : (val))
  #define DECOMP_WS_RIGHT_IF(cond, val) ((cond) ? HOOK_VIEWPORT_RIGHT() : (val))

#endif /* native widescreen */

/* Vertical expansion is not supported by the current renderer. */
#define HOOK_VIEWPORT_TOP()    (0)
#define HOOK_VIEWPORT_BOTTOM() (SCREEN_HEIGHT)
#define HOOK_VIEWPORT_HEIGHT() (SCREEN_HEIGHT)

#endif /* HOOKS_VIEWPORT_H */
