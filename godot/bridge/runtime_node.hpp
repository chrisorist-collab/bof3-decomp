#pragma once

#include <godot_cpp/classes/image.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/variant/string.hpp>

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
#ifdef _WIN32
  void *provider = nullptr;
  std::atomic<uint16_t> pad_mask{0};
  std::mutex frame_mutex;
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
  Ref<Image> take_video_frame();
  void _process(double delta) override;
  void _exit_tree() override;
};

} // namespace godot
