#!/bin/sh
# Prepare a checkout: Python environment, pinned toolchain, retail payloads.
#
#   tools/setup.sh [--dev] [--matching] [--no-payloads] [--no-sdk] [--check]
#
#   --dev          also install Ninja, clang-format, Ruff, pytest and the other pinned dev tools
#   --matching     also install the matching tools and their submodules (implies --dev)
#   --no-payloads  skip the retail media; the disc-free checks still work
#   --no-sdk       skip the PsyQ 3.7 library objects; the toolchain and tracked headers remain
#   --check        only list the host tools the other options need, and which are missing
#
# Safe to run again: every step checks its result first. With --dev it ends with
# `cmake -G Ninja -B build/cmake -S .`. Then put .venv/bin on PATH and run
#   cmake --build build/cmake --target check
set -eu
cd "$(dirname "$0")/.."

dev=
matching=
payloads=1
sdk=1
check=
for arg; do
	case $arg in
	--check) check=1 ;;
	--dev) dev=1 ;;
	--matching) dev=1 matching=1 ;;
	--no-payloads) payloads= ;;
	--no-sdk) sdk= ;;
	-h | --help)
		sed -n '2,14p' "$0" | sed 's/^# \{0,1\}//'
		exit 0
		;;
	*)
		echo "setup: unknown option $arg (see tools/setup.sh --help)" >&2
		exit 2
		;;
	esac
done

# Pinned downloads (SHA-256 checked before use).
GCC_URL=https://github.com/decompals/old-gcc/releases/download/0.13/gcc-2.7.2-psx.tar.gz
GCC_SHA256=aca64479041aa2d645dc52ebcaace276c0aa06f258c0e3f190ccf6d76701ffbc
PARSER_URL=https://github.com/mkst/maspsx/releases/download/aspsx/psyq-obj-parser
PARSER_SHA256=cadce246ea12f7419890f0a92835abae5c12ddc78c6b21ff66b2844a8eed2d83
BINUTILS_URL=https://github.com/Lameguy64/PSn00bSDK/releases/download/v0.24/gcc-mipsel-none-elf-12.3.0-linux.zip
BINUTILS_SHA256=228f031a25cf2687d8845fd1421f625bafc211fa27da428e458e80d030a726f8

# Host tools, all checked before anything changes. The rest comes pinned from uv.lock into .venv.
missing=
want() {
	for tool; do command -v "$tool" >/dev/null 2>&1 || missing="$missing $tool"; done
}
want git curl tar unzip uv cmake
if ! command -v sha256sum >/dev/null 2>&1 && ! command -v shasum >/dev/null 2>&1; then missing="$missing sha256sum"; fi
if command -v uv >/dev/null 2>&1 && ! uv python find '>=3.12' >/dev/null 2>&1; then missing="$missing python3.12"; fi
[ -z "$sdk" ] || want 7z
[ -z "$payloads" ] || want cc
if [ -n "$missing" ]; then
	echo "setup: missing host tools:$missing" >&2
	echo "setup: install them with your package manager (uv: https://docs.astral.sh/uv/), then run tools/setup.sh again" >&2
	exit 1
fi
if [ -n "$dev" ] && ! command -v dprint >/dev/null 2>&1; then
	echo "setup: dprint is missing; the format step needs it: https://dprint.dev/install/ (version 0.66.2)" >&2
	[ -z "$check" ] || exit 1
fi
[ -z "$check" ] || { echo "setup: host tools found"; exit 0; }

step() { printf 'setup: %s\n' "$*"; }

# The merge driver `.gitattributes` names for config/symbols/<image>.toml.
git config merge.symbols.driver 'python3 tools/build/merge_symbols.py %O %A %B'

# Submodules: a clone made without --recursive has them empty.
modules="third_party/maspsx"
[ -n "$matching" ] && modules="$modules third_party/decomp-permuter third_party/asm-differ third_party/m2c"
need=
for module in $modules; do
	# A worktree copy has the files but no .git, so git reports it as uninitialized.
	case $(git submodule status -- "$module") in
	-*) [ -n "$(ls -A "$module" 2>/dev/null)" ] || need="$need $module" ;;
	esac
done
if [ -n "$need" ]; then
	step "submodules:$need"
	# shellcheck disable=SC2086
	git submodule update --init -- $need || {
		echo "setup: could not fetch:$need" >&2
		echo "setup: check the network and your access to the repository above, then run tools/setup.sh again" >&2
		exit 1
	}
fi

# Python environment, locked. --inexact keeps groups installed earlier.
groups=
[ -n "$dev" ] && groups="--group dev"
[ -n "$matching" ] && groups="$groups --group matching"
step "python environment (uv downloads the pinned packages)"
# shellcheck disable=SC2086
uv sync --locked --inexact --quiet $groups

# Compiler, object parser and binutils.
gcc_root=toolchains/gcc-2.7.2-psx
if [ ! -x "$gcc_root/gcc" ]; then
	step "GCC 2.7.2 PSX: downloading $GCC_URL"
	sh tools/fetch_verified.sh "$GCC_URL" "$GCC_SHA256" toolchains/downloads/gcc-2.7.2-psx.tar.gz
	mkdir -p "$gcc_root"
	tar -xzf toolchains/downloads/gcc-2.7.2-psx.tar.gz -C "$gcc_root"
fi
parser=toolchains/psyq-compilers/psyq-obj-parser-cadce246
if [ ! -x "$parser" ]; then
	step "psyq-obj-parser: downloading $PARSER_URL"
	sh tools/fetch_verified.sh "$PARSER_URL" "$PARSER_SHA256" "$parser" --executable
fi
binutils=toolchains/psn00b_toolchain
if [ ! -x "$binutils/bin/mipsel-none-elf-as" ]; then
	step "PSn00b binutils: downloading $BINUTILS_URL"
	zip=toolchains/downloads/gcc-mipsel-none-elf-12.3.0-linux.zip
	sh tools/fetch_verified.sh "$BINUTILS_URL" "$BINUTILS_SHA256" "$zip"
	mkdir -p "$binutils"
	unzip -q -o "$zip" -d "$binutils"
	chmod +x "$binutils"/bin/*
fi

# PsyQ 3.7 library objects.
if [ -n "$sdk" ]; then
	sh tools/psyq.sh
else
	step "PsyQ library objects skipped"
fi

# Retail payloads from the disc image in inputs/external.
# A missing disc still leaves the disc-free build graph below.
failed=
if [ -n "$payloads" ]; then .venv/bin/python tools/build/setup.py || failed=1; else step "retail payloads skipped"; fi

# The build graph; re-running configure also picks up a disc added since the last run.
if command -v cmake >/dev/null 2>&1 && { [ -x .venv/bin/ninja ] || command -v ninja >/dev/null 2>&1; }; then
	bld=${BUILD_DIR:-build/cmake}
	step "cmake -G Ninja -B $bld -S ."
	mkdir -p build
	PATH="$PWD/.venv/bin:$PATH" cmake -G Ninja -B "$bld" -S . >build/setup.log 2>&1 ||
		{ echo "setup: cmake configure failed; see build/setup.log" >&2; exit 1; }
fi
[ -z "$failed" ] || exit 1
step "done. Put .venv/bin on PATH, then: cmake --build build/cmake --target check"
