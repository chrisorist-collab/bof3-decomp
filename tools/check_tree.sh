#!/bin/sh
# Reject tracked retail media, files over 1 MiB (config/symbols/<image>.toml, the append-only tables: 4 MiB), relative includes or imports, relative splat rows, old-style (K&R) definitions, and what tools/checks/sources.py rejects: struct members of enum type, prototypes that differ from their definition, sources no image layout compiles. Needs no build inputs.
set -eu
case "${1:-}" in
-h | --help) sed -n '2,2p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
esac
cd "$(dirname "$0")/.."

size_list() {
	if stat -c '%s %n' . >/dev/null 2>&1; then
		git ls-files -z | xargs -0 stat -c '%s %n'
	else
		git ls-files -z | xargs -0 stat -f '%z %N'
	fi
}
bad=$(size_list | awk '{
	name = substr($0, length($1) + 2)
	limit = (name ~ /^config\/symbols\/[^\/]+\.toml$/ || name == "exports/port_manifest.json") ? 4194304 : 1048576
	if ($1 > limit || tolower(name) ~ /\.(bin|iso|img|cue|exe|psx|7z|mdf|ccd|ecm)$/) print name
}')
if [ -n "$bad" ]; then
	echo "check-tree: retail data or oversized files tracked:"
	echo "$bad"
	echo "check-tree: run: git rm --cached <file>, and keep game data under inputs/ or build/"
	exit 1
fi

# Includes start at a root (src/ or include/), as in "overlays/area/X.h"; Python imports name the package.
relative=$(git grep -nE '#[[:space:]]*include[[:space:]]+"\.\.?/' -- src include ':!include/platform/psx/psyq'
	git grep -nE '^[[:space:]]*from \.+[A-Za-z_]* import' -- '*.py') || true
if [ -n "$relative" ]; then
	echo "check-tree: relative includes or imports:"
	echo "$relative"
	echo "check-tree: include from the source root (\"overlays/area/X.h\") and import as bof3.<module>"
	exit 1
fi
# One object has one C name: an asm label binds a second identifier to a symbol (`extern u8 x_byte __asm__("x");`).
labelled=$(git grep -nE '(__asm__|\basm)[[:space:]]*\([[:space:]]*"[A-Za-z_]' -- src include ':!include/platform/psx/psyq') || true
if [ -n "$labelled" ]; then
	echo "check-tree: asm labels on declarations:"
	echo "$labelled"
	echo "check-tree: declare the object once under its own name; where the bytes need another view, write it at the use site"
	exit 1
fi
# A splat row names a source outside its image folder by its path from src/ (engine/sound/SND_Init), never with ../.
dotted=$(git grep -nE '^[[:space:]]+- \[0x[0-9A-Fa-f]+, (c|\.rodata), \.\./' -- ':(glob)config/**/splat.yaml') || true
if [ -n "$dotted" ]; then
	echo "check-tree: relative splat rows:"
	echo "$dotted"
	echo "check-tree: name the row by its path from src/: engine/sound/SND_Init"
	exit 1
