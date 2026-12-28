#pragma once

#include "platform/video/video.h"
#include "borrowed_material.h"
#include <optional>
#include <cstdio>
#include <cstdlib>

// Capture the display settings sent to Classic's software renderer. Its
// FrameInfo describes the VRAM rectangle, which is independent of scanout aspect.
class HostedVideo final : public psx::IVideo {
  static constexpr int default_horizontal = 256;
  static constexpr int default_vertical = 240;

  psx::IVideo &video;
  uint32_t (*palette_tick)()=nullptr;
  int horizontal = default_horizontal;
  int vertical = default_vertical;
  bool pal = false;
  bool material_failed=false;
  int mask_set=0,mask_check=0;
  int area_x0=0,area_y0=0,area_x1=1023,area_y1=511;
  std::array<std::optional<BorrowedMaterial>,kBorrowLimit+1> materials;
  std::array<uint32_t,16384> previous_page{};
  std::array<uint32_t,128> previous_palette{};

  bool overlaps_draw_area(const psx::VideoRect& r) const {
    return area_x0<r.x+r.w&&area_x1>=r.x&&area_y0<r.y+r.h&&area_y1>=r.y;
  }
  int push_borrowed(const uint32_t* packets,unsigned id) {
    if(id==0||id>kBorrowLimit||!materials[id]){
      std::fprintf(stderr,"M5_BORROW_MISSING id=%u\n",id);material_failed=true;return 9;
    }
    auto& m=*materials[id];
    const bool audit=m.cross_blend&&!m.audited&&std::getenv("BOF3_M5_AREA_AUDIT");
    const int consumed=push_borrowed_layer(packets,id,m);
    if(m.secondary && !material_failed){
      if(push_borrowed_layer(packets,id,*m.secondary)!=9)material_failed=true;
    }
    if(m.tertiary && !material_failed){
      if(push_borrowed_layer(packets,id,*m.tertiary)!=9)material_failed=true;
    }
    if(audit){
      std::printf("M5_CROSS_BLEND_DRAW id=%u layers=%u restored=%d consumed=%d\n",id,1u+unsigned(bool(m.secondary))+unsigned(bool(m.tertiary)),int(!material_failed),consumed);
      std::fflush(stdout);
    }
    return consumed;
  }
  int push_borrowed_layer(const uint32_t* packets,unsigned id,BorrowedMaterial& m) {
    // The native viewport must not overlap the temporary source page or CLUT.
    // Never restore over the framebuffer or allow a stale resource to draw.
    if(overlaps_draw_area(m.page_rect)||overlaps_draw_area(m.palette_rect)){
      std::fprintf(stderr,"M5_BORROW_DRAW_OVERLAP id=%u draw=%d,%d:%d,%d\n",id,area_x0,area_y0,area_x1,area_y1);material_failed=true;return 9;
    }
    video.StoreImage(m.page_rect,previous_page.data());
    video.StoreImage(m.palette_rect,previous_palette.data());
    video.SetMask(0,0);
    video.LoadImage(m.page_rect,m.page.data());
    std::array<uint32_t,128> cycled{};
    const uint32_t* colors=m.palette.data();
    if(!m.cycles.empty()){
      std::copy(m.palette.begin(),m.palette.end(),cycled.begin());
      const uint32_t tick=palette_tick?palette_tick():0;
      for(const auto& cycle:m.cycles){
        const unsigned select=tick%cycle.period+1;
        for(const auto& frame:cycle.frames)if(select<=frame.until){
          std::copy(frame.colors.begin(),frame.colors.end(),cycled.begin()+cycle.word_offset);
          break;
        }
      }
      colors=cycled.data();
      if(std::getenv("BOF3_M5_AREA_AUDIT")){
        uint32_t hash=2166136261u;
        for(size_t i=0;i<m.palette.size();++i)hash=(hash^colors[i])*16777619u;
        if(!m.palette_audited||m.last_palette_hash!=hash){
          m.palette_audited=true;m.last_palette_hash=hash;
          std::printf("M5_BORROW_CYCLE id=%u tick=%u hash=%08x cycles=%zu\n",id,tick,hash,m.cycles.size());
          std::fflush(stdout);
        }
      }
    }
    video.LoadImage(m.palette_rect,colors);
    video.SetMask(mask_set,mask_check);
    std::array<uint32_t,9> packet{};
    std::copy_n(packets,9,packet.begin());
    if(m.native_uv){
      // Native sprite pairs supply both halves' real UVs and shading.
      // Only substitute the verified donor page/CLUT for this one packet.
      packet[2]&=0xffffu;packet[4]&=0xffffu;
    }else{
      const uint32_t shade=(m.word>>16)&0xf8u;
      if(!m.native_shade)packet[0]=((m.word&0x8000u)?0x2e000000u:0x2c000000u)|shade|(shade<<8)|(shade<<16);
      for(unsigned i=0;i<4;++i)packet[2+2*i]=m.uv[i];
    }
    packet[2]|=uint32_t(m.clut)<<16;
    packet[4]|=uint32_t(m.tpage)<<16;
    if(m.native_shade&&std::getenv("BOF3_M5_AREA_AUDIT")){
      const unsigned shade=(packet[0]&255u)>>3;
      if(shade<16&&!(m.shade_seen&(1u<<shade))){m.shade_seen|=uint16_t(1u<<shade);std::printf("M5_PLUME_NATIVE_SHADE id=%u shade=%u mask=%04x\n",id,shade*8,unsigned(m.shade_seen));std::fflush(stdout);}
    }
    const int consumed=video.PushPrim(packet.data(),9);
    video.SetMask(0,0);
    video.LoadImage(m.page_rect,previous_page.data());
    video.LoadImage(m.palette_rect,previous_palette.data());
    video.SetMask(mask_set,mask_check);
    if(!m.audited&&std::getenv("BOF3_M5_AREA_AUDIT")){
      m.audited=true;
      std::vector<uint32_t> check(m.page.size()),pal_check(m.palette.size());
      video.StoreImage(m.page_rect,check.data());
      video.StoreImage(m.palette_rect,pal_check.data());
      const bool restored=std::equal(check.begin(),check.end(),previous_page.begin())&&
                          std::equal(pal_check.begin(),pal_check.end(),previous_palette.begin());
      std::printf("M5_BORROW_DRAW id=%u page=%d,%d %dx%d clut=%d,%d restored=%d consumed=%d\n",
        id,m.page_rect.x,m.page_rect.y,m.page_rect.w,m.page_rect.h,m.palette_rect.x,m.palette_rect.y,restored,consumed);
      std::fflush(stdout);
      if(!restored)material_failed=true;
    }
    if(consumed!=9)material_failed=true;
    return consumed;
  }

public:
  explicit HostedVideo(psx::IVideo &renderer,uint32_t (*tick)()=nullptr) : video(renderer),palette_tick(tick) {}

