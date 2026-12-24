cmake_minimum_required(VERSION 3.24)
project(bof3-decomp VERSION 0.1.0 LANGUAGES NONE)

# The optional Godot host is an independent build directory, without retail generators.
option(BUILD_GODOT_EXTENSION "Configure the standalone Godot host extension" OFF)
if(BUILD_GODOT_EXTENSION)
  add_subdirectory(godot)
  return()
endif()

# A stale parent or cache would silently select the standalone SDK and interpreter.
get_cmake_property(_obsolete_options VARIABLES)
list(FILTER _obsolete_options INCLUDE REGEX "^REBOF3_")
if(_obsolete_options)
  message(FATAL_ERROR
    "Obsolete Decomp options: ${_obsolete_options}. "
    "Update the parent build or preset to BOF3_DECOMP_GENERATOR_PYTHON, "
    "BOF3_DECOMP_BUILD_PSX and BOF3_DECOMP_NATIVE_* and rerun cmake --fresh.")
endif()

# The PSX images, byte-for-byte, with the period toolchain (docs/toolchain.md#commands).
#
# tools/build/split.py runs at configure time: it splits the stale targets, writes each image's
# link script into build/ld and prints the build graph. Without the disc or the compiler,
# configure still works and offers only the targets that need neither.

if(PROJECT_IS_TOP_LEVEL)
  enable_testing()
endif()

set(ROOT "${CMAKE_CURRENT_SOURCE_DIR}")
set(BLD "${CMAKE_CURRENT_BINARY_DIR}")
set(TOOLS "${ROOT}/tools")

set(BOF3_DECOMP_GENERATOR_PYTHON "" CACHE FILEPATH "Python interpreter for decomp generators")
if(BOF3_DECOMP_GENERATOR_PYTHON)
  set(DECOMP_PYTHON "${BOF3_DECOMP_GENERATOR_PYTHON}")
elseif(EXISTS "${ROOT}/.venv/bin/python")
  set(DECOMP_PYTHON "${ROOT}/.venv/bin/python")
else()
  find_package(Python3 COMPONENTS Interpreter QUIET)
  if(Python3_Interpreter_FOUND)
    set(DECOMP_PYTHON "${Python3_EXECUTABLE}")
  else()
    set(DECOMP_PYTHON "")
  endif()
endif()

find_program(SH_EXE sh)
find_program(ENV_EXE env)

# Each entry is "<path>|<fix>" for the tools required to compile PSX images.
set(COMPILER_TOOL_CHECKS
  ".venv/bin/python|run tools/setup.sh"
  "toolchains/gcc-2.7.2-psx/gcc|run tools/setup.sh"
  "toolchains/psn00b_toolchain/bin/mipsel-none-elf-as|run tools/setup.sh"
  "third_party/maspsx/maspsx.py|run `git submodule update --init third_party/maspsx`"
)
set(MISSING_TOOLS "")
foreach(entry IN LISTS COMPILER_TOOL_CHECKS)
  string(REPLACE "|" ";" parts "${entry}")
  list(GET parts 0 rel_path)
  list(GET parts 1 fix_msg)
  if(NOT EXISTS "${ROOT}/${rel_path}")
    list(APPEND MISSING_TOOLS "${rel_path} (${fix_msg})")
  endif()
endforeach()

option(BOF3_DECOMP_BUILD_PSX "Configure PS1 retail build and header-probe targets" ${PROJECT_IS_TOP_LEVEL})
if(BOF3_DECOMP_BUILD_PSX)
  if(MISSING_TOOLS STREQUAL "")
    set(HAVE_COMPILER TRUE)
  else()
    set(HAVE_COMPILER FALSE)
  endif()
else()
  set(HAVE_COMPILER FALSE)
endif()

# The disc is extracted once into build/disc, and from there into build/bin.
if(IS_DIRECTORY "${ROOT}/build/bin" OR IS_DIRECTORY "${ROOT}/build/disc")
  set(HAVE_PAYLOADS TRUE)
