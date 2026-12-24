cmake_minimum_required(VERSION 3.24)
project(bof3-godot-host VERSION 0.1.0 LANGUAGES CXX)

include(FetchContent)

# Godot 4.8 stable API, godot-cpp 10.0.1 stable. Pin the source and its archive hash.
set(GODOTCPP_API_VERSION "4.8" CACHE STRING "Godot API version")
set(GODOTCPP_TARGET "template_debug" CACHE STRING "Godot extension build target")
set(GODOTCPP_BUILD_PROFILE "${CMAKE_CURRENT_SOURCE_DIR}/build_profile.json" CACHE FILEPATH
    "Godot binding classes used by the host")
if(NOT GODOTCPP_TARGET MATCHES "^template_(debug|release)$")
  message(FATAL_ERROR "Choose template_debug or template_release for GODOTCPP_TARGET")
endif()
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "The host manifest targets 64-bit builds")
endif()

FetchContent_Declare(godot_cpp
  URL https://github.com/godotengine/godot-cpp/archive/7d69bf214ce5f4bd2a75ce9047f606bdd536e679.tar.gz
  URL_HASH SHA256=a342b531be78c49af85cbec33103c908821fb12bfff940e80bb4ea1cd57579a0
  SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/godot-cpp"
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(godot_cpp)

add_library(bof3_host SHARED
  bridge/register_types.cpp
  bridge/runtime_node.cpp
  bridge/account_security.cpp
)
target_link_libraries(bof3_host PRIVATE godot::cpp)
if(WIN32)
  target_link_libraries(bof3_host PRIVATE Advapi32)
endif()
target_compile_features(bof3_host PRIVATE cxx_std_17)

string(REPLACE "template_" "" host_variant "${GODOTCPP_TARGET}")
set(host_bin "${CMAKE_CURRENT_SOURCE_DIR}/project/bin" CACHE PATH "Host DLL output directory")
set_target_properties(bof3_host PROPERTIES
  CXX_EXTENSIONS OFF
  CXX_VISIBILITY_PRESET hidden
  VISIBILITY_INLINES_HIDDEN ON
  PREFIX ""
  OUTPUT_NAME "bof3_host.${host_variant}"
  LIBRARY_OUTPUT_DIRECTORY "$<1:${host_bin}>"
  RUNTIME_OUTPUT_DIRECTORY "$<1:${host_bin}>"
  PDB_OUTPUT_DIRECTORY "$<1:${host_bin}>"
)

if(WIN32)
  # An installed OpenSSL 3.2+ Windows library provides Argon2id. Git for
  # Windows includes one; the path is overridable and no network is required.
  find_file(BOF3_OPENSSL_CRYPTO_DLL NAMES libcrypto-3-x64.dll
    HINTS "$ENV{BOF3_OPENSSL_DIR}" "$ENV{ProgramFiles}/Git/mingw64/bin")
  if(BOF3_OPENSSL_CRYPTO_DLL)
    add_custom_command(TARGET bof3_host POST_BUILD COMMAND "${CMAKE_COMMAND}" -E copy_if_different
      "${BOF3_OPENSSL_CRYPTO_DLL}" "${host_bin}/libcrypto-3-x64.dll")
  else()
    message(WARNING "OpenSSL Argon2id provider missing; ONLINE account service will fail closed.")
  endif()
endif()