  void clear_materials() { for(auto& m:materials)m.reset();material_failed=false; }
  bool material_error() const noexcept { return material_failed; }
  void install_material(unsigned id,BorrowedMaterial material) { materials.at(id)=std::move(material); }
  float display_aspect() const noexcept {
    return host::ConsoleDisplayAspect(horizontal, vertical, pal);
  }

  void Reset() override { video.Reset(); mask_set=mask_check=0; area_x0=area_y0=0;area_x1=1023;area_y1=511; }
  void HardReset() override {
    video.HardReset();
    clear_materials();mask_set=mask_check=0;area_x0=area_y0=0;area_x1=1023;area_y1=511;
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
  void SetAreaStart(int x, int y) override { area_x0=x;area_y0=y;video.SetAreaStart(x, y); }
  void SetAreaEnd(int x, int y) override { area_x1=x;area_y1=y;video.SetAreaEnd(x, y); }
  void SetOffset(int x, int y) override { video.SetOffset(x, y); }
  void SetMask(int set, int check) override { mask_set=set;mask_check=check;video.SetMask(set, check); }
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
    if(packets&&count>=9&&(packets[4]>>16)==0x8000u&&(packets[2]&0x80000000u)){
      const unsigned command=packets[0]>>24,id=(packets[2]>>16)&0x7fffu;
      // Source plumes preserve the native semitransparent FT4 command.
      // Only accept that command for an installed, verified native-shade material.
      if(command==0x2cu||(command==0x2eu&&id<=kBorrowLimit&&materials[id]&&materials[id]->native_shade))
        return push_borrowed(packets,id);
    }
    return video.PushPrim(packets, count);
  }
  void FlushBuffer() override { video.FlushBuffer(); }
  int ExequeSync() override { return video.ExequeSync(); }
  psx::FrameInfo GetFrameInfo() const override { return video.GetFrameInfo(); }
};
