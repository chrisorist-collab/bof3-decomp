from __future__ import annotations

from pathlib import Path
from struct import pack

from bof3.emi import archive


def test_emi_archive_replaces_one_payload_and_preserves_retail_layout(
    tmp_path: Path,
) -> None:
    header = pack("<II8s", 2, 1, b"MATH_TBL")
    first = pack("<II4sHH", 3, 0x80100000, b"abc", 0, 0x2E2E)
    second = pack("<II4sHH", 1, 0, b"x", 3, 0x2E2E)
    table = (header + first + second).ljust(0x800, b".")
    source = tmp_path / "input.EMI"
    source.write_bytes(table + b"abc".ljust(0x800, b"_") + b"x".ljust(0x800, b"_"))
    folder = tmp_path / "entries"
    archive.extract(source, folder)
    assert (folder / "0.bin").read_bytes() == b"abc"
    assert (folder / "1.bin").read_bytes() == b"x"
    output = tmp_path / "output.EMI"
    replacement = tmp_path / "replacement.bin"
    replacement.write_bytes(b"yz")
    archive.pack(folder, output, {1: replacement})
    second = pack("<II4sHH", 2, 0, b"yz", 3, 0x2E2E)
    table = (header + first + second).ljust(0x800, b".")
    assert output.read_bytes() == table + b"abc".ljust(0x800, b"_") + b"yz".ljust(
        0x800, b"_"
    )
