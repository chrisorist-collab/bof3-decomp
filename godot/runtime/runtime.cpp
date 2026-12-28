#include "lifecycle.h"
#include "hosted_video.h"
#include "online_wire.h"
#include "area_donor_catalog.h"
#include "native_blend_mask_catalog.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <bcrypt.h>
#include <unordered_map>

#include "app/classic/config.h"
#include "base/log.h"
#include "base/os.h"
#include "base/trace.h"
#include "console/cdrom/disc.h"
#include "console/memcard.h"
#include "platform/audio/audio_out.h"
#include "platform/video/video.h"
#include "platform/window/host.h"
#include "platform/window/shared_library.h"
#include "runtime/game_module_loader.h"
#include "runtime/machine.h"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

namespace {
namespace fs = std::filesystem;

// Keep the module and media alive until all callbacks and the machine are gone.
struct Session {
  std::optional<machine::LoadedGameModule> module;
  std::unique_ptr<psx::IDiscSource> disc;
  std::optional<HostedVideo> video;
  std::unique_ptr<machine::Machine> machine;
  std::optional<host::AudioOut> audio;
  std::optional<host::PacedLoop> loop;
  decltype(&bof3_game_online_v14) exchange_online = nullptr;
  using InstallAsset = int (*)(int, int, const uint8_t *, size_t);
  InstallAsset install_asset = nullptr;
  using InstallSound = int (*)(int, int, int, const uint8_t *, size_t, const uint8_t *, size_t, const uint8_t *, size_t);
  InstallSound install_sound = nullptr;
  using InstallArea = int (*)(int,const uint8_t*,size_t,const uint8_t*,size_t);
  InstallArea install_area = nullptr;
  using InstallSetup = int (*)(int,const uint8_t*,size_t,const uint32_t*,size_t);
  InstallSetup install_setup = nullptr;
  using InstallExit = int (*)(int,const uint32_t*,size_t);
  InstallExit install_exit = nullptr;
  using InstallInbound = int (*)(const uint32_t*,size_t);
  InstallInbound install_inbound = nullptr;
  using InstallFloor = int (*)(int,const uint32_t*,size_t);
  InstallFloor install_floor = nullptr;
  using InstallBlank = int (*)(int,const uint32_t*,const uint32_t*,size_t,const uint8_t*,size_t);
  InstallBlank install_blank = nullptr;
  using InstallSettings = int (*)(int,const uint32_t*,size_t);
  InstallSettings install_settings = nullptr;
  using InstallSigns = int (*)(int,const uint8_t*,size_t);
  InstallSigns install_signs = nullptr;
  using InstallCamera = int (*)(int,const uint32_t*,size_t);
  InstallCamera install_camera = nullptr;
  using PaletteTick = uint32_t (*)();
  PaletteTick palette_tick = nullptr;
  Bof3OnlineOutput online{};
  // StoreImage writes little-endian VRAM words into a word-aligned buffer.
  std::array<uint32_t, (sizeof(Bof3VideoFrame::rgb) + 3) / 4> scanout;
  bool platform = false;
  bool quick_title = true;
};

std::unique_ptr<Session> session;

// Character art is read only from this verified user's local disc. Decode
// the packed sprite payload, not code, sound or sequence entries. The
// controls below follow the retail LZ77_DecodeStep source.
constexpr size_t kOnlineAssetLimit = 0x60000;
uint32_t le32(const uint8_t *p) {
  return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}
std::optional<std::vector<uint8_t>> decode_party_sprite(const std::vector<uint8_t> &emi) {
  if (emi.size() < 0x800 || le32(emi.data() + 4) != 1 ||
      std::memcmp(emi.data() + 8, "MATH_TBL", 8)) return std::nullopt;
  const auto count = le32(emi.data());
  if (count > (0x800 - 16) / 16) return std::nullopt;
  size_t offset = 0x800;
  for (uint32_t i = 0; i < count; ++i) {
    const auto *entry = emi.data() + 16 + i * 16;
    const size_t size = le32(entry);
    if (offset > emi.size() || size > emi.size() - offset) return std::nullopt;
    if (entry[12] == 1 && entry[13] == 0 && le32(entry + 4) == 0x8003b800) {
      if (size < 7 || emi[offset + 4] != 255 || emi[offset + 5] != 255) return std::nullopt;
      const size_t decoded = le32(emi.data() + offset);
      if (decoded < 12 || decoded > kOnlineAssetLimit) return std::nullopt;
      size_t cursor = offset + 6, end = offset + size;
      std::vector<uint8_t> out;
      out.reserve(decoded);
      while (cursor < end) {
        const unsigned ctrl = emi[cursor++];
        if (ctrl == 0xff) return out.size() == decoded
            ? std::optional<std::vector<uint8_t>>(std::move(out)) : std::nullopt;
        if (ctrl & 0x10) {
          size_t len = 0x20 - (ctrl & 0x1f);
          if (len == 16) {
            if (cursor == end) return std::nullopt;
            len += emi[cursor++];
          }
          if (len > end - cursor || len > decoded - out.size()) return std::nullopt;
          out.insert(out.end(), emi.begin() + cursor, emi.begin() + cursor + len);
          cursor += len;
        } else {
          if (cursor == end) return std::nullopt;
          const size_t distance = 0x800 - (((ctrl & 0xe0) << 3) | emi[cursor++]);
          size_t len = ctrl & 15;
          if (len == 15) {
            if (cursor == end) return std::nullopt;
            len += emi[cursor++];
          }
          len += 3;
          if (!distance || distance > out.size() || len > decoded - out.size()) return std::nullopt;
          for (size_t j = 0; j < len; ++j) out.push_back(out[out.size() - distance]);
        }
      }
      return std::nullopt;
    }
    offset += (size + 0x7ff) & ~size_t(0x7ff);
  }
  return std::nullopt;
}

// BPL has three per-character banks. Preserve the original local-disc
// header, SE record table and ADPCM body together; don't touch BGM.
bool mount_character_sounds(Session &s, int family, int group, const std::vector<uint8_t> &emi) {
  if (emi.size() < 0x800 || le32(emi.data() + 4) != 1 ||
      std::memcmp(emi.data() + 8, "MATH_TBL", 8)) return false;
  const auto count = le32(emi.data());
  if (count > (0x800 - 16) / 16) return false;
  struct Entry { const uint8_t *data = nullptr; size_t size = 0; };
  std::array<std::array<Entry, 3>, 3> banks{};
  size_t offset = 0x800;
  for (uint32_t i = 0; i < count; ++i) {
    const auto *entry = emi.data() + 16 + i * 16;
    const size_t size = le32(entry);
    if (offset > emi.size() || size > emi.size() - offset) return false;
    const auto bank = le32(entry + 4);
    const int kind = entry[13] == 0 ? (entry[12] == 6 ? 0 : entry[12] == 8 ? 1 : entry[12] == 7 ? 2 : -1) : -1;
    if (bank >= 3 && bank <= 5 && kind >= 0) {
      if (banks[bank - 3][kind].data) return false;
      banks[bank - 3][kind] = {emi.data() + offset, size};
    }
    offset += (size + 0x7ff) & ~size_t(0x7ff);
  }
  for (int i = 0; i < 3; ++i) {
    const auto &b = banks[i];
    if (!s.install_sound(family, group, i, b[0].data, b[0].size,
                         b[1].data, b[1].size, b[2].data, b[2].size)) return false;
  }
  return true;
}

void mount_online_assets(Session &s) {
  constexpr const char *groups[] = {"012", "034", "015", "016"};
  constexpr const char *families[] = {"BIN/PLCHAR/PL", "BIN/BPLCHAR/BPLD", "BIN/BPLCHAR/BPLU"};
  for (int family = 0; family < 3; ++family) {
    for (int group = 0; group < 4; ++group) {
      const auto path = std::string(families[family]) + groups[group] + ".EMI";
      const auto raw = s.disc->ReadFile(path);
      const auto asset = raw ? decode_party_sprite(*raw) : std::nullopt;
      if (!asset || !s.install_asset(family, group, asset->data(), asset->size())) {
        std::fprintf(stderr, "ONLINE sprite data unavailable: %s\n", path.c_str());
      }
      if (family && (!raw || !mount_character_sounds(s, family, group, *raw))) {
        std::fprintf(stderr, "ONLINE character sound data unavailable: %s\n", path.c_str());
      }
    }
  }
}

uint8_t expand5(unsigned channel) {
  return static_cast<uint8_t>((channel << 3U) | (channel >> 2U));
}

void trace_audio(const host::AudioOut &audio, uint64_t vblank, unsigned speed) {
  auto &trace = core::Trace::Get();
  if (!trace.Enabled()) return;
  const auto stats = audio.Stats();
  trace.Event("audio",
              "vblank={} factor={} fill_ms={:.2f} target_ms={:.2f} hw_ms={:.2f} drc={:.5f} "
              "under={} over={} rate={}",
              vblank, speed, stats.ring_fill_ms, stats.target_fill_ms,
              stats.hardware_period_ms, stats.drc_ratio, stats.underruns,
              stats.overflows, stats.device_sample_rate);
}

void capture_frame(Session &s, Bof3VideoFrame &out) {
  const psx::FrameInfo frame = s.machine->Frame();
  const int width = frame.display_w;
  const int height = frame.display_h;
  if (width <= 0 || width > BOF3_FRAME_MAX_WIDTH || height <= 0 ||
      height > BOF3_FRAME_MAX_HEIGHT) {
    return;
  }
  const auto row_bytes = static_cast<size_t>(width) * 3;
  const auto pixel_bytes = row_bytes * height;
  out.width = width;
  out.height = height;
  out.display_aspect = s.video->display_aspect();
  if (!frame.display_on) {
    std::memset(out.rgb, 0, pixel_bytes);
    return;
  }

  // Both display modes address the scanout in 16-bit VRAM words.
  // StoreImage handles wrapping and preserves packed 24-bit movie pixels.
  const auto words = frame.color_24bit ? (row_bytes + 1) / 2 : static_cast<size_t>(width);
  s.video->StoreImage({static_cast<int16_t>(frame.display_x),
                       static_cast<int16_t>(frame.display_y),
                       static_cast<int16_t>(words),
                       static_cast<int16_t>(height)}, s.scanout.data());
  const auto *src = reinterpret_cast<const uint8_t *>(s.scanout.data());
  if (frame.color_24bit) {
    for (int y = 0; y < height; ++y) {
      std::memcpy(out.rgb + y * row_bytes, src + y * words * 2, row_bytes);
    }
    return;
  }

  for (size_t i = 0; i < pixel_bytes / 3; ++i) {
    const unsigned pixel = src[2 * i] | (static_cast<unsigned>(src[2 * i + 1]) << 8U);
    out.rgb[3 * i] = expand5(pixel & 31U);
    out.rgb[3 * i + 1] = expand5((pixel >> 5U) & 31U);
    out.rgb[3 * i + 2] = expand5((pixel >> 10U) & 31U);
  }
}
} // namespace

extern "C" int bof3_initialize_v1(const wchar_t *module, const wchar_t *disc,
                                  char *error, size_t capacity) {
  auto fail = [&](const std::string &message, int code = 1) {
    std::snprintf(error, capacity, "%s", message.c_str());
    return code;
  };
  if (session) return fail("A Classic session is already active.");
  try {
    session = std::make_unique<Session>();
    auto &s = *session;
    const machine::GameModuleHost host_info{.host_version = BOF3_VERSION};
    const machine::SharedLibraryOps ops{&host::OpenSharedLibrary,
                                        &host::FindSharedLibraryFunction,
                                        &host::CloseSharedLibrary};
    std::string detail;
    s.module = machine::LoadedGameModule::Load(module, host_info, ops, detail);
    if (!s.module) return fail(detail);
    // The module loader retains its own reference until the machine shuts down.
    if (auto handle = host::OpenSharedLibrary(module, detail)) {
      s.exchange_online = reinterpret_cast<decltype(s.exchange_online)>(
          host::FindSharedLibraryFunction(handle, "bof3_game_online_v14", detail));
      s.install_asset = reinterpret_cast<Session::InstallAsset>(
          host::FindSharedLibraryFunction(handle, "bof3_online_install_asset_v1", detail));
      s.install_sound = reinterpret_cast<Session::InstallSound>(
          host::FindSharedLibraryFunction(handle, "bof3_online_install_sound_v1", detail));
      s.install_area = reinterpret_cast<Session::InstallArea>(
          host::FindSharedLibraryFunction(handle, "bof3_online_install_area_v2", detail));
      s.install_setup = reinterpret_cast<Session::InstallSetup>(
          host::FindSharedLibraryFunction(handle,"bof3_online_install_setup_v1",detail));
      s.install_exit = reinterpret_cast<Session::InstallExit>(
          host::FindSharedLibraryFunction(handle,"bof3_online_install_exit_v1",detail));
      s.install_inbound = reinterpret_cast<Session::InstallInbound>(host::FindSharedLibraryFunction(handle,"bof3_online_install_inbound_v1",detail));
      s.install_blank = reinterpret_cast<Session::InstallBlank>(host::FindSharedLibraryFunction(handle,"bof3_online_install_blank_v1",detail));
      s.install_settings = reinterpret_cast<Session::InstallSettings>(host::FindSharedLibraryFunction(handle,"bof3_online_install_blank_settings_v1",detail));
      s.install_signs = reinterpret_cast<Session::InstallSigns>(host::FindSharedLibraryFunction(handle,"bof3_online_install_blank_signs_v1",detail));
      s.install_camera = reinterpret_cast<Session::InstallCamera>(host::FindSharedLibraryFunction(handle,"bof3_online_install_camera_v1",detail));
      s.palette_tick = reinterpret_cast<Session::PaletteTick>(host::FindSharedLibraryFunction(handle,"bof3_online_palette_tick_v1",detail));
      s.install_floor = reinterpret_cast<Session::InstallFloor>(host::FindSharedLibraryFunction(handle,"bof3_online_install_floor_v1",detail));
      host::CloseSharedLibrary(handle);
    }
    if (!s.exchange_online || !s.install_asset || !s.install_sound || !s.install_area || !s.install_setup || !s.install_exit || !s.install_inbound || !s.install_floor || !s.install_blank || !s.install_settings || !s.install_signs || !s.install_camera || !s.palette_tick) return fail("Incompatible hosted game module. Rebuild both runtime DLLs.");
    const auto &game = s.module->GameDescriptor();
    const std::array candidates{fs::path(disc)};
    s.disc = psx::LocateDisc(candidates, game.boot_exe);
    if (!s.disc || !psx::VerifyDisc(*s.disc, game.serial, game.boot_exe).ok) {
      return fail("Classic could not verify the US disc (SLUS-00422).", 2);
    }

    mount_online_assets(s);
    const auto bin = fs::path(module).parent_path();
    const auto dir = host::ResolveConfigDir(game.config_name, classic::FindConfigName(bin));
    const auto cfg = classic::LoadConfig(bin, dir);
    classic::ApplyFaithfulDefaults(false, game.title);
    host::SetHeadlessMode(true);
    // The windowless software renderer keeps VRAM available through StoreImage.
    host::SetRendererPreference(host::RendererMode::Software);
    s.platform = true;
    if (!host::InitHostPlatform()) {
      return fail(std::string(host::LastHostInitError()));
    }
    s.video.emplace(host::HostVideo(),s.palette_tick);
    s.machine = machine::Machine::Create(*s.disc, game, *s.video);
    if (!s.machine) return fail("Classic could not initialize the native machine.");
    psx::ConfigureMemCards(psx::ResolveSaveDir(dir, false));
    /* An explicit isolated save directory must also outrank individual card
     * locations from the user's Classic configuration. */
    const char *isolated_cards=core::GetEnv("BOF3_SAVE_DIR");
    if(!isolated_cards||!*isolated_cards){
      if (!cfg.card1.empty()) psx::SetMemCardPath(0, cfg.card1);
      if (!cfg.card2.empty()) psx::SetMemCardPath(1, cfg.card2);
    }
    s.audio.emplace();
    s.audio->SetFastForwardAudio(cfg.fast_forward_audio);
    (void)s.audio->Open();
    s.loop.emplace(game.is_pal);
    const char *retail = core::GetEnv("BOF3_RETAIL_TITLE_TIMING");
    s.quick_title = !retail || std::string_view(retail) != "1";
    return 0;
  } catch (const std::exception &e) {
    return fail(e.what());
  }
}

// One iteration of Classic's desktop RunPaced policy. PacedLoop alone decides
// when work is due and how many VBlanks are permitted. Never use Godot delta.
extern "C" int bof3_tick_v3(uint64_t *vsync, uint16_t pad, Bof3VideoFrame *frame) {
  frame->width = 0;
  try {
    if (!session || !session->loop) return -1;
    auto &s = *session;
    host::PollHostEvents();
    if (host::QuitRequested()) return 0;
    const bool loading = s.quick_title && s.module->IsLoadingTitle();
    // The replay queue is authoritative input, not a global speed control.
    // It may retain frames while command/result dispatch or local EMI loading
    // prevents consumption. Keep gameplay, UI and audio at retail cadence;
    // only the existing offline/title-loading shortcut may accelerate.
    const unsigned speed = loading ? 8U : 1U;
    const auto plan = s.loop->BeginTick(speed);
    if (s.online.replay_backlog > 8 && plan.vblanks && !plan.slept) {
      BOF3_TRACE_EVENT("online_pacing",
                       "backlog={} phase={} activity={} round_phase={} consumed={} speed={}",
                       s.online.replay_backlog, s.online.phase, s.online.activity,
                       s.online.command_phase, s.online.replay_consumed, speed);
    }
    if (plan.slept || !plan.vblanks) return 1;
    bool running = true;
    for (unsigned i = 0; i < plan.vblanks && running; ++i) {
      auto input = pad;
      switch (s.online.phase) {
        case BOF3_ONLINE_LOADING:
        case BOF3_ONLINE_SPAWN_FAILED:
          input = 0;
          break;
        case BOF3_ONLINE_RETURNING:
          input = (*vsync % 30 < 5) ? 0x0008 : 0;
          break;
      }
      const auto step = s.machine->RunVBlank({.port1 = input});
      *vsync = step.vsync;
      running = step.running;
      if(s.video->material_error())return -1;
      if (running) {
        s.audio->PushVBlank(s.machine->Audio(), speed);
        trace_audio(*s.audio, step.vsync, speed);
      }
      if (loading && !s.module->IsLoadingTitle()) break;
    }
    // The native presentation boundary holds the actual displayed buffer
    // while a replica waits. Do not guess from stale pre-tick network state;
    // every real scanout, including intentional fades, can be captured.
    if (running) capture_frame(s, *frame);
    (void)s.loop->EndTick(host::HostVideo(), plan, false, true);
    return running ? 1 : 0;
  } catch (...) {
    return -1;
  }
}

extern "C" void bof3_online_exchange_v14(const Bof3OnlineInput *input, Bof3OnlineOutput *output) {
  if (!session) return;
  session->exchange_online(input, &session->online);
  *output = session->online;
}

namespace {
unsigned le16(const uint8_t* p) { return unsigned(p[0])|(unsigned(p[1])<<8); }
int signed16(const uint8_t* p) { const int n=le16(p);return n<32768?n:n-65536; }
int signed8(uint8_t n) { return n<128?n:int(n)-256; }

// Source inventory mirrors Area_CellUpload, Area_DrawPartQuads,
// Area_DrawPartAnimation and Area_SceneDrawSprite. No arbitrary raw
// descriptor, texture/palette address, or code is accepted.
// Floor painting redirects a cell to an original, resident texture descriptor.
// Linked wall art and order-table flag bits must remain structurally identical.
unsigned terrain_edges(const uint8_t* bytes,unsigned w,unsigned h,unsigned x,unsigned y) {
  auto c=[&](unsigned cx,unsigned cy,unsigned i){return signed8(bytes[0x30+4*(cy*w+cx)+i]);};
  const bool south=y+1<h&&(c(x,y+1,0)<c(x,y,2)||c(x,y+1,1)<c(x,y,3));
  const bool east=x+1<w&&(c(x+1,y,0)<c(x,y,1)||c(x+1,y,2)<c(x,y,3));
  return unsigned(south)|2u*unsigned(east);
}
bool validate_terrain_paint(const uint8_t* a,const uint8_t* b,size_t n,unsigned w,unsigned h,unsigned grid) {
  const size_t tiles=grid+((w*h+1)&~1u)*2;
  bool changed=false;
  for(unsigned i=0;i<w*h;i++)if(le16(a+grid+2*i)!=le16(b+grid+2*i)){changed=true;break;}
  if(!changed)return true;
  std::array<uint8_t,65536> known{};
  for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
    const unsigned tile=le16(a+grid+2*(y*w+x)),mask=terrain_edges(a,w,h,x,y);
    const unsigned walls=unsigned(bool(mask&1))+unsigned(bool(mask&2));
    if(tile&&tiles+4u*(tile+1+walls)<=n)known[tile]|=uint8_t(1u<<mask);
  }
  for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
    const unsigned pos=y*w+x,old=le16(a+grid+2*pos),now=le16(b+grid+2*pos);
    if(old==now)continue;
    const unsigned mask=terrain_edges(a,w,h,x,y),walls=unsigned(bool(mask&1))+unsigned(bool(mask&2));
    if(!old||!now||x==0||x>=w-1||y==0||y>=h-1||mask!=terrain_edges(b,w,h,x,y)||!(known[now]&(1u<<mask)))return false;
    const size_t old_off=tiles+4u*old,new_off=tiles+4u*now;
    if(old_off+4u*(1+walls)>n||new_off+4u*(1+walls)>n)return false;
    if((le32(a+old_off)&0x40004000u)!=(le32(a+new_off)&0x40004000u))return false;
    for(unsigned slot=1;slot<=walls;slot++)if(le32(a+old_off+4*slot)!=le32(a+new_off+4*slot))return false;
  }
  return true;
}

