from __future__ import annotations

import hashlib
import tomllib
from pathlib import Path

from bof3.core import disc, disc_image


def manifest_for(folder: Path, track: Path) -> dict:
    payload = (folder / "A/B.BIN").read_bytes()
    text = disc.render(
        title="Game",
        region="NTSC-U",
        serial="SLUS-00001",
        redump="Game (USA)",
        cue=("Game.cue", disc.digest_file(track)),
        tracks=[(1, track.name, "MODE2/2352", disc.digest_file(track))],
        files=[("A/B.BIN", 24, len(payload), hashlib.sha1(payload).hexdigest())],
    )
    return tomllib.loads(text)


def test_a_rendered_manifest_reads_back_and_names_each_mismatch(tmp_path: Path) -> None:
    (tmp_path / "A").mkdir()
    (tmp_path / "A/B.BIN").write_bytes(b"data")
    track = tmp_path / "Game (Track 1).bin"
    track.write_bytes(b"track")
    data = manifest_for(tmp_path, track)
    assert data["disc"]["serial"] == "SLUS-00001"
    assert disc.verify_tracks(data, [track]) == []
    assert disc.verify_files(data, tmp_path) == []
    (tmp_path / "A/B.BIN").write_bytes(b"DATA")
    track.write_bytes(b"other")
    assert disc.verify_files(data, tmp_path) == ["A/B.BIN: SHA-1 differs"]
    assert disc.verify_tracks(data, [track]) == [
        f"{track.name}: SHA-1 {hashlib.sha1(b'other').hexdigest()}, expected "
        f"{hashlib.sha1(b'track').hexdigest()}"
    ]
    (tmp_path / "A/B.BIN").unlink()
    assert disc.verify_files(data, tmp_path) == ["A/B.BIN: missing"]


def test_data_track_extracts_files_and_mixed_mode_str(tmp_path: Path) -> None:
    sector = bytearray(disc_image.RAW_SIZE)
    sector[15] = 2
    sector[16:24] = b"sub head"
    sector[24:31] = b"payload"
    track = tmp_path / "track.bin"
    track.write_bytes(sector * 2)
    manifest = {
        "iso": {
            "files": [
                {"path": "DATA.BIN", "lba": 0, "size": 7},
                {"path": "VIDEO.STR", "lba": 1, "size": disc_image.XA_SIZE},
            ]
        },
    }
    folder = tmp_path / "files"
    disc_image.extract_files(manifest, track, folder)
    assert (folder / "DATA.BIN").read_bytes() == b"payload"
    assert (folder / "VIDEO.STR").read_bytes() == sector[16:]


def test_patch_reseals_the_changed_sector(tmp_path: Path) -> None:
    sector = bytearray(disc_image.RAW_SIZE)
    sector[1:11] = b"\xff" * 10
    sector[12:16] = b"\x01\x02\x03\x02"
    track = tmp_path / "track.bin"
    track.write_bytes(sector * 2)
    payload = tmp_path / "replacement.bin"
    payload.write_bytes(b"patched!")
    manifest = {"iso": {"files": [{"path": "DATA.BIN", "lba": 1, "size": 8}]}}
    disc_image.patch_files(manifest, track, {"DATA.BIN": payload})
    got = track.read_bytes()
    assert got[: disc_image.RAW_SIZE] == sector
    # Produced by the upstream psx-formats sector::seal using the same synthetic input.
    assert hashlib.sha256(got[disc_image.RAW_SIZE :]).hexdigest() == (
        "d8bace6199a91845759a0ef746b930a45b58656bd2ee372930cf28045249193d"
    )


def test_disc_set_keeps_the_cue_track_name_for_a_symlink(tmp_path: Path) -> None:
    source = tmp_path / "stored.bin"
    source.write_bytes(b"data")
    track = tmp_path / "Track 1.bin"
    track.symlink_to(source)
    cue = tmp_path / "Game.cue"
    cue.write_text('FILE "Track 1.bin" BINARY\n')
    assert disc.disc_set(tmp_path) == (cue, [track])
