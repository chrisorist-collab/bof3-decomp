#pragma once

#include "platform/video/video.h"

// Capture the display settings sent to Classic's software renderer. Its
// FrameInfo describes the VRAM rectangle, which is independent of scanout aspect.
class HostedVideo final : public psx::IVideo {
  static constexpr int default_horizontal = 256;
  static constexpr int default_vertical = 240;

  psx::IVideo &video;
  int horizontal = default_horizontal;
  int vertical = default_vertical;
  bool pal = false;

public:
  explicit HostedVideo(psx::IVideo &renderer) : video(renderer) {}

  float display_aspect() const noexcept {
    return host::ConsoleDisplayAspect(horizontal, vertical, pal);
  }

  void Reset() override { video.Reset(); }
  void HardReset() override {
    video.HardReset();
    horizontal = default_horizontal;
    vertical = default_vertical;
    pal = false;
  }
  void DisplayEnable(bool on) override { video.DisplayEnable(on); }
  void DisplayArea(unsigned x, unsigned y) override { video.DisplayArea(x, y); }
  void DisplayHorizontalRange(unsigned start, unsigned end) override {
    video.DisplayHorizontalRange(start, end);
    // The software renderer measures horizontal range in ten-clock units.
    horizontal = end > start ? static_cast<int>((end - start) / 10U) : default_horizontal;
  }
  void DisplayVerticalRange(unsigned start, unsigned end) override {
    video.DisplayVerticalRange(start, end);
    vertical = end > start ? static_cast<int>(end - start) : default_vertical;
  }
  void SetDisplayMode(const psx::VideoDisplayMode &mode) override {
    video.SetDisplayMode(mode);
    pal = mode.pal != 0;
  }
  void SetTexpageMode(const psx::VideoTexpageMode &mode) override {
    video.SetTexpageMode(mode);
  }
  void SetTextureWindow(unsigned mask_x, unsigned mask_y, unsigned off_x,
                        unsigned off_y) override {
    video.SetTextureWindow(mask_x, mask_y, off_x, off_y);
  }
  void SetAreaStart(int x, int y) override { video.SetAreaStart(x, y); }
  void SetAreaEnd(int x, int y) override { video.SetAreaEnd(x, y); }
  void SetOffset(int x, int y) override { video.SetOffset(x, y); }
  void SetMask(int set, int check) override { video.SetMask(set, check); }
  void ClearImage(const psx::VideoRect &rect, uint8_t r, uint8_t g, uint8_t b) override {
    video.ClearImage(rect, r, g, b);
  }
  void LoadImage(const psx::VideoRect &rect, const uint32_t *pixels) override {
    video.LoadImage(rect, pixels);
  }
  void StoreImage(const psx::VideoRect &rect, uint32_t *pixels) override {
    video.StoreImage(rect, pixels);
  }
  void MoveImage(const psx::VideoRect &rect, unsigned x, unsigned y) override {
    video.MoveImage(rect, x, y);
  }
  int PushPrim(const uint32_t *packets, int count) override {
    return video.PushPrim(packets, count);
  }
  void FlushBuffer() override { video.FlushBuffer(); }
  int ExequeSync() override { return video.ExequeSync(); }
  psx::FrameInfo GetFrameInfo() const override { return video.GetFrameInfo(); }
};