struct DonorSource {
  std::vector<uint8_t> raw,map;
};
bool read_donor(Session& session,unsigned id,DonorSource& donor) {
  if(id>=std::size(kAreaDonorCatalog))return false;
  const auto& known=kAreaDonorCatalog[id];
  auto raw=session.disc->ReadFile(known.path);
  if(!raw||raw->size()!=known.size||raw->size()<0x800||
     le32(raw->data()+4)!=1||std::memcmp(raw->data()+8,"MATH_TBL",8))return false;
  BCRYPT_ALG_HANDLE alg=nullptr;
  if(BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA1_ALGORITHM,nullptr,0)<0)return false;
  std::array<unsigned char,20> hash{};
  auto rc=BCryptHash(alg,nullptr,0,raw->data(),static_cast<ULONG>(raw->size()),hash.data(),static_cast<ULONG>(hash.size()));
  BCryptCloseAlgorithmProvider(alg,0);
  if(rc<0)return false;
  constexpr char hex[]="0123456789abcdef";
  for(unsigned i=0;i<hash.size();++i)
    if(hex[hash[i]>>4]!=known.sha1[2*i]||hex[hash[i]&15]!=known.sha1[2*i+1])return false;
  const unsigned count=le32(raw->data());
  if(!count||count>(0x800-16)/16)return false;
  size_t pos=0x800;
  for(unsigned i=0;i<count;++i){
    const auto* e=raw->data()+16+16*i;const size_t n=le32(e);
    if(!n||pos>raw->size()||n>raw->size()-pos)return false;
    if(le32(e+4)==0x80104000){
      if(!donor.map.empty()||le16(e+12)||n<0x30||n>0x28000||le32(raw->data()+pos)!=le32(e+8))return false;
      donor.map.assign(raw->begin()+pos,raw->begin()+pos+n);
    }
    pos+=(n+0x7ff)&~size_t(0x7ff);
  }
  donor.raw=std::move(*raw);return !donor.map.empty();
}
// Source width references cap authored footprint classes, never introduce
// movement absent from the generated geometry or inject raw donor bytes.
unsigned intersect_native_width(unsigned a,unsigned b) {
  if(!a||!b)return 0;
  const unsigned ae=(a-1)>>2,be=(b-1)>>2;
  if(ae<be)return a;
  if(be<ae)return b;
  return 4*ae+1+((a-1)&(b-1)&3);
}
bool source_width_table(const DonorSource& donor,const uint8_t*& data,size_t& n) {
  data=nullptr;n=0;
  const auto* raw=donor.raw.data();size_t pos=0x800;
  const unsigned count=le32(raw);
  for(unsigned i=0;i<count;++i){
    const auto* e=raw+16+16*i;const size_t bytes=le32(e);
    if(pos>donor.raw.size()||bytes>donor.raw.size()-pos)return false;
    if(le16(e+12)==0&&le32(e+4)==0x80032000u){
      if(data||bytes>0x1800||bytes<(unsigned(donor.map[0])*donor.map[1]+1)/2)return false;
      data=raw+pos;n=bytes;
    }
    pos+=(bytes+0x7ff)&~size_t(0x7ff);
  }
  return data!=nullptr;
}
bool apply_source_width_regions(Session& s,const uint8_t* rows,unsigned count,const uint8_t* map,unsigned w,unsigned h,unsigned code,unsigned grid,
                                std::vector<uint8_t>& width,std::unordered_map<unsigned,DonorSource>& donors) {
  unsigned budget=0;
  if(!count||count>32||width.size()!=(w*h+1)/2)return false;
  std::vector<uint8_t> border_proved(w*h,0);
  for(unsigned k=0;k<count;++k){
    const auto* r=rows+32*k;
    const unsigned id=le32(r),sx=le32(r+4),sy=le32(r+8),dx=le32(r+12),dy=le32(r+16),rw=le32(r+20),rh=le32(r+24);
    const auto z=int32_t(le32(r+28));
    if(id>=200||!sx||!sy||!dx||!dy||sx>254||sy>254||dx>=w-1||dy>=h-1||!rw||!rh||rw>BOF3_CUSTOM_MAX_AXIS||rh>BOF3_CUSTOM_MAX_AXIS||rw>w-1-dx||rh>h-1-dy||z<-255||z>255)return false;
    budget+=rw*rh;if(budget>32768)return false;
    if(!donors.count(id)){DonorSource d;if(!read_donor(s,id,d))return false;donors.emplace(id,std::move(d));}
    const auto& donor=donors.at(id);const auto* a=donor.map.data();
    const unsigned sw=a[0],sh=a[1],cells=sw*sh,sg=4u*le16(a+2),sc=4u*le16(a+0x14);
    if(sw<3||sh<3||sx>=sw-1||sy>=sh-1||rw>sw-1-sx||rh>sh-1-sy||sc!=0x30+4*cells||sg!=sc+((cells+3)&~3u)||sg+2*cells>donor.map.size())return false;
    const uint8_t* source_width=nullptr;size_t size=0;
    if(!source_width_table(donor,source_width,size))return false;
    // The outer map ring never has a native floor primitive. Its east/south
    // neighbor corners still affect the visible interior wall. Only exact
    // original edge geometry in a matched source-width region can differ.
    for(bool east:{true,false}){
      const unsigned sb=east?sx+rw:sy+rh,db=east?dx+rw:dy+rh;
      if(sb!=(east?sw-1:sh-1)||db!=(east?w-1:h-1))continue;
      for(unsigned j=0;j<(east?rh:rw);++j){
        const unsigned src=east?(sy+j)*sw+sb:sb*sw+sx+j;
        const unsigned dst=east?(dy+j)*w+db:db*w+dx+j;
        if(!le16(a+sg+2*(src-(east?1:sw))))continue;
        bool exact=true;
        for(unsigned c=0;c<4;++c)if(signed8(a[48+4*src+c])+z!=signed8(map[48+4*dst+c])){exact=false;break;}
        if(exact)border_proved[dst]=1;
      }
    }
    for(unsigned yy=0;yy<rh;++yy)for(unsigned xx=0;xx<rw;++xx){
      const unsigned src=(sy+yy)*sw+sx+xx,dst=(dy+yy)*w+dx+xx;
      if((a[sc+src]&&a[sc+src]!=0xc0)||(map[code+dst]&&map[code+dst]!=0xc0)||!le16(a+sg+2*src)||!le16(map+grid+2*dst))continue;
      bool same=true;
      for(unsigned j=0;j<4;++j)if(signed8(a[48+4*src+j])+z!=signed8(map[48+4*dst+j])){same=false;break;}
      if(!same)continue;
      const unsigned shift=(dst&1)?0:4,src_shift=(src&1)?0:4;
      const unsigned old=(width[dst/2]>>shift)&15u,reference=(source_width[src/2]>>src_shift)&15u;
      const unsigned cap=intersect_native_width(old,reference);
      width[dst/2]=uint8_t((width[dst/2]&~(15u<<shift))|(cap<<shift));
    }
  }
  const auto base=signed8(map[48]);
  for(unsigned y=0;y<h;++y)for(unsigned x=0;x<w;++x){
    if(!(!x||!y||x==w-1||y==h-1))continue;
    const unsigned i=y*w+x;
    for(unsigned c=0;c<4;++c)
      if(signed8(map[48+4*i+c])!=base&&!border_proved[i])return false;
  }
  return true;
}
// Native walking class references are checked independently of the editor.
bool source_walk_code(unsigned code) { return (code&0xf0u)==0x20u||code==0x60||code==0xc0||code==0x30||code==0xb3||code==0xd0; }
// Native ordinary cells can have steep geometry while their reach width is
// zero. Such cells are not open footprint members.
bool steep_ordinary_cell(const uint8_t* map,unsigned cell) {
  const auto* q=map+0x30+4*cell;
  return std::abs(signed8(q[1])-signed8(q[0]))>8||std::abs(signed8(q[2])-signed8(q[0]))>8||
         std::abs(signed8(q[3])-signed8(q[1]))>8||std::abs(signed8(q[3])-signed8(q[2]))>8;
}
bool source_walk_proofs(Session& s,const uint8_t* rows,unsigned count,const uint8_t* map,unsigned w,unsigned h,unsigned code,unsigned grid,
                        std::vector<uint8_t>& width,std::unordered_map<unsigned,DonorSource>& donors,
                        const std::unordered_map<unsigned,unsigned>& gate_sides,const std::unordered_map<unsigned,unsigned>& gate_sources) {
  if(!count||count>w*h||width.size()!=(w*h+1)/2)return false;
  const unsigned cells=w*h;
  std::unordered_set<unsigned> proved;
  std::unordered_map<unsigned,std::array<unsigned,3>> split_sources;
  std::unordered_map<unsigned,std::array<int,4>> ladder_sources;
  std::unordered_map<unsigned,unsigned> ladder_caps;
  for(unsigned i=0;i<count;++i){
    const auto* r=rows+16*i;
    const unsigned dst=le32(r),id=le32(r+4),src=le32(r+8);
    const int z=int32_t(le32(r+12));
    if(dst>=cells||dst%w==0||dst%w>=w-1||dst/w==0||dst/w>=h-1||id>=200||z<-255||z>255||!proved.insert(dst).second)return false;
    if(!donors.count(id)){DonorSource d;if(!read_donor(s,id,d))return false;donors.emplace(id,std::move(d));}
    const auto& d=donors.at(id);const auto* a=d.map.data();
    const unsigned sw=a[0],sh=a[1],scells=sw*sh,sg=4u*le16(a+2),sc=4u*le16(a+0x14);
    if(sw<3||sh<3||src>=scells||src%sw==0||src%sw>=sw-1||src/sw==0||src/sw>=sh-1||sc!=0x30+4*scells||sg!=sc+((scells+3)&~3u)||sg+2*scells>d.map.size())return false;
    const unsigned native=a[sc+src];
    if((!source_walk_code(native)&&!(native==0&&steep_ordinary_cell(a,src)))||map[code+dst]!=native||!le16(a+sg+2*src)||!le16(map+grid+2*dst))return false;
    for(unsigned k=0;k<4;++k)if(signed8(a[48+4*src+k])+z!=signed8(map[48+4*dst+k]))return false;
    const uint8_t* swidth=nullptr;size_t n=0;
    if(!source_width_table(d,swidth,n))return false;
    const unsigned shift=(dst&1)?0:4,src_shift=(src&1)?0:4;
    const unsigned own=(width[dst/2]>>shift)&15u,orig=(swidth[src/2]>>src_shift)&15u;
    if(native!=0xc0&&native!=0xb3&&(orig||own))return false;
    if(native==0xb3){
      if(own||(orig!=0&&orig!=1&&orig!=3))return false;
      ladder_sources.emplace(dst,std::array<int,4>{int(id),int(src),int(sw),z});
      ladder_caps.emplace(dst,orig);
    }
    if((native&0xf0u)==0x20u&&z==0)split_sources.emplace(dst,std::array<unsigned,3>{id,src%sw,src/sw});
    const unsigned cap=intersect_native_width(own,orig);
    width[dst/2]=uint8_t((width[dst/2]&~(15u<<shift))|(cap<<shift));
  }
  for(const auto& [dst,original]:ladder_caps){
    unsigned cap=original;
    const auto& r=ladder_sources.at(dst);
    const auto next=ladder_sources.find(dst+w);
    if(cap==3&&(next==ladder_sources.end()||next->second!=std::array<int,4>{r[0],r[1]+r[2],r[2],r[3]}))cap=1;
    const unsigned shift=(dst&1)?0:4;
    width[dst/2]=uint8_t((width[dst/2]&~(15u<<shift))|(cap<<shift));
  }
  for(unsigned i=0;i<cells;++i){
    const unsigned c=map[code+i];
    if(c==0&&le16(map+grid+2*i)&&steep_ordinary_cell(map,i)){
      if(!proved.count(i))return false;
      continue;
    }
    if(!source_walk_code(c)||proved.count(i))continue;
    if(c!=0xc0)return false;
    // A C0 belonging to an independently validated authored A trigger
    // already has an exit witness. All standalone C0 pads need disc proof.
    bool linked=false;
    for(int delta:{-1,1,-int(w),int(w)}){
      const unsigned k=unsigned(int(i)+delta);
      if(k>=cells)continue;
      const auto gate=gate_sides.find(k);
      if(gate==gate_sides.end()){if(map[code+k]==0xa1)linked=true;}
      else {
        const int approach=gate->second==1?-1:gate->second==2?1:gate->second==3?-int(w):int(w);
        if(unsigned(int(k)+approach)==i)linked=true;
      }
    }
    if(!linked)return false;
  }
  // Unequal non-approach sides of a native A2 gate may only adjoin
  // the exact original split-layer cell, from the same source area.
  for(const auto& [gate,source]:gate_sources){
    if(map[code+gate]!=0xa2)continue;
    for(int delta:{-1,1,-int(w),int(w)}){
      const unsigned k=unsigned(int(gate)+delta);
      if(k>=cells||(map[code+k]&0xf0u)!=0x20u)continue;
      const unsigned i=std::min(gate,k),j=std::max(gate,k);
      const bool east=j==i+1;
      const bool unequal=signed8(map[48+4*i+(east?1:2)])!=signed8(map[48+4*j])||
                         signed8(map[48+4*i+3])!=signed8(map[48+4*j+(east?2:1)]);
      if(!unequal)continue;
      const auto ref=split_sources.find(k);
      if(ref==split_sources.end()||ref->second!=std::array<unsigned,3>{source,k%w,k/w})return false;
    }
  }
  return true;
}
struct AnimationFrame {
  unsigned donor_id=0;
  size_t group_offset=0,index=0;
  std::string sequence;
};
// Native op16 run begins at four packed vertices, then period, count,
// cumulative thresholds and aligned descriptor table. Bounds are checked
// independently of the GDScript materializer.
bool animation_span(const uint8_t* a,size_t v,size_t stop,size_t& first,size_t& end) {
  if(v>stop||stop-v<20)return false;
  const unsigned period=a[v+16],count=a[v+17];
  if(!period||!count||count>32)return false;
  first=v+16+4*((count+5)>>2);end=first+4*count;
  if(end>stop)return false;
  unsigned previous=0;
  for(unsigned j=0;j<count;++j) {
    const unsigned threshold=a[v+18+j];
    if(threshold<=previous||!le32(a+first+4*j))return false;
    previous=threshold;
  }
  return previous==period;
}
std::string animation_sequence(const uint8_t* a,size_t v,size_t end) {
  return std::string(reinterpret_cast<const char*>(a+v+16),end-v-16);
}
bool native_plant_op(unsigned op){
  return (op>=1&&op<=3)||(op>=5&&op<=9)||(op>=49&&op<=51)||(op>=53&&op<=57);
}
// Source side scenery is indexed independently of floor descriptors. The
// original renderer samples the record cell and west/north neighbor corners.
bool native_void_side_support(const uint8_t* a,unsigned grid,unsigned w,unsigned h,unsigned x,unsigned y,unsigned op) {
  if(op<63||op>74||!x||!y||x>=w-1||y>=h-1)return false;
  const unsigned type=(op-63)>>1,count=type<4?1:2,side=type<4?type:(type-4)*2;
  for(unsigned i=0;i<count;++i){
    const bool west=(side+i)&1;
    const unsigned nx=x-unsigned(west),ny=y-unsigned(!west);
    if(!nx||!ny||!le16(a+grid+2*(ny*w+nx)))return false;
  }
  return true;
}
std::array<int,2> native_side_heights(const uint8_t* a,unsigned w,unsigned x,unsigned y,unsigned side) {
  const auto* p=a+0x30+4*(y*w+x);
  const bool west=side&1;
  const auto* q=p-(west?4:4*w);
  const int a0=signed8(p[0]),a1=signed8(p[west?2:1]),b0=signed8(q[west?1:2]),b1=signed8(q[3]);
  return (b0>a0||b1>a1)?std::array<int,2>{b0,b1}:std::array<int,2>{a0,a1};
}
// Scene storage can lie on the native invisible outer ring. Preserve only
// a complete, exact original draw record at its original coordinates and
// original raw relief; the destination ring stays non-walkable.
bool native_hidden_side_source(const uint8_t* a,unsigned grid,unsigned w,unsigned h,unsigned x,unsigned y,unsigned op) {
 if(op<63||op>74||x<2||y<2||x>=w-1||y>=h-1)return false;
 return !le16(a+grid+2*(y*w+x))&&!le16(a+grid+2*(y*w+x-1))&&!le16(a+grid+2*((y-1)*w+x));
}
bool source_hidden_side_matches(const DonorSource& donor,const uint8_t* b,unsigned grid,unsigned w,unsigned h,unsigned x,unsigned y,unsigned sx,unsigned sy,unsigned op) {
 const auto* a=donor.map.data();const size_t n=donor.map.size();
 if(n<0x30||a[0]!=w||a[1]!=h||x!=sx||y!=sy)return false;
 const unsigned sg=4u*le16(a+2),sc=4u*le16(a+0x14);
 if(sc!=0x30+4u*w*h||sg!=sc+((w*h+3)&~3u)||sg+2u*w*h>n)return false;
 if(!native_hidden_side_source(a,sg,w,h,x,y,op)||!native_hidden_side_source(b,grid,w,h,x,y,op))return false;
 for(const auto cell:{std::array<unsigned,2>{x,y},std::array<unsigned,2>{x-1,y},std::array<unsigned,2>{x,y-1}}){
  const unsigned i=cell[1]*w+cell[0];
  if(le32(a+0x30+4*i)!=le32(b+0x30+4*i))return false;
 }
 return true;
}
bool source_side_record_cell(const DonorSource& donor,unsigned offset,unsigned op,unsigned& sx,unsigned& sy) {
 const auto* a=donor.map.data();const size_t n=donor.map.size();
 if(n<0x30||op<63||op>74)return false;
 const unsigned w=a[0],h=a[1];
 size_t p=4u*le16(a+0x24);
 if(w<3||h<3||p<0x30||p+4>n)return false;
 while(p+4<=n&&le32(a+p)){
  const size_t end=p+4u*le16(a+p+2);
  if(end<=p+4||end>n)return false;
  for(size_t r=p+4;r<end;){
   if(r+4>end)return false;
   const size_t stride=4u*a[r+2];
   if(stride<4||r+stride>end)return false;
   if(r==offset){sx=a[p+1];sy=a[p];return stride==4&&a[r+3]==op&&sx>0&&sy>0&&sx<w&&sy<h;}
   r+=stride;
  }
  p=end;
 }
 return false;
}
bool source_outer_side_plant_matches(const DonorSource& donor,unsigned offset,const uint8_t* b,unsigned grid,unsigned w,unsigned h,unsigned x,unsigned y,unsigned op) {
  const auto* a=donor.map.data();const size_t n=donor.map.size();
  if(n<0x30||w<3||h<3||!x||!y||x>=w||y>=h||(x!=w-1&&y!=h-1)||a[0]!=w||a[1]!=h||(!native_plant_op(op)&&(op<63||op>74)))return false;
  const unsigned sg=4u*le16(a+2),sc=4u*le16(a+0x14);
  if(sc!=0x30+4u*w*h||sg!=sc+((w*h+3)&~3u)||sg+2u*w*h>n)return false;
  for(const auto cell: {std::array<unsigned,2>{x,y},std::array<unsigned,2>{x-1,y},std::array<unsigned,2>{x,y-1}}){
    const unsigned cx=cell[0],cy=cell[1],i=cy*w+cx;
    if(le32(a+0x30+4*i)!=le32(b+0x30+4*i))return false;
    if((cx==w-1||cy==h-1)&&le16(b+grid+2*i))return false;
  }
  size_t p=4u*le16(a+0x24);
  if(p<0x30||p+4>n)return false;
  while(p+4<=n&&le32(a+p)){
    const size_t end=p+4u*le16(a+p+2);
    if(end<=p+4||end>n)return false;
    for(size_t r=p+4;r<end;){
      if(r+4>end)return false;
      const size_t stride=4u*a[r+2];
      if(stride<4||r+stride>end)return false;
      if(r==offset)return stride==4&&a[r+3]==op&&a[p+1]==x&&a[p]==y;
      r+=stride;
    }
    p=end;
  }
  return false;
}
bool source_void_side_matches(const DonorSource& donor,unsigned offset,const uint8_t* b,unsigned grid,unsigned w,unsigned h,unsigned x,unsigned y,unsigned op) {
  const auto* a=donor.map.data();const size_t n=donor.map.size();
  if(n<0x30||!native_void_side_support(b,grid,w,h,x,y,op))return false;
  const unsigned sw=a[0],sh=a[1],sg=4u*le16(a+2),sc=4u*le16(a+0x14);
  if(sw<3||sh<3||sc!=0x30+4u*sw*sh||sg!=sc+((sw*sh+3)&~3u)||sg+2u*sw*sh>n)return false;
  size_t p=4u*le16(a+0x24);
  if(p<0x30||p+4>n)return false;
  while(p+4<=n&&le32(a+p)){
    const size_t end=p+4u*le16(a+p+2);
    if(end<=p+4||end>n)return false;
    for(size_t r=p+4;r<end;){
      if(r+4>end)return false;
      const size_t stride=4u*a[r+2];
      if(stride<4||r+stride>end)return false;
      if(r==offset){
        const unsigned sx=a[p+1],sy=a[p];
        if(stride!=4||a[r+3]!=op||!native_void_side_support(a,sg,sw,sh,sx,sy,op)||le16(a+sg+2*(sy*sw+sx)))return false;
        const unsigned type=(op-63)>>1,count=type<4?1:2,side=type<4?type:(type-4)*2;
        for(unsigned i=0;i<count;++i)if(native_side_heights(a,sw,sx,sy,side+i)!=native_side_heights(b,w,x,y,side+i))return false;
        return true;
      }
      r+=stride;
    }
    p=end;
  }
  return false;
}
// A zero east descriptor means no primitive, not a transparent borrowed texture.
// Match the occupied donor floor and both cells' exact signed corners up to
// a uniform vertical translation; never infer suppression from a missing wall.
bool source_suppressed_east(const DonorSource& donor,unsigned offset,unsigned floor_offset,
                            const uint8_t* map,unsigned w,unsigned h,unsigned grid,unsigned x,unsigned y) {
  const auto* a=donor.map.data();const size_t n=donor.map.size();
  if(n<0x30||offset<0x30||offset%4||offset>n-4||le32(a+offset)!=0||x<1||x>=w-1||y<1||y>=h-1)return false;
  const unsigned sw=a[0],sh=a[1],cells=sw*sh,sg=4u*le16(a+2),sc=4u*le16(a+0x14);
  if(sw<3||sh<3||sc!=0x30+4*cells||sg!=sc+((cells+3)&~3u)||sg+2*cells>n)return false;
  const unsigned tiles=sg+2*((cells+1)&~1u);
  const unsigned dst=y*w+x;
  auto shgt=[&](unsigned i,unsigned j){return signed8(a[0x30+4*i+j]);};
  auto dhgt=[&](unsigned i,unsigned j){return signed8(map[0x30+4*i+j]);};
  for(unsigned sy=1;sy<sh-1;++sy)for(unsigned sx=1;sx<sw-1;++sx){
    const unsigned src=sy*sw+sx,tile=le16(a+sg+2*src);
    if(!tile||tiles+4*tile!=floor_offset)continue;
    const bool south=shgt(src+sw,0)<shgt(src,2)||shgt(src+sw,1)<shgt(src,3);
    const bool east=shgt(src+1,0)<shgt(src,1)||shgt(src+1,2)<shgt(src,3);
    if(!east||floor_offset+4*(1u+unsigned(south))!=offset)continue;
    if(bool(le16(a+sg+2*(src+1)))!=bool(le16(map+grid+2*(dst+1))))continue;
    const int z=dhgt(dst,0)-shgt(src,0);
    bool same=true;
    for(unsigned k=0;k<8;++k)if(dhgt(dst,k)!=shgt(src,k)+z){same=false;break;}
    if(same)return true;
  }
  return false;
}

