#include "runtime_node.hpp"
#include "../runtime/lifecycle.h"

#include <godot_cpp/classes/project_settings.hpp>
#include <godot_cpp/core/class_db.hpp>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <filesystem>

namespace {
// Classic has process-wide machine and platform state. Access from the
// Godot main thread only, including when two scenes overlap during a swap.
bool occupied = false;
}
#endif

namespace godot {

void BOF3RuntimeNode::_bind_methods() {
  ClassDB::bind_method(D_METHOD("bridge_api_version"), &BOF3RuntimeNode::bridge_api_version);
  ClassDB::bind_method(D_METHOD("bridge_status"), &BOF3RuntimeNode::bridge_status);
  ClassDB::bind_method(D_METHOD("runtime_state"), &BOF3RuntimeNode::runtime_state);
  ClassDB::bind_method(D_METHOD("runtime_exit_code"), &BOF3RuntimeNode::runtime_exit_code);
  ClassDB::bind_method(D_METHOD("start_runtime", "disc"), &BOF3RuntimeNode::start_runtime);
  ClassDB::bind_method(D_METHOD("runtime_vsync"), &BOF3RuntimeNode::runtime_vsync);
  ClassDB::bind_method(D_METHOD("request_stop"), &BOF3RuntimeNode::request_stop);
}

int64_t BOF3RuntimeNode::bridge_api_version() const {
  return 2;
}

String BOF3RuntimeNode::runtime_state() const {
  switch (state) {
    case State::Idle: return "idle";
    case State::Starting: return "starting";
    case State::Running: return "running";
    case State::Stopping: return "stopping";
    case State::Exited: return "exited";
    case State::Failed: return "failed";
  }
  return "unknown";
}

String BOF3RuntimeNode::bridge_status() const {
  switch (state) {
    case State::Idle: return "Native host bridge loaded. Runtime not attached.";
    case State::Starting: return "Starting Classic...";
    case State::Running: return "Classic is running in its own window.";
    case State::Stopping: return "Waiting for Classic to close...";
    case State::Exited: return "Classic closed normally.";
    case State::Failed: return failure;
  }
  return {};
}

bool BOF3RuntimeNode::fail(const String &message) {
  failure = message;
  state = State::Failed;
  return false;
}

bool BOF3RuntimeNode::start_runtime(const String &disc) {
#ifdef _WIN32
  namespace fs = std::filesystem;
  if (worker.joinable()) return false;
  exit_code = -1;
  vsync = 0;
  if (!is_inside_tree()) return fail("Add the runtime node to the scene first.");
  if (occupied) return fail("Another node owns the Classic runtime.");
  const fs::path media(disc.wide_string().get_data());
  std::error_code ec;
  if (!media.is_absolute() || !(fs::is_regular_file(media, ec) || fs::is_directory(media, ec))) {
    return fail("Select an existing disc file or directory by absolute path.");
  }

  const String path = ProjectSettings::get_singleton()->globalize_path("res://bin");
  const fs::path bin(path.wide_string().get_data());
  const auto library = LoadLibraryExW((bin / L"bof3_runtime.dll").c_str(), nullptr,
                                     LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
  if (!library) {
    const DWORD code = GetLastError();
    return fail(String("Cannot load bin/bof3_runtime.dll. Windows error ") + String::num_int64(code));
  }
  const auto init = reinterpret_cast<decltype(&bof3_initialize_v1)>(
      GetProcAddress(library, "bof3_initialize_v1"));
  const auto tick = reinterpret_cast<decltype(&bof3_tick_v1)>(
      GetProcAddress(library, "bof3_tick_v1"));
  const auto shutdown = reinterpret_cast<decltype(&bof3_shutdown_v1)>(
      GetProcAddress(library, "bof3_shutdown_v1"));
  if (!init || !tick || !shutdown) {
    FreeLibrary(library);
    return fail("Incompatible Classic runtime. Expected lifecycle API v1.");
  }

  provider = library;
  occupied = true;
  stop = false;
  done = false;
  detail[0] = '\0';
  state = State::Starting;
  // The worker owns every Classic/SDL operation. Only atomics cross threads
  // while it runs. Read the error buffer and result only after joining.
  worker = std::thread([this, init, tick, shutdown, bin, media] {
    result = init((bin / L"bof3_game_hosted.dll").c_str(), media.c_str(), detail, sizeof(detail));
    uint64_t current = 0;
    while (!result && !stop.load()) {
      const int status = tick(&current);
      vsync = current;
      if (status <= 0) {
        result = status < 0 ? 1 : 0;
        break;
      }
    }
    shutdown();
    done = true;
  });
  set_process(true);
  return true;
#else
  return fail("Classic lifecycle support requires Windows x64.");
#endif
}

void BOF3RuntimeNode::request_stop() {
#ifdef _WIN32
  if (worker.joinable()) {
    state = State::Stopping;
    stop = true;
  }
#endif
}

#ifdef _WIN32
void BOF3RuntimeNode::finish() {
  if (!worker.joinable()) return;
  worker.join();
  FreeLibrary(static_cast<HMODULE>(provider));
  provider = nullptr;
  occupied = false;
  exit_code = result;
  if (result == 0) {
    state = State::Exited;
  } else {
    fail(detail[0] ? String::utf8(detail) : String("Classic runtime execution failed."));
  }
}
#endif

void BOF3RuntimeNode::_process(double) {
#ifdef _WIN32
  if (done.load()) {
    finish();
    set_process(false);
  } else if (state == State::Starting && vsync.load() > 0) {
    state = State::Running;
  }
#endif
}

void BOF3RuntimeNode::_exit_tree() {
#ifdef _WIN32
  request_stop();
  finish();
#endif
}

BOF3RuntimeNode::~BOF3RuntimeNode() {
#ifdef _WIN32
  stop = true;
  finish();
#endif
}

} // namespace godot