else()
  set(HAVE_PAYLOADS FALSE)
endif()

if(IS_DIRECTORY "${ROOT}/toolchains/psyq")
  set(HAVE_PSYQ TRUE)
else()
  set(HAVE_PSYQ FALSE)
endif()

if(HAVE_COMPILER AND HAVE_PAYLOADS AND HAVE_PSYQ)
  set(HAVE_GAME TRUE)
else()
  set(HAVE_GAME FALSE)
endif()

if(HAVE_COMPILER)
  if(NOT SH_EXE OR NOT ENV_EXE)
    message(FATAL_ERROR "PS1 build requires POSIX sh and env")
  endif()
  set(VENV_PYTHON "${ROOT}/.venv/bin/python")
  set(BINUTILS "${ROOT}/bin/internal/binutils")
  set(AS_EXE "${BINUTILS}/as")
  set(LD_EXE "${BINUTILS}/ld")
  set(OBJCOPY_EXE "${BINUTILS}/objcopy")
endif()

if(BOF3_DECOMP_BUILD_PSX AND NOT HAVE_GAME)
  set(REASONS ${MISSING_TOOLS})
  if(NOT HAVE_PAYLOADS)
    list(APPEND REASONS "build/bin or build/disc (extracted retail data)")
  endif()
  if(NOT HAVE_PSYQ)
    list(APPEND REASONS "toolchains/psyq (run tools/setup.sh)")
  endif()
  string(JOIN ", " REASONS_STR ${REASONS})
  message(STATUS "Disc-free build: no game images. Missing: ${REASONS_STR}. To enable the game build, follow README.md, then run: cmake -G Ninja -B build/cmake -S .")
endif()

# The C sources of every image, from the committed layouts alone: no disc, no compiler. A
# consumer that compiles the game's C reads this instead of a compile database.
if(DECOMP_PYTHON)
  # The configure-time generators: edits must trigger reconfigure.
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${TOOLS}/build/emit_units.py"
    "${TOOLS}/build/emit_images.py"
  )
  execute_process(
    COMMAND "${DECOMP_PYTHON}" "${TOOLS}/build/emit_units.py" --output "${BLD}/units.tsv"
    WORKING_DIRECTORY "${ROOT}"
    RESULT_VARIABLE _emit_units_rc
  )
  if(NOT _emit_units_rc EQUAL 0)
    message(FATAL_ERROR "emit_units.py failed (${_emit_units_rc})")
  endif()
  execute_process(
    COMMAND "${DECOMP_PYTHON}" "${TOOLS}/build/emit_images.py" --output-dir "${BLD}/images"
    WORKING_DIRECTORY "${ROOT}"
    RESULT_VARIABLE _emit_images_rc
  )
  if(NOT _emit_images_rc EQUAL 0)
    message(FATAL_ERROR "emit_images.py failed (${_emit_images_rc})")
  endif()
endif()

# The optional native build of the game C (cmake/native.cmake); the PS1 build below ignores it.
include("${ROOT}/cmake/native.cmake")
include(CheckLanguage)
check_language(C)
option(BOF3_DECOMP_CCACHE "Use ccache as the host C compiler launcher" ON)
if(BOF3_DECOMP_CCACHE AND NOT CMAKE_C_COMPILER_LAUNCHER)
  find_program(BOF3_DECOMP_CCACHE_PROGRAM NAMES ccache)
  if(BOF3_DECOMP_CCACHE_PROGRAM)
    set(CMAKE_C_COMPILER_LAUNCHER "${BOF3_DECOMP_CCACHE_PROGRAM}")
  endif()
endif()
if(CMAKE_C_COMPILER AND DECOMP_PYTHON)
  enable_language(C)
endif()
_decomp_native_targets()