bool donor_word(const DonorSource& donor,unsigned offset,unsigned category,uint32_t& word,AnimationFrame* animation=nullptr,bool floor_only=false) {
  const auto* a=donor.map.data();const size_t n=donor.map.size();
  if(offset<0x30||offset+4u>n||offset%4||category<1||(category>4&&(category<6||category>10)))return false;
  const unsigned w=a[0],h=a[1],cells=w*h,grid=4u*le16(a+2),code=4u*le16(a+0x14);
  if(w<3||h<3||code!=0x30+4*cells||grid!=code+((cells+3)&~3u)||grid+2*cells>n)return false;
  bool found=false;
  if(category<=2){
    const size_t tiles=grid+((cells+1)&~1u)*2;
    auto corner=[&](unsigned x,unsigned y,unsigned c){return signed8(a[0x30+4*(y*w+x)+c]);};
    for(unsigned y=0;y<h&&!found;++y)for(unsigned x=0;x<w&&!found;++x){
      const unsigned tile=le16(a+grid+2*(y*w+x));
      if(!tile)continue;
      const size_t o=tiles+4u*tile;
      const bool south=y+1<h&&(corner(x,y+1,0)<corner(x,y,2)||corner(x,y+1,1)<corner(x,y,3));
      const bool east=x+1<w&&(corner(x+1,y,0)<corner(x,y,1)||corner(x+1,y,2)<corner(x,y,3));
      found=category==1?(offset==o&&(!floor_only||(!south&&!east))):((south&&offset==o+4)||(east&&offset==o+(south?8:4)&&le32(a+offset)!=0));
    }
  }else{
    size_t q=4u*le16(a+0x24);
    if(q<0x30||q+4>n)return false;
    while(q+4<=n&&le32(a+q)&&!found){
      const size_t end=q+4u*le16(a+q+2);
      if(end<=q+4||end>n)return false;
      for(size_t r=q+4;r<end&&!found;){
        if(r+4>end)return false;
        const size_t stride=4u*a[r+2],stop=r+stride;
        if(stride<4||stop>end)return false;
        const unsigned op=a[r+3];
        if(category==3&&op==0){
          if((stride-4)%20)return false;
          for(size_t v=r+4;v+20<=stop;v+=20)if(offset==v+16)found=true;
        }else if((category==3||category==7)&&op==16){
          for(size_t v=r+4;v+20<=stop;){
            size_t first=0,finish=0;
            if(!animation_span(a,v,stop,first,finish))return false;
            if(category==3&&offset==first)found=true;
            if(category==7&&a[v+17]>1&&offset>=first&&offset<finish&&!( (offset-first)%4)) {
              found=true;
              if(animation) {
                animation->group_offset=v;animation->index=(offset-first)/4;
                animation->sequence=animation_sequence(a,v,finish);
              }
            }
            v=finish;
          }
        }else if(category>=8&&category<=9&&stride==4&&r==offset&&op>=63&&op<=74){
          const unsigned x=a[q+1],y=a[q],type=(op-63)>>1,count=type<4?1:2,side=type<4?type:(type-4)*2;
          if(!x||!y||x>=w||y>=h||category-8>=count||((x<w-1&&y<h-1)&&!le16(a+grid+2*(y*w+x))&&!native_void_side_support(a,grid,w,h,x,y,op)&&!native_hidden_side_source(a,grid,w,h,x,y,op)))return false;
          constexpr uint32_t side_words[]={0xb1800007u,0xb1810007u,0xbd800006u,0xbd810006u};
          word=side_words[side+category-8];return true;
        }else if(category==10&&stride==4&&r==offset&&op==15&&le16(a+r)==0){
          const unsigned x=a[q+1],y=a[q];
          if(x<2||!y||x>=w-1||y>=h-1||!le16(a+grid+2*(y*w+x))||!le16(a+grid+2*(y*w+x-1)))return false;
          word=0xBA009124u;return true;
        }else if(category==6&&stride==4&&r==offset&&native_plant_op(op)){
          // Area_DrawCellSpritePairs uses a fixed page 704,256 and
          // g_SpriteCellCluts for its nine native pair families.
          constexpr unsigned cluts[]={0,0,0,0,224,0,176,0,0};
          word=0xb0800000u|((cluts[(op&15)-1]>>4)<<24);
          return true;
        }else if(category==4&&op==39&&r+12<=stop&&a[r+8]&&a[r+9]){
          const unsigned frames=a[r+9];
          if(r+10+frames<=stop){
            unsigned i=0;while(i<frames&&!a[r+10+i])++i;
            const size_t box=r+((frames+5)>>2)*4+8*i+8;
            if(i<frames&&box+8<=stop&&offset==box+4)found=true;
          }
        }
        r=stop;
      }
      q=end;
    }
  }
  if(!found)return false;
  word=le32(a+offset);return (word!=0||category==1||category==2)&&!IsBorrowMarker(word);
}
// Source palette op80 copies one complete 16-color block from the
// selected threshold entry. Only resident, independent unconditional
// cycles are qualified here; conditional op82 dependencies stay static.
bool donor_palette_cycles(const DonorSource& src,unsigned palette_offset,unsigned palette_bytes,
                          const std::array<uint8_t,0x4000>& bank,const std::array<uint8_t,0x4000>& present,
                          BorrowedMaterial& material) {
  const auto* b=src.map.data();const size_t n=src.map.size();
  size_t p=4u*le16(b+0x22);
  if(p<0x30||p+4>n)return false;
  struct SourceCycle {
    unsigned period=0,dest=0;
    std::vector<std::pair<unsigned,unsigned>> frames;
  };
  std::vector<SourceCycle> cycles;
  std::unordered_set<unsigned> targets,conditional;
  const auto destination=[](uint32_t entry){return ((entry>>4)&255)*512+(entry&15)*32;};
  const auto origin=[](uint32_t entry){return ((entry>>16)&255)*512+((entry>>7)&0x1e0);};
  while(p+4<=n&&le32(b+p)){
    const size_t words=b[p+2],end=p+4*words;
    if(!words||end>n)return false;
    if(b[p+3]==0x80){
      SourceCycle cycle;cycle.period=b[p];unsigned previous=0;
      if(!cycle.period||words<2)return false;
      for(size_t q=p+4;q<end;q+=4){
        const uint32_t entry=le32(b+q);const unsigned until=entry>>24;
        if(!until){if(q!=p+4)return false;continue;} // initial native zero-threshold sentinel
        const unsigned dest=destination(entry),source=origin(entry);
        if(until<=previous||dest+32>bank.size()||source+32>bank.size()||
           (!cycle.frames.empty()&&dest!=cycle.dest))return false;
        cycle.dest=dest;cycle.frames.emplace_back(until,source);previous=until;
      }
      if(cycle.frames.empty()||previous<cycle.period)return false;
      targets.insert(cycle.dest);cycles.push_back(std::move(cycle));
    }else if(b[p+3]==0x82){
      for(size_t q=p+8;q<end;q+=4)conditional.insert(destination(le32(b+q)));
    }
    p=end;
  }
  if(p+4>n)return false;
  for(const auto& cycle:cycles){
    if(cycle.dest<palette_offset||cycle.dest+32>palette_offset+palette_bytes||conditional.count(cycle.dest))continue;
    BorrowedPaletteCycle next;next.period=cycle.period;next.word_offset=(cycle.dest-palette_offset)/4;
    bool qualified=true;
    for(auto [until,source]:cycle.frames){
      if(targets.count(source)||conditional.count(source)||
         std::find(present.begin()+source,present.begin()+source+32,0)!=present.begin()+source+32){qualified=false;break;}
      BorrowedPaletteFrame frame;frame.until=until;
      std::memcpy(frame.colors.data(),bank.data()+source,32);
      next.frames.push_back(frame);
    }
    if(qualified)material.cycles.push_back(std::move(next));
  }
  return true;
}
bool decode_borrowed(const DonorSource& src,unsigned offset,unsigned category,BorrowedMaterial& m,AnimationFrame* animation=nullptr,int orientation=-1,bool linked_cap=false) {
  if(!donor_word(src,offset,category,m.word,animation,orientation>=0&&!linked_cap))return false;
  if(orientation>=0){
    if(category!=1||orientation>7)return false;
    m.word=(m.word&~0x70000u)|(uint32_t(orientation)<<16);
  }
  m.native_uv=category==6;m.native_shade=category==10;
  const auto word=m.word;const unsigned sel=(word>>28)&3,pal=(word>>24)&15;
  const bool eight=!(word&0x80000000u);
  const unsigned x=320+128*sel,w=eight?128:64,clut_x=eight?0:16*pal,clut_y=483+(eight?pal:0);
  const unsigned palette_bytes=eight?512:32;
  const uint32_t pal_addr=0x80033800u+512u*(3+(eight?pal:0))+2u*clut_x;
  m.page_rect={int16_t(x),256,int16_t(w),256};
  m.palette_rect={int16_t(clut_x),int16_t(clut_y),int16_t(palette_bytes/2),1};
  m.page.resize(w*256/2);m.palette.resize(palette_bytes/4);
  std::array<uint8_t,32> strips{};
  std::array<uint8_t,512> palette_present{};
  std::array<uint8_t,0x4000> palette_bank{},bank_present{};
  const auto* raw=src.raw.data();size_t p=0x800;
  const unsigned count=le32(raw);
  for(unsigned i=0;i<count;++i){
    const auto* e=raw+16+16*i;const unsigned n=le32(e),addr=le32(e+4),kind=le16(e+12);
    if(p>src.raw.size()||n>src.raw.size()-p)return false;
    if(kind==3){
      const unsigned strip=(addr>>24)&63,row=(addr>>16)&31,cols=(addr>>8)&63;
      if(!cols||n%2048)return false;
      for(unsigned j=0;j<n/2048;++j){
        const unsigned sx=32*(strip+j%cols),sy=32*(row+j/cols);
        if(sx<x||sx>=x+w||sy<256||sy>=512)continue;
        const unsigned ix=sx-x,iy=sy-256;
        strips[(iy/32)*(w/32)+ix/32]=1;
        for(unsigned k=0;k<32;++k)
          std::memcpy(reinterpret_cast<uint8_t*>(m.page.data())+2*((iy+k)*w+ix),raw+p+2048*j+64*k,64);
      }
    }else if(kind==0){
      constexpr uint64_t bank_addr=0x80033800u;
      const uint64_t bank_start=std::max<uint64_t>(addr,bank_addr),bank_end=std::min<uint64_t>(uint64_t(addr)+n,bank_addr+palette_bank.size());
      if(bank_start<bank_end){
        std::memcpy(palette_bank.data()+bank_start-bank_addr,raw+p+bank_start-addr,bank_end-bank_start);
        std::fill(bank_present.begin()+bank_start-bank_addr,bank_present.begin()+bank_end-bank_addr,1);
      }
      const uint64_t start=std::max<uint64_t>(addr,pal_addr),end=std::min<uint64_t>(uint64_t(addr)+n,uint64_t(pal_addr)+palette_bytes);
      if(start<end){
        std::memcpy(reinterpret_cast<uint8_t*>(m.palette.data())+start-pal_addr,raw+p+start-addr,end-start);
        std::fill(palette_present.begin()+start-pal_addr,palette_present.begin()+end-pal_addr,1);
      }
    }
    p+=(n+0x7ff)&~size_t(0x7ff);
  }
  if(std::find(strips.begin(),strips.begin()+8*(w/32),0)!=strips.begin()+8*(w/32)||
     std::find(palette_present.begin(),palette_present.begin()+palette_bytes,0)!=palette_present.begin()+palette_bytes)return false;
  if(!donor_palette_cycles(src,pal_addr-0x80033800u,palette_bytes,palette_bank,bank_present,m))return false;
  // The opt-in custom blank cap route retains the same donor page and
  // palette cycles; only its UV orientation changed. Other paths stay gated.
  if(orientation>=0&&!m.cycles.empty()&&!linked_cap)return false;
  // Area_ApplyTileToQuad, including byte wrap and native orientation swaps.
  auto uv=[](unsigned u,unsigned v){return uint16_t((u&255)|((v&255)<<8));};
  const auto* b=src.map.data();const size_t size=src.map.size();
  if(word&0xf00u){
    const bool explicit_quad=(word&0x800u)!=0;
    const unsigned stride=explicit_quad?8:4;
    const size_t at=4u*le16(b+(explicit_quad?6:4)+4*sel)+(word&(explicit_quad?0x7ff:255))*stride;
    if(at<0x30||at+stride>size)return false;
    if(explicit_quad)m.uv={uv(b[at+3],b[at+2]),uv(b[at+1],b[at]),uv(b[at+7],b[at+6]),uv(b[at+5],b[at+4])};
    else{
      const unsigned u=b[at+3],v=b[at+2],du=b[at+1],dv=b[at];
      m.uv={uv(u,v),uv(u+du,v),uv(u,v+dv),uv(u+du,v+dv)};
    }
  }else{
    const unsigned u=(word&15)<<4,v=word&0xf0;
    m.uv={uv(u,v),uv(u+15,v),uv(u,v+15),uv(u+15,v+15)};
  }
  if(word&0x40000u)m.uv={m.uv[2],m.uv[0],m.uv[3],m.uv[1]};
  if(word&0x10000u)m.uv={m.uv[1],m.uv[0],m.uv[3],m.uv[2]};
  if(word&0x20000u)m.uv={m.uv[2],m.uv[3],m.uv[0],m.uv[1]};
  m.clut=uint16_t((clut_y<<6)|(clut_x>>4));
  m.tpage=uint16_t((eight?0x80:0)|(((word>>12)&3)<<5)|0x10|(x>>6));
  if(orientation>=0&&!m.cycles.empty()&&std::getenv("BOF3_M5_AREA_AUDIT")){
    // Independently report the native decoder's actual retained frames and UV.
    // The draw path uses the same palette bytes and cycle thresholds.
    std::vector<unsigned> ticks{0};
    for(const auto& cycle:m.cycles){
      unsigned start=0;
      for(const auto& frame:cycle.frames){
        if(start>=cycle.period)break;
        ticks.push_back(start);
        ticks.push_back(std::min(cycle.period,frame.until)-1);
        start=frame.until;
      }
      ticks.push_back(cycle.period);
    }
    std::sort(ticks.begin(),ticks.end());
    ticks.erase(std::unique(ticks.begin(),ticks.end()),ticks.end());
    for(unsigned tick:ticks){
      auto colors=m.palette;
      for(const auto& cycle:m.cycles){
        const unsigned select=tick%cycle.period+1;
        for(const auto& frame:cycle.frames)if(select<=frame.until){
          std::copy(frame.colors.begin(),frame.colors.end(),colors.begin()+cycle.word_offset);
          break;
        }
      }
      uint32_t hash=2166136261u;
      for(auto value:colors)hash=(hash^value)*16777619u;
      std::printf("M5_ANIMATED_CAP offset=%u orientation=%d tick=%u uv=%04x,%04x,%04x,%04x palette=%08x\n",offset,orientation,tick,unsigned(m.uv[0]),unsigned(m.uv[1]),unsigned(m.uv[2]),unsigned(m.uv[3]),hash);
    }
    std::fflush(stdout);
  }
  return true;
}

// Source-only custom corner recipes. The two source 16x16 swatches must
// share the native page, CLUT, lighting and ordering. We join palette indices
// in a private copy of that page; no pixels are sent over the world wire.
// Native AREA000..199 never enable this path.
bool donor_flat_corner_floor(const DonorSource& donor,unsigned offset) {
  const auto* a=donor.map.data();const size_t n=donor.map.size();
  if(n<0x30||offset%4||offset+4u>n)return false;
  const unsigned w=a[0],h=a[1],cells=w*h,grid=4u*le16(a+2),code=4u*le16(a+0x14);
  if(w<3||h<3||code!=0x30+4*cells||grid!=code+((cells+3)&~3u)||grid+2*cells>n)return false;
  const size_t tiles=grid+((cells+1)&~1u)*2;
  const auto height=[&](unsigned i,unsigned k){return signed8(a[0x30+4*i+k]);};
  for(unsigned y=1;y<h-1;++y)for(unsigned x=1;x<w-1;++x){
    const unsigned i=y*w+x,tile=le16(a+grid+2*i);
    if(!tile||tiles+4u*tile!=offset||(a[code+i]!=0&&a[code+i]!=0xc0))continue;
    const int z=height(i,0);
    if(height(i,1)!=z||height(i,2)!=z||height(i,3)!=z)continue;
    if(height(i+w,0)<z||height(i+w,1)<z||height(i+1,0)<z||height(i+1,2)<z)continue;
    return true;
  }
  return false;
}
// Cross-AREA masks are locally reconstructed from exact native witnesses by
// the Godot compiler. Only a digest of each qualified transient 256-bit mask
// is compiled here, not original art or a serialized mask.
bool qualified_blend_mask(const uint8_t* bits) {
  BCRYPT_ALG_HANDLE alg=nullptr;
  if(BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,nullptr,0)<0)return false;
  std::array<uint8_t,32> digest{};
  const auto rc=BCryptHash(alg,nullptr,0,const_cast<uint8_t*>(bits),32,digest.data(),unsigned(digest.size()));
  BCryptCloseAlgorithmProvider(alg,0);
  return rc>=0 && std::find(kNativeBlendMaskHashes.begin(),kNativeBlendMaskHashes.end(),digest)!=kNativeBlendMaskHashes.end();
}

bool blend_source_colors(const DonorSource& donor,unsigned offset,BorrowedMaterial& material,std::array<uint16_t,256>& pixels) {
  if(!donor_flat_corner_floor(donor,offset)||!decode_borrowed(donor,offset,1,material)||!material.cycles.empty()||(material.word&0x8f00u))return false;
  const bool eight=!(material.word&0x80000000u);
  const unsigned row_bytes=eight?256u:128u;
  const auto* page=reinterpret_cast<const uint8_t*>(material.page.data());
  const auto* colors=reinterpret_cast<const uint8_t*>(material.palette.data());
  const auto u=[&](unsigned i){return int(material.uv[i]&255u);};
  const auto v=[&](unsigned i){return int(material.uv[i]>>8);};
  for(unsigned y=0;y<16;++y)for(unsigned x=0;x<16;++x){
    const int sx=u(0)+(u(1)-u(0))*int(x)/15+(u(2)-u(0))*int(y)/15;
    const int sy=v(0)+(v(1)-v(0))*int(x)/15+(v(2)-v(0))*int(y)/15;
    if(sx<0||sx>255||sy<0||sy>255)return false;
    const unsigned byte=page[unsigned(sy)*row_bytes+unsigned(sx)/(eight?1u:2u)];
    const unsigned index=eight?byte:((byte>>((unsigned(sx)&1u)*4u))&15u);
    const uint16_t color=le16(colors+2*index);
    if(!color)return false; // Both original inputs must be entirely opaque.
    pixels[y*16+x]=color;
  }
  return true;
}

bool blend_indexed_layer(BorrowedMaterial& material,const std::array<uint16_t,256>& pixels,unsigned turn) {
  // Only the directly sampled 16x16 pixels are temporarily loaded into
  // the original source texture-page origin; restore that exact 8-word
  // rectangle and the 256-entry CLUT afterwards. No whole-page allocation.
  const int16_t x=material.page_rect.x;
  material.page_rect={x,256,8,16};material.palette_rect={0,483,256,1};
  material.page.assign(64,0u);material.palette.assign(128,0u);
  material.cycles.clear();material.native_uv=false;material.native_shade=false;
  material.clut=uint16_t(483u<<6);material.tpage=uint16_t(0x80u|0x10u|(unsigned(x)>>6));
  material.uv={0u,15u,0x0f00u,0x0f0fu};
  for(unsigned i=0;i<turn;++i)material.uv={material.uv[2],material.uv[0],material.uv[3],material.uv[1]};
  auto* page=reinterpret_cast<uint8_t*>(material.page.data());
  auto* palette=reinterpret_cast<uint16_t*>(material.palette.data());
  std::unordered_map<uint16_t,unsigned> indices;
  unsigned next=0;
  if(std::find(pixels.begin(),pixels.end(),0u)!=pixels.end()){indices.emplace(0u,0u);next=1;}
  for(unsigned i=0;i<256;++i){
    auto it=indices.find(pixels[i]);
    if(it==indices.end()){
      if(next>=256)return false;
      palette[next]=pixels[i];it=indices.emplace(pixels[i],next++).first;
    }
    page[i]=uint8_t(it->second);
  }
  return true;
}

bool decode_cross_blend(const DonorSource& background,unsigned offset,const DonorSource& foreground,unsigned foreground_offset,
                        const uint8_t* bits,unsigned turn,unsigned id,BorrowedMaterial& material) {
  if(turn>3||!qualified_blend_mask(bits))return false;
  BorrowedMaterial other;
  std::array<uint16_t,256> a{},b{},merged{},second{};
  if(!blend_source_colors(background,offset,material,a)||!blend_source_colors(foreground,foreground_offset,other,b))return false;
  const unsigned shade_a=(material.word>>16)&0xf8u,shade_b=(other.word>>16)&0xf8u;
  const bool dual=shade_a!=shade_b;
  const auto selected=[&](unsigned i){return (bits[i/8]>>(i%8))&1u;};
  for(unsigned i=0;i<256;++i){
    if(selected(i)){if(dual)second[i]=b[i];else merged[i]=b[i];}
    else merged[i]=a[i];
  }
  if(!blend_indexed_layer(material,merged,turn))return false;
  material.cross_blend=true;
  if(dual){
    if(!blend_indexed_layer(other,second,turn))return false;
    material.secondary=std::make_unique<BorrowedMaterial>(std::move(other));
  }
  if(std::getenv("BOF3_M5_AREA_AUDIT")){
    // Audit the emitted palette bytes, bitmap and UVs, not merely the
    // input colors. Two shade layers are mutually exclusive at each texel.
    uint32_t hash=2166136261u;
    const auto color_at=[](const BorrowedMaterial& layer,unsigned x,unsigned y)->uint16_t{
      const auto u=[&](unsigned i){return int(layer.uv[i]&255u);};
      const auto v=[&](unsigned i){return int(layer.uv[i]>>8);};
      const unsigned sx=unsigned(u(0)+(u(1)-u(0))*int(x)/15+(u(2)-u(0))*int(y)/15);
      const unsigned sy=unsigned(v(0)+(v(1)-v(0))*int(x)/15+(v(2)-v(0))*int(y)/15);
      const unsigned index=reinterpret_cast<const uint8_t*>(layer.page.data())[sy*16+sx];
      return le16(reinterpret_cast<const uint8_t*>(layer.palette.data())+2*index);
    };
    for(unsigned y=0;y<16;++y)for(unsigned x=0;x<16;++x){
      unsigned color=color_at(material,x,y),shade=shade_a;
      if(material.secondary){
        const unsigned next=color_at(*material.secondary,x,y);
        if(bool(color)==bool(next))return false;
        if(next){color=next;shade=shade_b;}
      }
      if(!color)return false;
      hash=(hash^(color|(shade<<16)))*16777619u;
    }
    std::printf("M5_NATIVE_CROSS_BLEND id=%u hash=%08x shade=%u,%u turn=%u layers=%u\n",id,hash,shade_a,shade_b,turn,dual?2u:1u);
    std::fflush(stdout);
  }
  return true;
}

// Three opaque materials: the verified binary contours are joined exactly,
// with an independently verified foreground divider for overlap. Each
// output texel belongs to exactly one original source, preserving its shade.
bool triple_labels(const uint8_t* extra,std::array<uint8_t,256>& classes) {
  const unsigned flags=le32(extra+20);
  if(flags&~511u)return false;
  const auto* one=extra+24;const auto* two=extra+56;const auto* split=extra+88;
  const bool divider=(flags&256u)!=0;
  if(!qualified_blend_mask(one)||!qualified_blend_mask(two)||
     (divider?!qualified_blend_mask(split):std::any_of(split,split+32,[](uint8_t v){return v!=0;})))return false;
  const auto bit=[](const uint8_t* b,unsigned i){return (b[i/8]>>(i%8))&1u;};
  std::array<unsigned,4> labels{};
  std::array<unsigned,3> counts{},corners{};
  for(unsigned k=0;k<4;++k){
    labels[k]=(flags>>(2*k))&3u;if(labels[k]>2)return false;++corners[labels[k]];
    unsigned a=0,b=0,d=0;
    for(unsigned y=0;y<4;++y)for(unsigned x=0;x<4;++x){
      const unsigned i=((k&2)?15-y:y)*16+((k&1)?15-x:x);
      a+=bit(one,i)==unsigned(labels[k]==1);
      b+=bit(two,i)==unsigned(labels[k]==2);
      d+=bit(split,i)==unsigned(labels[k]==2);
    }
    if(a<12||b<12||(divider&&labels[k]!=0&&d<12))return false;
  }
  if(std::any_of(corners.begin(),corners.end(),[](unsigned n){return n==0;}))return false;
  bool overlap=false;
  for(unsigned i=0;i<256;++i){
    const bool a=bit(one,i),b=bit(two,i);overlap|=a&&b;
    classes[i]=uint8_t(a&&b?(bit(split,i)?2:1):a?1:b?2:0);
    ++counts[classes[i]];
  }
  if(overlap!=divider||*std::min_element(counts.begin(),counts.end())<12)return false;
  for(unsigned k=0;k<4;++k){
    unsigned good=0;
    for(unsigned y=0;y<4;++y)for(unsigned x=0;x<4;++x)
      good+=classes[((k&2)?15-y:y)*16+((k&1)?15-x:x)]==labels[k];
    if(good<12)return false;
  }
  constexpr unsigned edges[4][2]={{0,1},{0,2},{1,3},{2,3}};
  for(unsigned e=0;e<4;++e){
    const unsigned a=labels[edges[e][0]],b=labels[edges[e][1]];
    unsigned na=0,nb=0,prior=3;bool direct=false;
    for(unsigned i=0;i<16;++i){
      const unsigned v=classes[e==0?i:e==1?16*i:e==2?16*i+15:240+i];
      na+=v==a;nb+=v==b;direct|=(prior==a&&v==b)||(prior==b&&v==a);prior=v;
    }
    if(a==b){if(na<12)return false;}
    else if(na+nb<14||!na||!nb||!direct)return false;
  }
  return true;
}
bool decode_triple_blend(const DonorSource& a,unsigned ao,const DonorSource& b,unsigned bo,
                         const DonorSource& c,unsigned co,const uint8_t* extra,unsigned turn,unsigned id,BorrowedMaterial& material) {
  if(turn>3)return false;
  std::array<uint8_t,256> classes{};
  if(!triple_labels(extra,classes))return false;
  BorrowedMaterial other,third;
  std::array<BorrowedMaterial*,3> src{&material,&other,&third};
  std::array<std::array<uint16_t,256>,3> colors{},layers{};
  if(!blend_source_colors(a,ao,material,colors[0])||!blend_source_colors(b,bo,other,colors[1])||
     !blend_source_colors(c,co,third,colors[2]))return false;
  std::array<unsigned,3> shades{},group{};
  std::vector<unsigned> groups;
  for(unsigned i=0;i<3;++i){
    shades[i]=(src[i]->word>>16)&0xf8u;group[i]=i;
    for(unsigned j:groups)if(shades[i]==shades[j]){group[i]=j;break;}
    if(group[i]==i)groups.push_back(i);
  }
  for(unsigned i=0;i<256;++i)layers[group[classes[i]]][i]=colors[classes[i]][i];
  for(unsigned j:groups)if(!blend_indexed_layer(*src[j],layers[j],turn))return false;
  material.cross_blend=true;
  if(std::getenv("BOF3_M5_AREA_AUDIT")){
    uint32_t hash=2166136261u;
    for(unsigned y=0;y<16;++y)for(unsigned x=0;x<16;++x){
      unsigned color=0,shade=0;
      for(unsigned j:groups){
        const auto& l=*src[j];
        const auto u=[&](unsigned i){return int(l.uv[i]&255u);};
        const auto v=[&](unsigned i){return int(l.uv[i]>>8);};
        const unsigned sx=unsigned(u(0)+(u(1)-u(0))*int(x)/15+(u(2)-u(0))*int(y)/15);
        const unsigned sy=unsigned(v(0)+(v(1)-v(0))*int(x)/15+(v(2)-v(0))*int(y)/15);
        const unsigned ci=reinterpret_cast<const uint8_t*>(l.page.data())[sy*16+sx];
        const unsigned next=le16(reinterpret_cast<const uint8_t*>(l.palette.data())+2*ci);
        if(next){if(color)return false;color=next;shade=shades[j];}
      }
      if(!color)return false;
      hash=(hash^(color|(shade<<16)))*16777619u;
    }
    std::printf("M5_NATIVE_TRIPLE_BLEND id=%u hash=%08x shade=%u,%u,%u turn=%u layers=%u\n",id,hash,shades[0],shades[1],shades[2],turn,unsigned(groups.size()));
    std::fflush(stdout);
  }
  if(groups.size()>1)material.secondary=std::make_unique<BorrowedMaterial>(std::move(*src[groups[1]]));
  if(groups.size()>2)material.tertiary=std::make_unique<BorrowedMaterial>(std::move(*src[groups[2]]));
  return true;
}
bool decode_corner_recipe(const DonorSource& src,unsigned packed_offset,uint32_t category,BorrowedMaterial& m) {
  const unsigned offset=packed_offset&~3u,turn=packed_offset&3u;
  const unsigned other_offset=((category>>8)&0x1ffffu)*4u;
  const unsigned first_uv=(category>>25)&7u,second_uv=(category>>28)&7u;
  if(!donor_flat_corner_floor(src,offset)||!donor_flat_corner_floor(src,other_offset))return false;
  BorrowedMaterial other;
  if(!decode_borrowed(src,offset,1,m,nullptr,int(first_uv))||
     !decode_borrowed(src,other_offset,1,other,nullptr,int(second_uv)))return false;
  if((m.word&0x8f00u)||(other.word&0x8f00u)||
     (m.word&0xfff8f000u)!=(other.word&0xfff8f000u)||
     m.page!=other.page||m.palette!=other.palette)return false;
  const bool eight=!(m.word&0x80000000u);
  const unsigned row_bytes=eight?256u:128u;
  const auto* page=reinterpret_cast<const uint8_t*>(m.page.data());
  const auto* colors=reinterpret_cast<const uint8_t*>(m.palette.data());
  std::array<uint8_t,256> pixels{};
  const auto sample=[&](const BorrowedMaterial& material,unsigned x,unsigned y)->unsigned {
    const auto u=[&](unsigned i){return int(material.uv[i]&255u);};
    const auto v=[&](unsigned i){return int(material.uv[i]>>8);};
    const auto sx=u(0)+(u(1)-u(0))*int(x)/15+(u(2)-u(0))*int(y)/15;
    const auto sy=v(0)+(v(1)-v(0))*int(x)/15+(v(2)-v(0))*int(y)/15;
    if(sx<0||sx>255||sy<0||sy>255)return 256u;
    const unsigned byte=page[unsigned(sy)*row_bytes+unsigned(sx)/(eight?1u:2u)];
    return eight?byte:((byte>>((unsigned(sx)&1u)*4u))&15u);
  };
  for(unsigned y=0;y<16;++y)for(unsigned x=0;x<16;++x){
    const unsigned index=sample(x>=y?m:other,x,y);
    if(index>=(eight?256u:16u)||!le16(colors+2*index))return false;
    pixels[y*16+x]=uint8_t(index);
  }
  auto* output=reinterpret_cast<uint8_t*>(m.page.data());
  for(unsigned y=0;y<16;++y)for(unsigned x=0;x<16;++x){
    const unsigned index=pixels[y*16+x],at=y*row_bytes+x/(eight?1u:2u);
    if(eight)output[at]=uint8_t(index);
    else output[at]=uint8_t((output[at]&~(15u<<((x&1u)*4u)))|(index<<((x&1u)*4u)));
  }
  m.uv={0u,15u,0x0f00u,0x0f0fu};
  for(unsigned i=0;i<turn;++i)m.uv={m.uv[2],m.uv[0],m.uv[3],m.uv[1]};
  if(std::getenv("BOF3_M5_AREA_AUDIT")){
    uint32_t hash=2166136261u;
    for(unsigned y=0;y<16;++y)for(unsigned x=0;x<16;++x){
      unsigned sx=x,sy=y;
      for(unsigned i=0;i<turn;++i){const unsigned former=sx;sx=sy;sy=15u-former;}
      const uint16_t color=le16(colors+2*pixels[sy*16+sx]);
      hash=(hash^color)*16777619u;
    }
    std::printf("M5_CORNER_RECIPE source=%u,%u uv=%u,%u turn=%u hash=%08x\n",offset,other_offset,first_uv,second_uv,turn,hash);
    std::fflush(stdout);
  }
  return true;
}

