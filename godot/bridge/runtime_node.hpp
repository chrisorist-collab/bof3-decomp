#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/variant/string.hpp>

#include <cstdint>

namespace godot {

// Phase 2 proves only native extension registration and method dispatch.
class BOF3RuntimeNode : public Node {
  GDCLASS(BOF3RuntimeNode, Node)

protected:
  static void _bind_methods();

public:
  int64_t bridge_api_version() const;
  String bridge_status() const;
};

} // namespace godot
