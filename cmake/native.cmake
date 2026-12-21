# A host can include this file directly. Only the top-level Decomp project configures
# the legacy native targets, smoke executable and diagnostics.

function(_decomp_read_sources dir)
  file(STRINGS "${dir}/sources.tsv" rows)
  set(sources "")
  set(modules "")
  foreach(row IN LISTS rows)
    string(REPLACE "\t" ";" row "${row}")
    list(GET row 0 wrapper)
    list(GET row 1 unit_dir)
    list(GET row 2 image)
    cmake_path(ABSOLUTE_PATH wrapper BASE_DIRECTORY "${dir}")
    set_property(SOURCE "${wrapper}" PROPERTY INCLUDE_DIRECTORIES "${unit_dir}")
    list(APPEND sources "${wrapper}")
    list(APPEND modules "${image}")
    list(APPEND units_${image} "${wrapper}")
  endforeach()
  list(REMOVE_DUPLICATES modules)
  set(_native_sources "${sources}" PARENT_SCOPE)
  set(_native_modules "${modules}" PARENT_SCOPE)
  foreach(image IN LISTS modules)
    set(_native_units_${image} "${units_${image}}" PARENT_SCOPE)
  endforeach()
endfunction()

function(decomp_prepare prefix)
  cmake_parse_arguments(PARSE_ARGV 1 arg "" "PYTHON;OUTPUT_DIR" "")
  if(NOT arg_PYTHON OR NOT arg_OUTPUT_DIR OR arg_UNPARSED_ARGUMENTS OR arg_KEYWORDS_MISSING_VALUES)
    message(FATAL_ERROR "Expected decomp_prepare(<prefix> PYTHON <path> OUTPUT_DIR <dir>)")
  endif()
  get_filename_component(root "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/.." ABSOLUTE)
  cmake_path(ABSOLUTE_PATH arg_OUTPUT_DIR BASE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}" OUTPUT_VARIABLE out)
  set(dir "${out}/native")

  # Track the inputs read by emit_images.py and native.py, including added units.
  file(GLOB_RECURSE inputs CONFIGURE_DEPENDS
    "${root}/config/symbols/*.toml" "${root}/config/emi/*" "${root}/config/exe/*"
    "${root}/tools/build/*.py" "${root}/tools/bof3/*.py"
    "${root}/src/*.c" "${root}/src/*.h" "${root}/include/*.h" "${root}/asm/*.s")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    ${inputs} "${root}/tools/harness/cparse.py" "${root}/config/link.toml" "${root}/config/disc.toml")
  execute_process(COMMAND "${arg_PYTHON}" "${root}/tools/build/emit_images.py" --output-dir "${out}/images"
    WORKING_DIRECTORY "${root}" COMMAND_ERROR_IS_FATAL ANY)
  execute_process(COMMAND "${arg_PYTHON}" "${root}/tools/build/native.py" emit
    --output-dir "${dir}" --images-dir "${out}/images" --no-host-sdk
    WORKING_DIRECTORY "${root}" COMMAND_ERROR_IS_FATAL ANY)

  _decomp_read_sources("${dir}")
  # Metadata includes images with no native units, such as the logo player.
  file(GLOB headers "${out}/images/*.image.h")
  list(APPEND headers "${dir}/native_slots.h")
  foreach(image IN LISTS _native_modules)
    string(REPLACE "/" "+" flat "${image}")
    list(APPEND headers "${dir}/${flat}/prefix.h")
    set(${prefix}_UNITS_${image} "${_native_units_${image}}" PARENT_SCOPE)
  endforeach()
  set(${prefix}_MODULES "${_native_modules}" PARENT_SCOPE)
  set(${prefix}_SOURCES "${_native_sources}" PARENT_SCOPE)
  set(${prefix}_INCLUDE_DIRS "${root}/src;${root}/include;${dir}" PARENT_SCOPE)
  set(${prefix}_HEADERS "${headers}" PARENT_SCOPE)
  set(${prefix}_SLOTS_SOURCE "${dir}/slots.c" PARENT_SCOPE)
  set(${prefix}_SLOTS_INCLUDE_DIR "${dir}" PARENT_SCOPE)
endfunction()

function(decomp_module_sources out prefix image)
  if(NOT image IN_LIST ${prefix}_MODULES)
    message(FATAL_ERROR "Unknown Decomp module: ${image}")
  endif()
  set(${out} "${${prefix}_UNITS_${image}}" PARENT_SCOPE)
endfunction()

function(decomp_source out prefix image source)
  decomp_module_sources(units "${prefix}" "${image}")
  string(REPLACE "/" "+" folder "${image}")
  string(REPLACE "/" "+" file "${source}")
  set(wrapper "${${prefix}_SLOTS_INCLUDE_DIR}/${folder}/${file}")
  if(NOT wrapper IN_LIST units)
    message(FATAL_ERROR "Unknown Decomp source in ${image}: ${source}")
  endif()
  set(${out} "${wrapper}" PARENT_SCOPE)
endfunction()

