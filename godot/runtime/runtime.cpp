#include "lifecycle.h"
#include "hosted_video.h"
#include "online_wire.h"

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
#include <cstring>
#include <filesystem>
#include <memory>
#include <optional>
#include <string>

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
  decltype(&bof3_game_online_v10) exchange_online = nullptr;
  using InstallAsset = int (*)(int, int, const uint8_t *, size_t);
  InstallAsset install_asset = nullptr;
  using InstallSound = int (*)(int, int, int, const uint8_t *, size_t, const uint8_t *, size_t, const uint8_t *, size_t);
  InstallSound install_sound = nullptr;
  using InstallArea = int (*)(int,const uint8_t*,const uint8_t*,size_t);
  InstallArea install_area = nullptr;
  using InstallSetup = int (*)(int,const uint8_t*,size_t,const uint32_t*,size_t);
  InstallSetup install_setup = nullptr;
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
          host::FindSharedLibraryFunction(handle, "bof3_game_online_v10", detail));
      s.install_asset = reinterpret_cast<Session::InstallAsset>(
          host::FindSharedLibraryFunction(handle, "bof3_online_install_asset_v1", detail));
      s.install_sound = reinterpret_cast<Session::InstallSound>(
          host::FindSharedLibraryFunction(handle, "bof3_online_install_sound_v1", detail));
      s.install_area = reinterpret_cast<Session::InstallArea>(
          host::FindSharedLibraryFunction(handle, "bof3_online_install_area_v1", detail));
      s.install_setup = reinterpret_cast<Session::InstallSetup>(
          host::FindSharedLibraryFunction(handle,"bof3_online_install_setup_v1",detail));
      host::CloseSharedLibrary(handle);
    }
    if (!s.exchange_online || !s.install_asset || !s.install_sound || !s.install_area || !s.install_setup) return fail("Incompatible hosted game module. Rebuild both runtime DLLs.");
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
    s.video.emplace(host::HostVideo());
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

extern "C" void bof3_online_exchange_v10(const Bof3OnlineInput *input, Bof3OnlineOutput *output) {
  if (!session) return;
  session->exchange_online(input, &session->online);
  *output = session->online;
}

/* Staged on the native worker, before authentication can be submitted. Validate
 * the exact original map against the media provider actually used by gameplay,
 * then retain only same-size, typed height/solid changes. */
extern "C" int bof3_prepare_world_v2(const uint8_t *bytes, size_t size) {
  if (!session || !session->install_area || !session->install_setup) return 0;
  auto &s=*session;
  if (!s.install_area(-1,nullptr,nullptr,0)) return 0;
  auto fail=[&](){s.install_area(-1,nullptr,nullptr,0);return 0;};
  if (size>6*0x28000+8192 || (size && !bytes)) return fail();
  bool seen[3]={false,false,false};
  size_t pos=0;
  while(pos<size){
    if(size-pos<16)return fail();
    unsigned id=le32(bytes+pos), n=le32(bytes+pos+4), setup_n=le32(bytes+pos+8), count=le32(bytes+pos+12);pos+=16;
    const int index=id==0?0:id==9?1:id==23?2:-1;
    const unsigned setup_bytes=id==0?2180u:id==9?328u:id==23?304u:0u;
    if(index<0||seen[index]||n<0x30||n>0x28000||count>128||
       (setup_n!=0 && setup_n!=setup_bytes)||(!setup_n&&count)||
       2*n+setup_n+12*count>size-pos)return fail();
    seen[index]=true;
    const auto original=bytes+pos, modified=original+n, setup=modified+n;
    const auto raw=s.disc->ReadFile(id==0?"BIN/WORLD00/AREA000.EMI":id==9?"BIN/WORLD00/AREA009.EMI":"BIN/WORLD00/AREA023.EMI");
    if(!raw||raw->size()<0x800||le32(raw->data()+4)!=1||std::memcmp(raw->data()+8,"MATH_TBL",8))return fail();
    const unsigned entries=le32(raw->data());
    if(entries>(0x800-16)/16)return fail();
    size_t offset=0x800;bool matched=false, setup_matched=!setup_n;
    for(unsigned i=0;i<entries;++i){
      const auto *entry=raw->data()+16+i*16;
      const size_t length=le32(entry);
      if(offset>raw->size()||length>raw->size()-offset)return fail();
      if(le32(entry+4)==0x80104000){
        if(matched||entry[12]||entry[13]||length!=n||std::memcmp(raw->data()+offset,original,n))return fail();
        matched=true;
      }
      if(setup_n&&le32(entry+4)==0x801f2c00&&!entry[12]&&!entry[13]&&le32(entry+8)==52+id){
        // Original AreaLoad addresses from g_AreaLoads, program pointer at +0.
        const unsigned load=(id==0?0x801f3ff8u:id==9?0x801f3608u:0x801f36d4u)-0x801f2c00u;
        if(load+4>length)return fail();
        const unsigned addr=le32(raw->data()+offset+load);
        if(addr<0x801f2c00u||addr-0x801f2c00u>length||setup_n>length-(addr-0x801f2c00u)||
           std::memcmp(raw->data()+offset+addr-0x801f2c00u,setup,setup_n))return fail();
        setup_matched=true;
      }
      offset+=(length+0x7ff)&~size_t(0x7ff);
    }
    if(!matched||!setup_matched)return fail();
    const unsigned w=original[0],h=original[1],cells=w*h;
    const unsigned code=(original[0x14]|(original[0x15]<<8))*4;
    const unsigned grid=(original[2]|(original[3]<<8))*4;
    if(w<3||h<3||code!=0x30+4*cells||grid!=code+((cells+3)&~3u)||grid+2*cells>n)return fail();
    for(unsigned i=0;i<n;++i){
      if(original[i]==modified[i])continue;
      unsigned cell=0;
      if(i>=0x30&&i<code)cell=(i-0x30)/4;
      else if(i>=code&&i<code+cells){
        cell=i-code;
        if(original[i]!=0||modified[i]!=0x10||!(original[grid+2*cell]||original[grid+2*cell+1]))return fail();
      }else return fail();
      if(cell%w==0||cell%w==w-1||cell/w==0||cell/w==h-1)return fail();
    }
    std::array<uint32_t,128*3> edits{};
    for(unsigned i=0;i<count;++i){
      for(unsigned j=0;j<3;++j) edits[3*i+j]=le32(setup+setup_n+12*i+4*j);
      const auto x=edits[3*i+1],y=edits[3*i+2];
      if(x<2||y<2||x>2*(w-2)||y>2*(h-2))return fail();
      for(unsigned cy=y/2;cy<=(y+1)/2;cy++)for(unsigned cx=x/2;cx<=(x+1)/2;cx++){
        const unsigned c=cy*w+cx;
        if(modified[code+c]!=0||!(modified[grid+2*c]||modified[grid+2*c+1]))return fail();
      }
    }
    if(!s.install_area(id,original,modified,n)||!s.install_setup(id,setup,setup_n,edits.data(),count))return fail();
    pos+=2*n+setup_n+12*count;
  }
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
