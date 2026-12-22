# bof3-decomp front door: thin wrappers over CMake + Ninja (the build graph) and tools/*. No logic lives here.
# Run `make help`. Without make: tools/README.md lists every `cmake --build build/cmake --target <name>`.

SHELL := bash
.SHELLFLAGS := -eu -o pipefail -c
.DELETE_ON_ERROR:
MAKEFLAGS += --no-builtin-rules
.DEFAULT_GOAL := help

# The pinned Ninja and formatters in .venv win over the host's, so every step sees one version.
export PATH := $(CURDIR)/.venv/bin:$(PATH)

BLD ?= build/cmake
JOBS ?= $(shell nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
SETUP_ARGS ?= --dev
FUNC ?=
CMAKE := cmake
CTEST := ctest
COMPILE = $(CMAKE) --build $(BLD) -j $(JOBS)

.PHONY: help setup sync doctor build check check-fast gate test format lint clean distclean \
  archives disc verify-disc checksums report match native need-cmake need-payloads need-disc

help: ## List the targets (default).
	@echo "bof3-decomp: CMake + Ninja builds the images; make only names the steps."
	@awk -F':.*## ' '/^[a-z%-]+:.*## /{gsub(/%/,"<image>",$$1); printf "  %-14s %s\n", $$1, $$2}' $(MAKEFILE_LIST)
	@echo "Variables: JOBS=$(JOBS) (parallel jobs), SETUP_ARGS='$(SETUP_ARGS)' (tools/setup.sh options), CHECK=1 (format: verify only),"
	@echo "  FUNC='<target>@0x<ADDR>' or '<target> <Name>' (match), BLD=$(BLD) (CMake build folder), BOF3_CLI=<path> (optional external bof3 command)."

need-cmake:
	@command -v $(CMAKE) >/dev/null 2>&1 || { echo "make: CMake is missing. Install cmake (3.24+) and ninja, then run: make setup" >&2; exit 1; }
	@command -v ninja >/dev/null 2>&1 || { echo "make: Ninja is missing. Run: make setup" >&2; exit 1; }
need-payloads: need-cmake
	@[ -x .venv/bin/python ] && [ -x toolchains/gcc-2.7.2-psx/gcc ] || { echo "make: the Python environment or the compiler is missing. Run: make setup" >&2; exit 1; }
	@[ -d build/bin ] || [ -d build/disc ] || { echo "make: no extracted disc (build/disc). Put your disc in inputs/external, then run: make setup" >&2; exit 1; }
need-disc: need-payloads
	@[ -d build/disc ] || { echo "make: build/disc is missing. Put your disc in inputs/external, then run: make setup" >&2; exit 1; }
# CMake is configured by setup; configure it once when only the folder is missing.
$(BLD)/build.ninja: | need-cmake
	$(CMAKE) -G Ninja -B $(BLD) -S .

setup: ## Install the toolchain, extract the disc, configure CMake (SETUP_ARGS).
	tools/setup.sh $(SETUP_ARGS)

sync: ## Align the initialized submodules with their recorded commits.
	git submodule sync --recursive
	git submodule update --checkout --recursive

doctor: ## List the host tools setup needs and which are missing.
	tools/setup.sh --dev --check

build: need-payloads $(BLD)/build.ninja ## Build every image.
	$(COMPILE)

check: need-payloads $(BLD)/build.ninja ## Build every image and compare each with its retail SHA-1.
	$(COMPILE) --target check

check-%: need-payloads $(BLD)/build.ninja ## Check one image or one CMake check, for example check-exe+slus_004_22.
	$(COMPILE) --target check-$*

archives: need-disc $(BLD)/build.ninja ## Repack every EMI archive with the built images in place.
	$(COMPILE) --target archives

disc: need-disc $(BLD)/build.ninja ## Rebuild the disc in build/disc-rebuild and compare every file and both tracks.
	$(COMPILE) --target disc

verify-disc: need-disc ## Check your disc dump and its extracted files against the manifest.
	.venv/bin/python tools/build/disc.py verify --no-images

checksums: need-disc ## Verify every disc file and built image against config/disc.toml.
	.venv/bin/python tools/build/disc.py verify

report: need-payloads $(BLD)/build.ninja ## Write build/report.json, the status site input (needs objdiff-cli).
	$(COMPILE) --target report

match: need-payloads $(BLD)/build.ninja ## Compare one function with retail: make match FUNC=exe/slus_004_22@0x8015C9CC.
	@[ -n "$(FUNC)" ] || { echo "make: set FUNC='<target>@0x<ADDR>' or FUNC='<target> <Name>'" >&2; exit 1; }
	tools/match.sh $(FUNC)

native: need-cmake $(BLD)/build.ninja ## Build the optional native (host C) program; print what blocks its link.
	$(COMPILE) --target native-report

test: need-cmake $(BLD)/build.ninja ## Run the tool tests (pytest, from setup --dev).
	$(CTEST) --test-dir $(BLD) --output-on-failure -j $(JOBS)

format: ## Format C, Python, TOML and Markdown; CHECK=1 only verifies.
	tools/format.sh $(if $(filter 1,$(CHECK)),--check)

lint: ## Verify formatting, include layers, seam hygiene, and branch hygiene.
	tools/format.sh --check
	python3 tools/checks/include_layers.py
	python3 tools/checks/port_seams.py
	python3 tools/checks/branch_hygiene.py

check-fast: need-cmake $(BLD)/build.ninja ## Run fast disc-free checks (lint, pytest, native-smoke).
	$(MAKE) lint
	$(MAKE) test
	$(COMPILE) --target native-smoke

gate: need-cmake $(BLD)/build.ninja ## Run the full pre-push gate via tools/pre_push.sh (commit first).
	$(COMPILE) --target pre-push

clean: ## Remove built objects, images, the report and scratch; keep the disc, venv, CMake setup and split cache.
	if [ -f $(BLD)/build.ninja ]; then $(CMAKE) --build $(BLD) --target clean >/dev/null; fi
	rm -rf work build/report.json build/pre-push $(BLD)/build.ninja

distclean: clean ## Also remove the CMake folder and .venv; keep the disc and toolchains.
	rm -rf $(BLD) .venv
