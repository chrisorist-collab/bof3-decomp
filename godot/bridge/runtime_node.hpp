#pragma once

#include <godot_cpp/classes/image.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/packed_int32_array.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>

#include "../runtime/online_wire.h"

#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <thread>

struct Bof3VideoFrame;

namespace godot {

class BOF3RuntimeNode : public Node {
  GDCLASS(BOF3RuntimeNode, Node)

  enum class State { Idle, Starting, Running, Stopping, Exited, Failed };
  State state = State::Idle;
  int64_t exit_code = -1;
  String failure;
  std::atomic<uint64_t> vsync{0};
  double consumed_display_aspect = 4.0 / 3.0;
#ifdef _WIN32
  void *provider = nullptr;
  std::atomic<uint16_t> pad_mask{0};
  std::mutex frame_mutex;
  std::mutex online_mutex;
  Bof3OnlineInput online_input{};
  Bof3OnlineOutput online_output{};
  PackedByteArray world_request;
  int world_status=0;
  bool world_pending=false;
  std::unique_ptr<Bof3VideoFrame> pending_frame;
  bool frame_ready = false;
  std::thread worker;
  std::atomic<bool> stop{false};
  std::atomic<bool> done{false};
  int result = 0;
  char detail[1024]{};
  void finish();
#endif
  bool fail(const String &message);

protected:
  static void _bind_methods();

public:
  BOF3RuntimeNode();
  ~BOF3RuntimeNode() override;
  int64_t bridge_api_version() const;
  String bridge_status() const;
  String runtime_state() const;
  int64_t runtime_exit_code() const { return exit_code; }
  int64_t runtime_vsync() const { return static_cast<int64_t>(vsync.load()); }
  bool start_runtime(const String &disc);
  void request_stop();
  void set_pad_buttons(int64_t buttons);
  PackedInt32Array online_rt_journal();
  bool online_rt_receive(const PackedInt32Array &intent);
  PackedInt32Array online_snapshot();
  void online_command(int64_t command, int64_t slot);
  void online_script_travel(int64_t slot, const PackedByteArray &payload);
  void online_debug(bool open);
  void online_round_resolve(int64_t round, const godot::PackedInt32Array &choices);
  godot::PackedInt32Array online_profile();
  void online_guest_offer(int64_t battle, const godot::PackedInt32Array &profile);
  godot::PackedInt32Array online_replay_setup();
  godot::PackedInt32Array online_replay_read(int64_t first);
  void online_replay_start(const godot::PackedInt32Array &setup);
  void online_replay_push(int64_t first, const godot::PackedInt32Array &frames);
  void online_remote(int64_t id, const PackedInt32Array &pose);
  PackedByteArray account_hash(const PackedByteArray &password, const PackedByteArray &salt);
  PackedByteArray online_auth_request();
  bool online_prepare_world(const PackedByteArray &bytes);
  int64_t online_world_status();
  void online_auth_key(int64_t key);
  void online_auth_result(int64_t result,const String &error,const PackedByteArray &payload);
  void online_recent(int64_t index,const String &name,bool token);
  PackedByteArray online_save_image();
  int64_t online_save_sequence();
  PackedInt32Array online_save_state();
  void online_save_ack(int64_t sequence);
  bool account_equal(const PackedByteArray &a, const PackedByteArray &b);
  bool account_write(const String &path, const PackedByteArray &bytes);
  bool account_token_write(const String &key, const PackedByteArray &token);
  PackedByteArray account_token_read(const String &key);
  void account_token_forget(const String &key);
  Ref<Image> take_video_frame();
  double video_display_aspect() const { return consumed_display_aspect; }
  void _process(double delta) override;
  void _exit_tree() override;
};

} // namespace godot
