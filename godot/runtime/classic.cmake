# Opt into two additional DLLs in a separate Classic build directory.
# Wait until all of Classic's targets (including the decomp objects) exist.
function(bof3_add_godot_runtime)
  if(NOT WIN32 OR NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "The Classic Godot provider requires Windows x64 MSVC")
  endif()
  set(BOF3_GODOT_RUNTIME_BIN "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../project/bin" CACHE PATH "Godot runtime output directory")
  set(out "${BOF3_GODOT_RUNTIME_BIN}")
  # The hooks stay dormant in an ordinary Classic process. The hosted
  # provider activates them through the game module's versioned exchange.
  target_sources(native_game PRIVATE "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/online_game.c" "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/realtime_combat.c" "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/realtime_native.c" "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/realtime_controls.c" "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/realtime_profile.c" "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/realtime_sync.c")
  target_compile_definitions(native_game PRIVATE BOF3_GODOT_ONLINE=1)
  add_library(bof3_runtime SHARED "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/runtime.cpp")
  target_compile_definitions(bof3_runtime PRIVATE BOF3_VERSION="${PROJECT_VERSION}")
  target_link_libraries(bof3_runtime PRIVATE
    bof3_classic_config bof3_machine bof3_host bof3_psx bof3_psx_backend bcrypt)
  # Mirror Classic's executable exports. The hosted game module must import
  # its services from this DLL instead of from bof3-classic.exe.
  foreach(runtime IN ITEMS bof3_machine bof3_psx bof3_core psyz)
    target_sources(bof3_runtime PRIVATE "$<TARGET_OBJECTS:${runtime}>")
  endforeach()
  target_link_options(bof3_runtime PRIVATE "/EXPORT:SsFCALL,DATA")
  set_target_properties(bof3_runtime PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)

  add_library(bof3_game_hosted SHARED src/game/module_entry.cpp)
  target_compile_definitions(bof3_game_hosted PRIVATE BOF3_VERSION="${PROJECT_VERSION}")
  target_link_libraries(bof3_game_hosted PRIVATE
    $<COMPILE_ONLY:bof3_game> $<TARGET_FILE:bof3_game> bof3_code bof3_runtime)
  add_dependencies(bof3_game_hosted bof3_game)
  set_target_properties(bof3_runtime bof3_game_hosted PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "$<1:${out}>" PDB_OUTPUT_DIRECTORY "$<1:${out}>")
endfunction()

cmake_language(DEFER CALL bof3_add_godot_runtime)
