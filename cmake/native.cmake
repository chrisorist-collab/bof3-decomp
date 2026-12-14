# The native build: the game C compiled with TARGET_PSX=0 by the host compiler and linked as one
# program. It is optional and separate from the PS1 build: no PS1 target depends on it and it is
# not part of `all`. tools/build/native.py lays out its sources and namespaces.
#
#   native_game    every C unit of the native images, each image in its own namespace; a port
#                  links this with its own platform
#   native         native_game linked with the generated stub platform (native/stub_platform.c)
#   native-report  builds what compiles, writes native-report.json (what blocks the link) and
#                  prints the counts; `make native` runs it
# Consumer opt-in overrides for native_game (e.g. a host port supplying its own PsyQ headers and
# hook prelude). Leaving them empty keeps the standalone stub build (`native-smoke`).
set(BOF3_DECOMP_NATIVE_PSYQ_INCLUDE_DIRS "" CACHE STRING "Custom PsyQ include dirs for native_game (skips host SDK emit and src/engine/sdk)")
set(BOF3_DECOMP_NATIVE_PSYQ_TARGET "" CACHE STRING "Custom PsyQ CMake target linked to native_game (skips host SDK emit and src/engine/sdk)")
set(BOF3_DECOMP_NATIVE_PRELUDE "" CACHE FILEPATH "Header force-included before prefix.h on native_game")
set(BOF3_DECOMP_NATIVE_COMPILE_DEFS "" CACHE STRING "Extra compile definitions for native_game")
set(BOF3_DECOMP_NATIVE_COMPILE_OPTIONS "" CACHE STRING "Extra compile options for native_game")
option(BOF3_DECOMP_NATIVE_WIDESCREEN "Build an additional native_game_widescreen object target" OFF)

