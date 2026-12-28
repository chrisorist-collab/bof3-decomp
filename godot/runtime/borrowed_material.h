#pragma once
#include "console/gpu/video.h"
#include <array>
#include <cstdint>
#include <vector>
#include <memory>

struct BorrowedPaletteFrame {
  unsigned until=0;
  std::array<uint32_t,8> colors{};
};
struct BorrowedPaletteCycle {
  unsigned period=0,word_offset=0;
  std::vector<BorrowedPaletteFrame> frames;
};
// A hosted-only source texture reference. Source pixels stay in local RAM and
// are temporarily resident for exactly one native FT4 packet.
struct BorrowedMaterial {
  uint32_t word=0;
  uint16_t clut=0,tpage=0;
  std::array<uint16_t,4> uv{};
  psx::VideoRect page_rect{},palette_rect{};
  std::vector<uint32_t> page,palette;
  std::vector<BorrowedPaletteCycle> cycles;
  uint32_t last_palette_hash=0;
  bool native_uv=false;
  bool native_shade=false;
  uint16_t shade_seen=0;
  bool palette_audited=false;
  bool audited=false;
  bool cross_blend=false;
  // Two complementary binary masks only when native source shades differ.
  // Each opaque texel renders once with its original shade.
  std::unique_ptr<BorrowedMaterial> secondary,tertiary;
};
constexpr uint32_t kBorrowMarker=0x2b800800u;
constexpr uint32_t kBorrowOrderMask=0x40004000u;
constexpr unsigned kBorrowIdMask=0x7ffu;
// Preserve the three original 128-ID retail slots and extend only the
// logical AREA200 last slot (385..2047). Original descriptor corpus audited.
constexpr unsigned kBorrowLimit=kBorrowIdMask;
inline bool IsBorrowMarker(uint32_t word) {
  return (word&~(kBorrowOrderMask|kBorrowIdMask))==kBorrowMarker;
}