# Compiler flags and header probes (available whenever the compiler is installed, even disc-free).
if(HAVE_COMPILER)
  # Run as a script: `python -m` would put the working directory, the build directory,
  # first on the import path, and its modification time changes with every object.
  set(CC_CMD "${VENV_PYTHON}" "${TOOLS}/harness/cc.py" --build-dir "${BLD}")
  # The compiler wrapper is part of the compiler: a change to it rebuilds every object.
  set(CC_DEPS "${TOOLS}/harness/cc.py" "${TOOLS}/harness/dmpsx.py")

  set(CPP_INCLUDES -Isrc -Iinclude -isystem include/platform/psx/psyq)
  set(CPP_DEFINES -DTARGET_PSX=1)
  set(CC_OPT -O2)
  set(CC_TARGET -G0 -funsigned-char -msoft-float -gcoff)
  set(AS_MASPSX -Wa,--aspsx-version=2.56 -Wa,--expand-div)
  set(AS_TARGET -Wa,-G0,-EL,-mips1)
  set(AS_INCLUDES "-Wa,-I${ROOT}/src" "-Wa,-I${ROOT}/build/asm" "-Wa,-I${ROOT}/include/match")
  set(CFLAGS ${CPP_DEFINES} ${CPP_INCLUDES} ${CC_TARGET} ${AS_MASPSX} ${AS_TARGET} ${AS_INCLUDES})
  set(ASFLAGS -G0 -EL -mips1 -Iinclude/match)

  # The flags `check-plain` compiles with: the C flags without TARGET_PSX=1 and without the
  # assembler ones, which carry the source root.
  string(JOIN " " PLAIN_FLAGS_STR -DPSX_ABI=1 ${CPP_INCLUDES} ${CC_TARGET} ${CC_OPT})
  file(WRITE "${BLD}/plain-flags.txt" "${PLAIN_FLAGS_STR}\n")

  # The project C flags for one-off compiles and decomp.me.
  string(JOIN " " CFLAGS_STR ${CFLAGS})
  file(WRITE "${BLD}/cflags.txt" "${CFLAGS_STR}\n")

  # Header probes: every public header compiles on its own. The probe includes the header
  # into an empty translation unit.
  file(GLOB_RECURSE _inc_headers RELATIVE "${ROOT}" "${ROOT}/include/*.h")
  file(GLOB_RECURSE _src_headers RELATIVE "${ROOT}" "${ROOT}/src/*.h")
  set(HEADERS_LIST ${_inc_headers} ${_src_headers})
  list(SORT HEADERS_LIST)
  string(JOIN "\n" HEADERS_TXT ${HEADERS_LIST})
  file(WRITE "${BLD}/headers.txt" "${HEADERS_TXT}\n")

  set(PROBES "")
  foreach(h IN LISTS HEADERS_LIST)
    string(REPLACE "/" ";" parts "${h}")
    list(LENGTH parts nparts)
    list(GET parts 0 p0)
    math(EXPR last_idx "${nparts} - 1")
    math(EXPR prev_idx "${nparts} - 2")
    list(GET parts ${last_idx} plast)
    list(GET parts ${prev_idx} pprev)

    set(_probe FALSE)
    if(p0 STREQUAL "include")
      if(NOT h MATCHES "^include/platform/psx/psyq/")
        set(_probe TRUE)
      endif()
    elseif(h STREQUAL "src/shared/etc.h")
      set(_probe TRUE)
    elseif(plast STREQUAL "${pprev}.h")
      set(_probe TRUE)
    elseif(nparts GREATER_EQUAL 5)
      math(EXPR prev2_idx "${nparts} - 3")
      list(GET parts ${prev2_idx} pprev2)
      if(plast STREQUAL "${pprev2}_${pprev}.h")
        set(_probe TRUE)
      endif()
    endif()
    if(NOT _probe AND pprev STREQUAL "area" AND plast MATCHES "^world0")
      set(_probe TRUE)
    endif()

    if(_probe)
      string(REPLACE "/" "+" flat_h "${h}")
      set(probe_obj "header-probe+${flat_h}.o")
      add_custom_command(
        OUTPUT "${BLD}/${probe_obj}"
        COMMAND ${CC_CMD} ${CFLAGS} -I. "-DASM_DIR=\"build/asm/exe/slus_004_22\"" ${CC_OPT}
                -MMD -MP -MF "${probe_obj}.d"
                -include "${h}" -c tools/harness/empty.c -o "${probe_obj}"
        DEPFILE "${BLD}/${probe_obj}.d"
        DEPENDS "${ROOT}/${h}" "${ROOT}/tools/harness/empty.c" ${CC_DEPS}
        WORKING_DIRECTORY "${BLD}"
        VERBATIM
      )
      list(APPEND PROBES "${BLD}/${probe_obj}")
    endif()
  endforeach()

  add_custom_target(check-headers
    COMMAND "${TOOLS}/check_configured.sh" headers "${BLD}/headers.txt"
    DEPENDS ${PROBES}
    WORKING_DIRECTORY "${ROOT}"
    VERBATIM
  )
