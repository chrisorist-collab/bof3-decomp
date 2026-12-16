"""The LZ77 decoder's C models decode what the original decodes.

LZ77_DecodeBegin, LZ77_DecodeStep and LZ77_CopyBytes use assembly on PS1. Their C models build
on the host (`-DTARGET_PSX=0`, where `USE_ASM` is `0`). The test runs the models under the game's loop: a 0x400-byte
scratchpad window per call, the first one starting after the 6-byte entry prefix, until the step returns 15.
The expected bytes come from a reference decoder written from the format (include/sys/lz77.h) and, when a
disc and the `bof3` binary are present, from `bof3 assets extract` (BOF3_BIN, BOF3_CUE).
"""

from __future__ import annotations

import os
import random
import shutil
import subprocess
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[2]
WINDOW = 0x400
HARNESS = r"""
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

typedef unsigned char u8;

/* The models' externals, declared by hand: the game's include path shadows the system headers. */
void LZ77_DecodeBegin(u8* dest);
int  LZ77_DecodeStep(void);
u8   D_8016432C;
unsigned int test_lz77_ctx[16];
#define CONTEXT_DEST  ((u8*)test_lz77_ctx[0])
#define CONTEXT_STATE test_lz77_ctx[4]

static u8* slurp(const char* path, long* size) {
    FILE* fh = fopen(path, "rb");
    u8*   data;

    if (fh == NULL) { perror(path); exit(2); }
    fseek(fh, 0, SEEK_END);
    *size = ftell(fh);
    rewind(fh);
    data = malloc(*size + WINDOW_PAD);
    memset(data, 0, *size + WINDOW_PAD);
    if (fread(data, 1, *size, fh) != (size_t)*size) { exit(2); }
    fclose(fh);
    return data;
}

/* argv: packed entry, expected output; prints the resume states the decoder saved. */
int main(int argc, char** argv) {
    long packed_size, want_size, offset, seen[24] = {0};
    u8*  packed;
    u8*  want;
    u8*  got;
    int  i, status;

    if (mmap((void*)0x1F800000, 0x1000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void*)0x1F800000) { return 3; }
    packed = slurp(argv[1], &packed_size);
    want   = slurp(argv[2], &want_size);
    got    = calloc(want_size + 0x1000, 1);
    LZ77_DecodeBegin(got);
    status = 1;
    for (offset = 0; status != 15 && offset < packed_size; offset += WINDOW) {
        memcpy((void*)0x1F800000, packed + offset, WINDOW);
        status = LZ77_DecodeStep();
        seen[CONTEXT_STATE / 4 % 24]++;
    }
    if (status != 15) { printf("no end marker\n"); return 1; }
    if (memcmp(got, want, want_size) != 0) {
        for (i = 0; i < want_size && got[i] == want[i]; i++) {}
        printf("differs at %d of %ld\n", i, want_size);
        return 1;
    }
    for (i = 0; i < 5; i++) { printf("%ld ", seen[i]); }
    printf("\n");
    return 0;
}
"""
UNITS = [
    "src/engine/cd/lz77/lz77_decode_begin.c",
    "src/engine/cd/lz77/lz77_decode_step.c",
    "src/engine/slus/LZ77_CopyBytes.c",
]


def reference_decode(packed: bytes) -> bytes:
    """The format of include/sys/lz77.h, from its words and not from the model."""
    out = bytearray()
    pos = 6
    while True:
        ctrl = packed[pos]
        pos += 1
        if ctrl == 0xFF:
            return bytes(out)
        if ctrl & 0x10:
            count = 0x20 - (ctrl & 0x1F)
            if count == 16:
                count += packed[pos]
                pos += 1
            out += packed[pos : pos + count]
            pos += count
        else:
            low = packed[pos]
            pos += 1
            count = ctrl & 0x0F
            if count == 15:
                count += packed[pos]
                pos += 1
            start = len(out) - (0x800 - (((ctrl & 0xE0) << 3) | low))
            for k in range(count + 3):
                out.append(out[start + k])


def random_entry(rng: random.Random, size: int) -> tuple[bytes, bytes]:
    """A random packed entry of about `size` decoded bytes and its decoded form."""
    out = bytearray()
    ops = bytearray()
    while len(out) < size:
        if len(out) < 3 or rng.random() < 0.4:
            count = rng.choice([1, 2, 15, 16, 17, 100, 271, rng.randint(1, 271)])
            ops += bytes([0x20 - count if count < 16 else 0x10])
            if count >= 16:
                ops += bytes([count - 16])
            data = bytes(rng.randrange(256) for _ in range(count))
            ops += data
            out += data
        else:
            count = rng.choice([3, 4, 17, 18, 19, 273, rng.randint(3, 273)])
            dist = rng.randint(1, min(len(out), 0x800))
            value = 0x800 - dist
            code = min(count - 3, 15)
            ops += bytes([((value >> 3) & 0xE0) | code, value & 0xFF])
            if code == 15:
                ops += bytes([count - 3 - 15])
            for _ in range(count):
                out.append(out[-dist])
    packed = len(out).to_bytes(4, "little") + b"\xff\xff" + bytes(ops) + b"\xff"
    return packed, bytes(out)


