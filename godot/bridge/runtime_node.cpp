#include "runtime_node.hpp"
#include "../runtime/lifecycle.h"

#include <godot_cpp/classes/os.hpp>
#include <godot_cpp/classes/project_settings.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>

#include <cstring>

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
  ClassDB::bind_method(D_METHOD("set_pad_buttons", "buttons"), &BOF3RuntimeNode::set_pad_buttons);
  ClassDB::bind_method(D_METHOD("online_rt_journal"), &BOF3RuntimeNode::online_rt_journal);
  ClassDB::bind_method(D_METHOD("online_rt_receive","intent"), &BOF3RuntimeNode::online_rt_receive);
  ClassDB::bind_method(D_METHOD("online_snapshot"), &BOF3RuntimeNode::online_snapshot);
  ClassDB::bind_method(D_METHOD("online_script_travel", "slot", "payload"), &BOF3RuntimeNode::online_script_travel);
  ClassDB::bind_method(D_METHOD("online_command", "command", "slot"), &BOF3RuntimeNode::online_command);
  ClassDB::bind_method(D_METHOD("online_debug", "open"), &BOF3RuntimeNode::online_debug);
  ClassDB::bind_method(D_METHOD("online_round_resolve", "round", "choices"), &BOF3RuntimeNode::online_round_resolve);
  ClassDB::bind_method(D_METHOD("online_profile"), &BOF3RuntimeNode::online_profile);
  ClassDB::bind_method(D_METHOD("online_guest_offer", "battle", "profile"), &BOF3RuntimeNode::online_guest_offer);
  ClassDB::bind_method(D_METHOD("online_replay_setup"), &BOF3RuntimeNode::online_replay_setup);
  ClassDB::bind_method(D_METHOD("online_replay_read", "first"), &BOF3RuntimeNode::online_replay_read);
  ClassDB::bind_method(D_METHOD("online_replay_start", "setup"), &BOF3RuntimeNode::online_replay_start);
  ClassDB::bind_method(D_METHOD("online_replay_push", "first", "frames"), &BOF3RuntimeNode::online_replay_push);
  ClassDB::bind_method(D_METHOD("online_remote", "id", "pose"), &BOF3RuntimeNode::online_remote);
  ClassDB::bind_method(D_METHOD("online_auth_request"), &BOF3RuntimeNode::online_auth_request);
  ClassDB::bind_method(D_METHOD("online_prepare_world","bytes"), &BOF3RuntimeNode::online_prepare_world);
  ClassDB::bind_method(D_METHOD("online_world_status"), &BOF3RuntimeNode::online_world_status);
  ClassDB::bind_method(D_METHOD("online_auth_key", "key"), &BOF3RuntimeNode::online_auth_key);
  ClassDB::bind_method(D_METHOD("online_auth_result", "result", "error", "payload"), &BOF3RuntimeNode::online_auth_result);
  ClassDB::bind_method(D_METHOD("online_recent", "index", "name", "token"), &BOF3RuntimeNode::online_recent);
  ClassDB::bind_method(D_METHOD("online_save_image"), &BOF3RuntimeNode::online_save_image);
  ClassDB::bind_method(D_METHOD("online_save_sequence"), &BOF3RuntimeNode::online_save_sequence);
  ClassDB::bind_method(D_METHOD("online_save_state"), &BOF3RuntimeNode::online_save_state);
  ClassDB::bind_method(D_METHOD("online_save_ack", "sequence"), &BOF3RuntimeNode::online_save_ack);
  ClassDB::bind_method(D_METHOD("account_hash", "password", "salt"), &BOF3RuntimeNode::account_hash);
  ClassDB::bind_method(D_METHOD("account_equal", "a", "b"), &BOF3RuntimeNode::account_equal);
  ClassDB::bind_method(D_METHOD("account_write", "path", "bytes"), &BOF3RuntimeNode::account_write);
  ClassDB::bind_method(D_METHOD("account_token_write", "key", "token"), &BOF3RuntimeNode::account_token_write);
  ClassDB::bind_method(D_METHOD("account_token_read", "key"), &BOF3RuntimeNode::account_token_read);
  ClassDB::bind_method(D_METHOD("account_token_forget", "key"), &BOF3RuntimeNode::account_token_forget);
  ClassDB::bind_method(D_METHOD("take_video_frame"), &BOF3RuntimeNode::take_video_frame);
  ClassDB::bind_method(D_METHOD("video_display_aspect"), &BOF3RuntimeNode::video_display_aspect);
}