bool hidden_scene_bytes(const uint8_t* a,const uint8_t* b,size_t n,std::unordered_set<size_t>& allowed) {
  size_t p=4u*le16(a+0x24);unsigned hidden=0;
  if(p<0x30||p+4>n)return false;
  while(p+4<=n&&le32(a+p)){
    const size_t end=p+4u*le16(a+p+2);
    if(end<=p+4||end>n)return false;
    for(size_t r=p+4;r<end;){
      if(r+4>end)return false;
      const size_t stride=4u*a[r+2];
      if(stride<4||r+stride>end)return false;
      if((a[r+3]==0||a[r+3]==16||a[r+3]==39)&&le16(a+r)!=0x4000&&le16(b+r)==0x4000){
        if(++hidden>128)return false;
        allowed.insert(r);allowed.insert(r+1);
      }
      r+=stride;
    }
    p=end;
  }
  return p+4<=n;
}
// Native save_data scene_flag_rows is 20 rows of 8 bytes. No other
// Area_TestCondition modes are admitted for newly authored draw-only records.
bool valid_composite_condition(uint16_t tag) {
  return tag==0x4000||tag==0x4001||
    (tag<0x4000&&((tag>>8)&31)<20&&(tag&255)<64);
}
// Source render-only event flags use the actual contiguous SaveData layout:
// scene_flag_rows begin at 0x5b0, 20*8 bytes, event field 0x650 has 40 bytes.
// Area_TestCondition row20 and SYS_TestFlag's low-byte bit index address at
// most the first 32 event bytes. Do not broaden sign or exit flag validation.
bool valid_source_mode_billboard_condition(uint16_t tag) {
  return (tag>=0xfe00&&tag<=0xfe03)||tag==0xfa09;
}
bool valid_source_context_draw_condition(uint16_t tag) {
  // FE00..FE03 retain exact original draw predicates; the actual area load sets mode 0. No mode override or original scenario logic.
  return (tag>>8)==0x14||(tag>>8)==0x34||tag==0xfb00||tag==0xfb01||(tag>=0xfe00&&tag<=0xfe03)||tag==0xff00||((tag>=0xfd01&&tag<=0xfd0a)&&tag!=0xfd04)||tag==0xfa09;
}
// Independently verify source-mesh faces. An FT4 uses ordered (x,y,z)
// integer vertices where x/y are signed local bytes and z is native signed
// world height. A legal rigid mesh face preserves every relative vertex
// and texture ordering under one of the four quarter-turn rotations.
// This index is derived only from verified original AREA map data; no
// authored geometry, runtime addresses or proprietary pixel payloads are trusted.
using SourceQuad=std::array<std::array<int,3>,4>;
using ShapeSet=std::unordered_set<std::string>;
struct NativeMeshShapes {
  std::unordered_map<uint32_t,ShapeSet> words;
  std::unordered_map<uint32_t,ShapeSet> void_scene_words;
  std::unordered_map<uint32_t,ShapeSet> static_scene_words;
  std::unordered_map<std::string,ShapeSet> animations;
  std::unordered_map<uint32_t,ShapeSet> high_scene_words;
  std::unordered_map<std::string,ShapeSet> high_animations;
};
SourceQuad read_source_quad(const uint8_t* p) {
  SourceQuad q{};
  for(unsigned i=0;i<4;++i)q[i]={signed8(p[4*i+3]),signed8(p[4*i+2]),signed16(p+4*i)};
  return q;
}
std::string source_quad_signature(const SourceQuad& q,unsigned facing=0) {
  std::array<int32_t,9> delta{};
  for(unsigned i=1;i<4;++i){
    const int x=q[i][0]-q[0][0],y=q[i][1]-q[0][1],z=q[i][2]-q[0][2];
    auto* d=delta.data()+3*(i-1);
    switch(facing){
      case 1:d[0]=-y;d[1]=x;break;
      case 2:d[0]=-x;d[1]=-y;break;
      case 3:d[0]=y;d[1]=-x;break;
      default:d[0]=x;d[1]=y;break;
    }
    d[2]=z;
  }
  return std::string(reinterpret_cast<const char*>(delta.data()),sizeof(delta));
}
bool source_mesh_exceeds_height(const SourceQuad& q) {
  for(const auto& v:q)if(v[2]<-127*16||v[2]>128*16)return true;
  return false;
}
std::string source_high_signature(const SourceQuad& q,uint16_t tag) {
  std::array<int32_t,13> exact{};
  for(unsigned i=0;i<4;i++)for(unsigned j=0;j<3;j++)exact[3*i+j]=q[i][j];
  exact[12]=tag;
  return std::string(reinterpret_cast<const char*>(exact.data()),sizeof(exact));
}
void add_source_quad(ShapeSet& out,const SourceQuad& q) {
  // Some verified original FT4 records are intentionally collinear (the
  // AREA000 cabinet includes two). Keep those exact source signatures too;
  // the runtime still rejects every unverified material/relative vertex
  // combination and geometry outside the qualified native world bounds.
  for(unsigned f=0;f<4;++f)out.insert(source_quad_signature(q,f));
}
bool index_source_meshes(const uint8_t* a,size_t n,NativeMeshShapes& out) {
  if(n<0x30)return false;
  const unsigned w=a[0],h=a[1],grid=4u*le16(a+2),code=4u*le16(a+0x14),cells=w*h;
  if(w<3||h<3||code!=0x30+4*cells||grid!=code+((cells+3)&~3u)||grid+2*cells>n)return false;
  const size_t tiles=grid+((cells+1)&~1u)*2;
  auto corner=[&](unsigned x,unsigned y,unsigned c){return -16*signed8(a[0x30+4*(y*w+x)+c]);};
  auto add_word=[&](size_t p,const SourceQuad& q){
    if(p+4<=n&&le32(a+p)&&!IsBorrowMarker(le32(a+p)))add_source_quad(out.words[le32(a+p)],q);
  };
  for(unsigned y=0;y<h;++y)for(unsigned x=0;x<w;++x){
    const unsigned tile=le16(a+grid+2*(y*w+x));
    if(!tile)continue;
    const size_t offset=tiles+4u*tile;
    const int z0=corner(x,y,0),z1=corner(x,y,1),z2=corner(x,y,2),z3=corner(x,y,3);
    add_word(offset,SourceQuad{{{-32,-32,z0},{32,-32,z1},{-32,32,z2},{32,32,z3}}});
    const bool south=y+1<h&&(corner(x,y+1,0)>z2||corner(x,y+1,1)>z3);
    const bool east=x+1<w&&(corner(x+1,y,0)>z1||corner(x+1,y,2)>z3);
    if(south)add_word(offset+4,SourceQuad{{{-32,32,z2},{32,32,z3},{-32,32,corner(x,y+1,0)},{32,32,corner(x,y+1,1)}}});
    if(east)add_word(offset+(south?8:4),SourceQuad{{{32,32,z3},{32,-32,z1},{32,32,corner(x+1,y,2)},{32,-32,corner(x+1,y,0)}}});
  }
  size_t q=4u*le16(a+0x24);
  if(q<0x30||q+4>n)return false;
  while(q+4<=n&&le32(a+q)){
    const size_t end=q+4u*le16(a+q+2);
    if(end<=q+4||end>n)return false;
    for(size_t r=q+4;r<end;){
      if(r+4>end)return false;
      const size_t stride=4u*a[r+2],stop=r+stride;
      if(stride<4||stop>end)return false;
      if(a[r+3]==0){
        if((stride-4)%20)return false;
        const unsigned cx=a[q+1],cy=a[q];
        const bool void_record=cx<w&&cy<h&&!le16(a+grid+2*(cy*w+cx))&&le16(a+r)==0x4001;
        for(size_t v=r+4;v+20<=stop;v+=20){
          const auto shape=read_source_quad(a+v);
          add_word(v+16,shape);
          const uint32_t word=le32(a+v+16);
          if(void_record&&word&&!IsBorrowMarker(word))add_source_quad(out.void_scene_words[word],shape);
          if(le16(a+r)==0x4001&&word&&!IsBorrowMarker(word))out.static_scene_words[word].insert(source_quad_signature(shape));
          if(word&&!IsBorrowMarker(word)&&source_mesh_exceeds_height(shape))out.high_scene_words[word].insert(source_high_signature(shape,le16(a+r)));
        }
      }else if(a[r+3]==16){
        for(size_t v=r+4;v+20<=stop;){
          size_t first=0,finish=0;
          if(!animation_span(a,v,stop,first,finish))return false;
          const auto shape=read_source_quad(a+v);
          if(a[v+17]>1){
            const auto seq=animation_sequence(a,v,finish);
            add_source_quad(out.animations[seq],shape);
            if(source_mesh_exceeds_height(shape))out.high_animations[seq].insert(source_high_signature(shape,le16(a+r)));
          }else{
            add_word(first,shape);
            const auto word=le32(a+first);
            if(word&&!IsBorrowMarker(word)&&source_mesh_exceeds_height(shape))out.high_scene_words[word].insert(source_high_signature(shape,le16(a+r)));
          }
          v=finish;
        }
      }
      r=stop;
    }
    q=end;
  }
  return q+4<=n;
}
bool source_mesh_in_bounds(const SourceQuad& q,unsigned x,unsigned y,unsigned w,unsigned h,bool exact_high=false) {
  for(const auto& v:q){
    // Reuse the previously qualified authored native vertical range.
    // Include the entire translated XY face, not merely its record cell.
    const int xx=int(x)*64+32+v[0],yy=int(y)*64+32+v[1];
    if((!exact_high&&(v[2]<-127*16||v[2]>128*16))||xx<64||yy<64||
       xx>int(w-1)*64||yy>int(h-1)*64)return false;
  }
  return true;
}
bool source_mesh_footprint_rendered(const uint8_t* b,unsigned grid,unsigned w,unsigned h,const SourceQuad& shape,unsigned x,unsigned y) {
  int lx=int(w)*64,ly=int(h)*64,hx=0,hy=0;
  for(const auto& v:shape){
    const int px=int(x)*64+32+v[0],py=int(y)*64+32+v[1];
    lx=std::min(lx,px);ly=std::min(ly,py);hx=std::max(hx,px);hy=std::max(hy,py);
  }
  if(lx<64||ly<64||hx>int(w-1)*64||hy>int(h-1)*64)return false;
  for(int cy=ly/64;cy<=std::max(ly/64,(hy+63)/64-1);++cy)
    for(int cx=lx/64;cx<=std::max(lx/64,(hx+63)/64-1);++cx)
      if(cx<=0||cy<=0||cx>=int(w)-1||cy>=int(h)-1||!le16(b+grid+2*(cy*w+cx)))return false;
  return true;
}
// Exact original static FT4 reference. The donor descriptor offset identifies
// its actual source cell and ordered local vertices, not just same texture art.
// Only non-solid, unconditional, unrotated source geometry can preserve void.
bool source_static_void_matches(const DonorSource& donor,unsigned word_offset,const uint8_t* b,unsigned grid,unsigned w,unsigned h,
                                const SourceQuad& shape,unsigned x,unsigned y,bool void_record) {
  const auto* a=donor.map.data();const size_t n=donor.map.size();
  const unsigned sw=a[0],sh=a[1],sg=4u*le16(a+2);
  if(sw<3||sh<3||sg+2u*sw*sh>n||!source_mesh_in_bounds(shape,x,y,w,h))return false;
  size_t q=4u*le16(a+0x24);
  if(q<0x30||q+4>n)return false;
  while(q+4<=n&&le32(a+q)){
    const size_t end=q+4u*le16(a+q+2);
    if(end<=q+4||end>n)return false;
    const unsigned sx=a[q+1],sy=a[q];
    for(size_t r=q+4;r<end;){
      if(r+4>end)return false;
      const size_t stride=4u*a[r+2],stop=r+stride;
      if(stride<4||stop>end)return false;
      if(a[r+3]==0&&le16(a+r)==0x4001&&(stride-4)%20==0){
        for(size_t v=r+4;v+20<=stop;v+=20)if(v+16==word_offset){
          if(!sx||!sy||sx>=sw-1||sy>=sh-1|| (void_record&&le16(a+sg+2*(sy*sw+sx))))return false;
          const auto original=read_source_quad(a+v);
          const int dz=shape[0][2]-original[0][2];
          int lx=int(w)*64,ly=int(h)*64,hx=0,hy=0;
          for(unsigned i=0;i<4;++i){
            if(shape[i][0]!=original[i][0]||shape[i][1]!=original[i][1]||shape[i][2]-original[i][2]!=dz)return false;
            const int px=int(x)*64+32+shape[i][0],py=int(y)*64+32+shape[i][1];
            lx=std::min(lx,px);ly=std::min(ly,py);hx=std::max(hx,px);hy=std::max(hy,py);
          }
          for(int cy=ly/64;cy<=std::max(ly/64,(hy+63)/64-1);++cy)
            for(int cx=lx/64;cx<=std::max(lx/64,(hx+63)/64-1);++cx){
              if(cx<=0||cy<=0||cx>=int(w)-1||cy>=int(h)-1)return false;
              if(le16(b+grid+2*(cy*w+cx)))continue;
              const int ox=cx-int(x)+int(sx),oy=cy-int(y)+int(sy);
              if(ox<=0||oy<=0||ox>=int(sw)-1||oy>=int(sh)-1||le16(a+sg+2*(oy*sw+ox)))return false;
            }
          return true;
        }
      }
      r=stop;
    }
    q=end;
  }
  return false;
}
// Area_CellIndex places scene records independently of Area_CellGet and
// may store real interior faces on an invisible border cell. Require the
// exact original record cell/local XYZ (no translation), identical map
// dimensions and per-cell interior footprint occupancy. Never paint or
// unlock the outer ring and never reuse this material witness.
bool source_mesh_degenerate_edge(const SourceQuad& shape,unsigned x,unsigned y,unsigned w,unsigned h) {
  int lx=int(w)*64,ly=int(h)*64,hx=0,hy=0;
  for(const auto& point:shape){
    const int px=int(x)*64+32+point[0],py=int(y)*64+32+point[1];
    lx=std::min(lx,px);ly=std::min(ly,py);hx=std::max(hx,px);hy=std::max(hy,py);
  }
  return (lx==hx&&lx==int(w-1)*64)||(ly==hy&&ly==int(h-1)*64);
}
bool source_mesh_crosses_inner(const SourceQuad& shape,unsigned x,unsigned y,unsigned w,unsigned h) {
  for(const auto& p:shape){
    const int px=int(x)*64+32+p[0],py=int(y)*64+32+p[1];
    if(px<64||py<64||px>int(w-1)*64||py>int(h-1)*64)return true;
  }
  return false;
}
bool source_mesh_full_ring_bounds(const SourceQuad& shape,unsigned x,unsigned y,unsigned w,unsigned h) {
  if(!source_mesh_crosses_inner(shape,x,y,w,h))return false;
  for(const auto& p:shape){
    const int px=int(x)*64+32+p[0],py=int(y)*64+32+p[1];
    if(px<0||py<0||px>int(w)*64||py>int(h)*64||p[2]<-127*16||p[2]>128*16)return false;
  }
  return true;
}
bool source_static_exact_cell_matches(const DonorSource& donor,unsigned word_offset,const uint8_t* b,unsigned grid,unsigned w,unsigned h,const SourceQuad& shape,unsigned x,unsigned y,uint16_t tag,bool border,bool full_ring=false) {
  const auto* a=donor.map.data();const size_t n=donor.map.size();
    if(n<0x30||a[0]!=w||a[1]!=h||x>=w||y>=h||!(full_ring?source_mesh_full_ring_bounds(shape,x,y,w,h):source_mesh_in_bounds(shape,x,y,w,h)))return false;
  const bool ring=!x||!y||x==w-1||y==h-1;
  if(ring!=border||(border&&le16(b+grid+2*(y*w+x))))return false;
  const unsigned sg=4u*le16(a+2);
  if(sg+2u*w*h>n)return false;
  if(!border&&bool(le16(a+sg+2*(y*w+x)))!=bool(le16(b+grid+2*(y*w+x))))return false;
  size_t q=4u*le16(a+0x24);
  if(q<0x30||q+4>n)return false;
  while(q+4<=n&&le32(a+q)){
    const size_t end=q+4u*le16(a+q+2);
    if(end<=q+4||end>n)return false;
    const unsigned sx=a[q+1],sy=a[q];
    for(size_t r=q+4;r<end;){
      if(r+4>end)return false;
      const size_t stride=4u*a[r+2],stop=r+stride;
      if(stride<4||stop>end)return false;
      if(a[r+3]==0&&le16(a+r)==tag&&(stride-4)%20==0){
        for(size_t v=r+4;v+20<=stop;v+=20)if(v+16==word_offset){
          if(sx!=x||sy!=y||shape!=read_source_quad(a+v))return false;
          int lx=int(w)*64,ly=int(h)*64,hx=0,hy=0;
          for(const auto& point:shape){
            const int px=int(x)*64+32+point[0],py=int(y)*64+32+point[1];
            lx=std::min(lx,px);ly=std::min(ly,py);hx=std::max(hx,px);hy=std::max(hy,py);
          }
          int first_x=lx/64,first_y=ly/64,last_x=std::max(first_x,(hx+63)/64-1),last_y=std::max(first_y,(hy+63)/64-1);
          // An exactly original zero-width face on the maximum interior
          // edge has no area in the invisible ring, so compare its inner
          // neighboring source footprint instead. Actual vertices stay fixed.
          if(!full_ring){
            if(lx==hx&&lx==int(w-1)*64)first_x=last_x=int(w)-2;
            if(ly==hy&&ly==int(h-1)*64)first_y=last_y=int(h)-2;
          }else{
            if(lx==hx&&lx==int(w)*64)first_x=last_x=int(w)-1;
            if(ly==hy&&ly==int(h)*64)first_y=last_y=int(h)-1;
          }
          for(int cy=first_y;cy<=last_y;++cy)
            for(int cx=first_x;cx<=last_x;++cx){
              if(cx<0||cy<0||cx>=int(w)||cy>=int(h))return false;
              const unsigned i=unsigned(cy)*w+unsigned(cx);
              if(cx==0||cy==0||cx==int(w)-1||cy==int(h)-1){
                if(!full_ring||le16(b+grid+2*i))return false;
                continue;
              }
              if(bool(le16(a+sg+2*i))!=bool(le16(b+grid+2*i)))return false;
            }
          return true;
        }
      }
      r=stop;
    }
    q=end;
  }
  return false;
}
// Source effect witnesses never authorize arbitrary scene packets. Resolve the
// original record at a genuine cell-list boundary on verified local media.
bool native_source_effect(const DonorSource& donor,unsigned source_offset,
                          const uint8_t* b,size_t m,unsigned grid,unsigned w,unsigned h,
                          size_t r,size_t end,unsigned x,unsigned y,
                          const std::unordered_set<unsigned>& wall_cells) {
  const auto* a=donor.map.data();const size_t n=donor.map.size();
  if(n<48||m<48||source_offset>n-4||r+4>end||end>m)return false;
  const unsigned sw=a[0],sh=a[1],sg=4*le16(a+2);
  if(sw<3||sh<3||sg+2u*sw*sh>n||48+4u*sw*sh>n||grid+2u*w*h>m||48+4u*w*h>m)return false;
  size_t p=4*le16(a+0x24);unsigned sx=0,sy=0;size_t source_length=0;
  if(p<48||p+4>n)return false;
  while(p+4<=n&&le32(a+p)){
    const size_t stop=p+4*le16(a+p+2);
    if(stop<=p+4||stop>n)return false;
    for(size_t q=p+4;q<stop;){
      if(q+4>stop)return false;
      const size_t length=4u*a[q+2];if(length<4||q+length>stop)return false;
      if(q==source_offset){sx=a[p+1];sy=a[p];source_length=length;break;}
      q+=length;
    }
    if(source_length)break;
    p=stop;
  }
  if(!source_length||!sx||!sy||sx>=sw-1||sy>=sh-1||!x||!y||x>=w-1||y>=h-1)return false;
  const unsigned sc=sy*sw+sx,dc=y*w+x,op=a[source_offset+3];
  if(!le16(a+sg+2*sc)||!le16(b+grid+2*dc)||b[r+3]!=op||le16(a+source_offset)!=le16(b+r))return false;
  const auto height=[](const uint8_t* data,unsigned cell,unsigned k){return signed8(data[48+4*cell+k]);};
  if(op==15)return source_length==4&&b[r+2]==2&&r+8<=end&&sx>=2&&x>=2&&le16(a+sg+2*(sc-1))&&le16(b+grid+2*(dc-1));
  // Source native flat overlays select cached floor / south / east primitives.
  if(op>=17&&op<=31&&((op-16)&7u)){
    if(source_length!=4||b[r+2]!=2||r+8>end||le16(b+r+6))return false;
    const unsigned mask=op-16;
    const bool south=height(a,sc+sw,0)<height(a,sc,2)||height(a,sc+sw,1)<height(a,sc,3);
    const bool east=height(a,sc+1,0)<height(a,sc,1)||height(a,sc+1,2)<height(a,sc,3);
    if((mask&2u)&&(!south||!wall_cells.count(2*dc)))return false;
    if((mask&4u)&&(!east||!wall_cells.count(2*dc+1)))return false;
    const size_t tiles=sg+2u*((sw*sh+1u)&~1u);
    const size_t descriptor=tiles+4u*le16(a+sg+2*sc);
    if(descriptor+4>n||(south&&descriptor+8>n)||(east&&(descriptor+4u*(2u+unsigned(south))>n||!le32(a+descriptor+4u*(1u+unsigned(south))))))return false;
    unsigned color[2]={le16(a+0x1a),le16(a+0x1c)};
    p=4u*le16(a+0x20);
    if(p<48||p+4>n)return false;
    while(p+4<=n&&le32(a+p)){
      const size_t length=4u*a[p+2];if(length<4||p+length>n)return false;
      if((a[p+3]&0x3f)==1){if(length!=12)return false;color[0]=le16(a+p+4);color[1]=le16(a+p+8);}
      p+=length;
    }
    return p+4<=n&&!le32(a+p)&&le16(b+r+4)==color[mask>>3];
  }
  if(op!=33||a[source_offset+2]<9||a[source_offset+2]>65||(a[source_offset+2]-1)%8||
     b[r+2]!=a[source_offset+2]||r+source_length>end)return false;
  const int dz=height(b,dc,0)-height(a,sc,0);
  for(unsigned k=1;k<4;++k)if(height(b,dc,k)-height(a,sc,k)!=dz)return false;
  for(size_t q=4;q<source_length;q+=32){
    for(unsigned j=0;j<4;++j){
      const auto* av=a+source_offset+q+4*j;const auto* bv=b+r+q+4*j;
      if(av[2]!=bv[2]||av[3]!=bv[3]||signed16(bv)!=signed16(av)-16*dz)return false;
      const int px=int(x)*64+32+signed8(bv[3]),py=int(y)*64+32+signed8(bv[2]);
      if(px<0||py<0||px>int(w-1)*64||py>int(h-1)*64)return false;
    }
    if(std::memcmp(a+source_offset+q+16,b+r+q+16,16))return false;
  }
  return true;
}
bool validate_native_composites(const uint8_t* a,size_t n,const uint8_t* b,size_t m,
                                unsigned w,unsigned h,unsigned grid,const std::unordered_map<uint32_t,unsigned>& borrowed,
                                const std::unordered_map<uint32_t,uint32_t>& borrowed_sprite_boxes,
                                const std::unordered_map<uint32_t,uint32_t>& borrowed_sprite_offsets,
                                const std::unordered_map<uint32_t,std::pair<unsigned,unsigned>>& borrowed_plant_refs,
                                const std::unordered_map<uint32_t,std::pair<unsigned,unsigned>>& borrowed_plume_refs,
                                const std::unordered_map<uint32_t,std::array<unsigned,3>>& borrowed_side_refs,
                                const std::unordered_map<uint32_t,AnimationFrame>& borrowed_animation,
                                const std::unordered_map<uint32_t,std::pair<unsigned,uint32_t>>& borrowed_shape_refs,
                                const std::unordered_set<uint32_t>& borrowed_scene_markers,
                                const std::unordered_map<uint32_t,unsigned>& borrowed_scene_offsets,
                                const std::unordered_map<unsigned,DonorSource>& donors,const std::unordered_map<unsigned,std::pair<unsigned,unsigned>>& effect_proofs,const std::unordered_set<unsigned>& wall_cells,bool blank=false,bool custom=false) {
  const auto scene_fail=[](int line){if(std::getenv("BOF3_M5_AREA_AUDIT"))std::fprintf(stderr,"M5_SCENE_REJECT runtime.cpp:%d\n",line);return false;};
  const size_t original_tiles=4u*le16(a+2)+((unsigned(a[0])*a[1]+1)&~1u)*2;
  const size_t modified_tiles=grid+((w*h+1)&~1u)*2;
  if(blank&&original_tiles>n)return scene_fail(__LINE__);
  const size_t base=blank?std::max(n,modified_tiles+(n-original_tiles)):n;
  const size_t tail=(base+3)&~size_t(3);
  const size_t start=blank?((tail+4+w*h+3)&~size_t(3)):tail;
  if(blank&&m==tail+4+w*h&&le16(b+0x24)*4==tail)return borrowed.empty()&&effect_proofs.empty();
  if(m<=start+4||m>0x28000||le16(b+0x24)*4!=start)return scene_fail(__LINE__);
  for(size_t i=blank?tail+4+w*h:n;i<start;++i)if(b[i])return scene_fail(__LINE__);
  const unsigned old_grid=4*le16(a+2);
  const size_t tiles=old_grid+((unsigned(a[0])*a[1]+1)&~1u)*2;
  std::unordered_set<uint32_t> words;
  std::unordered_set<uint64_t> sprites;
  std::unordered_set<uint32_t> vegetation;
  std::unordered_set<uint32_t> native_sides;
  std::unordered_set<std::string> animations;
  auto add_word=[&](size_t p){if(p+4<=n&&le32(a+p))words.insert(le32(a+p));};
  const unsigned ow=a[0],oh=a[1];
  auto corner=[&](unsigned x,unsigned y,unsigned c){return signed8(a[0x30+4*(y*ow+x)+c]);};
  for(unsigned y=0;y<oh;y++)for(unsigned x=0;x<ow;x++){
    const auto tile=le16(a+old_grid+2*(y*ow+x));
    if(!tile)continue;
    const size_t offset=tiles+4*tile;
    add_word(offset);
    const bool south=y+1<oh&&(corner(x,y+1,0)<corner(x,y,2)||corner(x,y+1,1)<corner(x,y,3));
    const bool east=x+1<ow&&(corner(x+1,y,0)<corner(x,y,1)||corner(x+1,y,2)<corner(x,y,3));
    if(south)add_word(offset+4);
    if(east)add_word(offset+(south?8:4));
  }
  size_t p=le16(a+0x24)*4;
  if(p<0x30||p+4>n)return scene_fail(__LINE__);
  // Read known texture identities from the verified original map only.
  size_t q=p;
  while(q+4<=n&&le32(a+q)){
    const size_t end=q+4*le16(a+q+2);
    if(end<=q+4||end>n)return scene_fail(__LINE__);
    for(size_t r=q+4;r<end;){
      if(r+4>end)return scene_fail(__LINE__);
      const auto stride=4*unsigned(a[r+2]);const size_t stop=r+stride;
      if(stride<4||stop>end)return scene_fail(__LINE__);
      const unsigned op=a[r+3];
      if(op==0){
        if((stride-4)%20)return scene_fail(__LINE__);
        for(size_t v=r+4;v+20<=stop;v+=20)add_word(v+16);
      }else if(op==16){
        for(size_t v=r+4;v+20<=stop;){
          size_t first=0,finish=0;
          if(!animation_span(a,v,stop,first,finish))return scene_fail(__LINE__);
          add_word(first);
          if(a[v+17]>1)animations.insert(animation_sequence(a,v,finish));
          for(size_t f=first;f<finish;f+=4)if(IsBorrowMarker(le32(a+f)))return scene_fail(__LINE__);
          v=finish;
        }
      }else if(stride==4&&op>=63&&op<=74&&a[q+1]>0&&a[q+1]<ow-1&&a[q]>0&&a[q]<oh-1&&le16(a+old_grid+2*(a[q]*ow+a[q+1]))){
        native_sides.insert(le32(a+r));
      }else if(stride==4&&((op>=1&&op<=3)||(op>=5&&op<=9)||(op>=49&&op<=51)||(op>=53&&op<=57))){
        vegetation.insert(le32(a+r));
      }else if(op==39&&r+12<=stop&&a[r+8]&&a[r+9]){
        const unsigned frames=a[r+9];
        if(r+10+frames<=stop){
          unsigned i=0;while(i<frames&&!a[r+10+i])++i;
          const size_t box=r+((frames+5)>>2)*4+8*i+8;
          if(i<frames&&box+8<=stop){
            add_word(box+4);
            sprites.insert((uint64_t(le32(a+box+4))<<32)|le32(a+box));
          }
        }
      }
      r=stop;
    }
    q=end;
  }
  if(q+4>n)return scene_fail(__LINE__);
  std::unordered_set<unsigned> cells;
  unsigned added=0;
  std::unordered_set<uint32_t> used;
  std::unordered_set<uint32_t> reusable_scene_markers;
  for(auto word:words)if(IsBorrowMarker(word))return scene_fail(__LINE__);
  std::unordered_map<unsigned,NativeMeshShapes> donor_shapes;
  NativeMeshShapes original_shapes;
  bool indexed_original=false;
  auto source_shape_matches=[&](const SourceQuad& shape,int donor_id,uint32_t word,const std::string& sequence,bool void_record=false,bool exact_static=false,bool exact_high=false,uint16_t tag=0){
    const NativeMeshShapes* known=nullptr;
    if(donor_id<0){
      if(!indexed_original){if(!index_source_meshes(a,n,original_shapes))return scene_fail(__LINE__);indexed_original=true;}
      known=&original_shapes;
    }else{
      const auto source=donors.find(unsigned(donor_id));
      if(source==donors.end())return scene_fail(__LINE__);
      auto it=donor_shapes.find(unsigned(donor_id));
      if(it==donor_shapes.end()){
        NativeMeshShapes indexed;
        if(!index_source_meshes(source->second.map.data(),source->second.map.size(),indexed))return scene_fail(__LINE__);
        it=donor_shapes.emplace(unsigned(donor_id),std::move(indexed)).first;
      }
      known=&it->second;
    }
    if(exact_high){
      const auto exact=source_high_signature(shape,tag);
      if(!sequence.empty()){
        const auto it=known->high_animations.find(sequence);
        return it!=known->high_animations.end()&&it->second.count(exact);
      }
      const auto it=known->high_scene_words.find(word);
      return it!=known->high_scene_words.end()&&it->second.count(exact);
    }
    const auto signature=source_quad_signature(shape);
    if(!sequence.empty()){
      auto it=known->animations.find(sequence);
      return it!=known->animations.end()&&it->second.count(signature);
    }
    const auto& shapes=exact_static?known->static_scene_words:(void_record?known->void_scene_words:known->words);
    auto it=shapes.find(word);
    return it!=shapes.end()&&it->second.count(signature);
  };
  // Verify a source-anchored static billboard against the exact original
  // signed origin and frame. Storage may lie in void only if the original
  // record did, while the actual projected anchor remains on painted floor.
  const auto source_sprite_matches=[&](const uint8_t* src,size_t sn,unsigned offset,uint32_t word,uint32_t box,const uint8_t* record,unsigned x,unsigned y,bool void_record){
    if(sn<0x30)return scene_fail(__LINE__);
    const unsigned sw=src[0],sh=src[1],sg=4*le16(src+2);
    if(sw<3||sh<3||sg+2u*sw*sh>sn||0x30+4u*sw*sh>sn)return scene_fail(__LINE__);
    const int dx=signed8(record[7]),dy=signed8(record[6]);
    const auto anchor=[&](unsigned cx,unsigned cy,unsigned ww,unsigned hh,int& ax,int& ay){
      const int px=int(cx)*64+32+dx,py=int(cy)*64+32+dy;
      if(px<64||py<64||px>=int(ww-1)*64||py>=int(hh-1)*64)return scene_fail(__LINE__);
      ax=px/64;ay=py/64;return true;
    };
    int tx,ty;
    if(!anchor(x,y,w,h,tx,ty)||!le16(b+grid+2*(unsigned(ty)*w+unsigned(tx))))return scene_fail(__LINE__);
    const auto ground=[](const uint8_t* data,unsigned cell){return -8*(signed8(data[0x30+4*cell+1])+signed8(data[0x30+4*cell+2]));};
    const int dest_ground=ground(b,unsigned(ty)*w+unsigned(tx));
    size_t p=4*le16(src+0x24);
    if(p<0x30||p+4>sn)return scene_fail(__LINE__);
    while(p+4<=sn&&le32(src+p)){
      const size_t stop=p+4*le16(src+p+2);
      if(stop<=p+4||stop>sn)return scene_fail(__LINE__);
      unsigned sx=src[p+1],sy=src[p];
      for(size_t r=p+4;r<stop;){
        if(r+4>stop)return scene_fail(__LINE__);
        const size_t length=4u*src[r+2];
        if(length<4||r+length>stop)return scene_fail(__LINE__);
        const auto source_tag=le16(src+r);
        const bool exact_condition=custom&&(valid_composite_condition(source_tag)||valid_source_mode_billboard_condition(source_tag))&&source_tag!=0x4001&&source_tag==le16(record)&&
          sw==w&&sh==h&&sx==x&&sy==y&&length==20&&signed16(src+r+4)==signed16(record+4);
        if(length==20&&src[r+3]==39&&(source_tag==0x4001||exact_condition)&&
           (!void_record||le16(record)==0x4001||exact_condition)&&le32(src+r+8)==0x00010101u&&
           (!offset||r+16==offset)&&le32(src+r+16)==word&&le32(src+r+12)==box&&
           signed8(src[r+6])==dy&&signed8(src[r+7])==dx&&sx<sw&&sy<sh){
          int ax,ay;
          if(anchor(sx,sy,sw,sh,ax,ay)&&le16(src+sg+2*(unsigned(ay)*sw+unsigned(ax)))&&
             (!void_record||!le16(src+sg+2*(sy*sw+sx)))&&
             signed16(record+4)==signed16(src+r+4)+dest_ground-ground(src,unsigned(ay)*sw+unsigned(ax)))return true;
        }
        r+=length;
      }
      p=stop;
    }
    return scene_fail(__LINE__);
  };
  const auto plant_matches=[&](const DonorSource& donor,unsigned offset,const uint8_t* record,unsigned x,unsigned y){
    const auto* src=donor.map.data();const size_t sn=donor.map.size();
    if(sn<0x30||offset+4u>sn||x<2)return scene_fail(__LINE__);
    const unsigned sw=src[0],sh=src[1],sg=4*le16(src+2);
    if(sw<3||sh<3||sg+2u*sw*sh>sn)return scene_fail(__LINE__);
    if((le32(src+offset)&~0x00ff0000u)!=(le32(record)&~0x00ff0000u)||src[offset+2]!=1)return scene_fail(__LINE__);
    const auto tile=[](const uint8_t* data,unsigned g,unsigned ww,unsigned xx,unsigned yy){return le16(data+g+2*(yy*ww+xx))!=0;};
    const auto adjacent=[&](const uint8_t* data,unsigned g,unsigned ww,unsigned hh,unsigned xx,unsigned yy){
      return xx>0&&yy>0&&xx+1<ww&&yy+1<hh&&
        (tile(data,g,ww,xx-1,yy)||tile(data,g,ww,xx+1,yy)||tile(data,g,ww,xx,yy-1)||tile(data,g,ww,xx,yy+1));
    };
    size_t p=4*le16(src+0x24);
    if(p<0x30||p+4>sn)return scene_fail(__LINE__);
    while(p+4<=sn&&le32(src+p)){
      unsigned sx=src[p+1],sy=src[p];size_t stop=p+4*le16(src+p+2);
      if(stop<=p+4||stop>sn)return scene_fail(__LINE__);
      for(size_t r=p+4;r<stop;){
        if(r+4>stop)return scene_fail(__LINE__);
        const size_t length=4u*src[r+2];
        if(length<4||r+length>stop)return scene_fail(__LINE__);
        if(r==offset){
          if(length!=4||!native_plant_op(src[r+3])||sx<2||sx>=sw-1||!sy||sy>=sh-1)return scene_fail(__LINE__);
          const bool original_anchor=tile(src,sg,sw,sx-1,sy);
          const bool original_storage=tile(src,sg,sw,sx,sy);
          if(!original_anchor&&!adjacent(src,sg,sw,sh,sx-1,sy))return scene_fail(__LINE__);
          if(!tile(b,grid,w,x-1,y)&&(!blank||original_anchor||!adjacent(b,grid,w,h,x-1,y)))return scene_fail(__LINE__);
          if(!tile(b,grid,w,x,y)&&(!blank||original_storage))return scene_fail(__LINE__);
          return true;
        }
        r+=length;
      }
      p=stop;
    }
    return scene_fail(__LINE__);
  };
  std::unordered_set<unsigned> used_effects;
  auto extra=[&](size_t begin,size_t end,unsigned x,unsigned y){
    if(begin==end)return true;
    if(x>=w||y>=h)return scene_fail(__LINE__);
    const bool border_record=!x||!y||x==w-1||y==h-1;
    if(border_record&&(!blank||!custom))return scene_fail(__LINE__);
    const bool void_record=!le16((blank?b:a)+grid+2*(y*w+x));
    if(void_record&&!blank)return scene_fail(__LINE__);
    for(size_t r=begin;r<end;){
      if(++added>(custom?1024u:128u)||end-r<4)return scene_fail(__LINE__);
      if(border_record){
        const bool exact_static=end-r>=24&&b[r+2]==6&&b[r+3]==0&&le16(b+r)==0x4001;
        const bool borrowed_side=b[r+3]>=63&&b[r+3]<=74&&b[r+2]>1&&end-r>=4u*b[r+2];
        const bool borrowed_plant=end-r>=8&&b[r+2]==2&&native_plant_op(b[r+3]);
        if(!void_record||(!exact_static&&!borrowed_side&&!borrowed_plant))return scene_fail(__LINE__);
      }
      const auto effect=effect_proofs.find(unsigned(r));
      if(effect!=effect_proofs.end()){
        const auto donor=donors.find(effect->second.first);
        if(!custom||void_record||donor==donors.end()||!used_effects.insert(unsigned(r)).second||!native_source_effect(donor->second,effect->second.second,b,m,grid,w,h,r,end,x,y,wall_cells))return scene_fail(__LINE__);
        if(b[r+3]==15){
          const uint32_t marker=le32(b+r+4);const auto material=borrowed_plume_refs.find(marker);
          if(!IsBorrowMarker(marker)||material==borrowed_plume_refs.end()||!borrowed.count(marker)||!used.insert(marker).second||material->second!=effect->second)return scene_fail(__LINE__);
        }
        r+=4u*b[r+2];continue;
      }
      if(b[r+3]>=63&&b[r+3]<=74){
        if(void_record&&!custom)return scene_fail(__LINE__);
        const unsigned count=b[r+3]<71?1:2, stride=b[r+2];
        if(stride==1){if(void_record||!native_sides.count(le32(b+r)))return scene_fail(__LINE__);r+=4;continue;}
        if(stride!=count+1||end-r<4u*stride)return scene_fail(__LINE__);
        unsigned donor_id=0,offset=0;
        for(unsigned i=0;i<count;i++){
          const uint32_t marker=le32(b+r+4+4*i);
          const auto ref=borrowed_side_refs.find(marker);
          if(!IsBorrowMarker(marker)||ref==borrowed_side_refs.end()||!borrowed.count(marker)||!used.insert(marker).second||ref->second[2]!=i)return scene_fail(__LINE__);
          if(i==0){donor_id=ref->second[0];offset=ref->second[1];}
          if(ref->second[0]!=donor_id||ref->second[1]!=offset)return scene_fail(__LINE__);
        }
        const auto donor=donors.find(donor_id);
        if(donor==donors.end()||offset+4u>donor->second.map.size()||
           (le32(donor->second.map.data()+offset)&~0x00ff0000u)!=(le32(b+r)&~0x00ff0000u))return scene_fail(__LINE__);
        unsigned sx=0,sy=0;
        if(!source_side_record_cell(donor->second,offset,b[r+3],sx,sy))return scene_fail(__LINE__);
        const bool donor_ring=sx==donor->second.map[0]-1||sy==donor->second.map[1]-1;
        if(donor_ring!=border_record)return scene_fail(__LINE__);
        const auto* original=donor->second.map.data();
        const unsigned sg=4u*le16(original+2);
        const bool hidden_source=native_hidden_side_source(original,sg,original[0],original[1],sx,sy,b[r+3]);
        if(hidden_source){
          if(!custom||!void_record||!source_hidden_side_matches(donor->second,b,grid,w,h,x,y,sx,sy,b[r+3]))return scene_fail(__LINE__);
        }else if(void_record&&!(border_record?source_outer_side_plant_matches(donor->second,offset,b,grid,w,h,x,y,b[r+3]):source_void_side_matches(donor->second,offset,b,grid,w,h,x,y,b[r+3])))return scene_fail(__LINE__);
        r+=4*stride;continue;
      }
      if(end-r>=8&&b[r+2]==2&&native_plant_op(b[r+3])){
        const uint32_t marker=le32(b+r+4);
        const auto ref=borrowed_plant_refs.find(marker);
        if(!IsBorrowMarker(marker)||ref==borrowed_plant_refs.end()||!borrowed.count(marker)||!used.insert(marker).second)return scene_fail(__LINE__);
        const auto donor=donors.find(ref->second.first);
        if(donor==donors.end())return scene_fail(__LINE__);
        if(border_record){
          const unsigned off=ref->second.second;
          if(!source_outer_side_plant_matches(donor->second,off,b,grid,w,h,x,y,b[r+3])||
             (le32(donor->second.map.data()+off)&~0x00ff0000u)!=(le32(b+r)&~0x00ff0000u))return scene_fail(__LINE__);
        }else if(!plant_matches(donor->second,ref->second.second,b+r,x,y))return scene_fail(__LINE__);
        r+=8;continue;
      }
      if(vegetation.count(le32(b+r))){
        if(void_record)return scene_fail(__LINE__);
        // Native pair renderer uses the west cell as its actual ground anchor.
        if(x<2||!le16((blank?b:a)+grid+2*(y*w+x-1)))return scene_fail(__LINE__);
        r+=4;
        continue;
      }
      if((le32(b+r)&0xffff0000u)==0x27050000u&&(valid_composite_condition(le16(b+r))||(custom&&valid_source_mode_billboard_condition(le16(b+r))))){
        const bool source_mode=valid_source_mode_billboard_condition(le16(b+r));
        if(end-r<20||le32(b+r+8)!=0x00010101u)return scene_fail(__LINE__);
        const unsigned cell=y*w+x;
        const int ground=-8*(signed8(b[0x30+4*cell+1])+signed8(b[0x30+4*cell+2]));
        const bool centered=!void_record&&!b[r+6]&&!b[r+7]&&signed16(b+r+4)==ground;
        if(void_record&&(!blank||(!custom&&le16(b+r)!=0x4001)))return scene_fail(__LINE__);
        const uint32_t box=le32(b+r+12),word=le32(b+r+16);
        if(signed8(b[r+13])<=0||signed8(b[r+15])<=0)return scene_fail(__LINE__);
        if(IsBorrowMarker(word)){
          auto found=borrowed_sprite_boxes.find(word);
          if(found==borrowed_sprite_boxes.end()||found->second!=box||!borrowed.count(word)||!used.insert(word).second)return scene_fail(__LINE__);
          if(!centered||source_mode){
            const auto ref=borrowed_shape_refs.find(word);
            const auto off=borrowed_sprite_offsets.find(word);
            if(ref==borrowed_shape_refs.end()||off==borrowed_sprite_offsets.end())return scene_fail(__LINE__);
            const auto donor=donors.find(ref->second.first);
            if(donor==donors.end()||!source_sprite_matches(donor->second.map.data(),donor->second.map.size(),off->second,ref->second.second,box,b+r,x,y,void_record))return scene_fail(__LINE__);
          }
        }else{
          if(source_mode||!sprites.count((uint64_t(word)<<32)|box))return scene_fail(__LINE__);
          if(!centered&&!source_sprite_matches(a,n,0,word,box,b+r,x,y,void_record))return scene_fail(__LINE__);
        }
        r+=20;
        continue;
      }
      if(end-r<24)return scene_fail(__LINE__);
      size_t record_end=r+24;
      int shape_donor=-1;
      uint32_t shape_word=0;
      std::string shape_animation;
      bool repeated_scene_material=false;
      if(b[r+3]==16&&valid_composite_condition(le16(b+r))){
        record_end=r+4u*b[r+2];
        size_t first=0,finish=0;
        if(record_end>end||!animation_span(b,r+4,record_end,first,finish)||finish!=record_end||b[r+21]<2)return scene_fail(__LINE__);
        const uint32_t word=le32(b+first);
        if(IsBorrowMarker(word)){
          const AnimationFrame* group=nullptr;
          for(size_t f=first;f<finish;f+=4){
            const auto marker=le32(b+f);
            auto it=borrowed_animation.find(marker);
            if(it==borrowed_animation.end()||!borrowed.count(marker)||!used.insert(marker).second)return scene_fail(__LINE__);
            const auto& frame=it->second;
            if(!group)group=&frame;
            if(frame.donor_id!=group->donor_id||frame.group_offset!=group->group_offset||frame.index!=(f-first)/4||frame.sequence!=group->sequence)return scene_fail(__LINE__);
          }
          if(!group||group->sequence.size()!=finish-r-20||
             std::memcmp(group->sequence.data(),b+r+20,first-r-20))return scene_fail(__LINE__);
          shape_donor=int(group->donor_id);
          shape_animation=group->sequence;
        }else{
          shape_animation=animation_sequence(b,r+4,finish);
          if(!animations.count(shape_animation))return scene_fail(__LINE__);
        }
      }else{
        if((le32(b+r)&0xffff0000u)!=0x00060000u||(!valid_composite_condition(le16(b+r))&&!(custom&&valid_source_context_draw_condition(le16(b+r)))))return scene_fail(__LINE__);
        const uint32_t word=le32(b+r+20);
        if(IsBorrowMarker(word)){
          const auto shape_ref=borrowed_shape_refs.find(word);
          if(borrowed_animation.count(word)||!borrowed.count(word)||shape_ref==borrowed_shape_refs.end())return scene_fail(__LINE__);
          repeated_scene_material=!used.insert(word).second;
          if(repeated_scene_material&&(!custom||void_record||le16(b+r)!=0x4001||!borrowed_scene_markers.count(word)||!reusable_scene_markers.count(word)))return scene_fail(__LINE__);
          shape_donor=int(shape_ref->second.first);
          shape_word=shape_ref->second.second;
        }else{
          if(!words.count(word))return scene_fail(__LINE__);
          shape_word=word;
        }
      }
      const int top=signed16(b+r+4), bottom=signed16(b+r+12);
      const int y0=signed8(b[r+6]),x0=signed8(b[r+7]),y1=signed8(b[r+10]),x1=signed8(b[r+11]);
      const bool legacy_panel=top>=-127*16&&bottom<=128*16&&bottom-top==128&&signed16(b+r+8)==top&&signed16(b+r+16)==bottom&&
        x0==-x1&&y0==-y1&&((x0==0)!=(y0==0))&&(x0==0||x0==32||x0==-32)&&(y0==0||y0==32||y0==-32)&&
        b[r+6]==b[r+14]&&b[r+7]==b[r+15]&&b[r+10]==b[r+18]&&b[r+11]==b[r+19];
      if(border_record){
        const auto marker=le32(b+r+20);const auto ref=borrowed_scene_offsets.find(marker);
        const auto donor=donors.find(unsigned(shape_donor));
        if(shape_donor<0||!borrowed_scene_markers.count(marker)||ref==borrowed_scene_offsets.end()||donor==donors.end()||
           !source_static_exact_cell_matches(donor->second,ref->second,b,grid,w,h,read_source_quad(b+r+4),x,y,0x4001,true,source_mesh_crosses_inner(read_source_quad(b+r+4),x,y,w,h)))return scene_fail(__LINE__);
      }else if(valid_source_context_draw_condition(le16(b+r))||
               (custom&&b[r+2]==6&&b[r+3]==0&&le16(b+r)==0x4001&&source_mesh_crosses_inner(read_source_quad(b+r+4),x,y,w,h))||
               (custom&&b[r+2]==6&&b[r+3]==0&&le16(b+r)==0x4001&&source_mesh_degenerate_edge(read_source_quad(b+r+4),x,y,w,h))||
               (custom&&b[r+2]==6&&b[r+3]==0&&le16(b+r)!=0x4001&&valid_composite_condition(le16(b+r))&&
                (void_record||!source_mesh_footprint_rendered(b,grid,w,h,read_source_quad(b+r+4),x,y)))){
        const auto marker=le32(b+r+20);const auto ref=borrowed_scene_offsets.find(marker);
        const auto donor=donors.find(unsigned(shape_donor));
        if(!custom||b[r+2]!=6||b[r+3]!=0||shape_donor<0||!borrowed_scene_markers.count(marker)||ref==borrowed_scene_offsets.end()||donor==donors.end()||
           !source_static_exact_cell_matches(donor->second,ref->second,b,grid,w,h,read_source_quad(b+r+4),x,y,le16(b+r),false,le16(b+r)==0x4001&&source_mesh_crosses_inner(read_source_quad(b+r+4),x,y,w,h)))return scene_fail(__LINE__);
      }else if(void_record){
        const auto shape=read_source_quad(b+r+4);
        if(b[r+3]!=0||le16(b+r)!=0x4001||shape_donor<0||!borrowed_scene_markers.count(le32(b+r+20))||
           !source_mesh_in_bounds(shape,x,y,w,h)||!source_shape_matches(shape,shape_donor,shape_word,shape_animation,true))return scene_fail(__LINE__);
        if(!source_mesh_footprint_rendered(b,grid,w,h,shape,x,y)){
          const auto marker=le32(b+r+20);const auto ref=borrowed_scene_offsets.find(marker);
          const auto donor=donors.find(unsigned(shape_donor));
          if(!custom||ref==borrowed_scene_offsets.end()||donor==donors.end()||!source_static_void_matches(donor->second,ref->second,b,grid,w,h,shape,x,y,true))return scene_fail(__LINE__);
        }
      }else if(!legacy_panel){
        const auto shape=read_source_quad(b+r+4);
        // Native scene vertices use signed 16-bit heights, independently of
        // terrain corners. Admit an extended range only for an exact donor
        // local XYZ, condition and material/animation witness, with the
        // complete face and record cell on rendered interior ground.
        const bool exact_high=custom&&shape_donor>=0&&source_mesh_exceeds_height(shape)&&
          source_mesh_footprint_rendered(b,grid,w,h,shape,x,y)&&
          source_shape_matches(shape,shape_donor,shape_word,shape_animation,false,false,true,le16(b+r));
        if(!source_mesh_in_bounds(shape,x,y,w,h,exact_high)||!source_shape_matches(shape,shape_donor,shape_word,shape_animation))return scene_fail(__LINE__);
      }
      if(custom&&!void_record&&b[r+3]==0&&shape_donor>=0&&borrowed_scene_markers.count(le32(b+r+20))){
        const auto shape=read_source_quad(b+r+4);
        const auto marker=le32(b+r+20);
        const bool rendered=source_mesh_footprint_rendered(b,grid,w,h,shape,x,y);
        // Repeated material references do not authorize new geometry. Each
        // use must independently match an unconditional original static face,
        // and every covered cell and the record storage must remain rendered.
        const bool reusable=rendered&&le16(b+r)==0x4001&&source_mesh_in_bounds(shape,x,y,w,h)&&
          source_shape_matches(shape,shape_donor,shape_word,shape_animation,false,true);
        if(repeated_scene_material&&!reusable)return scene_fail(__LINE__);
        if(reusable)reusable_scene_markers.insert(marker);
        if(!rendered){
          const auto ref=borrowed_scene_offsets.find(le32(b+r+20));const auto donor=donors.find(unsigned(shape_donor));
          if(ref==borrowed_scene_offsets.end()||donor==donors.end())return scene_fail(__LINE__);
          // The ordinary unconditional source-void path remains unchanged.
          // Conditional scenery over void requires the original record's
          // exact position, tag and footprint; a generic flag cannot grant it.
          if(le16(b+r)==0x4001&&!source_mesh_degenerate_edge(shape,x,y,w,h)&&!source_mesh_crosses_inner(shape,x,y,w,h)){
            if(!source_static_void_matches(donor->second,ref->second,b,grid,w,h,shape,x,y,false))return scene_fail(__LINE__);
          }else if(!source_static_exact_cell_matches(donor->second,ref->second,b,grid,w,h,shape,x,y,le16(b+r),false,le16(b+r)==0x4001&&source_mesh_crosses_inner(shape,x,y,w,h)))return scene_fail(__LINE__);
        }
      }
      r=record_end;
    }
    return true;
  };
  size_t t=start;
  // Original cell headers and every original record are preserved verbatim
  // and in order. Only audited new FT4 records can follow the old payload.
  while(!blank&&p+4<=n&&le32(a+p)){
    const size_t old_len=4*le16(a+p+2);
    if(t+4>m||p+old_len>n||old_len<4||a[p]!=b[t]||a[p+1]!=b[t+1])return scene_fail(__LINE__);
    const unsigned x=a[p+1],y=a[p];
    if(!cells.insert((y<<8)|x).second)return scene_fail(__LINE__);
    const size_t new_len=4*le16(b+t+2);
    if(new_len<old_len||new_len>m-t||std::memcmp(b+p+4,b+t+4,old_len-4)||!extra(t+old_len,t+new_len,x,y))return scene_fail(__LINE__);
    p+=old_len;t+=new_len;
  }
  while(t+4<=m&&le32(b+t)){
    const size_t len=4*le16(b+t+2);
    const unsigned x=b[t+1],y=b[t];
    if(len<=4||len>m-t||!cells.insert((y<<8)|x).second||!extra(t+4,t+len,x,y))return scene_fail(__LINE__);
    t+=len;
  }
  return added>0&&t+4==m&&le32(b+t)==0&&used.size()==borrowed.size()&&used_effects.size()==effect_proofs.size();
}
constexpr unsigned kExitWords=13;
using ExitEdit=std::array<uint32_t,kExitWords>;
// The online logical namespace is explicit. AREA200 is an authored blank
// map carried by the verified AREA009 native resources, not a retail entry.
constexpr unsigned kOnlineCustomArea=200;
constexpr std::array<unsigned,4> kHostedAreaIds={{0,9,23,kOnlineCustomArea}};
int exit_slot(unsigned id) {
  const auto it=std::find(kHostedAreaIds.begin(),kHostedAreaIds.end(),id);
  return it==kHostedAreaIds.end()?-1:int(it-kHostedAreaIds.begin());
}
const char* exit_area_path(unsigned id) {
  // Only retail destinations may be loaded directly from the disc.
  // A reference to custom AREA200 is valid only if its explicit authored
  // effective map has already been validated in this world transaction.
  return id==0?"BIN/WORLD00/AREA000.EMI":id==9?"BIN/WORLD00/AREA009.EMI":id==23?"BIN/WORLD00/AREA023.EMI":nullptr;
}
unsigned local_area_load(unsigned id) {
  return (id==0?0x801f3ff8u:id==9?0x801f3608u:0x801f36d4u)-0x801f2c00u;
}
/* Exact source program-row identity. Derive native expected link and choice
 * words from verified media, never accept raw executable data in the edit. */