@pytest.fixture(scope="module")
def harness(tmp_path_factory: pytest.TempPathFactory) -> Path:
    gcc = shutil.which("gcc")
    if gcc is None:
        pytest.skip("no host gcc")
    work = tmp_path_factory.mktemp("lz77")
    probe = work / "probe.c"
    probe.write_text("int main(void) { return sizeof(void*) != 4; }\n")
    if (
        subprocess.run(
            [gcc, "-m32", str(probe), "-o", str(work / "probe")],
            capture_output=True,
            check=False,
        ).returncode
        != 0
    ):
        pytest.skip("no 32-bit host compiler")
    main = work / "main.c"
    main.write_text("#define WINDOW_PAD 0x800\n#define WINDOW 0x400\n" + HARNESS)
    seam = work / "seam.h"
    seam.write_text(
        "extern unsigned int test_lz77_ctx[16];\n"
        "#define g_LZ77DecodeContext ((EMIDecodeContext*)test_lz77_ctx)\n"
    )
    objs = []
    exe = work / "model"
    game = [
        gcc,
        "-m32",
        "-std=gnu89",
        "-w",
        "-funsigned-char",
        "-DTARGET_PSX=0",
        "-DLANGUAGE_C",
        "-D_LANGUAGE_C",
        "-O1",
        "-include",
        str(seam),
        "-I" + str(ROOT / "src"),
        "-I" + str(ROOT / "include"),
        "-isystem",
        str(ROOT / "include/platform/psx/psyq"),
    ]
    for unit in UNITS:
        obj = work / (Path(unit).stem + ".o")
        built = subprocess.run(
            [*game, "-c", str(ROOT / unit), "-o", str(obj)],
            capture_output=True,
            text=True,
            cwd=ROOT,
            check=False,
        )
        assert built.returncode == 0, built.stderr
        objs.append(str(obj))
    built = subprocess.run(
        [gcc, "-m32", "-std=gnu89", "-w", str(main), *objs, "-o", str(exe)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert built.returncode == 0, built.stderr
    return exe


def run(harness: Path, tmp: Path, packed: bytes, want: bytes) -> list[int]:
    (tmp / "packed").write_bytes(packed)
    (tmp / "want").write_bytes(want)
    done = subprocess.run(
        [str(harness), str(tmp / "packed"), str(tmp / "want")],
        capture_output=True,
        text=True,
        check=False,
    )
    assert done.returncode == 0, done.stdout + done.stderr
    return [int(n) for n in done.stdout.split()]


def test_the_models_decode_random_entries_across_window_edges(
    harness: Path, tmp_path: Path
) -> None:
    rng = random.Random(1997)
    states = [0] * 5
    for size in [10, 1000, 1018, 5000, 20000] + [
        rng.randint(500, 9000) for _ in range(60)
    ]:
        packed, plain = random_entry(rng, size)
        assert reference_decode(packed) == plain
        states = [
            a + b
            for a, b in zip(states, run(harness, tmp_path, packed, plain), strict=True)
        ]
    assert all(states), f"a resume state was never reached: {states}"


def test_the_models_decode_retail_entries(harness: Path, tmp_path: Path) -> None:
    binary = os.environ.get("BOF3_BIN") or shutil.which("bof3")
    cue = os.environ.get("BOF3_CUE")
    if not binary or not cue or not Path(cue).exists():
        pytest.skip("needs BOF3_BIN and BOF3_CUE (the disc)")
    for mode in ("raw", "modern"):
        subprocess.run(
            [
                binary,
                "assets",
                "extract",
                "--only",
                "character-sprites",
                "--mode",
                mode,
                "-i",
                cue,
                "-o",
                str(tmp_path / mode),
                "-q",
            ],
            check=True,
        )
    packed_files = sorted((tmp_path / "raw").rglob("*.lz77"))
    assert packed_files
    for packed in packed_files:
        want = (
            tmp_path
            / "modern"
            / packed.relative_to(tmp_path / "raw").with_suffix(".bin")
        )
        run(harness, tmp_path, packed.read_bytes(), want.read_bytes())
