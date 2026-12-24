#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { BOF3_FRAME_MAX_WIDTH = 640, BOF3_FRAME_MAX_HEIGHT = 480 };

typedef struct Bof3VideoFrame {
  uint32_t width;
  uint32_t height;
  float display_aspect;
  uint8_t rgb[BOF3_FRAME_MAX_WIDTH * BOF3_FRAME_MAX_HEIGHT * 3];
} Bof3VideoFrame;

// One session per provider. Every call runs on the runtime thread.
// Tick takes the active-high digital pad wire mask for port 1. It returns
// 1 to continue, 0 on quit, or -1 on failure. Width zero means no new frame.
int bof3_initialize_v1(const wchar_t *module, const wchar_t *disc, char *error, size_t capacity);
int bof3_tick_v3(uint64_t *vsync, uint16_t pad, Bof3VideoFrame *frame);
void bof3_shutdown_v1(void);
int bof3_prepare_world_v2(const uint8_t *bytes, size_t size);

#ifdef __cplusplus
}
#endif