bool validate_exit_record(const uint8_t* p,size_t pn,unsigned id,const uint8_t* map,
                          unsigned w,unsigned h,unsigned code,ExitEdit& e) {
  if(!p||pn<0x44)return false;
  const size_t load=local_area_load(id);
  if(load+0x44>pn)return false;
  auto loc=[&](uint32_t address,size_t bytes)->const uint8_t* {
    if(address<0x801f2c00u)return nullptr;
    const size_t offset=address-0x801f2c00u;
    return offset<=pn&&bytes<=pn-offset?p+offset:nullptr;
  };
  const unsigned rows=unsigned(p[load+0x30])+1;
  const auto* links=loc(le32(p+load+0x20),12u*rows);
  if(!links||e[0]>=rows||exit_slot(e[2])<0||e[3]<2||e[3]>509||e[4]<2||e[4]>509||e[5]>7)return false;
  const auto* link=links+12*e[0];
  if(!link[9])return false;
  for(unsigned i=0;i<link[9];++i){
    const unsigned x=link[0]+(link[8]==0?i:0),y=link[1]+(link[8]!=0?i:0);
    if(x>=w||y>=h||(map[code+y*w+x]&0xf0)!=0xa0)return false;
  }
  for(unsigned i=0;i<3;++i)e[7+i]=le32(link+4*i);
  unsigned facing=link[10];
  e[6]=0;e[10]=e[11]=e[12]=0;
  if(le16(link+2)==0xffff){
    const unsigned list=le16(link+4);
    const auto* counts=loc(le32(p+load+0x28),size_t(list)+1);
    const auto* lists=loc(le32(p+load+0x24),4u*(size_t(list)+1));
    if(!counts||!lists)return false;
    const unsigned count=counts[list];
    const auto* branches=loc(le32(lists+4*list),10u*(count+1));
    if(!branches||e[1]>count)return false;
    const auto* choice=branches+10*e[1];
    e[6]=count;
    e[10]=le32(choice);e[11]=le32(choice+4);e[12]=le16(choice+8);
    facing=choice[8];
  }else if(e[1]!=0xffffffffu)return false;
  return facing<=7; // special native entry modes remain read-only
}
bool validate_exit_destination(const std::vector<uint8_t>& b,unsigned x2,unsigned y2,bool threshold=false) {
  if(b.size()<0x30||b.size()>0x28000)return false;
  const unsigned w=b[0],h=b[1],cells=w*h,code=4*le16(b.data()+0x14),grid=4*le16(b.data()+2);
  if(w<3||h<3||code!=0x30+4*cells||grid!=code+((cells+3)&~3u)||grid+2*cells>b.size()||
     x2<2||y2<2||x2>2*(w-2)||y2>2*(h-2))return false;
  for(unsigned y=y2/2;y<=(y2+1)/2;++y)for(unsigned x=x2/2;x<=(x2+1)/2;++x){
    const unsigned i=y*w+x;
    if(b[code+i]!=(threshold?0xc0:0)||le16(b.data()+grid+2*i)==0)return false;
  }
  return true;
}
// The source archive itself is already SHA-1 verified by read_donor.
// Resolve the unconditional original span-two exit from its own AreaLoad,
// not from an authored destination list.
bool validate_source_gate_exit(const DonorSource& donor,unsigned area,unsigned row,const ExitEdit& e,unsigned span=2,const std::vector<uint8_t>* authored=nullptr,unsigned side=0,const std::vector<ExitEdit>* group=nullptr) {
  if(area>=std::size(kAreaLoadAddresses)||donor.raw.size()<0x800)return false;
  const auto* raw=donor.raw.data();
  const unsigned entries=le32(raw);
  size_t offset=0x800;
  for(unsigned i=0;i<entries;++i){
    const auto* item=raw+16+16*i;const size_t n=le32(item);
    if(offset>donor.raw.size()||n>donor.raw.size()-offset)return false;
    if(le32(item+4)==0x801f2c00&&!item[12]&&!item[13]&&le32(item+8)==52+area){
      const auto* p=raw+offset;
      const unsigned load=kAreaLoadAddresses[area]-0x801f2c00u;
      if(load>n||n-load<0x44)return false;
      const unsigned count=unsigned(p[load+0x30])+1, address=le32(p+load+0x20);
      if(row>=count||address<0x801f2c00u)return false;
      const size_t at=address-0x801f2c00u;
      if(at>n||12u*count>n-at)return false;
      const auto* link=p+at+12*row;
      if(link[9]!=span||link[8]>1)return false;
      if(le16(link+2)!=0xffffu){
        if((group&&group->size()!=1)||(e[0]>>8)||le16(link+2)!=e[2]||le16(link+4)!=128*e[3]||le16(link+6)!=128*e[4]||link[10]!=e[5])return false;
      }else{
        if(!group||group->size()<2||group->size()>9)return false;
        const unsigned list=le16(link+4),counts=le32(p+load+0x28),lists=le32(p+load+0x24);
        if(counts<0x801f2c00u||lists<0x801f2c00u)return false;
        const size_t ci=size_t(counts-0x801f2c00u)+list,li=size_t(lists-0x801f2c00u)+4u*list;
        if(ci>=n||li>n||n-li<4)return false;
        const unsigned choices=p[ci],ptr=le32(p+li);
        if(!choices||choices>8||group->size()!=choices+1||ptr<0x801f2c00u)return false;
        const size_t choice_at=ptr-0x801f2c00u;
        if(choice_at>n||n-choice_at<10u*(choices+1))return false;
        for(unsigned j=0;j<=choices;++j){
          const auto& g=(*group)[j];const auto* q=p+choice_at+10*j;
          for(unsigned k=6;k<=9;++k)if(g[k]!=e[k])return false;
          const unsigned encoded=g[0]>>8;
          if(j<choices){if(q[6]>=20||q[7]>=64||encoded!=1u+(unsigned(q[6])<<8)+q[7])return false;}
          else if(encoded)return false;
          const unsigned target=g[2]==kOnlineCustomArea?area:g[2];
          if(le16(q)!=target||le16(q+2)!=128*g[3]||le16(q+4)!=128*g[4]||q[8]!=g[5])return false;
        }
      }
      if(!authored)return true;
      // Extended/source-self gates reproduce the original trigger and C0
      // approach corners at their original coordinates. No program bytes
      // from the donor are installed.
      if(side<1||side>4||(link[8]==1)!=(side<=2))return false;
      const unsigned x=e[0]&255u,y=e[1]&255u;
      if(link[8]==1?(x!=link[0]||y<link[1]||y>=unsigned(link[1])+span):(y!=link[1]||x<link[0]||x>=unsigned(link[0])+span))return false;
      const auto compare=[&](int xx,int yy,bool approach){
        const auto& a=donor.map;const auto& b=*authored;
        if(a.size()<0x30||b.size()<0x30||xx<0||yy<0||xx>=a[0]||yy>=a[1]||xx>=b[0]||yy>=b[1])return false;
        unsigned ac=unsigned(yy)*a[0]+unsigned(xx),bc=unsigned(yy)*b[0]+unsigned(xx);
        unsigned ap=4u*le16(a.data()+0x14),bp=4u*le16(b.data()+0x14);
        unsigned ag=4u*le16(a.data()+2),bg=4u*le16(b.data()+2);
        if(ap+ac>=a.size()||bp+bc>=b.size()||ag+2*ac+2>a.size()||bg+2*bc+2>b.size()||0x30+4*ac+4>a.size()||0x30+4*bc+4>b.size())return false;
        if(!le16(a.data()+ag+2*ac)||!le16(b.data()+bg+2*bc)||a[ap+ac]!=b[bp+bc])return false;
        if(approach?a[ap+ac]!=0xc0:(a[ap+ac]!=0xa1&&a[ap+ac]!=0xa2&&a[ap+ac]!=0xa3))return false;
        return !std::memcmp(a.data()+0x30+4*ac,b.data()+0x30+4*bc,4);
      };
      return compare(x,y,false)&&compare(int(x)+(side==1?-1:side==2?1:0),int(y)+(side==3?-1:side==4?1:0),true);
    }
    offset+=(n+0x7ff)&~size_t(0x7ff);
  }
  return false;
}
// Original A1/A2 gate exits block ordinary motion; only their exact lateral
// source-side geometry and non-expanded reach class can justify a seam.
// Caller has already verified original exit program, row, span and approach.
bool validate_source_gate_lateral(const DonorSource& donor,const std::vector<uint8_t>& map,const std::vector<uint8_t>& width,const ExitEdit& e) {
  const auto& a=donor.map;const auto& b=map;
  if(a.size()<0x30||b.size()<0x30||e[9]<1||e[9]>4)return false;
  const unsigned sw=a[0],sh=a[1],w=b[0],h=b[1],sg=4u*le16(a.data()+2),sc=4u*le16(a.data()+0x14),grid=4u*le16(b.data()+2),code=4u*le16(b.data()+0x14);
  const unsigned x=e[0]&255u,y=e[1]&255u;
  if(!x||!y||x>=w-1||y>=h-1||x>=sw-1||y>=sh-1||sg+2u*sw*sh>a.size()||grid+2u*w*h>b.size()||width.size()!=(w*h+1)/2)return false;
  const unsigned gate=y*w+x;
  if(b[code+gate]!=0xa1&&b[code+gate]!=0xa2&&b[code+gate]!=0xa3)return true;
  if(!e[8]&&b[code+gate]!=0xa1&&b[code+gate]!=0xa3)return true;
  const bool east=e[9]>2;
  const int stride=east?1:int(w);
  for(int d:{-stride,stride}){
    const unsigned j=unsigned(int(gate)+d);
    if(j>=w*h||!le16(b.data()+grid+2*j)||b[code+j]==0x10||b[code+j]==0x30)continue;
    if((b[code+gate]==0xa2||b[code+gate]==0xa3||(b[code+gate]==0xa1&&!e[8]))&&b[code+j]!=0)continue; // split-layer source walk retains its own separate proof
    const unsigned l=std::min(gate,j),r=std::max(gate,j);
    const bool unequal=signed8(b[48+4*l+(east?1:2)])!=signed8(b[48+4*r])||signed8(b[48+4*l+3])!=signed8(b[48+4*r+(east?2:1)]);
    if(!unequal)continue;
    const uint8_t* original_width=nullptr;size_t size=0;
    if(!source_width_table(donor,original_width,size))return false;
    for(const unsigned k:{gate,j}){
      const unsigned kx=k%w,ky=k/w;
      if(!kx||!ky||kx>=sw-1||ky>=sh-1)return false;
      const unsigned src=ky*sw+kx;
      if(!le16(a.data()+sg+2*src)||a[sc+src]!=b[code+k]||std::memcmp(a.data()+48+4*src,b.data()+48+4*k,4))return false;
      const unsigned old=(original_width[src/2]>>((src&1)?0:4))&15u,now=(width[k/2]>>((k&1)?0:4))&15u;
      if(intersect_native_width(old,now)!=now||(k==gate&&(old||now)))return false;
    }
  }
  return true;
}
// Exact original A3 rear edge: the gate and closed ordinary neighbor
// both have native width zero and original identical local coordinates.
bool validate_source_a3_rear(const DonorSource& donor,const std::vector<uint8_t>& map,const std::vector<uint8_t>& width,const ExitEdit& e) {
 const auto& a=donor.map;const auto& b=map;
 if(a.size()<0x30||b.size()<0x30||e[9]<1||e[9]>4)return false;
 const unsigned sw=a[0],sh=a[1],w=b[0],h=b[1],sg=4u*le16(a.data()+2),sc=4u*le16(a.data()+0x14),grid=4u*le16(b.data()+2),code=4u*le16(b.data()+0x14);
 const unsigned x=e[0]&255u,y=e[1]&255u;
 if(!x||!y||x>=w-1||y>=h-1||x>=sw-1||y>=sh-1||sg+2u*sw*sh>a.size()||grid+2u*w*h>b.size()||width.size()!=(w*h+1)/2)return false;
 const unsigned gate=y*w+x;
 if(b[code+gate]!=0xa3)return true;
 const bool east=e[9]<=2;
 const int delta=e[9]==1?1:e[9]==2?-1:e[9]==3?int(w):-int(w);
 const unsigned j=unsigned(int(gate)+delta);
 if(j>=w*h||!le16(b.data()+grid+2*j)||b[code+j]==0x10||b[code+j]==0x30)return true;
 const unsigned l=std::min(gate,j),r=std::max(gate,j);
 const bool unequal=signed8(b[48+4*l+(east?1:2)])!=signed8(b[48+4*r])||signed8(b[48+4*l+3])!=signed8(b[48+4*r+(east?2:1)]);
 if(!unequal)return true;
 if(b[code+j]!=0)return true; // only ordinary rear seam defers to this proof; other types retain existing validation
 const uint8_t* original_width=nullptr;size_t size=0;
 if(!source_width_table(donor,original_width,size))return false;
 for(const unsigned k:{gate,j}){
  const unsigned kx=k%w,ky=k/w;
  if(!kx||!ky||kx>=sw-1||ky>=sh-1)return false;
  const unsigned src=ky*sw+kx;
  if(!le16(a.data()+sg+2*src)||a[sc+src]!=b[code+k]||std::memcmp(a.data()+48+4*src,b.data()+48+4*k,4))return false;
  const unsigned old=(original_width[src/2]>>((src&1)?0:4))&15u,now=(width[k/2]>>((k&1)?0:4))&15u;
  if(old||now)return false;
 }
 return true;
}
bool threshold_chain_footprint(const std::vector<uint8_t>& map,unsigned x2,unsigned y2) {
 if(map.size()<0x30)return false;
 const unsigned w=map[0],h=map[1],code=4u*le16(map.data()+0x14),grid=4u*le16(map.data()+2);
 if(w<3||h<3||x2<2||y2<2||x2>2*(w-2)||y2>2*(h-2)||code+w*h>map.size()||grid+2u*w*h>map.size())return false;
 for(unsigned y=y2/2;y<=(y2+1)/2;++y)for(unsigned x=x2/2;x<=(x2+1)/2;++x){
  const unsigned i=y*w+x;
  if(!le16(map.data()+grid+2*i)||(map[code+i]!=0&&map[code+i]!=0xc0))return false;
 }
 return true;
}
bool exact_source_threshold_chain(const std::vector<uint8_t>& a,const std::vector<uint8_t>& b,const ExitEdit& e) {
 if(a.size()<0x30||b.size()<0x30||a[0]!=b[0]||a[1]!=b[1]||!(e[5]&1u))return false;
 const unsigned w=a[0],ac=4u*le16(a.data()+0x14),bc=4u*le16(b.data()+0x14),f=e[5]&7u;
 const int dx=f==3?1:f==7?-1:0,dy=f==1?-1:f==5?1:0;
 for(int step=0;step<=6;++step){
  const unsigned x2=unsigned(int(e[3])+dx*step),y2=unsigned(int(e[4])+dy*step);
  if(!threshold_chain_footprint(a,x2,y2)||!threshold_chain_footprint(b,x2,y2))return false;
  for(unsigned y=y2/2;y<=(y2+1)/2;++y)for(unsigned x=x2/2;x<=(x2+1)/2;++x){
   const unsigned i=y*w+x;
   if(a[ac+i]!=b[bc+i]||std::memcmp(a.data()+48+4*i,b.data()+48+4*i,4))return false;
  }
  if(step>=2&&validate_exit_destination(a,x2,y2)&&validate_exit_destination(b,x2,y2))return true;
 }
 return false;
}
bool validate_threshold_arrival(const std::vector<uint8_t>& map,const ExitEdit& e,bool external=false) {
  if((e[5]&~0x37u)||!validate_exit_destination(map,e[3],e[4],true))return false;const unsigned facing=e[5]&7u;
  if(facing&1u){
    const int dx=facing==3?2:facing==7?-2:0,dy=facing==1?-2:facing==5?2:0;
    if(validate_exit_destination(map,unsigned(int(e[3])+dx),unsigned(int(e[4])+dy)))return true;
    if(external)return false;
    return exact_source_threshold_chain(map,map,e);
  }
  if(!external)return false;
  unsigned escapes=0;
  for(unsigned f:{1u,3u,5u,7u}){
    const int dx=f==3?2:f==7?-2:0,dy=f==1?-2:f==5?2:0;
    escapes+=validate_exit_destination(map,unsigned(int(e[3])+dx),unsigned(int(e[4])+dy));
  }
  return escapes>=1; // exact external source tuple; multiple available native escapes are permitted
}
// Independently reconstruct the permitted flat map. No executable/setup bytes,
// arbitrary descriptor words, inherited scene records or cell patches accepted.
bool validate_blank(const uint8_t* a,size_t n,const uint8_t* b,size_t m,
                    unsigned w,unsigned h,unsigned code,unsigned grid,
                    std::vector<uint8_t>& width,bool terraces,bool relief,const std::unordered_map<unsigned,unsigned>& gate_sides,const std::unordered_set<unsigned>& gate_relief,const std::unordered_map<unsigned,unsigned>& gate_sources,bool custom,bool native_steps,bool source_walk,bool source_width) {
  const unsigned cells=w*h;
  const unsigned ow=a[0],oh=a[1];
  // Only logical custom AREA200 may grow beyond its original carrier grid.
  // The native width table fits within the independently bounded width arena.
  const unsigned axis=custom?BOF3_CUSTOM_MAX_AXIS:100,limit=custom?BOF3_CUSTOM_MAX_CELLS:ow*oh;
  const unsigned min_axis=custom?10u:16u; // Original AREA031 and AREA186 are 10x241.
  if(ow!=90||oh!=50||w<min_axis||w>axis||h<min_axis||h>axis||cells>limit||m>0x28000)return false;
  const unsigned old_grid=4*le16(a+2);
  const size_t old_tiles=old_grid+((ow*oh+1)&~1u)*2;
  const size_t tiles=grid+((cells+1)&~1u)*2;
  if(code!=0x30+4*cells||grid!=code+((cells+3)&~3u)||old_tiles>n)return false;
  const size_t copied_end=tiles+(n-old_tiles),base=std::max(n,copied_end);
  const size_t tail=(base+3)&~size_t(3),end=tail+4+cells;
  if(m<end||copied_end>m)return false;
  if(std::memcmp(a+old_tiles,b+tiles,n-old_tiles))return false;
  for(size_t i=copied_end;i<base;++i)if(b[i])return false;
  for(unsigned i=4;i<=18;i+=2){
    const size_t uv=4*le16(a+i);
    if(uv<old_tiles||uv>n||4u*le16(b+i)!=tiles+(uv-old_tiles))return false;
  }
  for(size_t i=code+cells;i<grid;++i)if(b[i])return false;
  for(size_t i=grid+2*cells;i<tiles;++i)if(b[i])return false;
  for(unsigned off:{0x20u,0x22u,0x28u})if(le16(b+off)*4!=tail)return false;
  if(le16(b+0x2a)*4!=tail+4)return false;
  for(size_t i=base;i<end;++i)if(b[i])return false;
  std::unordered_set<unsigned> known;
  auto corner=[&](unsigned i,unsigned c){return signed8(a[0x30+4*i+c]);};
  for(unsigned y=0;y<oh;++y)for(unsigned x=0;x<ow;++x){
    const unsigned i=y*ow+x,t=le16(a+old_grid+2*i);
    if(!t||old_tiles+4u*t+4>n)continue;
    if(y+1<oh&&(corner(i+ow,0)<corner(i,2)||corner(i+ow,1)<corner(i,3)))continue;
    if(x+1<ow&&(corner(i+1,0)<corner(i,1)||corner(i+1,2)<corner(i,3)))continue;
    known.insert(t);
  }
  for(size_t i=0;i<0x30;++i){
    if(i<0x16||(i>=0x20&&i<0x26)||(i>=0x28&&i<0x2c))continue;
    if(a[i]!=b[i])return false;
  }
  const auto is_gate=[&](unsigned cell){return gate_sides.count(cell)!=0;};
  const auto approach=[&](unsigned cell)->unsigned{
    const auto p=gate_sides.find(cell);
    if(p==gate_sides.end())return cells;
    const int delta=p->second==1?-1:p->second==2?1:p->second==3?-int(w):int(w);
    return unsigned(int(cell)+delta);
  };
  for(unsigned y=0;y<h;++y)for(unsigned x=0;x<w;++x){
    const unsigned i=y*w+x,t=le16(b+grid+2*i),c=b[code+i];
    if(c!=0&&c!=0x10&&c!=0xa1&&c!=0xa2&&c!=0xa3&&c!=0xc0&&!(source_walk&&source_walk_code(c)))return false;
    if(((c==0xa2||c==0xa3)&&!is_gate(i))||(is_gate(i)&&(c!=0xa1&&c!=0xa2&&c!=0xa3)))return false;
    const auto height=[&](unsigned cell,unsigned k){return signed8(b[0x30+4*cell+k]);};
    const int base_height=height(0,0);
    int lo=127,hi=-128;
    for(unsigned k=0;k<4;++k){
      const int z=height(i,k);
      const bool border_candidate=custom&&native_steps&&source_width&&((x==w-1&&y>0&&y<h-1)||(y==h-1&&x>0&&x<w-1));
      if(!t&&z!=base_height&&(!relief||!x||!y||x==w-1||y==h-1)&&!border_candidate)return false;
      lo=std::min(lo,z);hi=std::max(hi,z);
      if(z!=base_height&&!terraces&&!relief){
        const unsigned vx=x+(k&1),vy=y+(k>>1);
        if(vx<2||vy<2||vx>w-2||vy>h-2)return false;
        for(unsigned oy=0;oy<2;++oy)for(unsigned ox=0;ox<2;++ox){
          const unsigned adjacent=(vy-oy)*w+vx-ox;
          if(!le16(b+grid+2*adjacent)||height(adjacent,ox+2*oy)!=z)return false;
        }
      }
    }
    // Match the authored terrain compiler: a walkable floor retains the
    // two-unit rise bound; the original solid terrain corpus supports up
    // to eight here without permitting movement through a mountain side.
    const bool flat_gate=(is_gate(i)&&!gate_relief.count(i))||(terraces&&!relief);
    const bool solid=c==0x10||c==0x30;
    const bool proved_split_candidate=source_walk&&((c&0xf0u)==0x20u||(c==0&&steep_ordinary_cell(b,i)));
    if(native_steps&&!solid&&!flat_gate){
      if(!proved_split_candidate&&(std::abs(height(i,1)-height(i,0))>8||std::abs(height(i,2)-height(i,0))>8||
         std::abs(height(i,3)-height(i,1))>8||std::abs(height(i,3)-height(i,2))>8))return false;
    }else if(hi-lo>(flat_gate?0:(solid?(native_steps?255:(relief?16:8)):(relief?4:2))))return false;
    if(relief&&t&&c!=0x10&&c!=0x30){
      // Mixed relief permits arbitrary signed heights on blocked ground
      // and void, but every ordinary rendered walking edge must weld.
      // A verified grouped gate may only break its own approach edge.
      for(unsigned j:{i+1,i+w}){
        if(j>=cells||!le16(b+grid+2*j)||b[code+j]==0x10||b[code+j]==0x30)continue;
        const bool east=j==i+1;
        const bool unequal=east?(height(i,1)!=height(j,0)||height(i,3)!=height(j,2)):
                                (height(i,2)!=height(j,0)||height(i,3)!=height(j,1));
        if(unequal){
          const bool forward=is_gate(i)&&approach(i)==j&&b[code+j]==0xc0;
          const bool reverse=is_gate(j)&&approach(j)==i&&c==0xc0;
          const bool original_side=source_walk&&((c==0xa2&&gate_relief.count(i)&&(b[code+j]&0xf0u)==0x20u)||(b[code+j]==0xa2&&gate_relief.count(j)&&(c&0xf0u)==0x20u));
          // Defer only source A1 relief gate lateral edges. The donor exit,
          // both cells and final reach classes are independently verified
          // after source width regions and donor archives have been decoded.
          const auto lateral_candidate=[&](unsigned k,unsigned other){
            return custom&&native_steps&&source_width&&(b[code+k]==0xa1||((b[code+k]==0xa2||b[code+k]==0xa3)&&b[code+other]==0))&&
              (gate_relief.count(k)||b[code+k]==0xa3||(b[code+k]==0xa1&&b[code+other]==0))&&gate_sources.count(k)&&is_gate(k)&&((gate_sides.at(k)<=2)!=east);
          };
          const auto rear_candidate=[&](unsigned k,unsigned other){
            return custom&&native_steps&&source_width&&b[code+k]==0xa3&&b[code+other]==0&&gate_sources.count(k)&&is_gate(k)&&int(other)==2*int(k)-int(approach(k));
          };
          if(!forward&&!reverse&&!original_side&&!lateral_candidate(i,j)&&!lateral_candidate(j,i)&&!rear_candidate(i,j)&&!rear_candidate(j,i)&&(!native_steps||is_gate(i)||is_gate(j)||c==0xa1||b[code+j]==0xa1))return false;
        }
      }
    }
    if(terraces&&!relief&&t){
      if(lo<base_height)return false;
      for(unsigned j:{i+1,i+w}){
        if(j>=cells||!le16(b+grid+2*j))continue;
        if(c!=0x10&&c!=0x30&&b[code+j]!=0x10&&b[code+j]!=0x30&&height(j,0)!=lo){
          // Only a raised explicit gate viewed from its designated C0
          // threshold is a legal walking discontinuity.
          bool forward=is_gate(i)&&approach(i)==j&&b[code+j]==0xc0&&lo>height(j,0);
          bool reverse=is_gate(j)&&approach(j)==i&&c==0xc0&&height(j,0)>lo;
          if(!forward&&!reverse)return false;
        }
      }
    }
    if(!t){if(c!=0x10)return false;}
    else if(!x||!y||x==w-1||y==h-1||!known.count(t))return false;
    if(c==0xc0||c==0||c==0xa1||c==0xa2||c==0xa3){
      unsigned links=0,legacy_links=0,approaches=0;
      for(int d:{-1,1,-int(w),int(w)}){
        const unsigned k=unsigned(int(i)+d);
        if(k>=cells)continue;
        if(b[code+k]==0xa1&&!is_gate(k)){++links;++legacy_links;}
        if(is_gate(k)&&approach(k)==i)++links;
        approaches+=b[code+k]==0xc0;
      }
      if(c==0xc0&&!links&&!source_walk)return false;
      if(c==0&&(legacy_links||links))return false;
      if(is_gate(i)){
        const unsigned k=approach(i);
        if(k>=cells||b[code+k]!=0xc0||!le16(b+grid+2*k))return false;
        // Legacy terrace gates are level/raised. A native-step source gate
        // can have a sloped C0 whose distant corner is higher (AREA023
        // row 3); its exact source trigger and approach are proved later.
        if(terraces&&height(i,0)<height(k,0)&&!(custom&&native_steps&&gate_sources.count(i)))return false;
      }else if(c==0xa1&&!approaches)return false;
    }
  }
  auto open=[&](unsigned x,unsigned y,unsigned dx,unsigned dy){
    if(x+dx>w||y+dy>h)return false;
    for(unsigned j=y;j<y+dy;++j)for(unsigned i=x;i<x+dx;++i){
      const auto cell=j*w+i;
      if((b[code+cell]&&b[code+cell]!=0xc0)||!le16(b+grid+2*cell))return false;
      if(native_steps){
        if(steep_ordinary_cell(b,cell))return false;
        const auto height=[&](unsigned n,unsigned k){return signed8(b[0x30+4*n+k]);};
        if(i+1<x+dx&&(std::abs(height(cell,1)-height(cell+1,0))>2||std::abs(height(cell,3)-height(cell+1,2))>2))return false;
        if(j+1<y+dy&&(std::abs(height(cell,2)-height(cell+w,0))>2||std::abs(height(cell,3)-height(cell+w,1))>2))return false;
      }
    }
    return true;
  };
  width.assign((cells+1)/2,0);
  for(unsigned y=0;y<h;++y)for(unsigned x=0;x<w;++x){
    unsigned e=0,c=0,i=y*w+x;
    for(unsigned k=1;k<=4&&open(x,y,k,k);++k)e=k;
    if(e)c=std::min(13u,4*(e-1)+1+unsigned(open(x,y,e+1,e))+2u*unsigned(open(x,y,e,e+1)));
    width[i/2]|=uint8_t(c<<((i&1)?0:4));
  }
  return true;
}
bool read_exit_destination(Session& s,unsigned id,std::vector<uint8_t>& out) {
  const char* path=exit_area_path(id);
  if(!path)return false;
  const auto raw=s.disc->ReadFile(path);
  if(!raw||raw->size()<0x800||le32(raw->data()+4)!=1||std::memcmp(raw->data()+8,"MATH_TBL",8))return false;
  const unsigned entries=le32(raw->data());
  if(entries>(0x800-16)/16)return false;
  size_t offset=0x800;
  for(unsigned i=0;i<entries;++i){
    const auto* entry=raw->data()+16+16*i;
    const size_t n=le32(entry);
    if(offset>raw->size()||n>raw->size()-offset)return false;
    if(le32(entry+4)==0x80104000){
      if(!out.empty()||le16(entry+12)||n<0x30||n>0x28000||le32(raw->data()+offset)!=le32(entry+8))return false;
      out.assign(raw->begin()+offset,raw->begin()+offset+n);
    }
    offset+=(n+0x7ff)&~size_t(0x7ff);
  }
  return !out.empty();
}
} // namespace