include(CheckLanguage)
check_language(C)
if(CMAKE_C_COMPILER AND DECOMP_PYTHON)
  enable_language(C)
  set(_native_custom_psyq FALSE)
  set(_native_emit_args emit --output-dir "${BLD}/native" --images-dir "${BLD}/images")
  if(NOT "${BOF3_DECOMP_NATIVE_PSYQ_TARGET}" STREQUAL "")
    if(NOT TARGET "${BOF3_DECOMP_NATIVE_PSYQ_TARGET}")
      message(FATAL_ERROR "BOF3_DECOMP_NATIVE_PSYQ_TARGET must name one existing target")
    endif()
    set(_native_custom_psyq TRUE)
  elseif(BOF3_DECOMP_NATIVE_PSYQ_INCLUDE_DIRS)
    set(_native_custom_psyq TRUE)
  elseif(BOF3_DECOMP_NATIVE_PRELUDE)
    message(FATAL_ERROR "A native prelude requires a PsyQ target or include directories")
  endif()
  if(_native_custom_psyq)
    list(APPEND _native_emit_args --no-host-sdk)
  endif()
  execute_process(
    COMMAND "${DECOMP_PYTHON}" "${TOOLS}/build/native.py" ${_native_emit_args}
    WORKING_DIRECTORY "${ROOT}"
    RESULT_VARIABLE _native_rc
  )
  if(NOT _native_rc EQUAL 0)
    message(FATAL_ERROR "native.py emit failed (${_native_rc})")
  endif()
  file(GLOB _symbol_tables CONFIGURE_DEPENDS "${ROOT}/config/symbols/*.toml")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    ${_symbol_tables} "${ROOT}/config/link.toml" "${TOOLS}/build/native.py")
  file(STRINGS "${BLD}/native/sources.tsv" _native_rows)
  set(_native_sources "")
  foreach(row IN LISTS _native_rows)
    string(REPLACE "\t" ";" row "${row}")
    list(GET row 0 _wrapper)
    list(GET row 1 _unit_dir)
    if(NOT IS_ABSOLUTE "${_wrapper}")
      set(_wrapper "${BLD}/native/${_wrapper}")
    endif()
    list(APPEND _native_sources "${_wrapper}")
    set_property(SOURCE "${_wrapper}" PROPERTY INCLUDE_DIRECTORIES "${_unit_dir}")
  endforeach()
  # Share the game ABI and diagnostics with the standalone Clang check.
  set(_game_defines TARGET_PSX=0 LANGUAGE_C _LANGUAGE_C)
  set(_c_flags -funsigned-char -fwrapv -Werror=int-conversion -Werror=incompatible-pointer-types
    -Werror=return-type -Werror=implicit-function-declaration)
  set(_clang_flags -Werror=incompatible-pointer-types-discards-qualifiers -Werror=return-mismatch)
  set(_clang_args ${_game_defines})
  list(TRANSFORM _clang_args PREPEND "-D")
  string(JOIN " " _clang_args -std=gnu90 ${_clang_args} ${_c_flags} ${_clang_flags})
  file(CONFIGURE OUTPUT "${BLD}/native/clang.rsp" CONTENT "@_clang_args@\n" @ONLY)

  function(bof3_decomp_native_object target)
    add_library(${target} OBJECT EXCLUDE_FROM_ALL ${ARGN})
    set_target_properties(${target} PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
    if(CMAKE_C_COMPILER_ID STREQUAL "MSVC")
      target_compile_options(${target} PRIVATE /J)
    else()
      target_compile_options(${target} PRIVATE ${_c_flags})
    endif()
    if(CMAKE_C_COMPILER_ID MATCHES "^(Clang|AppleClang)$")
      target_compile_options(${target} PRIVATE ${_clang_flags})
    elseif(CMAKE_C_COMPILER_ID STREQUAL "GNU")
      target_compile_options(${target} PRIVATE -Werror=discarded-qualifiers -Werror=stringop-overflow)
    endif()
  endfunction()

  function(bof3_decomp_add_native_game target)
    bof3_decomp_native_object(${target} ${_native_sources})
    target_include_directories(${target} PUBLIC "${ROOT}/src" "${ROOT}/include")
    target_include_directories(${target} PRIVATE "${BLD}/native")
    if(_native_custom_psyq)
      if(BOF3_DECOMP_NATIVE_PSYQ_INCLUDE_DIRS)
        target_include_directories(${target} SYSTEM PUBLIC ${BOF3_DECOMP_NATIVE_PSYQ_INCLUDE_DIRS})
      endif()
      if(NOT "${BOF3_DECOMP_NATIVE_PSYQ_TARGET}" STREQUAL "")
        target_link_libraries(${target} PUBLIC ${BOF3_DECOMP_NATIVE_PSYQ_TARGET})
      endif()
    else()
      # The verbatim SDK would shadow the compiler's <stddef.h>.
      target_include_directories(${target} SYSTEM PUBLIC "${BLD}/native/psyq")
      target_compile_options(${target} PRIVATE $<$<NOT:$<C_COMPILER_ID:MSVC>>:-g>)
    endif()
    target_compile_definitions(${target} PUBLIC ${_game_defines})
    if(BOF3_DECOMP_NATIVE_PRELUDE)
      if(MSVC)
        target_compile_options(${target} PRIVATE "/FI${BOF3_DECOMP_NATIVE_PRELUDE}")
      else()
        target_compile_options(${target} PRIVATE "SHELL:-include \"${BOF3_DECOMP_NATIVE_PRELUDE}\"")
      endif()
    endif()
    target_compile_definitions(${target} PRIVATE ${BOF3_DECOMP_NATIVE_COMPILE_DEFS})
    target_compile_options(${target} PRIVATE ${BOF3_DECOMP_NATIVE_COMPILE_OPTIONS})
  endfunction()
  bof3_decomp_add_native_game(native_game)
  if(BOF3_DECOMP_NATIVE_WIDESCREEN)
    bof3_decomp_add_native_game(native_game_widescreen)
    target_compile_definitions(native_game_widescreen PRIVATE DECOMP_FEATURE_WIDESCREEN=1)
  endif()
  # The slot runtime includes only the host C library: the game's include folders shadow <stdio.h>.
  bof3_decomp_native_object(native_slots "${BLD}/native/slots.c")
  target_include_directories(native_slots PUBLIC "${BLD}/native")
  file(GENERATE OUTPUT "${BLD}/native/objects.txt" CONTENT "$<JOIN:$<TARGET_OBJECTS:native_game>;$<TARGET_OBJECTS:native_slots>,\n>\n")

  # With consumer headers the parent owns the final link. Never supply smoke stubs there.
  if(_native_custom_psyq)
    return()
  endif()
  bof3_decomp_native_object(native_stub "${BLD}/native/stub_platform.c")
  target_include_directories(native_stub PRIVATE "${BLD}/native")
  if(NOT CMAKE_C_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(native_stub PRIVATE -fno-builtin-csqrt)
  endif()
  add_executable(native EXCLUDE_FROM_ALL)
  set_target_properties(native PROPERTIES OUTPUT_NAME "bof3-native")
  target_link_libraries(native PRIVATE native_game native_slots native_stub)
  file(GENERATE OUTPUT "${BLD}/native/stub-objects.txt" CONTENT "$<JOIN:$<TARGET_OBJECTS:native_stub>,\n>\n")
  set(_native_checks "")
  if(NOT MSVC)
    list(APPEND _native_checks
      COMMAND "${DECOMP_PYTHON}" "${TOOLS}/checks/native_pointers.py" $<TARGET_FILE:native>
      COMMAND "${DECOMP_PYTHON}" "${TOOLS}/checks/native_clang.py" "${BLD}")
  endif()
  add_custom_target(native-smoke
    COMMAND $<TARGET_FILE:native>
    ${_native_checks}
    DEPENDS native
    WORKING_DIRECTORY "${ROOT}"
    VERBATIM
  )
  add_custom_target(native-report
    COMMAND "${DECOMP_PYTHON}" "${TOOLS}/build/native.py" report --build-dir "${BLD}" --nm "${CMAKE_NM}" --cmake "${CMAKE_COMMAND}"
    DEPENDS native_stub
    WORKING_DIRECTORY "${ROOT}"
    VERBATIM
  )
endif()