fi
# A definition takes its parameter types in the parentheses: an old-style one names only identifiers there (`f(void)` is ANSI) and declares them before its brace.
oldstyle=$(git grep -lzE '^[A-Za-z_].*[A-Za-z_][A-Za-z0-9_]*\([[:space:]]*[A-Za-z_][A-Za-z0-9_]*([[:space:]]*,[[:space:]]*[A-Za-z_][A-Za-z0-9_]*)*[[:space:]]*\)' -- src include ':!include/platform/psx/psyq' | xargs -0 -r awk '
	FNR == 1 { head = "" }
	head != "" {
		if ($0 ~ /^[[:space:]]*\{/) { if (decls) print head; head = ""; next }
		if ($0 ~ /^[[:space:]]*[A-Za-z_][A-Za-z0-9_ *]*[A-Za-z0-9_\]][[:space:]]*;[[:space:]]*$/) { decls = 1; next }
		head = ""
	}
	/^[A-Za-z_]/ && $0 !~ /;[[:space:]]*$/ {
		s = $0
		gsub(/\([[:space:]]*void[[:space:]]*\)/, "", s)
		if (s ~ /[A-Za-z_][A-Za-z0-9_]*\([[:space:]]*[A-Za-z_][A-Za-z0-9_]*([[:space:]]*,[[:space:]]*[A-Za-z_][A-Za-z0-9_]*)*[[:space:]]*\)/) { head = FILENAME ":" FNR ": " $0; decls = 0 }
	}') || true
if [ -n "$oldstyle" ]; then
	echo "check-tree: old-style definitions:"
	echo "$oldstyle"
	echo "check-tree: write the types in the parameter list: s16 x as a parameter, or wide parameters and narrowing locals (s16 x = raw_x;)"
	exit 1
fi
# Lists the decompiler locals (temp_, var_, phi_, saved_reg_) that a file has at HEAD and lacks at the base.
local_locals() {
	tmp=$(mktemp)
	tmp2=$(mktemp)
	git diff -M --name-status "$base...HEAD" -- src include | while IFS='	' read -r st a b; do
		case $st in
		A) old='' new=$a ;;
		D) continue ;;
		R*) old=$a new=$b ;;
		*) old=$a new=$a ;;
		esac
		if [ -n "$old" ]; then git show "$base:$old" >"$tmp" 2>/dev/null || : >"$tmp"; else : >"$tmp"; fi
		git show "HEAD:$new" >"$tmp2" 2>/dev/null || : >"$tmp2"
		awk -v f="$new" -v re='(temp|var|phi|saved_reg)_[a-z0-9]+' '
			FILENAME == ARGV[1] { s = $0; while (match(s, re)) { known[substr(s, RSTART, RLENGTH)] = 1; s = substr(s, RSTART + RLENGTH) }; next }
			{ s = $0; while (match(s, re)) { if (!(substr(s, RSTART, RLENGTH) in known)) { print f ":" FNR ": " $0; break }; s = substr(s, RSTART + RLENGTH) } }
		' "$tmp" "$tmp2"
	done
	rm -f "$tmp" "$tmp2"
}