/* Staged on the native worker, before authentication can be submitted. Validate
 * the exact original map against the media provider actually used by gameplay,
 * then retain only same-size, typed height/solid changes. */
extern "C" int bof3_prepare_world_v2(const uint8_t *bytes, size_t size) {
  if (!session || !session->install_area || !session->install_setup || !session->install_exit || !session->install_inbound || !session->install_floor || !session->install_blank || !session->install_settings || !session->install_signs || !session->install_camera) return 0;
  auto &s=*session;
  if (!s.install_area(-1,nullptr,0,nullptr,0)) return 0;
  s.video->clear_materials();
  auto fail=[&](int line){if(std::getenv("BOF3_M5_AREA_AUDIT"))std::fprintf(stderr,"M5_WORLD_REJECT runtime.cpp:%d\n",line);s.video->clear_materials();s.install_area(-1,nullptr,0,nullptr,0);return 0;};
  if (size>BOF3_ONLINE_WORLD_MAX_BYTES || (size && !bytes)) return fail(__LINE__);
  std::array<bool,kHostedAreaIds.size()> seen{};
  // The hosted native carrier has one blank metadata block. Legacy blank
  // AREA009 and independent logical AREA200 cannot be active together.
  bool seen_blank=false;
  std::array<std::vector<uint8_t>,kHostedAreaIds.size()> effective;
  std::array<std::vector<ExitEdit>,kHostedAreaIds.size()> exits;
  std::array<std::vector<ExitEdit>,kHostedAreaIds.size()> blank_links;
  std::array<std::array<uint32_t,3>,kHostedAreaIds.size()> blank_spawns{};
  std::array<std::vector<uint8_t>,kHostedAreaIds.size()> widths;
  std::array<std::vector<uint32_t>,kHostedAreaIds.size()> settings;
  std::array<std::vector<uint8_t>,kHostedAreaIds.size()> signs;
  std::array<std::vector<uint32_t>,kHostedAreaIds.size()> cameras;
  std::unordered_map<unsigned,DonorSource> donors;
  std::vector<std::array<uint32_t,8>> inbound;
  size_t pos=0;
  while(pos<size){
    // A unique final semantic inbound table, separate from physical map slots.
    if(size-pos>=8&&le32(bytes+pos)==0xfffffffeu){
      unsigned count=le32(bytes+pos+4);
      if(!count||count>128||size-pos!=8+28u*count)return fail(__LINE__);
      for(unsigned i=0;i<count;++i){
        std::array<uint32_t,8> r{};
        for(unsigned j=0;j<7;++j)r[j]=le32(bytes+pos+8+28*i+4*j);
        inbound.push_back(r);
      }
      pos=size;break;
    }
    if(size-pos<16)return fail(__LINE__);
    unsigned id=le32(bytes+pos), n=le32(bytes+pos+4), setup_n=le32(bytes+pos+8), count=le32(bytes+pos+12);pos+=16;
    bool expanded=(n&0x80000000u)!=0;
    const bool edited_exits=(n&0x40000000u)!=0;
    const bool borrowed_materials=(n&0x20000000u)!=0;
    const bool borrowed_floors=(n&0x10000000u)!=0;
    const bool blank=(n&0x08000000u)!=0;
    const bool configured=(n&0x04000000u)!=0;
    const bool has_signs=(n&0x02000000u)!=0;
    const bool has_camera=(n&0x01000000u)!=0;
    const bool relief=(n&0x00800000u)!=0;
    const bool native_steps=(n&0x00400000u)!=0;
    const bool source_width=(n&0x00200000u)!=0;
    const bool source_effects=(n&0x00100000u)!=0;
    const bool source_walk=(n&0x00080000u)!=0;
    n&=0x0007ffffu;
    if(source_walk&&(!blank||!native_steps||!relief||id!=kOnlineCustomArea))return fail(__LINE__);
    if(source_effects&&(!blank||id!=kOnlineCustomArea))return fail(__LINE__);
    if(source_width&&(!blank||id!=kOnlineCustomArea))return fail(__LINE__);
    if(native_steps&&(!blank||!relief||id!=kOnlineCustomArea))return fail(__LINE__);
    if((has_camera||relief)&&!blank)return fail(__LINE__);
    const unsigned camera_bytes=has_camera?16:0;
    unsigned modified_n=n;
    if(expanded){if(size-pos<4)return fail(__LINE__);modified_n=le32(bytes+pos);pos+=4;}
    unsigned exit_count=0;
    if(edited_exits){if(size-pos<4)return fail(__LINE__);exit_count=le32(bytes+pos);pos+=4;if(!exit_count||exit_count>128)return fail(__LINE__);}
    unsigned borrow_count=0;
    if(borrowed_materials){if(size-pos<4)return fail(__LINE__);borrow_count=le32(bytes+pos);pos+=4;if(!borrow_count||borrow_count>kBorrowLimit)return fail(__LINE__);}
    unsigned floor_count=0;
    if(borrowed_floors){if(size-pos<4||!borrowed_materials)return fail(__LINE__);floor_count=le32(bytes+pos);pos+=4;if(!floor_count||floor_count>(id==kOnlineCustomArea?3*BOF3_CUSTOM_MAX_CELLS:4096))return fail(__LINE__);}
    unsigned zones=0;
    if(configured){if(!blank||size-pos<4)return fail(__LINE__);zones=le32(bytes+pos);pos+=4;if(zones>16)return fail(__LINE__);}
    const unsigned settings_bytes=configured?8+20*zones:0;
    unsigned sign_count=0;
    if(has_signs){if(!blank||size-pos<4)return fail(__LINE__);sign_count=le32(bytes+pos);pos+=4;if(!sign_count||sign_count>32)return fail(__LINE__);}
    const unsigned sign_bytes=108*sign_count;
    unsigned width_count=0;
    if(source_width){if(size-pos<4)return fail(__LINE__);width_count=le32(bytes+pos);pos+=4;if(!width_count||width_count>32)return fail(__LINE__);}
    const unsigned width_bytes=32*width_count;
    unsigned effect_count=0;
    if(source_effects){if(size-pos<4)return fail(__LINE__);effect_count=le32(bytes+pos);pos+=4;if(!effect_count||effect_count>128)return fail(__LINE__);}
    const unsigned effect_bytes=12*effect_count;
    unsigned walk_count=0;
    if(source_walk){if(size-pos<4)return fail(__LINE__);walk_count=le32(bytes+pos);pos+=4;if(!walk_count||walk_count>BOF3_CUSTOM_MAX_CELLS)return fail(__LINE__);}
    const unsigned walk_bytes=16*walk_count;
    if(modified_n<n||modified_n>0x28000||expanded!=(modified_n>n))return fail(__LINE__);
    const int index=exit_slot(id);
    const bool custom=id==kOnlineCustomArea;
    // Explicit disable for every original native AREA. Only an authored
    // ONLINE blank map may register source-derived corner textures.
    const bool allow_custom_corner_recipes=custom&&blank;
    const unsigned source_id=custom?9:id;
    const unsigned setup_bytes=id==0?2180u:id==9?328u:id==23?304u:0u;
    if(custom&&!blank)return fail(__LINE__);
    if(blank&&((id!=9&&!custom)||seen_blank||!expanded||!exit_count||setup_n||count))return fail(__LINE__);
    if(index<0||seen[index]||n<0x30||n>0x28000||count>128||
       (setup_n!=0 && setup_n!=setup_bytes)||(!setup_n&&count)||
       n+modified_n+setup_n+12*count+24*exit_count+16*borrow_count+12*floor_count+12*unsigned(blank)+settings_bytes+sign_bytes+camera_bytes+width_bytes+effect_bytes+walk_bytes>size-pos)return fail(__LINE__);
    const unsigned first_id=unsigned(index)*128+1;
    const unsigned last_id=custom?kBorrowLimit:first_id+127;
    if(first_id>last_id||borrow_count>last_id-first_id+1)return fail(__LINE__);
    seen[index]=true;
    if(blank)seen_blank=true;
    const auto original=bytes+pos, modified=original+n, setup=modified+modified_n;
    const auto* source_path=exit_area_path(source_id);
    if(!source_path)return fail(__LINE__);
    const auto raw=s.disc->ReadFile(source_path);
    if(!raw||raw->size()<0x800||le32(raw->data()+4)!=1||std::memcmp(raw->data()+8,"MATH_TBL",8))return fail(__LINE__);
    const unsigned entries=le32(raw->data());
    if(entries>(0x800-16)/16)return fail(__LINE__);
    size_t offset=0x800;bool matched=false, setup_matched=!setup_n;
    const uint8_t* program=nullptr;size_t program_n=0;
    for(unsigned i=0;i<entries;++i){
      const auto *entry=raw->data()+16+i*16;
      const size_t length=le32(entry);
      if(offset>raw->size()||length>raw->size()-offset)return fail(__LINE__);
      if(le32(entry+4)==0x80104000){
        if(matched||entry[12]||entry[13]||length!=n||std::memcmp(raw->data()+offset,original,n))return fail(__LINE__);
        matched=true;
      }
      if((setup_n||(exit_count&&!blank))&&le32(entry+4)==0x801f2c00&&!entry[12]&&!entry[13]&&le32(entry+8)==52+source_id){
        if(program)return fail(__LINE__);
        program=raw->data()+offset;program_n=length;
        if(setup_n){
        // Original AreaLoad addresses from g_AreaLoads, program pointer at +0.
        const unsigned load=local_area_load(source_id);
        if(load+4>length)return fail(__LINE__);
        const unsigned addr=le32(raw->data()+offset+load);
        if(addr<0x801f2c00u||addr-0x801f2c00u>length||setup_n>length-(addr-0x801f2c00u)||
           std::memcmp(raw->data()+offset+addr-0x801f2c00u,setup,setup_n))return fail(__LINE__);
        setup_matched=true;
        }
      }
      offset+=(length+0x7ff)&~size_t(0x7ff);
    }
    if(!matched||!setup_matched||(exit_count&&!blank&&!program))return fail(__LINE__);
    const unsigned ow=original[0],oh=original[1],original_cells=ow*oh;
    const unsigned old_code=4*le16(original+0x14),old_grid=4*le16(original+2);
    if(ow<3||oh<3||old_code!=0x30+4*original_cells||old_grid!=old_code+((original_cells+3)&~3u)||old_grid+2*original_cells>n)return fail(__LINE__);
    const unsigned w=blank?modified[0]:ow,h=blank?modified[1]:oh,cells=w*h;
    const unsigned code=4*le16(modified+0x14),grid=4*le16(modified+2);
    if(w<3||h<3||(!blank&&cells!=original_cells)||code!=0x30+4*cells||grid!=code+((cells+3)&~3u)||grid+2*cells>modified_n)return fail(__LINE__);
    const auto* wall_probe=setup+setup_n+12*count+12*unsigned(blank)+24*exit_count+16*borrow_count;
    bool terraces=false;
    for(unsigned i=0;i<floor_count;++i)if(le32(wall_probe+12*i)&~255u)terraces=true;
    if(terraces&&!blank)return fail(__LINE__);
    std::unordered_map<unsigned,unsigned> gate_sides;
    std::unordered_set<unsigned> gate_relief;
    std::unordered_map<unsigned,unsigned> gate_sources;
    if(blank){
      const auto* gate_probe=setup+setup_n+12*count+12;
      for(unsigned i=0;i<exit_count;++i){
        const auto* row=gate_probe+24*i;
        unsigned packed_y=le32(row+4),side=(packed_y>>8)&7u;
        const unsigned span_code=((packed_y>>27)&1u)|((packed_y>>28)&14u),source_tag=(packed_y>>11)&255u;
        if(span_code>8||(span_code>1&&(!source_tag||id!=kOnlineCustomArea))||(!side&&(packed_y>>11))||((packed_y&(1u<<28))&&(!relief||!source_tag)))return fail(__LINE__);
        if(!side)continue;
        unsigned x=le32(row)&255u,y=packed_y&255u;
        if(side>4||!x||x>=w-1||!y||y>=h-1)return fail(__LINE__);
        if(le32(row)>>8){if(!((packed_y>>11)&255u))return fail(__LINE__);continue;}
        if(!gate_sides.emplace(y*w+x,side).second)return fail(__LINE__);
        if(packed_y&(1u<<28))gate_relief.insert(y*w+x);
        if((packed_y>>11)&255u)gate_sources.emplace(y*w+x,((packed_y>>11)&255u)-1);
      }
      if(!validate_blank(original,n,modified,modified_n,w,h,code,grid,widths[index],terraces,relief,gate_sides,gate_relief,gate_sources,id==kOnlineCustomArea,native_steps,source_walk,source_width))return fail(__LINE__);
    }
    else {
    std::unordered_set<size_t> hidden;
    if(!hidden_scene_bytes(original,modified,n,hidden))return fail(__LINE__);
    for(unsigned i=0;i<n;++i){
      if(original[i]==modified[i])continue;
      if(expanded&&(i==0x24||i==0x25))continue;
      if(hidden.count(i))continue;
      unsigned cell=0;
      if(i>=0x30&&i<code)cell=(i-0x30)/4;
      else if(i>=code&&i<code+cells){
        cell=i-code;
        if(original[i]!=0||modified[i]!=0x10||!(original[grid+2*cell]||original[grid+2*cell+1]))return fail(__LINE__);
      }else if(i>=grid&&i<grid+2*cells){cell=(i-grid)/2;}else return fail(__LINE__);
      if(cell%w==0||cell%w==w-1||cell/w==0||cell/w==h-1)return fail(__LINE__);
    }
    if(!validate_terrain_paint(original,modified,n,w,h,grid))return fail(__LINE__);
    }
    std::unordered_map<uint32_t,unsigned> borrowed;
    std::unordered_map<uint32_t,uint32_t> borrowed_sprite_boxes;
    std::unordered_map<uint32_t,uint32_t> borrowed_sprite_offsets;
    std::unordered_map<uint32_t,std::pair<unsigned,unsigned>> borrowed_plant_refs,borrowed_plume_refs;
    std::unordered_map<uint32_t,std::array<unsigned,3>> borrowed_side_refs;
    std::unordered_map<uint32_t,AnimationFrame> borrowed_animation;
    std::unordered_map<uint32_t,std::pair<unsigned,uint32_t>> borrowed_shape_refs;
    std::unordered_set<uint32_t> borrowed_scene_markers;
    std::unordered_map<uint32_t,unsigned> borrowed_scene_offsets;
    const auto* borrow_data=setup+setup_n+12*count+24*exit_count+12*unsigned(blank);
    const auto* blend_data=borrow_data+16*borrow_count;
    unsigned blend_count=0;
    size_t blend_bytes=0;
    for(unsigned i=0;i<borrow_count;++i){
      const auto category=le32(borrow_data+16*i+12);
      if(!(category&0x80000000u)&&(category&0x40000000u)){++blend_count;blend_bytes+=(category&0x20000000u)?120u:44u;}
    }
    const size_t base_bytes=size_t(n)+modified_n+setup_n+12u*count+24u*exit_count+16u*borrow_count+12u*floor_count+12u*unsigned(blank)+settings_bytes+sign_bytes+camera_bytes+width_bytes+effect_bytes+walk_bytes;
    if(base_bytes>size-pos||blend_bytes>size-pos-base_bytes||
       (blend_count&&(!custom||!blank||!borrowed_floors)))return fail(__LINE__);
    const auto* floor_data=blend_data+blend_bytes;
    if(configured){
      const auto* config=floor_data+12*floor_count;
      const unsigned rate=le32(config),music=le32(config+4);
      if(rate>6||(music!=0xffffffffu&&music!=1&&music!=9&&music!=10&&music!=23))return fail(__LINE__);
      auto& rows=settings[index];rows={rate,music};
      for(unsigned k=0;k<zones;++k){
        std::array<uint32_t,5> row{};
        for(unsigned j=0;j<5;++j)row[j]=le32(config+8+20*k+4*j);
        if(!row[0]||!row[1]||row[0]>row[2]||row[1]>row[3]||row[2]>=w-1||row[3]>=h-1||row[4]>6)return fail(__LINE__);
        for(size_t i=2;i<rows.size();i+=5)if(row[0]<=rows[i+2]&&row[2]>=rows[i]&&row[1]<=rows[i+3]&&row[3]>=rows[i+1])return fail(__LINE__);
        rows.insert(rows.end(),row.begin(),row.end());
      }
    }
    if(has_signs){
      const auto* records=floor_data+12*floor_count+settings_bytes;
      std::unordered_set<unsigned> occupied;
      for(unsigned i=0;i<sign_count;++i){
        const auto* r=records+108*i;
        const unsigned x=le32(r),y=le32(r+4),len=le32(r+8);
        if(!x||!y||x>=w-1||y>=h-1||!len||len>92||!occupied.insert(y*w+x).second||
           !le16(modified+grid+2*(y*w+x))||(modified[code+y*w+x]!=0&&modified[code+y*w+x]!=0x10&&modified[code+y*w+x]!=0x30))return fail(__LINE__);
        unsigned lines=1,cols=0;bool visible=false;
        for(unsigned j=0;j<len;++j){
          const unsigned ch=r[12+j];
          if(ch==10){if(!visible||++lines>3)return fail(__LINE__);cols=0;visible=false;continue;}
          if(ch<32||ch>126||!std::strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 ?!.,-:'()",int(ch))||++cols>30)return fail(__LINE__);
          if(ch!=32)visible=true;
        }
        if(!visible)return fail(__LINE__);
        for(unsigned j=len;j<92;++j)if(r[12+j])return fail(__LINE__);
        const uint32_t condition=le32(r+104);
        if(condition&&(condition>0x4002||!valid_composite_condition(uint16_t(condition-1))))return fail(__LINE__);
      }
      signs[index].assign(records,records+sign_bytes);
    }
    if(has_camera){
      const auto* c=floor_data+12*floor_count+settings_bytes+sign_bytes;
      auto& bounds=cameras[index];
      for(unsigned j=0;j<4;++j)bounds.push_back(le32(c+4*j));
      if(!bounds[0]||!bounds[1]||bounds[0]>bounds[2]||bounds[1]>bounds[3]||bounds[2]>=w-1||bounds[3]>=h-1)return fail(__LINE__);
    }
    std::vector<uint32_t> floor_edits;
    std::unordered_set<unsigned> floor_ids,floor_cells,wall_ids,wall_cells;
    std::unordered_map<unsigned,unsigned> floor_material_by_cell;
    for(unsigned i=0;i<floor_count;++i){
      const unsigned packed_x=le32(floor_data+i*12),x=packed_x&255u,side=packed_x>>8,y=le32(floor_data+i*12+4),material=le32(floor_data+i*12+8);
      if(x<1||x>=w-1||y<1||y>=h-1||material<first_id||material>=first_id+borrow_count||side>2||(!blank&&side))return fail(__LINE__);
      const unsigned cell=y*w+x,off=grid+2*cell;
      if(blank?!le16(modified+off):(!le16(original+off)||le16(original+off)!=le16(modified+off)))return fail(__LINE__);
      if(side){
        if(!wall_cells.insert(2*cell+side-1).second)return fail(__LINE__);
        wall_ids.insert(material);
      }else {if(!floor_cells.insert(cell).second)return fail(__LINE__);floor_material_by_cell.emplace(cell,material);}
      floor_ids.insert(material);floor_edits.insert(floor_edits.end(),{packed_x,y,material});
    }
    if(blank){
      const auto height=[&](unsigned cell,unsigned k){return signed8(modified[0x30+4*cell+k]);};
      for(unsigned y=1;y<h-1;++y)for(unsigned x=1;x<w-1;++x){
        unsigned cell=y*w+x;
        bool rendered=le16(modified+grid+2*cell)!=0;
        bool south=rendered&&(height(cell+w,0)<height(cell,2)||height(cell+w,1)<height(cell,3));
        bool east=rendered&&(height(cell+1,0)<height(cell,1)||height(cell+1,2)<height(cell,3));
        if(south!=bool(wall_cells.count(2*cell))||east!=bool(wall_cells.count(2*cell+1)))return fail(__LINE__);
      }
    }
    // Composite material IDs precede the unique floor material IDs. A row
    // cannot be simultaneously consumed by a relocated quad and a floor.
    const unsigned floor_start=first_id+borrow_count-unsigned(floor_ids.size());
    for(unsigned material:floor_ids)if(material<floor_start)return fail(__LINE__);
    unsigned blend_index=0;
    size_t blend_cursor=0;
    for(unsigned i=0;i<borrow_count;++i){
      const auto* ref=borrow_data+16*i;
      const unsigned material_id=le32(ref),donor_id=le32(ref+4),offset=le32(ref+8),wire_category=le32(ref+12);
      const bool corner_recipe=(wire_category&0x80000000u)!=0;
      const bool cross_blend=!corner_recipe&&(wire_category&0x40000000u)!=0;
      const bool triple=cross_blend&&(wire_category&0x20000000u)!=0;
      const unsigned category=wire_category&255u,orientation_code=(corner_recipe||cross_blend)?0u:wire_category>>8;
      if(cross_blend&&(!custom||!blank||category!=1||(wire_category&~(triple?0x60000301u:0x40000301u))||!floor_ids.count(material_id)||wall_ids.count(material_id)))return fail(__LINE__);
      if(corner_recipe&&(!allow_custom_corner_recipes||category!=1||!floor_ids.count(material_id)||wall_ids.count(material_id)))return fail(__LINE__);
      if(orientation_code&&(!custom||!blank||category!=1||orientation_code>8||!floor_ids.count(material_id)||wall_ids.count(material_id)))return fail(__LINE__);
      if(material_id!=first_id+i||material_id>kBorrowLimit||id==donor_id||donor_id>=kOnlineCustomArea)return fail(__LINE__);
      if(!donors.count(donor_id)){
        DonorSource source;
        if(!read_donor(s,donor_id,source))return fail(__LINE__);
        donors.emplace(donor_id,std::move(source));
      }
      if(category==11){
        if(!custom||!blank||!wall_ids.count(material_id))return fail(__LINE__);
        bool witnessed=false;
        for(size_t j=0;j<floor_edits.size();j+=3)if(floor_edits[j+2]==material_id){
          const unsigned px=floor_edits[j],x=px&255u,y=floor_edits[j+1];
          if((px>>8)!=2)return fail(__LINE__);
          const auto ft=floor_material_by_cell.find(y*w+x);
          if(ft==floor_material_by_cell.end())return fail(__LINE__);
          const auto* floor=borrow_data+16*(ft->second-first_id);
          if(le32(floor+4)!=donor_id||le32(floor+12)!=1||
             !source_suppressed_east(donors.at(donor_id),offset,le32(floor+8),modified,w,h,grid,x,y))return fail(__LINE__);
          floor_edits[j+2]|=BOF3_WALL_SUPPRESS_FLAG;witnessed=true;
        }
        if(!witnessed)return fail(__LINE__);
        continue; // No texture is registered for this primitive suppression.
      }
      BorrowedMaterial material;
      AnimationFrame animation;animation.donor_id=donor_id;
      if(cross_blend){
        if(blend_index>=blend_count)return fail(__LINE__);
        const auto* extra=blend_data+blend_cursor;++blend_index;blend_cursor+=triple?120u:44u;
        const unsigned other_id=le32(extra+4),other_offset=le32(extra+8);
        if(le32(extra)!=material_id||other_id>=kOnlineCustomArea||other_id==donor_id)return fail(__LINE__);
        if(!donors.count(other_id)){DonorSource d;if(!read_donor(s,other_id,d))return fail(__LINE__);donors.emplace(other_id,std::move(d));}
        if(triple){
          const unsigned third_id=le32(extra+12),third_offset=le32(extra+16);
          if(third_id>=kOnlineCustomArea||third_id==donor_id||(third_id==other_id&&third_offset==other_offset))return fail(__LINE__);
          if(!donors.count(third_id)){DonorSource d;if(!read_donor(s,third_id,d))return fail(__LINE__);donors.emplace(third_id,std::move(d));}
          if(!decode_triple_blend(donors.at(donor_id),offset,donors.at(other_id),other_offset,donors.at(third_id),third_offset,extra,(wire_category>>8)&3u,material_id,material))return fail(__LINE__);
        }else if(!decode_cross_blend(donors.at(donor_id),offset,donors.at(other_id),other_offset,extra+12,(wire_category>>8)&3u,material_id,material))return fail(__LINE__);
      }else if(corner_recipe){
        if(!decode_corner_recipe(donors.at(donor_id),offset,wire_category,material))return fail(__LINE__);
      }else if(!decode_borrowed(donors.at(donor_id),offset,category,material,category==7?&animation:nullptr,int(orientation_code)-1,custom&&blank&&orientation_code!=0&&category==1))return fail(__LINE__);
      const uint32_t marker=kBorrowMarker|material_id|(material.word&kBorrowOrderMask);
      if(floor_ids.count(material_id)){
        if(wall_ids.count(material_id)){
          if(category!=2)return fail(__LINE__);
          for(size_t j=0;j<floor_edits.size();j+=3)if(floor_edits[j+2]==material_id){
            if(!(floor_edits[j]>>8))return fail(__LINE__);
            floor_edits[j+2]|=material.word&0x40000000u;
          }
        }else if(category!=1)return fail(__LINE__);
        if(!wall_ids.count(material_id)){
          const size_t tiles=old_grid+((original_cells+1)&~1u)*2;
          for(size_t j=0;j<floor_edits.size();j+=3)if(floor_edits[j+2]==material_id){
            const unsigned cell=floor_edits[j+1]*w+(floor_edits[j]&255u);
            const unsigned tile=le16(modified+grid+2*cell);
            if(tiles+4u*tile+4>n)return fail(__LINE__);
            // Preserve the original ordering on existing maps. A blank's
            // donor, rather than its placeholder carrier tile, owns ordering.
            const uint32_t word=blank?material.word:le32(original+tiles+4u*tile);
            floor_edits[j+2]|=word&kBorrowOrderMask;
          }
        }
      }
      else {
        if(!borrowed.emplace(marker,material_id).second)return fail(__LINE__);
        borrowed_shape_refs.emplace(marker,std::make_pair(donor_id,material.word));
        if(category==3){borrowed_scene_markers.insert(marker);borrowed_scene_offsets.emplace(marker,offset);}
        if(category==4){borrowed_sprite_boxes.emplace(marker,le32(donors.at(donor_id).map.data()+offset-4));borrowed_sprite_offsets.emplace(marker,offset);}
        if(category==6)borrowed_plant_refs.emplace(marker,std::make_pair(donor_id,offset));
        if(category==10)borrowed_plume_refs.emplace(marker,std::make_pair(donor_id,offset));
        if(category>=8&&category<=9)borrowed_side_refs.emplace(marker,std::array<unsigned,3>{donor_id,offset,category-8});
        if(category==7)borrowed_animation.emplace(marker,std::move(animation));
      }
      s.video->install_material(material_id,std::move(material));
    }
    if(blend_index!=blend_count||blend_cursor!=blend_bytes)return fail(__LINE__);
    if(source_width&&!apply_source_width_regions(s,floor_data+12*floor_count+settings_bytes+sign_bytes+camera_bytes,width_count,modified,w,h,code,grid,widths[index],donors))return fail(__LINE__);
    std::unordered_map<unsigned,std::pair<unsigned,unsigned>> effect_proofs;
    const auto* source_effect_data=floor_data+12*floor_count+settings_bytes+sign_bytes+camera_bytes+width_bytes;
    if(source_walk&&!source_walk_proofs(s,source_effect_data+effect_bytes,walk_count,modified,w,h,code,grid,widths[index],donors,gate_sides,gate_sources))return fail(__LINE__);
    for(unsigned i=0;i<effect_count;++i){
      const auto* ref=source_effect_data+12*i;
      const unsigned dest=le32(ref),donor_id=le32(ref+4),source_offset=le32(ref+8);
      if(dest<48||dest>=modified_n-4||(dest&3u)||donor_id>=kOnlineCustomArea||(source_offset&3u)||!effect_proofs.emplace(dest,std::make_pair(donor_id,source_offset)).second)return fail(__LINE__);
      if(!donors.count(donor_id)){DonorSource d;if(!read_donor(s,donor_id,d))return fail(__LINE__);donors.emplace(donor_id,std::move(d));}
    }
    if(!expanded&&(!borrowed.empty()||!effect_proofs.empty()))return fail(__LINE__);
    if(expanded&&!validate_native_composites(original,n,modified,modified_n,w,h,grid,borrowed,borrowed_sprite_boxes,borrowed_sprite_offsets,borrowed_plant_refs,borrowed_plume_refs,borrowed_side_refs,borrowed_animation,borrowed_shape_refs,borrowed_scene_markers,borrowed_scene_offsets,donors,effect_proofs,wall_cells,blank,custom))return fail(__LINE__);
    std::array<uint32_t,128*3> edits{};
    for(unsigned i=0;i<count;++i){
      for(unsigned j=0;j<3;++j) edits[3*i+j]=le32(setup+setup_n+12*i+4*j);
      const auto x=edits[3*i+1],y=edits[3*i+2];
      if(x<2||y<2||x>2*(w-2)||y>2*(h-2))return fail(__LINE__);
      for(unsigned cy=y/2;cy<=(y+1)/2;cy++)for(unsigned cx=x/2;cx<=(x+1)/2;cx++){
        const unsigned c=cy*w+cx;
        if(modified[code+c]!=0||!(modified[grid+2*c]||modified[grid+2*c+1]))return fail(__LINE__);
      }
    }
    if(!s.install_area(id,original,n,modified,modified_n)||!s.install_setup(id,setup,setup_n,edits.data(),count))return fail(__LINE__);
    if(floor_count&&!s.install_floor(id,floor_edits.data(),floor_count))return fail(__LINE__);
    effective[index].assign(modified,modified+modified_n);
    const auto* exit_data=setup+setup_n+12*count;
    if(blank){
      auto& sp=blank_spawns[index];
      for(unsigned j=0;j<3;++j)sp[j]=le32(exit_data+4*j);
      exit_data+=12;
      if(sp[2]>7||!validate_exit_destination(effective[index],sp[0],sp[1]))return fail(__LINE__);
      // Two independent clients must fit on the authored spawn and neighboring cell.
      if(!validate_exit_destination(effective[index],sp[0]+2,sp[1]))return fail(__LINE__);
      auto native_reach=[&](unsigned x2,unsigned y2){
        unsigned i=(y2/2)*w+x2/2;
        unsigned cls=(widths[index][i/2]>>((i&1)?0:4))&15u;
        if(cls>=5)return true;
        if(x2&1u)return !(y2&1u)&&(cls==2||cls==4);
        if(y2&1u)return cls==3||cls==4;
        return cls==1;
      };
      if(!native_reach(sp[0],sp[1])||!native_reach(sp[0]+2,sp[1]))return fail(__LINE__);
      for(size_t i=0;i<signs[index].size();i+=108){
        const auto* r=signs[index].data()+i;
        const unsigned x=le32(r),y=le32(r+4);
        if(y==sp[1]/2&&(x==sp[0]/2||x==sp[0]/2+1))return fail(__LINE__);
      }
      std::unordered_set<unsigned> triggers;
      std::unordered_map<unsigned,ExitEdit> grouped;
      std::unordered_set<unsigned> conditions;
      unsigned pending=0xffffffffu;
      for(unsigned i=0;i<exit_count;++i){
        ExitEdit e{};
        for(unsigned j=0;j<6;++j)e[j]=le32(exit_data+24*i+4*j);
        const unsigned x=e[0]&255u,encoded=e[0]>>8,side=(e[1]>>8)&7u,source_bits=(e[1]>>11)&0xffffu;
        const unsigned source_tag=source_bits&255u,source_row=source_bits>>8;
        // Span codes 0 and 1 preserve the old span 2/3 representation. Others need exact donor proof.
        const unsigned span_code=((e[1]>>27)&1u)|((e[1]>>28)&14u);
        if(span_code>8)return fail(__LINE__);
        const unsigned span=span_code<=1?span_code+2:span_code==2?1:span_code+1,source_relief=(e[1]>>28)&1u;
        if(((span<2||span>3)&&(!source_tag||id!=kOnlineCustomArea))||source_tag>200||(!source_tag&&source_row)||(source_tag&&(!side||(e[2]>=200&&id!=200)))||(!side&&(span!=2||source_relief))||(source_relief&&(!source_tag||!relief)))return fail(__LINE__);
        e[6]=source_bits;e[7]=span;e[8]=source_relief;e[9]=side;
        e[1]&=255u;
        if(!x||x>=w-1||!e[1]||e[1]>=h-1||e[2]>kOnlineCustomArea||side>4||
           e[3]<2||e[3]>509||e[4]<2||e[4]>509||(e[5]>7&&(!source_tag||id!=kOnlineCustomArea||(e[5]&~0x37u)))||
           (modified[code+e[1]*w+x]!=0xa1&&modified[code+e[1]*w+x]!=0xa2&&modified[code+e[1]*w+x]!=0xa3))return fail(__LINE__);
        const unsigned cell=e[1]*w+x;
        if(modified[code+cell]==0xa2&&(!source_tag||id!=kOnlineCustomArea))return fail(__LINE__);
        if(side){
          if(!gate_sides.count(cell)||gate_sides.at(cell)!=side||(encoded&&!source_tag)||(!encoded&&!grouped.emplace(cell,e).second))return fail(__LINE__);
        }else if(gate_sides.count(cell))return fail(__LINE__);
        if(pending!=0xffffffffu&&pending!=cell)return fail(__LINE__);
        if(triggers.count(cell))return fail(__LINE__);
        if(encoded){
          if(encoded>0x4000u||!valid_composite_condition(uint16_t(encoded-1))||
             !conditions.insert(encoded).second||conditions.size()>8)return fail(__LINE__);
          pending=cell;
        }else{
          triggers.insert(cell);pending=0xffffffffu;conditions.clear();
        }
        blank_links[index].push_back(e);
      }
      if(pending!=0xffffffffu)return fail(__LINE__);
      for(unsigned i=0;i<cells;++i)if((modified[code+i]==0xa1||modified[code+i]==0xa2||modified[code+i]==0xa3)!=bool(triggers.count(i)))return fail(__LINE__);
      std::unordered_set<unsigned> gate_approaches;
      for(const auto& entry:grouped){
        unsigned cell=entry.first,side=gate_sides.at(cell);
        int delta=side<=2?int(w):1;
        const auto matches=[&](unsigned k){
          auto other=grouped.find(k);
          if(other==grouped.end()||gate_sides.at(k)!=side||modified[code+k]!=modified[code+cell])return false;
          if(!entry.second[8]&&std::memcmp(modified+0x30+4*k,modified+0x30+4*cell,4))return false;
          for(unsigned j=2;j<10;++j)if(entry.second[j]!=other->second[j])return false;
          return true;
        };
        unsigned members=1;
        for(int d:{-delta,delta})for(unsigned k=unsigned(int(cell)+d);matches(k);k=unsigned(int(k)+d))++members;
        int toward=side==1?-1:side==2?1:side==3?-int(w):int(w);
        if(members!=entry.second[7]||!gate_approaches.insert(unsigned(int(cell)+toward)).second)return fail(__LINE__);
      }
    }else
    for(unsigned i=0;i<exit_count;++i){
      ExitEdit e{};
      for(unsigned j=0;j<6;++j)e[j]=le32(exit_data+i*24+j*4);
      if(!validate_exit_record(program,program_n,id,original,w,h,code,e))return fail(__LINE__);
      for(const auto& prior:exits[index])if(prior[0]==e[0]&&prior[1]==e[1])return fail(__LINE__);
      exits[index].push_back(e);
    }
    pos+=n+modified_n+setup_n+12*count+24*exit_count+16*borrow_count+blend_bytes+12*floor_count+12*unsigned(blank)+settings_bytes+sign_bytes+camera_bytes+width_bytes+effect_bytes+walk_bytes;
  }
  for(unsigned i=0;i<kHostedAreaIds.size();++i){
    const unsigned logical_id=kHostedAreaIds[i];
    for(const auto& e:exits[i]){
      const int target=exit_slot(e[2]);
      if(target<0)return fail(__LINE__);
      if(effective[target].empty()&&!read_exit_destination(s,e[2],effective[target]))return fail(__LINE__);
      if(!validate_exit_destination(effective[target],e[3],e[4]))return fail(__LINE__);
    }
    if(!blank_links[i].empty()){
      std::vector<uint32_t> links;
      for(const auto& e:blank_links[i]){
        const int target=exit_slot(e[2]);
        const std::vector<uint8_t>* map=nullptr;
        if(target>=0&&seen[target]){
          if(e[6]&&!(e[2]==kOnlineCustomArea&&logical_id==kOnlineCustomArea))return fail(__LINE__); // only verified original self-links may target an authored map
          map=&effective[target];
        }else{
          if(e[2]>=200)return fail(__LINE__);
          if(!donors.count(e[2])){DonorSource d;if(!read_donor(s,e[2],d))return fail(__LINE__);donors.emplace(e[2],std::move(d));}
          map=&donors.at(e[2]).map;
        }
        if(e[6]){
          const unsigned source=(e[6]&255u)-1,row=e[6]>>8;
          if(!donors.count(source)){DonorSource d;if(!read_donor(s,source,d))return fail(__LINE__);donors.emplace(source,std::move(d));}
          const bool self=e[2]==kOnlineCustomArea;
          ExitEdit original_entry=e;
          if(self)original_entry[2]=source;
          const bool extended=self||e[7]!=2||e[8]||logical_id==kOnlineCustomArea;
          std::vector<ExitEdit> group;
          for(const auto& candidate:blank_links[i])if((candidate[0]&255u)==(e[0]&255u)&&candidate[1]==e[1])group.push_back(candidate);
          if(!validate_source_gate_exit(donors.at(source),source,row,original_entry,e[7],extended?&effective[i]:nullptr,e[9],&group))return fail(__LINE__);
          if(logical_id==kOnlineCustomArea&&!validate_source_gate_lateral(donors.at(source),effective[i],widths[i],e))return fail(__LINE__);
          if(logical_id==kOnlineCustomArea&&!validate_source_a3_rear(donors.at(source),effective[i],widths[i],e))return fail(__LINE__);
          // Self-link must retain the original destination class and exact
          // native outward reach within its authored logical AREA.
          if(self){
            const auto& original=donors.at(source).map;
            const bool open=validate_exit_destination(original,e[3],e[4]);
            if(open!=validate_exit_destination(*map,e[3],e[4]))return fail(__LINE__);
            unsigned xx=e[3],yy=e[4],facing=e[5]&7u;bool threshold_chain=false;
            if(!open){
              if(!validate_threshold_arrival(original,original_entry)||!validate_threshold_arrival(*map,e))return fail(__LINE__);
              xx=unsigned(int(xx)+(facing==3?2:facing==7?-2:0));
              yy=unsigned(int(yy)+(facing==1?-2:facing==5?2:0));
              threshold_chain=!validate_exit_destination(original,xx,yy)||!validate_exit_destination(*map,xx,yy);
              if(threshold_chain&&!exact_source_threshold_chain(original,*map,e))return fail(__LINE__);
            }
            const auto reachable=[&](unsigned px,unsigned py){
              if(!validate_exit_destination(*map,px,py))return false;
              const unsigned ci=(py/2)*(*map)[0]+px/2;
              if(ci/2>=widths[target].size())return false;
              const unsigned cls=(widths[target][ci/2]>>((ci&1)?0:4))&15u;
              return cls>=5||((px&1u)?(!(py&1u)&&(cls==2||cls==4)):((py&1u)?(cls==3||cls==4):cls==1));
            };
            bool arrival=reachable(xx,yy);
            if(!arrival&&threshold_chain){
              const int dx=facing==3?1:facing==7?-1:0,dy=facing==1?-1:facing==5?1:0;
              for(int d=1;d<=6&&!arrival;++d){
                const unsigned px=unsigned(int(e[3])+dx*d),py=unsigned(int(e[4])+dy*d);
                if(!threshold_chain_footprint(*map,px,py))break;
                if(validate_exit_destination(*map,px,py)){arrival=reachable(px,py);break;}
              }
            }
            if(!arrival&&!open&&!threshold_chain){
              const int dx=facing==3?1:facing==7?-1:0,dy=facing==1?-1:facing==5?1:0;
              for(int d=1;d<=2&&!arrival;++d){
                const unsigned px=unsigned(int(xx)+dx*d),py=unsigned(int(yy)+dy*d);
                if(!validate_exit_destination(*map,px,py))break;
                arrival=reachable(px,py);
              }
            }
            if(!arrival)return fail(__LINE__);
          }else{
            // Reacquire map after unordered-map insertion.
            map=&donors.at(e[2]).map;
          }
        }
        const bool threshold=!validate_exit_destination(*map,e[3],e[4]);
        if(threshold&&(!e[6]||!validate_threshold_arrival(*map,e,logical_id==kOnlineCustomArea&&e[2]!=kOnlineCustomArea)))return fail(__LINE__);
        links.insert(links.end(),e.begin(),e.begin()+6);
        if(threshold)links.back()|=0x100u;
      }
      if(!s.install_blank(logical_id,blank_spawns[i].data(),links.data(),blank_links[i].size(),widths[i].data(),widths[i].size()))return fail(__LINE__);
      if(!settings[i].empty()&&!s.install_settings(logical_id,settings[i].data(),settings[i].size()))return fail(__LINE__);
      if(!signs[i].empty()&&!s.install_signs(logical_id,signs[i].data(),signs[i].size()))return fail(__LINE__);
      if(!cameras[i].empty()&&!s.install_camera(logical_id,cameras[i].data(),cameras[i].size()))return fail(__LINE__);
    }
    if(!exits[i].empty()&&!s.install_exit(logical_id,exits[i][0].data(),exits[i].size()))return fail(__LINE__);
  }
  std::unordered_set<unsigned> inbound_keys;
  for(auto& r:inbound){
    const unsigned source=r[0],row=r[1],original=r[2],target=r[3],x=r[4],y=r[5],facing=r[6];
    const int source_index=exit_slot(source),target_index=exit_slot(target);
    if(source>=200||original>=200||row>255||target!=kOnlineCustomArea||target_index<0||
       (source_index>=0&&seen[source_index])||blank_links[target_index].empty()||
       !inbound_keys.insert((source<<8)|row).second)return fail(__LINE__);
    for(unsigned area:{source,original})
      if(!donors.count(area)){DonorSource d;if(!read_donor(s,area,d))return fail(__LINE__);donors.emplace(area,std::move(d));}
    ExitEdit entry{};entry[2]=original;entry[3]=x;entry[4]=y;entry[5]=facing;
    if(!validate_source_gate_exit(donors.at(source),source,row,entry))return fail(__LINE__);
    const auto& retail=donors.at(original).map;
    const auto& custom_map=effective[target_index];
    const bool open=validate_exit_destination(retail,x,y);
    if(open!=validate_exit_destination(custom_map,x,y))return fail(__LINE__);
    unsigned xx=x,yy=y;
    if(!open){
      if(!validate_threshold_arrival(retail,entry)||!validate_threshold_arrival(custom_map,entry))return fail(__LINE__);
      xx=unsigned(int(x)+(facing==3?2:facing==7?-2:0));
      yy=unsigned(int(y)+(facing==1?-2:facing==5?2:0));
      r[7]=1;
    }
    const unsigned ci=(yy/2)*custom_map[0]+xx/2;
    if(ci/2>=widths[target_index].size())return fail(__LINE__);
    const unsigned cls=(widths[target_index][ci/2]>>((ci&1)?0:4))&15u;
    const bool reach=cls>=5||((xx&1u)?(!(yy&1u)&&(cls==2||cls==4)):((yy&1u)?(cls==3||cls==4):cls==1));
    if(!reach)return fail(__LINE__);
  }
  if(!inbound.empty()&&!s.install_inbound(inbound.front().data(),inbound.size()))return fail(__LINE__);
  return 1;
}

extern "C" void bof3_shutdown_v1() {
  if (!session) return;
  session->loop.reset();
  session->audio.reset();
  session->machine.reset();
  session->video.reset();
  if (session->platform) host::ShutdownPlatform();
  core::Log::Close();
  session.reset();
}
