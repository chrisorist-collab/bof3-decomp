#ifndef PLATFORM_CARD_H
#define PLATFORM_CARD_H

#include "platform/attributes.h"
#include "platform/config.h"

/* A memory card title occupies a fixed-width field; a full title has no terminator. */
#if TARGET_PSX
  /* @bug Retail strcpy writes the terminator into the reserve after a full title. */
  #define Seam_CopyCardTitle(dst, src, width) strcpy(dst, src)
#else
SEAM_HELPER static inline void Seam_CopyCardTitle(char* dst, const char* src, unsigned int width) {
    unsigned int i;

    for (i = 0; i < width && src[i] != '\0'; i++) {
        dst[i] = src[i];
    }
    for (; i < width; i++) {
        dst[i] = '\0';
    }
}
#endif

#endif
