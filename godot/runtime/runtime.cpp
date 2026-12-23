#include "lifecycle.h"

#include "app/classic/config.h"
#include "base/log.h"
#include "base/os.h"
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
  std::unique_ptr<machine::Machine> machine;
  std::optional<host::AudioOut> audio;
  std::optional<host::PacedLoop> loop;
  // StoreImage writes little-endian VRAM words into a word-aligned buffer.
  std::array<uint32_t, (sizeof(Bof3VideoFrame::rgb) + 3) / 4> scanout;
  bool platform = false;
  bool quick_title = true;
};

std::unique_ptr<Session> session;

uint8_t expand5(unsigned channel) {
  return static_cast<uint8_t>((channel << 3U) | (channel >> 2U));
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
  if (!frame.display_on) {
    std::memset(out.rgb, 0, pixel_bytes);
    return;
  }

  // Both display modes address the scanout in 16-bit VRAM words.
  // StoreImage handles wrapping and preserves packed 24-bit movie pixels.
  const auto words = frame.color_24bit ? (row_bytes + 1) / 2 : static_cast<size_t>(width);
  host::HostVideo().StoreImage({static_cast<int16_t>(frame.display_x),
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
    const auto &game = s.module->GameDescriptor();
    const std::array candidates{fs::path(disc)};
    s.disc = psx::LocateDisc(candidates, game.boot_exe);
    if (!s.disc || !psx::VerifyDisc(*s.disc, game.serial, game.boot_exe).ok) {
      return fail("Classic could not verify the US disc (SLUS-00422).", 2);
    }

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
    s.machine = machine::Machine::Create(*s.disc, game, host::HostVideo());
    if (!s.machine) return fail("Classic could not initialize the native machine.");
    psx::ConfigureMemCards(psx::ResolveSaveDir(dir, false));
    if (!cfg.card1.empty()) psx::SetMemCardPath(0, cfg.card1);
    if (!cfg.card2.empty()) psx::SetMemCardPath(1, cfg.card2);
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
extern "C" int bof3_tick_v2(uint64_t *vsync, uint16_t pad, Bof3VideoFrame *frame) {
  frame->width = 0;
  try {
    if (!session || !session->loop) return -1;
    auto &s = *session;
    host::PollHostEvents();
    if (host::QuitRequested()) return 0;
    const bool loading = s.quick_title && s.module->IsLoadingTitle();
    const unsigned speed = loading ? 8U : 1U;
    const auto plan = s.loop->BeginTick(speed);
    if (plan.slept || !plan.vblanks) return 1;
    bool running = true;
    for (unsigned i = 0; i < plan.vblanks && running; ++i) {
      const auto step = s.machine->RunVBlank({.port1 = pad});
      *vsync = step.vsync;
      running = step.running;
      if (running) s.audio->PushVBlank(s.machine->Audio(), speed);
      if (loading && !s.module->IsLoadingTitle()) break;
    }
    if (running) capture_frame(s, *frame);
    (void)s.loop->EndTick(host::HostVideo(), plan, false, true);
    return running ? 1 : 0;
  } catch (...) {
    return -1;
  }
}

extern "C" void bof3_shutdown_v1() {
  if (!session) return;
  session->loop.reset();
  session->audio.reset();
  session->machine.reset();
  if (session->platform) host::ShutdownPlatform();
  core::Log::Close();
  session.reset();
}