function(_decomp_c_semantics target)
  set_target_properties(${target} PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
  if(CMAKE_C_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC" OR CMAKE_C_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(${target} PRIVATE /J)
    if(CMAKE_C_COMPILER_ID STREQUAL "Clang")
      target_compile_options(${target} PRIVATE /clang:-fwrapv /clang:-fno-strict-aliasing)
    endif()
  else()
    target_compile_options(${target} PRIVATE -funsigned-char -fwrapv -fno-strict-aliasing)
  endif()
endfunction()

function(_decomp_preinclude target header)
  if(header)
    if(CMAKE_C_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC" OR CMAKE_C_COMPILER_ID STREQUAL "MSVC")
      target_compile_options(${target} PRIVATE "/FI${header}")
    else()
      target_compile_options(${target} PRIVATE "SHELL:-include \"${header}\"")
    endif()
  endif()
endfunction()

function(decomp_target_game target prefix)
  cmake_parse_arguments(PARSE_ARGV 2 arg "" "PROVIDER;PRELUDE" "MODULES")
  set(providers ${ARGN})
  list(FILTER providers INCLUDE REGEX "^PROVIDER$")
  if(NOT providers STREQUAL "PROVIDER" OR NOT TARGET "${arg_PROVIDER}")
    message(FATAL_ERROR "PROVIDER must name one existing target")
  endif()
  if(arg_UNPARSED_ARGUMENTS OR arg_KEYWORDS_MISSING_VALUES)
    message(FATAL_ERROR "decomp_target_game requires one existing PROVIDER target and optional PRELUDE and MODULES")
  endif()
  if(DEFINED arg_MODULES)
    foreach(image IN LISTS arg_MODULES)
      decomp_module_sources(units "${prefix}" "${image}")
      target_sources(${target} PRIVATE ${units})
    endforeach()
  else()
    target_sources(${target} PRIVATE ${${prefix}_SOURCES})
  endif()
  _decomp_c_semantics(${target})
  target_include_directories(${target} PRIVATE ${${prefix}_INCLUDE_DIRS})
  target_compile_definitions(${target} PRIVATE TARGET_PSX=0 LANGUAGE_C _LANGUAGE_C)
  target_link_libraries(${target} PRIVATE ${arg_PROVIDER})
  _decomp_preinclude(${target} "${arg_PRELUDE}")
endfunction()

function(decomp_target_slots target prefix)
  _decomp_c_semantics(${target})
  target_sources(${target} PRIVATE "${${prefix}_SLOTS_SOURCE}")
  target_include_directories(${target} PUBLIC "${${prefix}_SLOTS_INCLUDE_DIR}")
endfunction()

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
function(_decomp_native_targets)
  set(BOF3_DECOMP_NATIVE_PSYQ_INCLUDE_DIRS "" CACHE STRING "Custom PsyQ include dirs for native_game (skips host SDK emit and src/engine/sdk)")
  set(BOF3_DECOMP_NATIVE_PSYQ_TARGET "" CACHE STRING "Custom PsyQ CMake target linked to native_game (skips host SDK emit and src/engine/sdk)")
  set(BOF3_DECOMP_NATIVE_PRELUDE "" CACHE FILEPATH "Header force-included before prefix.h on native_game")
  set(BOF3_DECOMP_NATIVE_COMPILE_DEFS "" CACHE STRING "Extra compile definitions for native_game")
  set(BOF3_DECOMP_NATIVE_COMPILE_OPTIONS "" CACHE STRING "Extra compile options for native_game")
  option(BOF3_DECOMP_NATIVE_WIDESCREEN "Build an additional native_game_widescreen object target" OFF)
  if(NOT CMAKE_C_COMPILER OR NOT DECOMP_PYTHON)
    return()
  endif()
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
    ${_symbol_tables} "${ROOT}/config/link.toml" "${ROOT}/config/disc.toml" "${TOOLS}/build/native.py"
    "${TOOLS}/harness/cparse.py")
  _decomp_read_sources("${BLD}/native")
  # Share the game ABI and diagnostics with the standalone Clang check.
  set(_game_defines TARGET_PSX=0 LANGUAGE_C _LANGUAGE_C)
  set(_c_flags -funsigned-char -fwrapv -fno-strict-aliasing -Werror=int-conversion -Werror=incompatible-pointer-types
    -Werror=return-type -Werror=implicit-function-declaration)
  set(_clang_flags -Werror=incompatible-pointer-types-discards-qualifiers -Werror=return-mismatch)
  set(_clang_args ${_game_defines})
  list(TRANSFORM _clang_args PREPEND "-D")
  string(JOIN " " _clang_args -std=gnu90 ${_clang_args} ${_c_flags} ${_clang_flags})
  file(CONFIGURE OUTPUT "${BLD}/native/clang.rsp" CONTENT "@_clang_args@\n" @ONLY)

  function(bof3_decomp_native_object target)
    add_library(${target} OBJECT EXCLUDE_FROM_ALL ${ARGN})
    set_target_properties(${target} PROPERTIES C_STANDARD 90 C_EXTENSIONS ON)
    if(CMAKE_C_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC" OR CMAKE_C_COMPILER_ID STREQUAL "MSVC")
      target_compile_options(${target} PRIVATE /J)
      if(CMAKE_C_COMPILER_ID STREQUAL "Clang")
        target_compile_options(${target} PRIVATE /clang:-fwrapv /clang:-fno-strict-aliasing)
      endif()
    else()
      target_compile_options(${target} PRIVATE ${_c_flags})
      if(CMAKE_C_COMPILER_ID MATCHES "^(Clang|AppleClang)$")
        target_compile_options(${target} PRIVATE ${_clang_flags})
      elseif(CMAKE_C_COMPILER_ID STREQUAL "GNU")
        target_compile_options(${target} PRIVATE -Werror=discarded-qualifiers -Werror=stringop-overflow -Werror=array-bounds)
      endif()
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
      if(NOT (CMAKE_C_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC" OR CMAKE_C_COMPILER_ID STREQUAL "MSVC"))
        target_compile_options(${target} PRIVATE -g)
      endif()
    endif()
    target_compile_definitions(${target} PUBLIC ${_game_defines})
    _decomp_preinclude(${target} "${BOF3_DECOMP_NATIVE_PRELUDE}")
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
  if(NOT (CMAKE_C_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC" OR CMAKE_C_COMPILER_ID STREQUAL "MSVC"))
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
endfunction()
