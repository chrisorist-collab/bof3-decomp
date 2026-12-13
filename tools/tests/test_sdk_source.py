"""Compare reconstructed PsyQ leaves before the linker resolves their relocations."""

import hashlib
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build import objdiff_config
from harness import cc

BINUTILS = ROOT / "bin/internal/binutils"
pytestmark = [
    pytest.mark.slow,
    pytest.mark.skipif(
        not Path(cc.GCC).is_file() or not Path(cc.MASPSX).is_file(),
        reason="the PSX toolchain is not installed",
    ),
]


def compile_leaf(source: Path, output: Path, monkeypatch: pytest.MonkeyPatch) -> Path:
    monkeypatch.chdir(ROOT)
    monkeypatch.setenv("BOF3_CC_CACHE", "0")
    flags = [
        "-DTARGET_PSX=1",
        "-Isrc",
        "-Iinclude",
        "-isystem",
        "include/platform/psx/psyq",
        "-G0",
        "-funsigned-char",
        "-msoft-float",
        "-gcoff",
        "-O2",
        "-Wa,--aspsx-version=2.56",
        "-Wa,--expand-div",
        "-Wa,-G0,-EL,-mips1",
    ]
    assert cc.main([*flags, "-c", str(source), "-o", str(output)]) == 0
    return output


def text_section(path: Path, symbol: str) -> bytes:
    data = path.read_bytes()
    [(offset, length, section)] = [
        (offset, size, header)
        for name, offset, size, info, _, header in objdiff_config._elf_symbols(
            data, path
        )
        if name == symbol.encode() and info == 0x12
    ]
    start, size = section[4:6]
    assert section[2] & 4 and offset == 0
    # The converted PsyQ member leaves the function size unset.
    assert length in (0, size)
    return data[start : start + size]


def relocations(path: Path) -> list[str]:
    result = subprocess.run(
        [BINUTILS / "objdump", "-r", "-j", ".text", path],
        check=True,
        capture_output=True,
        text=True,
    )
    # The converter groups jumps before address pairs. GAS emits them by offset.
    return sorted(line for line in result.stdout.splitlines() if "R_MIPS_" in line)


def compare_leaf(member: Path, rebuilt: Path, symbol: str) -> None:
    # MIPS REL addends live in the instructions. Never mask those fields.
    assert text_section(member, symbol) == text_section(rebuilt, symbol)
    assert relocations(member) == relocations(rebuilt)


def test_spu_get_key_status(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> None:
    rows = [
        r
        for r in objdiff_config._library_rows(ROOT)
        if r["symbol"] == "SpuGetKeyStatus"
    ]
    [row] = rows
    assert row["id"] == "exe/slus_004_22@0x801682E0"
    member = ROOT / row["object"]
    if not member.is_file():
        pytest.skip("local PsyQ 3.7 LIBSPU is unavailable")
    assert (
        hashlib.sha256(member.read_bytes()).hexdigest()
        == "a53ca02f0cfba0909388bfb7761ef2d562e8484a91c178356f3c22846edf54e4"
    )
    source = ROOT / "src/engine/sdk/SpuGetKeyStatus.c"
    rebuilt = compile_leaf(source, tmp_path / "s_gks.o", monkeypatch)
    assert len(text_section(rebuilt, row["symbol"])) == row["size"] == 148
    assert len(relocations(member)) == 7
    compare_leaf(member, rebuilt, row["symbol"])
