#pragma once

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// One session per loaded provider. All three calls run on the same thread.
// Zero means success. Tick returns 1 to continue, 0 on quit, -1 on failure.
int bof3_initialize_v1(const wchar_t *module, const wchar_t *disc, char *error, size_t capacity);
int bof3_tick_v1(uint64_t *vsync);
void bof3_shutdown_v1(void);

#ifdef __cplusplus
}
#endif