int64_t BOF3RuntimeNode::bridge_api_version() const {
  return 9;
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
    case State::Running: return "Classic is running.";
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

  const auto *os = OS::get_singleton();
  const String path = os->has_feature("template")
      ? os->get_executable_path().get_base_dir().path_join("bin")
      : ProjectSettings::get_singleton()->globalize_path("res://bin");
  const fs::path bin(path.wide_string().get_data());
  const auto library = LoadLibraryExW((bin / L"bof3_runtime.dll").c_str(), nullptr,
                                     LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
  if (!library) {
    const DWORD code = GetLastError();
    return fail(String("Cannot load bin/bof3_runtime.dll. Windows error ") + String::num_int64(code));
  }
  const auto init = reinterpret_cast<decltype(&bof3_initialize_v1)>(
      GetProcAddress(library, "bof3_initialize_v1"));
  const auto tick = reinterpret_cast<decltype(&bof3_tick_v3)>(
      GetProcAddress(library, "bof3_tick_v3"));
  const auto shutdown = reinterpret_cast<decltype(&bof3_shutdown_v1)>(
      GetProcAddress(library, "bof3_shutdown_v1"));
  const auto exchange_online = reinterpret_cast<decltype(&bof3_online_exchange_v14)>(
      GetProcAddress(library, "bof3_online_exchange_v14"));
  const auto prepare_world = reinterpret_cast<decltype(&bof3_prepare_world_v2)>(
      GetProcAddress(library,"bof3_prepare_world_v2"));
  if (!init || !tick || !shutdown || !exchange_online || !prepare_world) {
    FreeLibrary(library);
    return fail("Incompatible Classic runtime. Rebuild the runtime DLLs.");
  }

  provider = library;
  occupied = true;
  pad_mask = 0;
  online_input = {};
  online_output = {};
  world_pending=false;world_status=0;world_request.clear();
  consumed_display_aspect = 4.0 / 3.0;
  pending_frame = std::make_unique<Bof3VideoFrame>();
  frame_ready = false;
  stop = false;
  done = false;
  detail[0] = '\0';
  state = State::Starting;
  // The worker owns Classic/SDL. Godot image creation stays on the main thread.
  worker = std::thread([this, init, tick, shutdown, exchange_online, prepare_world, bin, media,
                        frame = std::make_unique<Bof3VideoFrame>()]() mutable {
    result = init((bin / L"bof3_game_hosted.dll").c_str(), media.c_str(), detail, sizeof(detail));
    uint64_t current = 0;
    while (!result && !stop.load()) {
      Bof3OnlineInput input;
      {
        const std::lock_guard<std::mutex> lock(online_mutex);
        if(world_pending){
          world_status=prepare_world(world_request.ptr(),world_request.size())?1:-1;
          world_pending=false;world_request.clear();
        }
        input = online_input;
        online_input.command = BOF3_ONLINE_NO_COMMAND;
        online_input.resolved_round = 0;
        online_input.replay_count = 0;
        online_input.rt_intent[0] = 0;
          online_input.auth_key_count=0;online_input.auth_result=0;online_input.save_ack=0;
      }
      Bof3OnlineOutput output{};
      exchange_online(&input, &output);
      {
        const std::lock_guard<std::mutex> lock(online_mutex);
        online_output = output;
      }
      const int status = tick(&current, pad_mask.load(), frame.get());
      if (frame->width) {
        const std::lock_guard<std::mutex> lock(frame_mutex);
        pending_frame.swap(frame);
        frame_ready = true;
      }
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
    pad_mask = 0;
    stop = true;
  }
#endif
}

void BOF3RuntimeNode::set_pad_buttons(int64_t buttons) {
#ifdef _WIN32
  pad_mask = static_cast<uint16_t>(buttons);
#endif
}

PackedInt32Array BOF3RuntimeNode::online_snapshot() {
  PackedInt32Array snapshot;
  snapshot.resize(25 + BOF3_ONLINE_BATTLE_WORDS + BOF3_ONLINE_CHOICE_WORDS + BOF3_ONLINE_RT_INTENT_WORDS);
#ifdef _WIN32
  const std::lock_guard<std::mutex> lock(online_mutex);
  snapshot.set(0, online_output.phase);
  snapshot.set(1, online_output.self.x);
  snapshot.set(2, online_output.self.y);
  snapshot.set(3, online_output.self.z);
  snapshot.set(4, online_output.self.facing);
  snapshot.set(5, online_output.self.motion);
  snapshot.set(6, online_output.peer_drawn);
  snapshot.set(7, online_output.area);
  snapshot.set(8, online_output.activity);
  snapshot.set(9, online_output.prompt);
  snapshot.set(10, online_output.join_request);
  snapshot.set(11, online_output.join_cancel);
  snapshot.set(12, online_output.marker_drawn);
  snapshot.set(13, online_output.battle_open);
  snapshot.set(14, online_output.battle_end);
  snapshot.set(15, online_output.battle_waiting);
  for (int i = 0; i < BOF3_ONLINE_BATTLE_WORDS; ++i) snapshot.set(16 + i, online_output.battle[i]);
  snapshot.set(69, online_output.replay_epoch);
  snapshot.set(70, online_output.replay_recorded);
  snapshot.set(71, online_output.replay_consumed);
  snapshot.set(72, online_output.replay_backlog);
  snapshot.set(73, online_output.replay_failed);
  snapshot.set(74, online_output.command_round);
  snapshot.set(75, online_output.command_eligible);
  snapshot.set(76, online_output.command_phase);
  snapshot.set(77, online_output.selected_command.type);
  snapshot.set(78, online_output.selected_command.target);
  snapshot.set(79, online_output.selected_command.id);
  snapshot.set(80, online_output.selected_command.item_slot);
  snapshot.set(81, online_output.selected_command.flags);
  snapshot.set(82, online_output.selected_command.equipment_low);
  snapshot.set(83, online_output.selected_command.equipment_high);
  snapshot.set(84, online_output.selected_command.genes);
  snapshot.set(85, online_output.rt_active);
  for (int i=0;i<BOF3_ONLINE_RT_INTENT_WORDS;++i) snapshot.set(86+i,online_output.rt_intent[i]);
#endif
  return snapshot;
}

bool BOF3RuntimeNode::online_prepare_world(const PackedByteArray &bytes) {
#ifdef _WIN32
  const std::lock_guard<std::mutex> lock(online_mutex);
  if(online_output.phase!=BOF3_ONLINE_AUTH||world_pending||bytes.size()>BOF3_ONLINE_WORLD_MAX_BYTES)return false;
  world_request=bytes;world_pending=true;world_status=0;
  return true;
#else
  return false;
#endif
}
int64_t BOF3RuntimeNode::online_world_status() {
#ifdef _WIN32
  const std::lock_guard<std::mutex> lock(online_mutex);
  return world_status;
#else
  return -1;
#endif
}
PackedByteArray BOF3RuntimeNode::online_auth_request() {
    PackedByteArray out;
#ifdef _WIN32
    const std::lock_guard<std::mutex> lock(online_mutex);
    out.resize(8+33+129);
    memcpy(out.ptrw(),&online_output.auth_serial,4);memcpy(out.ptrw()+4,&online_output.auth_op,4);
    memcpy(out.ptrw()+8,online_output.auth_user,33);memcpy(out.ptrw()+41,online_output.auth_secret,129);
#endif
    return out;
}
void BOF3RuntimeNode::online_auth_key(int64_t key) {
#ifdef _WIN32
    const std::lock_guard<std::mutex> lock(online_mutex);
    if(online_input.auth_key_count<32)online_input.auth_keys[online_input.auth_key_count++]=(int32_t)key;
#endif
}
void BOF3RuntimeNode::online_auth_result(int64_t result,const String &error,const PackedByteArray &payload) {
#ifdef _WIN32
    const std::lock_guard<std::mutex> lock(online_mutex);
    if(result==2 && payload.size()!=BOF3_ONLINE_SAVE_DATA)return;
    online_input.auth_result=(int32_t)result;
    memset(online_input.auth_error,0,sizeof(online_input.auth_error));
    auto text=error.ascii();memcpy(online_input.auth_error,text.get_data(),std::min<size_t>(text.length(),95));
    if(result==2)memcpy(online_input.resume_data,payload.ptr(),BOF3_ONLINE_SAVE_DATA);
#endif
}
void BOF3RuntimeNode::online_recent(int64_t index,const String &name,bool token) {
#ifdef _WIN32
    if(index<0 || index>1)return;
    const std::lock_guard<std::mutex> lock(online_mutex);
    memset(online_input.recent_name[index],0,33);
    auto text=name.ascii();memcpy(online_input.recent_name[index],text.get_data(),std::min<size_t>(text.length(),32));
    online_input.recent_token[index]=token;
#endif
}
PackedByteArray BOF3RuntimeNode::online_save_image() {
    PackedByteArray out;
#ifdef _WIN32
    const std::lock_guard<std::mutex> lock(online_mutex);
    if(online_output.save_sequence){out.resize(BOF3_ONLINE_SAVE_IMAGE);memcpy(out.ptrw(),online_output.save_image,BOF3_ONLINE_SAVE_IMAGE);}
#endif
    return out;
}
PackedInt32Array BOF3RuntimeNode::online_save_state(){
    PackedInt32Array result;result.resize(4);
#ifdef _WIN32
    const std::lock_guard<std::mutex> lock(online_mutex);
    result.set(0,online_output.save_sequence);result.set(1,online_output.save_kind);result.set(2,online_output.save_round);result.set(3,online_output.save_shared);
#endif
    return result;
}
int64_t BOF3RuntimeNode::online_save_sequence() {
#ifdef _WIN32
    const std::lock_guard<std::mutex> lock(online_mutex);return online_output.save_sequence;
#else
    return 0;
#endif
}
void BOF3RuntimeNode::online_save_ack(int64_t sequence) {
#ifdef _WIN32
    const std::lock_guard<std::mutex> lock(online_mutex);online_input.save_ack=(int32_t)sequence;
#endif
}
void BOF3RuntimeNode::online_command(int64_t command, int64_t slot) {
#ifdef _WIN32
  if (command < BOF3_ONLINE_ACCEPT || (command > BOF3_ONLINE_JOIN_COMMIT && command != BOF3_ONLINE_BATTLE_OUTCOME) || slot < 0 || slot > INT32_MAX) return;
  const std::lock_guard<std::mutex> lock(online_mutex);
  online_input.command = static_cast<int32_t>(command);
  online_input.slot = static_cast<int32_t>(slot);
#endif
}

void BOF3RuntimeNode::online_script_travel(int64_t slot, const PackedByteArray &payload) {
#ifdef _WIN32
  if (slot < 0 || slot > 200 || payload.size()!=BOF3_ONLINE_SAVE_DATA) return;
  const std::lock_guard<std::mutex> lock(online_mutex);
  memcpy(online_input.resume_data,payload.ptr(),BOF3_ONLINE_SAVE_DATA);
  online_input.command=BOF3_ONLINE_SCRIPT_TRAVEL;
  online_input.slot=static_cast<int32_t>(slot);
#endif
}

void BOF3RuntimeNode::online_remote(int64_t id, const PackedInt32Array &pose) {
#ifdef _WIN32
  const std::lock_guard<std::mutex> lock(online_mutex);
  if (id <= 0 || id > INT32_MAX || pose.size() != 8 || pose[7] < 0 || pose[7] > 6 ||
      pose[3] < 0 || pose[3] > 7 || pose[4] < 0 || pose[4] > 2) {
    online_input.peer_id = 0;
    return;
  }
  online_input.peer_id = static_cast<int32_t>(id);
  online_input.peer = {pose[0], pose[1], pose[2], pose[3], pose[4]};
  online_input.peer_activity = pose[5];
  online_input.peer_battle = pose[6];
  online_input.peer_character = pose[7];
#endif
}

void BOF3RuntimeNode::online_debug(bool open) {
#ifdef _WIN32
  const std::lock_guard<std::mutex> lock(online_mutex);
  online_input.debug_open = open;
#endif
}

void BOF3RuntimeNode::online_round_resolve(int64_t round, const PackedInt32Array &choices) {
#ifdef _WIN32
  if (round <= 0 || round > INT32_MAX || choices.size() != BOF3_ONLINE_CHOICE_WORDS * 2) return;
  const std::lock_guard<std::mutex> lock(online_mutex);
  online_input.resolved_round = static_cast<int32_t>(round);
  for (int slot = 0; slot < 2; ++slot) {
    const int offset = slot * BOF3_ONLINE_CHOICE_WORDS;
    online_input.round_choices[slot] = {
        choices[offset], choices[offset + 1], choices[offset + 2], choices[offset + 3], choices[offset + 4],
        choices[offset + 5], choices[offset + 6], choices[offset + 7]};
  }
#endif
}

PackedInt32Array BOF3RuntimeNode::online_profile() {
  PackedInt32Array profile;
#ifdef _WIN32
  const std::lock_guard<std::mutex> lock(online_mutex);
  profile.resize(BOF3_ONLINE_PROFILE_WORDS);
  for (int i = 0; i < BOF3_ONLINE_PROFILE_WORDS; ++i) profile.set(i, online_output.field_profile[i]);
#endif
  return profile;
}

void BOF3RuntimeNode::online_guest_offer(int64_t battle, const PackedInt32Array &profile) {
#ifdef _WIN32
  if (battle <= 0 || battle > INT32_MAX || profile.size() != BOF3_ONLINE_PROFILE_WORDS) return;
  const std::lock_guard<std::mutex> lock(online_mutex);
  online_input.slot = static_cast<int32_t>(battle);
  for (int i = 0; i < BOF3_ONLINE_PROFILE_WORDS; ++i) online_input.guest_profile[i] = profile[i];
  online_input.command = BOF3_ONLINE_JOIN_OFFER;
#endif
}

PackedInt32Array BOF3RuntimeNode::online_replay_setup() {
  PackedInt32Array setup;
#ifdef _WIN32
  const std::lock_guard<std::mutex> lock(online_mutex);
  setup.resize(BOF3_ONLINE_REPLAY_SETUP_WORDS);
  for (int i = 0; i < BOF3_ONLINE_REPLAY_SETUP_WORDS; ++i) setup.set(i, online_output.replay_setup[i]);
#endif
  return setup;
}

PackedInt32Array BOF3RuntimeNode::online_replay_read(int64_t first) {
  PackedInt32Array frames;
#ifdef _WIN32
  const std::lock_guard<std::mutex> lock(online_mutex);
  const int64_t last = online_output.replay_recorded;
  if (first <= 0 || first > last || last - first >= BOF3_ONLINE_REPLAY_WINDOW) return frames;
  const int count = static_cast<int>(std::min(last - first + 1, int64_t{BOF3_ONLINE_REPLAY_BATCH}));
  frames.resize(count * BOF3_ONLINE_REPLAY_FRAME_WORDS);
  for (int i = 0; i < count; ++i) {
    const auto &frame = online_output.replay_frames[(first + i - 1) % BOF3_ONLINE_REPLAY_WINDOW];
    const int offset=i*BOF3_ONLINE_REPLAY_FRAME_WORDS;
    frames.set(offset, static_cast<int32_t>(frame.pad));
    frames.set(offset+1, static_cast<int32_t>(frame.flags));
    for(int slot=0;slot<2;++slot)for(int word=0;word<4;++word)
      frames.set(offset+2+slot*4+word,static_cast<int32_t>(frame.rt_action[slot][word]));
    frames.set(offset+10,static_cast<int32_t>(frame.rt_hash));
    for(int e=0;e<BOF3_ONLINE_RT_ENEMIES;++e)frames.set(offset+11+e,static_cast<int32_t>(frame.rt_enemy[e]));
  }
#endif
  return frames;
}

void BOF3RuntimeNode::online_replay_start(const PackedInt32Array &setup) {
#ifdef _WIN32
  if (setup.size() != BOF3_ONLINE_REPLAY_SETUP_WORDS) return;
  const std::lock_guard<std::mutex> lock(online_mutex);
  for (int i = 0; i < BOF3_ONLINE_REPLAY_SETUP_WORDS; ++i) online_input.replay_setup[i] = setup[i];
  online_input.command = BOF3_ONLINE_REPLAY_START;
#endif
}

void BOF3RuntimeNode::online_replay_push(int64_t first, const PackedInt32Array &frames) {
#ifdef _WIN32
  if (first <= 0 || first > INT32_MAX || frames.size() % BOF3_ONLINE_REPLAY_FRAME_WORDS || frames.size() > BOF3_ONLINE_REPLAY_BATCH * BOF3_ONLINE_REPLAY_FRAME_WORDS) return;
  const std::lock_guard<std::mutex> lock(online_mutex);
  if (online_input.replay_count != 0) return;
  online_input.replay_first = static_cast<int32_t>(first);
  online_input.replay_count = frames.size() / BOF3_ONLINE_REPLAY_FRAME_WORDS;
  for (int i = 0; i < online_input.replay_count; ++i) {
    auto &frame=online_input.replay_frames[i];
    const int offset=i*BOF3_ONLINE_REPLAY_FRAME_WORDS;
    frame.pad=static_cast<uint32_t>(frames[offset]);
    frame.flags=static_cast<uint32_t>(frames[offset+1]);
    for(int slot=0;slot<2;++slot)for(int word=0;word<4;++word)
      frame.rt_action[slot][word]=static_cast<uint32_t>(frames[offset+2+slot*4+word]);
    frame.rt_hash=static_cast<uint32_t>(frames[offset+10]);
    for(int e=0;e<BOF3_ONLINE_RT_ENEMIES;++e)frame.rt_enemy[e]=static_cast<uint32_t>(frames[offset+11+e]);
  }
#endif
}

Ref<Image> BOF3RuntimeNode::take_video_frame() {
#ifdef _WIN32
  uint32_t width, height;
  PackedByteArray pixels;
  {
    const std::lock_guard<std::mutex> lock(frame_mutex);
    if (!frame_ready) return {};
    width = pending_frame->width;
    height = pending_frame->height;
    if (pixels.resize(static_cast<int64_t>(width) * height * 3) != OK) return {};
    std::memcpy(pixels.ptrw(), pending_frame->rgb, pixels.size());
    consumed_display_aspect = pending_frame->display_aspect;
    frame_ready = false;
  }
  return Image::create_from_data(width, height, false, Image::FORMAT_RGB8, pixels);
#else
  return {};
#endif
}

#ifdef _WIN32
void BOF3RuntimeNode::finish() {
  if (!worker.joinable()) return;
  worker.join();
  frame_ready = false;
  pending_frame.reset();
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

BOF3RuntimeNode::BOF3RuntimeNode() = default;

BOF3RuntimeNode::~BOF3RuntimeNode() {
#ifdef _WIN32
  stop = true;
  finish();
#endif
}

PackedInt32Array BOF3RuntimeNode::online_rt_journal(){
  PackedInt32Array result;
#ifdef _WIN32
  const std::lock_guard<std::mutex> lock(online_mutex);
  if(!online_output.rt_guest_journal[0])return result;
  result.resize(BOF3_ONLINE_RT_JOURNAL_WORDS);
  for(int i=0;i<BOF3_ONLINE_RT_JOURNAL_WORDS;++i)result.set(i,online_output.rt_guest_journal[i]);
#endif
  return result;
}
bool BOF3RuntimeNode::online_rt_receive(const PackedInt32Array &intent) {
#ifdef _WIN32
  if(intent.size()!=BOF3_ONLINE_RT_INTENT_WORDS||intent[0]<=0)return false;
  const std::lock_guard<std::mutex> lock(online_mutex);
  if(online_input.rt_intent[0])return false;
  for(int i=0;i<BOF3_ONLINE_RT_INTENT_WORDS;++i)online_input.rt_intent[i]=intent[i];
  return true;
#else
  return false;
#endif
}

} // namespace godot