endif()

# Game images (requires compiler, extracted disc payloads, and PsyQ).
if(HAVE_GAME)
  execute_process(
    COMMAND "${VENV_PYTHON}" "${TOOLS}/build/split.py"
    WORKING_DIRECTORY "${ROOT}"
    OUTPUT_FILE "${BLD}/split-graph.tsv"
    ERROR_VARIABLE _split_err
    RESULT_VARIABLE _split_rc
  )
  string(STRIP "${_split_err}" _split_err)
  if(NOT _split_rc EQUAL 0)
    message(FATAL_ERROR "${_split_err}")
  endif()
  message(STATUS "${_split_err}")

  # The hand-written assembly present now; the checks notice one added since.
  file(GLOB_RECURSE _hand_files RELATIVE "${ROOT}" "${ROOT}/asm/*.s")
  list(FILTER _hand_files INCLUDE REGEX "/hand/[^/]+\\.s$")
  list(SORT _hand_files)
  string(JOIN "\n" HAND_TXT ${_hand_files})
  file(WRITE "${BLD}/hand.txt" "${HAND_TXT}\n")

  # Precompute compile_commands.json template pieces.
  string(REPLACE "\\" "\\\\" CDB_ROOT "${ROOT}")
  string(REPLACE "\"" "\\\"" CDB_ROOT "${CDB_ROOT}")
  set(CDB_FLAGS "")
  foreach(flag IN LISTS CFLAGS)
    string(REPLACE "\\" "\\\\" _f "${flag}")
    string(REPLACE "\"" "\\\"" _f "${_f}")
    list(APPEND CDB_FLAGS "\"${_f}\"")
  endforeach()
  string(JOIN ", " CDB_FLAGS_STR ${CDB_FLAGS})
  string(JOIN "\", \"" CDB_OPT_STR ${CC_OPT})
  set(CDB_OPT_JSON "\"${CDB_OPT_STR}\"")

  # Parse split-graph.tsv into units and build rules.
  file(STRINGS "${BLD}/split-graph.tsv" GRAPH_LINES)

  set(UNIT_IMAGES "")
  set(CDB_ENTRIES "")

  set(_cur_image "")
  set(_cur_flat "")
  set(_cur_sha1 "")
  set(_cur_payload "")
  set(_cur_script "")
  set(_cur_discs "")
  set(_cur_sym_maps "")
  set(_cur_objs "")

  macro(_flush_unit)
    if(NOT _cur_image STREQUAL "")
      list(APPEND UNIT_IMAGES "${_cur_image}")
      set("UNIT_FLAT_${_cur_image}" "${_cur_flat}")
      set("UNIT_SHA1_${_cur_image}" "${_cur_sha1}")
      set("UNIT_PAYLOAD_${_cur_image}" "${_cur_payload}")
      set("UNIT_SCRIPT_${_cur_image}" "${_cur_script}")
      set("UNIT_DISCS_${_cur_image}" "${_cur_discs}")
      set("UNIT_SYMMAPS_${_cur_image}" "${_cur_sym_maps}")
      set("UNIT_OBJS_${_cur_image}" "${_cur_objs}")
    endif()
  endmacro()

  set(CONFIGURE_DEPS "")
  foreach(line IN LISTS GRAPH_LINES)
    string(REPLACE "\t" ";" row "${line}")
    list(GET row 0 kind)

    if(kind STREQUAL "dep")
      list(GET row 1 dep_path)
      list(APPEND CONFIGURE_DEPS "${ROOT}/${dep_path}")
    elseif(kind STREQUAL "target")
      _flush_unit()
      list(GET row 1 _cur_image)
      string(REPLACE "/" "+" _cur_flat "${_cur_image}")
      list(GET row 2 _cur_sha1)
      list(GET row 3 _cur_payload)
      list(GET row 4 _cur_script)
      list(GET row 5 _cur_discs)
      set(_cur_sym_maps "")
      set(_cur_objs "")
    elseif(kind STREQUAL "m")
      list(GET row 1 sym_map)
      list(APPEND _cur_sym_maps "${ROOT}/${sym_map}")
    elseif(kind STREQUAL "c")
      list(GET row 1 obj_name)
      list(GET row 2 src_path)
      list(GET row 3 asm_dir_val)
      get_filename_component(inc_dir "${src_path}" DIRECTORY)
      add_custom_command(
        OUTPUT "${BLD}/${obj_name}"
        COMMAND ${CC_CMD} ${CFLAGS} "-DASM_DIR=\"${asm_dir_val}\"" "-I${inc_dir}" ${CC_OPT}
                -MMD -MP -MF "${obj_name}.d" -c "${src_path}" -o "${obj_name}"
        DEPFILE "${BLD}/${obj_name}.d"
        DEPENDS "${ROOT}/${src_path}" ${CC_DEPS}
        WORKING_DIRECTORY "${BLD}"
        VERBATIM
      )
      list(APPEND _cur_objs "${BLD}/${obj_name}")
      list(APPEND CDB_ENTRIES
        "{\"directory\": \"${CDB_ROOT}\", \"arguments\": [\"clang\", ${CDB_FLAGS_STR}, \"-DASM_DIR=\\\"${asm_dir_val}\\\"\", \"-I${inc_dir}\", ${CDB_OPT_JSON}, \"-c\", \"${src_path}\"], \"file\": \"${src_path}\", \"output\": \"${obj_name}\"}"
      )
    elseif(kind STREQUAL "s")
      list(GET row 1 obj_name)
      list(GET row 2 src_path)
      set(_extra_dep "")
      if(src_path MATCHES "^build/p2/")
        set(_extra_dep "${ROOT}/${_cur_payload}")
      endif()
      add_custom_command(
        OUTPUT "${BLD}/${obj_name}"
        COMMAND "${ENV_EXE}" -C "${ROOT}" "${AS_EXE}" ${ASFLAGS} -o "${BLD}/${obj_name}" "${src_path}"
        DEPENDS "${ROOT}/${src_path}" ${_extra_dep}
        WORKING_DIRECTORY "${BLD}"
        VERBATIM
      )
      list(APPEND _cur_objs "${BLD}/${obj_name}")
    elseif(kind STREQUAL "b")
      list(GET row 1 obj_name)
      list(GET row 2 src_path)
      add_custom_command(
        OUTPUT "${BLD}/${obj_name}"
        COMMAND "${ENV_EXE}" -C "${ROOT}" "${OBJCOPY_EXE}" -I binary -O elf32-littlemips -B mips
                "${src_path}" "${BLD}/${obj_name}"
        DEPENDS "${ROOT}/${src_path}"
        WORKING_DIRECTORY "${BLD}"
        VERBATIM
      )
      list(APPEND _cur_objs "${BLD}/${obj_name}")
    endif()
  endforeach()
  _flush_unit()

  if(CONFIGURE_DEPS)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${CONFIGURE_DEPS})
  endif()

  set(SYMS_TOOL_DEPS
    "${ROOT}/config/link.toml"
    "${TOOLS}/build/link_symbols.py"
    "${TOOLS}/bof3/link/symbols.py"
    "${TOOLS}/bof3/link/inputs.py"
  )

  set(SYMS_OUTPUTS "")
  set(SYMS_DEPS "${SYMS_TOOL_DEPS}")
  set(SYMS_TARGETS "")
  set(IMAGE_BINS "")
  set(ENGINE_BINS "")
  set(OVERLAY_BINS "")
  set(CHECKSUMS "")

  foreach(image IN LISTS UNIT_IMAGES)
    set(flat "${UNIT_FLAT_${image}}")
    set(retail_sha1 "${UNIT_SHA1_${image}}")
    set(script "${UNIT_SCRIPT_${image}}")
    set(objs "${UNIT_OBJS_${image}}")
    set(sym_maps "${UNIT_SYMMAPS_${image}}")

    set(link_inputs
      "${ROOT}/${script}"
      "${ROOT}/build/asm/${image}/undefined_syms_auto.txt"
      "${ROOT}/build/asm/${image}/undefined_funcs_auto.txt"
    )
    list(APPEND SYMS_OUTPUTS "${BLD}/${flat}.syms.ld")
    list(APPEND SYMS_TARGETS "${image}")
    list(APPEND SYMS_DEPS ${objs} ${sym_maps} ${link_inputs}
      "${ROOT}/build/ld/${flat}.maps"
      "${ROOT}/config/${image}/splat.yaml")
    set(ld_args "")
    foreach(inp IN LISTS link_inputs)
      list(APPEND ld_args -T "${inp}")
    endforeach()
    list(APPEND ld_args -T "${BLD}/${flat}.syms.ld")

    add_custom_command(
      OUTPUT "${BLD}/${flat}.elf" "${BLD}/${flat}.map"
      COMMAND "${SH_EXE}" -c
        "py=$1 tool=$2 root=$3 target=$4 map=$5; shift 5; \"$@\" || { \"$py\" \"$tool\" --root \"$root\" --target \"$target\" --explain \"$map\"; exit 1; }"
        link "${VENV_PYTHON}" "${TOOLS}/build/link_symbols.py" "${ROOT}" "${image}" "${BLD}/${flat}.map"
        "${LD_EXE}" -EL ${ld_args} "-Map=${BLD}/${flat}.map" -o "${BLD}/${flat}.elf"
      DEPENDS ${objs} "${BLD}/${flat}.syms.ld" ${link_inputs}
      WORKING_DIRECTORY "${BLD}"
      VERBATIM
    )

    add_custom_command(
      OUTPUT "${BLD}/${flat}.bin"
      COMMAND "${OBJCOPY_EXE}" -O binary "${BLD}/${flat}.elf" "${BLD}/${flat}.bin"
      DEPENDS "${BLD}/${flat}.elf"
      WORKING_DIRECTORY "${BLD}"
      VERBATIM
    )

    list(APPEND IMAGE_BINS "${BLD}/${flat}.bin")
    if(image MATCHES "^exe/")
      list(APPEND ENGINE_BINS "${BLD}/${flat}.bin")
    else()
      list(APPEND OVERLAY_BINS "${BLD}/${flat}.bin")
    endif()
    list(APPEND CHECKSUMS "${retail_sha1}  ${BLD}/${flat}.bin")

    # Map EMI archive slots to their built image binary.
    string(REPLACE " " ";" disc_list "${UNIT_DISCS_${image}}")
    foreach(disc_id IN LISTS disc_list)
      if(disc_id MATCHES "^([^#]+)#(.+)$")
        set(emi_name "${CMAKE_MATCH_1}")
        set(slot_id "${CMAKE_MATCH_2}")
        string(REPLACE "/" "+" emi_key "${emi_name}")
        list(APPEND "ARCHIVE_SLOTS_${emi_key}" "${slot_id}|${BLD}/${flat}.bin")
      endif()
    endforeach()

    add_custom_target("check-${flat}"
      COMMAND "${SH_EXE}" -c "\"$2\" hand \"$3\" && echo \"$0  $1\" | sha1sum -c -"
        "${retail_sha1}" "${BLD}/${flat}.bin" "${TOOLS}/check_configured.sh" "${BLD}/hand.txt"
      DEPENDS "${BLD}/${flat}.bin"
      WORKING_DIRECTORY "${ROOT}"
      VERBATIM
    )
  endforeach()

  if(SYMS_OUTPUTS)
    add_custom_command(
      OUTPUT ${SYMS_OUTPUTS}
      COMMAND "${VENV_PYTHON}" "${TOOLS}/build/link_symbols.py" --root "${ROOT}" --build-dir "${BLD}"
              --all ${SYMS_TARGETS}
      DEPENDS ${SYMS_DEPS}
      WORKING_DIRECTORY "${ROOT}"
      VERBATIM
    )
  endif()

  add_custom_target(images ALL DEPENDS ${IMAGE_BINS})
  add_custom_target(engine DEPENDS ${ENGINE_BINS})
  add_custom_target(overlays DEPENDS ${OVERLAY_BINS})

  list(LENGTH CHECKSUMS NUM_CHECKSUMS)
  string(JOIN "\n" CHECKSUMS_TXT ${CHECKSUMS})
  file(WRITE "${BLD}/images.sha1" "${CHECKSUMS_TXT}\n")

  string(JOIN ",\n" CDB_TXT ${CDB_ENTRIES})
  file(WRITE "${BLD}/compile_commands.json" "[\n${CDB_TXT}\n]\n")

  add_custom_target(check
    COMMAND "${SH_EXE}" -c "\"$2\" hand \"$3\" && sha1sum --quiet -c \"$0\" && echo \"check: $1 images match\""
      "${BLD}/images.sha1" "${NUM_CHECKSUMS}" "${TOOLS}/check_configured.sh" "${BLD}/hand.txt"
    DEPENDS ${IMAGE_BINS}
    WORKING_DIRECTORY "${ROOT}"
    VERBATIM
  )

  # One packed archive per EMI file of the disc: its extracted entries, with a built image in each slot it fills.
  file(STRINGS "${ROOT}/config/disc.toml" DISC_TOML_LINES REGEX "\\.EMI\"")
  set(ARCHIVES "")
  foreach(line IN LISTS DISC_TOML_LINES)
    if(line MATCHES "\"([^\"]+\\.EMI)\"")
      set(emi "${CMAKE_MATCH_1}")
      string(REPLACE ".EMI" "" emi_stem "${emi}")
      set(folder "build/disc/${emi_stem}")
      string(REPLACE "/" "+" emi_flat "${emi}")
      set(pack_cmd "${VENV_PYTHON}" "${TOOLS}/build/disc.py" pack "${folder}" --output "${BLD}/archive+${emi_flat}")
      set(pack_deps "${ROOT}/${folder}/emi.json" "${TOOLS}/build/disc.py" "${TOOLS}/bof3/emi/archive.py")
      foreach(entry IN LISTS "ARCHIVE_SLOTS_${emi_flat}")
        string(REPLACE "|" ";" slot_pair "${entry}")
        list(GET slot_pair 0 slot_id)
        list(GET slot_pair 1 bin_path)
        list(APPEND pack_cmd --built "${slot_id}" "${bin_path}")
        list(APPEND pack_deps "${bin_path}")
      endforeach()
      add_custom_command(
        OUTPUT "${BLD}/archive+${emi_flat}"
        COMMAND ${pack_cmd}
        DEPENDS ${pack_deps}
        WORKING_DIRECTORY "${ROOT}"
        VERBATIM
      )
      list(APPEND ARCHIVES "${BLD}/archive+${emi_flat}")
    endif()
  endforeach()
  add_custom_target(archives DEPENDS ${ARCHIVES})

  # The disc: the packed archives and the executables patched into a copy of yours, compared with config/disc.toml.
  add_custom_target(disc
    COMMAND "${VENV_PYTHON}" "${TOOLS}/build/disc.py" rebuild --build-dir "${BLD}"
    DEPENDS ${ARCHIVES} ${ENGINE_BINS}
    WORKING_DIRECTORY "${ROOT}"
    VERBATIM
  )

  add_custom_command(
    OUTPUT "${BLD}/objdiff.json" "${BLD}/sdk.json"
    COMMAND "${VENV_PYTHON}" "${TOOLS}/build/objdiff_config.py" generate --root "${ROOT}" --build-dir "${BLD}"
    DEPENDS ${IMAGE_BINS} "${ROOT}/config/sdk_units.jsonl" "${TOOLS}/build/objdiff_config.py"
    WORKING_DIRECTORY "${ROOT}"
    VERBATIM
  )
  add_custom_target(objdiff DEPENDS "${BLD}/objdiff.json")

  # The report names the commit that wrote it, so it is always rewritten.
  add_custom_target(report
    COMMAND "${VENV_PYTHON}" "${TOOLS}/build/objdiff_config.py" report --root "${ROOT}" --build-dir "${BLD}"
    DEPENDS "${BLD}/objdiff.json"
    WORKING_DIRECTORY "${ROOT}"
    VERBATIM
  )
