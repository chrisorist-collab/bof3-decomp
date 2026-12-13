"""Tests for the include/types.h host/port override seam and <stdbool.h> compatibility."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[2]
INCLUDE = ROOT / "include"


def _compile(
    compiler: str,
    std: str,
    code: str,
    *,
    extra: list[str] | None = None,
    tmp_path: Path,
) -> subprocess.CompletedProcess[str]:
    cmd = [
        compiler,
        f"-std={std}",
        "-DTARGET_PSX=0",
        f"-I{INCLUDE}",
        "-isystem",
        str(INCLUDE / "platform/psx/psyq"),
        *(extra or []),
        "-x",
        "c++" if compiler.endswith("++") else "c",
        "-fsyntax-only",
        "-",
    ]
    return subprocess.run(
        cmd,
        input=code,
        capture_output=True,
        text=True,
        check=False,
        cwd=tmp_path,
    )


def _has_tool(name: str) -> bool:
    return shutil.which(name) is not None


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_only_native_builds_can_select_an_sdk_header(tmp_path: Path) -> None:
    (tmp_path / "selected.h").write_text(
        '#include "platform/native/sdk.h"\nextern u8 selected_status;\n'
    )
    flags = [f"-I{tmp_path}", '-DPLATFORM_SDK_HEADER="selected.h"']
    code = (
        '#include "platform/platform.h"\nu8 status(void) { return selected_status; }\n'
    )
    native = _compile("gcc", "c11", code, extra=flags, tmp_path=tmp_path)
    assert native.returncode == 0, native.stderr
    exact = _compile(
        "gcc", "c11", code, extra=[*flags, "-DMATCHING=1"], tmp_path=tmp_path
    )
    assert exact.returncode != 0
    assert "cannot replace the PS1 SDK" in exact.stderr


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_c11_stdbool_before_types(tmp_path: Path) -> None:
    code = """
    #include <stdbool.h>
    #include "types.h"
    _Static_assert(sizeof(bool) == sizeof(_Bool), "bool width matches _Bool");
    bool check(void) { return true && !false; }
    """
    proc = _compile("gcc", "c11", code, tmp_path=tmp_path)
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_c11_stdbool_after_types_keeps_bool_size(tmp_path: Path) -> None:
    code = """
    #include "types.h"
    enum { BOOL_SIZE_BEFORE = sizeof(bool) };
    #include <stdbool.h>
    enum { BOOL_SIZE_AFTER = sizeof(bool) };
    _Static_assert(BOOL_SIZE_BEFORE == BOOL_SIZE_AFTER, "sizeof(bool) must not flip mid-TU");
    """
    proc = _compile("gcc", "c11", code, tmp_path=tmp_path)
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_c23_types(tmp_path: Path) -> None:
    probe = _compile("gcc", "c23", "int x;\n", tmp_path=tmp_path)
    if probe.returncode != 0:
        pytest.skip("host gcc does not support -std=c23")
    code = """
    #include "types.h"
    static_assert(sizeof(s32) == 4);
    static_assert(sizeof(uptr) == sizeof(void*));
    bool check(void) { return true && !false; }
    """
    proc = _compile("gcc", "c23", code, tmp_path=tmp_path)
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("g++"), reason="g++ not installed")
def test_cpp20_types(tmp_path: Path) -> None:
    code = """
    #include "types.h"
    static_assert(sizeof(s32) == 4);
    static_assert(sizeof(uptr) == sizeof(void*));
    bool check() { return true && !false; }
    """
    proc = _compile("g++", "c++20", code, tmp_path=tmp_path)
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_decomp_types_header_with_common_h(tmp_path: Path) -> None:
    override = tmp_path / "custom_types.h"
    override.write_text(
        """
        #include <stdint.h>
        #define CUSTOM_TYPES_USED 1
        typedef int8_t s8;
        typedef int16_t s16;
        typedef int32_t s32;
        typedef int64_t s64;
        typedef uint8_t u8;
        typedef uint16_t u16;
        typedef uint32_t u32;
        typedef uint64_t u64;
        typedef intptr_t sptr;
        typedef uintptr_t uptr;
        """,
        encoding="utf-8",
    )
    code = """
    #include "common.h"
    #ifndef CUSTOM_TYPES_USED
    #error "DECOMP_TYPES_HEADER was not included by common.h -> types.h"
    #endif
    _Static_assert(sizeof(s32) == 4, "s32 width");
    """
    proc = _compile(
        "gcc",
        "c11",
        code,
        extra=[f"-I{tmp_path}", '-DDECOMP_TYPES_HEADER="custom_types.h"'],
        tmp_path=tmp_path,
    )
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_decomp_custom_types_and_assert_overrides(tmp_path: Path) -> None:
    prelude = tmp_path / "prelude.h"
    prelude.write_text(
        """
        #include <stdint.h>
        #define DECOMP_CUSTOM_TYPES 1
        #define ASSERT_SIZE(t, n) typedef char custom_size_##t[1]
        #define ASSERT_OFFSET(t, m, n) typedef char custom_off_##t##_##m[1]
        typedef int8_t s8;
        typedef int16_t s16;
        typedef int32_t s32;
        typedef int64_t s64;
        typedef uint8_t u8;
        typedef uint16_t u16;
        typedef uint32_t u32;
        typedef uint64_t u64;
        typedef intptr_t sptr;
        typedef uintptr_t uptr;
        """,
        encoding="utf-8",
    )
    code = """
    #include "types.h"
    typedef struct { s32 a; } Sample;
    ASSERT_SIZE(Sample, 999);
    ASSERT_OFFSET(Sample, a, 999);
    """
    proc = _compile(
        "gcc",
        "c11",
        code,
        extra=["-include", str(prelude)],
        tmp_path=tmp_path,
    )
    assert proc.returncode == 0, proc.stderr

    # Width assertions remain active even under DECOMP_CUSTOM_TYPES.
    bad_prelude = tmp_path / "bad_prelude.h"
    bad_prelude.write_text(
        prelude.read_text(encoding="utf-8").replace(
            "typedef int32_t s32;", "typedef int16_t s32;"
        ),
        encoding="utf-8",
    )
    bad = _compile(
        "gcc",
        "c11",
        '#include "types.h"\n',
        extra=["-include", str(bad_prelude)],
        tmp_path=tmp_path,
    )
    assert bad.returncode != 0


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_platform_config_decouples_target_psx_and_matching(tmp_path: Path) -> None:
    code = """
    #include "platform/config.h"
    #include "platform/attributes.h"
    #include "platform/assert.h"
    DECOMP_STATIC_ASSERT(psx_on, TARGET_PSX == 1);
    DECOMP_STATIC_ASSERT(matching_off, MATCHING == 0);
    DECOMP_STATIC_ASSERT(use_asm_off, USE_ASM == 0);
    #ifndef AVOID_UB
    #error "AVOID_UB must default on for nonmatching PS1 builds"
    #endif
    ALIGN(4) static int aligned_word UNUSED;
    NOINLINE static int noinline_fn(void) { return 0; }
    """
    proc = _compile(
        "gcc",
        "c11",
        code,
        extra=["-UTARGET_PSX", "-DTARGET_PSX=1", "-DNON_MATCHING=1"],
        tmp_path=tmp_path,
    )
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("clang"), reason="clang not installed")
@pytest.mark.parametrize("target", ["x86_64-linux-gnu", "powerpc64-linux-gnu"])
def test_scalar_parts_follow_byte_order_and_keep_storage_offsets(target: str) -> None:
    # Let Clang fold the reads and writes for both byte orders without a target runtime.
    code = """
    #include "common/util.h"
    int check(void) {
        u32 value = 0x11223344;
        u64 wide = 0x1122334455667788ULL;
        struct { u16 first, second; } row = { 1, 2 };
        if (LOBU(value) != 0x44 || LOHU(value) != 0x3344 || HIH(value) != 0x1122)
            return 0;
        LOBU(value) = 0x55;
        if (value != 0x11223355 || LOWU(wide) != 0x55667788)
            return 0;
        LOHU(value) = 0x5566;
        HIH(value) = 0x3344;
        LOWU(wide) = 0x22334455;
        LOHU(row) = 3;
        return value == 0x33445566 && wide == 0x1122334422334455ULL
            && row.first == 3 && HIH(row) == 2;
    }
    """
    ir = subprocess.run(
        [
            "clang",
            f"--target={target}",
            "-std=gnu90",
            "-ffreestanding",
            f"-I{INCLUDE}",
            "-isystem",
            str(INCLUDE / "platform/psx/psyq"),
            "-O2",
            "-S",
            "-emit-llvm",
            "-xc",
            "-",
            "-o",
            "-",
        ],
        input=code,
        capture_output=True,
        text=True,
        check=True,
    ).stdout
    assert "ret i32 1" in ir, ir


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_bit_array_uses_unsigned_masks_and_keeps_partial_words(tmp_path: Path) -> None:
    code = """
    #include "common/util.h"
    _Static_assert(BIT_ARRAY_WORDS(32) == 1, "full word");
    _Static_assert(BIT_ARRAY_WORDS(33) == 2, "partial word");
    _Static_assert(BIT_ARRAY_MASK(31) == 0x80000000u, "high bit");
    _Static_assert(BIT_ARRAY_MASK(32) == 1u, "next word");
    """
    proc = _compile(
        "gcc", "c11", code, extra=["-Werror=shift-overflow=2"], tmp_path=tmp_path
    )
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("gcc"), reason="gcc not installed")
def test_host_text_format_accepts_standard_c_variadic_calls(tmp_path: Path) -> None:
    code = """
    #include "platform/runtime.h"
    void format(unsigned char *buffer, const unsigned char *fmt) {
        TEXT_FormatLiteral(buffer, fmt);
        TEXT_Format(buffer, fmt, 1);
        TEXT_Format(buffer, fmt, 1, 2);
    }
    """
    proc = _compile("gcc", "c11", code, extra=["-pedantic-errors"], tmp_path=tmp_path)
    assert proc.returncode == 0, proc.stderr


@pytest.mark.skipif(not _has_tool("clang"), reason="clang not installed")
@pytest.mark.parametrize("target", ["mipsel-linux-gnu", "mips64el-linux-gnu"])
def test_mips_hosts_use_native_widths(target: str, tmp_path: Path) -> None:
    code = """
    #include "platform/types.h"
    _Static_assert(!PSX_ABI, "MIPS host must use the native ABI");
    _Static_assert(sizeof(s32) == 4, "fixed-width word");
    _Static_assert(sizeof(uptr) == sizeof(void *), "host pointer");
    """
    proc = _compile(
        "clang",
        "c11",
        code,
        extra=[f"--target={target}", "-ffreestanding", "-nostdlibinc"],
        tmp_path=tmp_path,
    )
    assert proc.returncode == 0, proc.stderr
