#include "runtime_node.hpp"

#include <godot_cpp/core/class_db.hpp>

namespace godot {

void BOF3RuntimeNode::_bind_methods() {
  ClassDB::bind_method(D_METHOD("bridge_api_version"), &BOF3RuntimeNode::bridge_api_version);
  ClassDB::bind_method(D_METHOD("bridge_status"), &BOF3RuntimeNode::bridge_status);
}

int64_t BOF3RuntimeNode::bridge_api_version() const {
  return 1;
}

String BOF3RuntimeNode::bridge_status() const {
  return "Native host bridge loaded. Runtime not attached.";
}

} // namespace godot