endif()

if(PROJECT_IS_TOP_LEVEL)
  if(SH_EXE AND ENV_EXE)
    # The rows of tools/gate.txt that name a build target run as that target, with no base ref.
    file(STRINGS "${TOOLS}/gate.txt" GATE_LINES)
    foreach(row IN LISTS GATE_LINES)
      if(row MATCHES "^#" OR row STREQUAL "")
        continue()
      endif()
      string(REPLACE "|" ";" fields "${row}")
      list(LENGTH fields nfields)
      if(nfields EQUAL 5)
        list(GET fields 3 target_name)
        list(GET fields 4 cmd)
        if(NOT target_name STREQUAL "")
          add_custom_target("${target_name}"
            COMMAND "${ENV_EXE}" "bld=${BLD}" "ref=" "${SH_EXE}" -c "${cmd}"
            WORKING_DIRECTORY "${ROOT}"
            VERBATIM
          )
        endif()
      endif()
    endforeach()
  endif()

  add_custom_target(format
    COMMAND "${TOOLS}/format.sh"
    WORKING_DIRECTORY "${ROOT}"
    VERBATIM
  )

  # Every check a push needs, one line each (tools/gate.txt, tools/pre_push.sh).
  add_custom_target(pre-push
    COMMAND "${TOOLS}/pre_push.sh"
    WORKING_DIRECTORY "${ROOT}"
    VERBATIM
  )

  # pytest is in the dev group: tools/setup.sh --dev installs it.
  if(EXISTS "${ROOT}/.venv/bin/pytest")
    add_test(NAME tools COMMAND "${ROOT}/.venv/bin/pytest" -q -m "not slow" WORKING_DIRECTORY "${ROOT}")
    set_tests_properties(tools PROPERTIES TIMEOUT 600)
    add_test(NAME tools-slow COMMAND "${ROOT}/.venv/bin/pytest" -q -m slow WORKING_DIRECTORY "${ROOT}")
    set_tests_properties(tools-slow PROPERTIES TIMEOUT 600)
  elseif(SH_EXE)
    message(STATUS "Tool tests cannot run: pytest is missing. Run tools/setup.sh --dev, then cmake -G Ninja -B build/cmake -S .")
    add_test(NAME tools
      COMMAND "${SH_EXE}" -c "echo 'pytest is missing: run tools/setup.sh --dev, then cmake -G Ninja -B build/cmake -S .' >&2; exit 1"
    )
  else()
    message(STATUS "Tool tests cannot run: pytest is missing.")
  endif()
endif()