# Source rules on the lines a change adds, against the base ref. A line the formatter only re-aligns is not added.
base=${1:-}
if [ -n "$base" ]; then
	bad=0
	# An added line that a removed line matches once the called names are dropped is a renamed call, not new.
	words_file=$(mktemp)
	git diff -w -U0 "$base...HEAD" -- src include >"$words_file"
	# A `Renamed: <old> -> <new>` line in a commit message maps the removed lines to the new names.
	pool_file=$(mktemp)
	(cd tools && python3 -m bof3.symbols.renames "$base") <"$words_file" >"$pool_file"
	added=$(awk '
		function key(s) { gsub(/[A-Za-z_][A-Za-z0-9_]*\(/, "(", s); gsub(/[ \t]+/, "", s); return s }
		NR == FNR { if ($0 ~ /^-[^-]/) pool[key(substr($0, 2))]++; next }
		$0 ~ /^\+[^+]/ { k = key(substr($0, 2)); if (pool[k] > 0) pool[k]--; else print }
	' "$pool_file" "$words_file" || true)
	rm -f "$words_file" "$pool_file"
	# A literal that a removed line of the diff already holds is moved or renamed, not new.
	diff_file=$(mktemp)
	git diff -U0 "$base...HEAD" -- src include >"$diff_file"
	fresh=$(awk '
		function isaddr(t,   h) { h = toupper(substr(t, 3)); while (length(h) < 8) h = "0" h; return h ~ /^(80[01]|1F80[0-2]|A0[01]|BFC)/ }
		function lits(s, out,   n, t) { n = 0; while (match(s, /0x[0-9A-Fa-f]{7,8}/)) { t = substr(s, RSTART, RLENGTH); if (isaddr(t)) out[++n] = t; s = substr(s, RSTART + RLENGTH) } return n }
		NR == FNR { if ($0 ~ /^\+\+\+ /) f = $0; else if ($0 ~ /^-[^-]/) { n = lits($0, a); for (i = 1; i <= n; i++) pool[a[i]]++ } next }
		$0 ~ /^\+\+\+ / { f = $0; next }
		$0 ~ /^\+[^+]/ { n = lits($0, a); keep = 0
			for (i = 1; i <= n; i++) if (pool[a[i]] > 0) pool[a[i]]--; else keep = 1
			if (keep) print }
	' "$diff_file" "$diff_file" || true)
	rm -f "$diff_file"
	rule() {
		case $2 in "raw address") src=$fresh ;; *) src=$added ;; esac
		printf '%s\n' "$src" | grep -nE "$1" | head -n 5 | while IFS= read -r l; do
			echo "check-tree: $2: $l"
		done
	}
	for spec in 'asm\("\$|register pin' 'goto L[0-9A-Fa-f]{4,}|decompiler label' \
		'\bsp[0-9][0-9A-F]*\b|stack-offset name' '\bSELF_BYTES\b|\(\(u8 ?\*\) ?g_Self\)|task read by offset' \
		'\bFIELD(_PTR)?\b|removed offset macro, write typed struct or array members' \
		'\bM2C_|m2c macro' '\bFAKE_ORDER_LOCK|removed spelling, write a plain do { } while (0)' '0x[0-9A-Fa-f]{7,8}|raw address'; do
		out=$(rule "${spec%|*}" "${spec##*|}")
		if [ -n "$out" ]; then
			printf '%s\n' "$out"
			bad=1
		fi
	done
	# A decompiler local is new to its file when the base copy of the file (following renames) lacks it.
	locals=$(local_locals)
	if [ -n "$locals" ]; then
		printf '%s\n' "$locals" | sed 's/^/check-tree: decompiler local: /'
		bad=1
	fi
	# A prototype added to a header must be the only declaration of that name in a visible header.
	dups=$(python3 - "$base" <<'PY'
import os
import re
import subprocess
import sys

base = sys.argv[1]
grep = subprocess.run(
    [
        "git",
        "grep",
        "-E",
        r"^[[:space:]]*[A-Za-z_][A-Za-z0-9_ *]*[ *][A-Za-z_][A-Za-z0-9_]*\([^;]*\);[[:space:]]*$",
        "HEAD",
        "--",
        "include",
        "src",
    ],
    capture_output=True,
    text=True,
    errors="replace",
    check=False,
)
decl_re = re.compile(
    r"^[ \t]*[A-Za-z_][A-Za-z0-9_ *]*[ *]([A-Za-z_][A-Za-z0-9_]*)\([^;]*\);[ \t]*$"
)
by_fn: dict[str, set[str]] = {}
for row in grep.stdout.splitlines():
    if not row.startswith("HEAD:"):
        continue
    path, _, text = row[5:].partition(":")
    if not path.endswith(".h"):
        continue
    match = decl_re.match(text)
    if match:
        by_fn.setdefault(match.group(1), set()).add(path)

diff = subprocess.run(
    ["git", "diff", "-U0", f"{base}...HEAD", "--", "include", "src"],
    capture_output=True,
    text=True,
    errors="replace",
    check=False,
)
added_fn_re = re.compile(r"^[A-Za-z_][A-Za-z0-9_ *]*[ *]([A-Za-z_][A-Za-z0-9_]*)\(")
cur_file = ""
for raw in diff.stdout.splitlines():
    if raw.startswith("+++ b/"):
        cur_file = raw[6:]
        continue
    if not (raw.startswith("+") and not raw.startswith("++") and cur_file.endswith(".h")):
        continue
    line = raw[1:]
    if re.match(r"^[ \t]*#", line) or re.search(r"MATCH|static inline|typedef", line):
        continue
    if not re.search(r";[ \t]*$", line):
        continue
    match = added_fn_re.match(line)
    if not match:
        continue
    fn = match.group(1)
    hits: list[str] = []
    for other in sorted(by_fn.get(fn, ())):
        if other == cur_file:
            continue
        if cur_file.startswith("include/"):
            if other.startswith("include/"):
                hits.append(other)
        elif other.startswith("include/"):
            hits.append(other)
        else:
            other_dir = os.path.dirname(other)
            if other_dir != os.path.dirname(cur_file) and cur_file.startswith(
                other_dir + "/"
            ):
                hits.append(other)
    if hits:
        print(
            f"check-tree: duplicate declaration: {cur_file} declares {fn}, also in {' '.join(hits)}"
        )
PY
	)
	if [ -n "$dups" ]; then
		echo "$dups"
		bad=1
	fi
	# A new header that carries a guard names it from its path.
	guards=$(git diff --name-only --diff-filter=A "$base...HEAD" -- 'include/*.h' 'src/*.h' |
		while IFS= read -r f; do
			guard=$(sed -n '1,20s/^#ifndef[[:space:]]\+\([A-Za-z0-9_]*\).*/\1/p' "$f" | head -n 1)
			[ -n "$guard" ] || continue
			case $f in
			include/*)
				want=$(printf '%s' "${f#include/}" | tr '[:lower:]./' '[:upper:]__')
				[ "$guard" = "$want" ] || echo "check-tree: header guard: $f guard $guard should be $want"
				;;
			src/overlays/*/*/*/*.h | src/engine/*/*/*.h)
				dir=$(dirname "$f")
				slot=$(basename "$dir")
				arch=$(basename "$(dirname "$dir")")
				suffix=$(printf '%s_%s_H' "$arch" "$slot" | tr '[:lower:]' '[:upper:]')
				case $guard in
				OVERLAY_*"$suffix") ;;
				*) echo "check-tree: header guard: $f guard $guard should end $suffix" ;;
				esac
				;;
			src/overlays/*/*.h)
				family=$(basename "$(dirname "$f")")
				prefix=$(printf '%s_' "$family" | tr '[:lower:]' '[:upper:]')
				case $guard in
				"$prefix"*) ;;
				*) echo "check-tree: header guard: $f guard $guard should start $prefix" ;;
				esac
				;;
			src/logo/*.h)
				case $guard in
				LOGO_*) ;;
				*) echo "check-tree: header guard: $f guard $guard should start LOGO_" ;;
				esac
				;;
			esac
		done)
	if [ -n "$guards" ]; then
		echo "$guards"
		bad=1
	fi
	# A body added to a header must not duplicate one that another header already defines.
	shared=$(git diff --diff-filter=A --name-only "$base...HEAD" -- 'src/*.h' 'src/*.inc.c' | while IFS= read -r h; do
		grep -oE '^MATCH [^(]* \**([A-Za-z_][A-Za-z0-9_]*)\(' "$h" |
			sed -E 's/.*[ *]([A-Za-z_0-9]+)\($/\1/' |
			while IFS= read -r fn; do
				git grep -lE "^MATCH .*[ *]$fn\(" HEAD -- 'src/*.h' 'src/*.inc.c' | sed 's/^HEAD://' | grep -vx "$h" |
					while IFS= read -r o; do echo "check-tree: shared-body: $h defines $fn, already defined in $o"; done
			done
	done)
	if [ -n "$shared" ]; then
		echo "$shared"
		bad=1
	fi
	# A .c file gains no `extern` line (a declaration lives in a header; a shared `.inc.c` counts as its header).
	externs='^[[:space:]]*extern[[:space:]]'
	extern_now=$(git grep -hcE "$externs" -- 'src/*.c' ':!src/*.inc.c' | awk '{n += $1} END {print n + 0}')
	extern_before=$(git grep -hcE "$externs" "$base" -- 'src/*.c' ':!src/*.inc.c' | awk '{n += $1} END {print n + 0}')
	if [ "$extern_now" -gt "$extern_before" ]; then
		echo "check-tree: $((extern_now - extern_before)) more extern lines in .c files than $base; declare the symbol in a header"
		bad=1
	fi
	[ "$bad" = 0 ] || exit 1
fi
python3 tools/checks/sources.py
echo "check-tree: ok"
