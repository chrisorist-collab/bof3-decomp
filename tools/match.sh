#!/bin/sh
# Compare one function's compiled bytes with the retail bytes, without the image link.
#
#   tools/match.sh <target> <function>      tools/match.sh exe/slus_004_22 Actor_ApplyVelocity
#   tools/match.sh <target>@<address>       tools/match.sh exe/slus_004_22@0x8015C9CC
#   tools/match.sh --diff <target>@<address>   also print the whole function side by side
#                                              (retail | candidate, "!" marks a differing line)
#   tools/match.sh --report <target>@<address>   the verdict plus one report: frame and instruction
#                                              counts, first divergence, differences by kind, the
#                                              register map, helpers in the body
#
# <function> is a symbol name, an address (8015C9CC, 0x8015C9CC) or func_<ADDR>.
#
# Exit 0: the function's .text bytes equal retail. Exit 1: they differ; the first differing
# instruction prints for retail and for the candidate. Exit 2: nothing was compared (the
# message says why and the next step).
#
# MATCH_SRC=FILE compiles FILE with the unit's command instead of the unit's source, into a
# private object, so several copies can be measured at once without touching the tree.
# MATCH_LOG=FILE also copies the compiler's output there (its warnings).
# MATCH_CAND_OUT=FILE also writes the candidate's bytes there.
# Only .text is compared, with the unit's own .rodata (jump table, string) and .data (a variable
# the unit defines) placed at their retail addresses; own .bss and gp-relative code are not
# covered. `check-<image>` stays the acceptance gate. Method and limits: docs/toolchain.md#matchsh.
set -eu
case "${1:-}" in
-h | --help) sed -n '2,23p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
esac
cd "$(dirname "$0")/.."

B=${BUILD_DIR:-build/cmake}
BIN=bin/internal/binutils

die() {
	printf 'match.sh: %s\n' "$*" >&2
	exit 2
}

show='' report=''
case "${1:-}" in
--diff) show=1; shift ;;
--report) report=1; shift ;;
esac
case $# in
1) case $1 in
	*@*) target=${1%@*} func=${1#*@} ;;
	*) die "usage: tools/match.sh <target> <function>   (or <target>@<address>)" ;;
	esac ;;
2) target=$1 func=$2 ;;
*) die "usage: tools/match.sh <target> <function>   (or <target>@<address>)" ;;
esac

flat=$(printf %s "$target" | tr / +)
payload=build/bin/$target.bin
ldscript=build/ld/$flat.ld
[ -d "config/$target" ] || die "unknown target '$target': no config/$target. Targets are the folders under config/ that hold a splat.yaml."
[ -f "$payload" ] || die "no retail bytes at $payload. Extract the disc: tools/setup.sh (see docs/toolchain.md#setup)."
[ -f "$ldscript" ] && [ -f "$B/build.ninja" ] || die "no build graph at $B. Run: cmake -G Ninja -B $B -S ."
[ -x "$BIN/objdump" ] || die "no $BIN. Run: tools/setup.sh"

# --- Function address ------------------------------------------------------------------

case $func in
0x*) hex=${func#0x} ;;
func_*) hex=${func#func_} ;;
*) hex=$func ;;
esac
case $hex in
[0-9A-Fa-f][0-9A-Fa-f][0-9A-Fa-f][0-9A-Fa-f][0-9A-Fa-f][0-9A-Fa-f][0-9A-Fa-f][0-9A-Fa-f]) ;;
*)
	hex=$(awk -v n="$func" '$1 == n { sub(/^0x/, "", $2); print $2; exit }' \
		"build/symbols/$flat.link" 2>/dev/null) || :
	[ -n "$hex" ] || die "no function '$func' in [$target] of config/symbols/<image>.toml. Give its address instead: tools/match.sh $target@0xADDRESS"
	;;
esac
addr=$(printf %08X "0x$hex")

# --- The unit: the C object whose asm file holds that address --------------------------

unit="" asmfile=""
for f in $(grep -lE "^ +/\* [0-9A-F]+ $addr " "build/asm/$target"/*.s 2>/dev/null || :); do
	u=${f##*/}
	u=${u%.s}
	if grep -qE "^ +src\+.*\+$u\.c\.o\(\.text\);" "$ldscript"; then
		unit=$u asmfile=$f
		break
	fi
done
[ -n "$unit" ] || die "$target@0x$addr is not in a C unit (no asm file with a C object in $ldscript): SDK, hand-written assembly, or a wrong address."
obj=$(awk -v u="$unit" '$1 ~ ("^src\\+.*\\+" u "\\.c\\.o\\(\\.text\\);$") { sub(/\(.*/, "", $1); print $1; exit }' "$ldscript")

# base, function name, file offset, size from the unit's asm
# shellcheck disable=SC2046 # the output is a few fields to split
set -- $(awk -v addr="$addr" '
	/^\.section/ { text = ($2 ~ /^\.text/); next }
	/^glabel / { g = $2; next }
	/^endlabel / { if (infn) { infn = 0 } next }
	$1 == "/*" && $5 == "*/" && text {
		if (base == "") base = $3
		if (g != "") { if ($3 == addr) { fname = g; foff = $2; cnt = 0; infn = 1 } g = "" }
		if (infn) cnt++
	}
	END { print base, fname, foff, cnt * 4 }' "$asmfile")
[ $# -eq 4 ] || die "no function starts at $target@0x$addr: $asmfile has that address inside another function or in a data row."
base=$1 fname=$2 foff=$3 size=$4
rel=$((0x$addr - 0x$base))

# --- Candidate object (ninja, the recorded edge) ---------------------------------------

src=$(printf %s "$obj" | sed 's/\.o$//; s/+/\//g')
[ -f "$src" ] || die "no source $src for $obj"
unit_stem=${src%.c}  # the compiled unit's repo path without the suffix, the form splat rows name
srcdir=$(dirname "$src")
cand=$obj
if [ -n "${MATCH_SRC:-}" ]; then
	[ -f "$MATCH_SRC" ] || die "no file MATCH_SRC=$MATCH_SRC"
	src=$MATCH_SRC
fi
if grep -Eq "^NON_MATCHING[^(]*[ *]$fname\(" "$src"; then
	cand=draft+${obj#src+}
	draft=1
else
	draft=
fi
log=$(mktemp "${TMPDIR:-/tmp}/match.XXXXXX")
tmp=$(mktemp -d "${TMPDIR:-/tmp}/match.XXXXXX")
trap 'rm -rf "$log" "$tmp"' EXIT
# A row is scored as the matching build lays out its unit: this draft as C, every other draft
# of the file as its INCLUDE_ASM branch, so their sizes cannot move this function.
only=
if [ -n "$draft" ] && [ "$(grep -cE '^NON_MATCHING[^(]*[ *][A-Za-z_][A-Za-z0-9_]*\(' "$src")" -gt 1 ]; then
	only=$tmp/${src##*/}
	awk -v keep="$fname" '
		function flush(  i, own) {
			own = 0
			for (i = 1; i <= nd; i++) if (d[i] ~ ("^NON_MATCHING[^(]*[ *]" keep "\\(")) own = 1
			other = 0
			for (i = 1; i <= nd; i++) if (d[i] ~ /^NON_MATCHING[^(]*[ *][A-Za-z_][A-Za-z0-9_]*\(/) other = 1
			if (own || !other) { for (i = 1; i <= nd; i++) print d[i]; for (i = 1; i <= ne; i++) print e[i]; return }
			for (i = 1; i <= nd; i++) print ""
			for (i = 1; i <= ne; i++) print (i == 1 || i == ne) ? "" : e[i]
		}
		blk == 0 && /^[ \t]*#[ \t]*ifdef NON_MATCHING[ \t]*$/ { blk = 1; depth = 0; nd = 1; ne = 0; d[1] = $0; next }
		blk == 0 { print; next }
		/^[ \t]*#[ \t]*if/ { depth++ }
		depth == 0 && blk == 1 && /^[ \t]*#[ \t]*else/ { blk = 2; e[++ne] = $0; next }
		depth == 0 && /^[ \t]*#[ \t]*endif/ { if (blk == 1) d[++nd] = $0; else e[++ne] = $0; flush(); blk = 0; next }
		/^[ \t]*#[ \t]*endif/ { depth-- }
		{ if (blk == 1) d[++nd] = $0; else e[++ne] = $0 }' "$src" >"$only"
fi
if [ -n "${MATCH_SRC:-}" ] || [ -n "$only" ]; then
	[ -n "$only" ] || only=$(realpath "$src")
	# The unit's recorded command on another source, into a private object: no tree file changes.
	co=$tmp/cand.o
	cmd=$(ninja -C "$B" -t commands "$cand" | tail -n 1 | sed 's/ -MMD -MP -MF [^ ]*//')
	cmd="${cmd% -c *} -I$(realpath "$srcdir") -c $only -o $co"
	(cd "$B" && BOF3_CC_CACHE=0 sh -c "$cmd") >"$log" 2>&1 || :
	[ -z "${MATCH_LOG:-}" ] || cp "$log" "$MATCH_LOG"
elif ! ninja -C "$B" "$cand" >"$log" 2>&1; then
	sed -n '1,40p' "$log" >&2
	die "ninja could not build $cand. Fix the compile error above; a new file or header needs: cmake -G Ninja -B $B -S ."
else
	co=$B/$cand
fi
if [ ! -s "$co" ]; then
	# A draft object is empty when the draft does not compile; run its command to show why.
	[ -n "$only" ] || cmd=$(ninja -C "$B" -t commands "$cand" | tail -n 1)
	(cd "$B" && sh -c "$(printf %s "$cmd" | sed 's/ --empty-on-failure//')") 2>&1 | sed -n '1,10p' >&2 || :
	die "the draft in $src does not compile (error above). Fix it and run again."
fi

# --- Candidate bytes -------------------------------------------------------------------

"$BIN/nm" -S "$co" >"$tmp/nm.txt"
# The function must come from C. The split assembly's `nonmatching` macro gives its address a
# `<name>.NON_MATCHING` alias, so its presence proves the object still holds the retail assembly
# whatever the build graph says about the object's inputs.
if awk -v n="$fname.NON_MATCHING" '$NF == n { found = 1 } END { exit !found }' "$tmp/nm.txt"; then
	die "$fname in $src is still INCLUDE_ASM$([ -z "$draft" ] || printf ' (the draft does not replace it)'): the object holds the retail assembly, not your C."
fi
# shellcheck disable=SC2046 # the output is a few fields to split
set -- $(awk -v n="$fname" '$NF == n && $(NF - 1) ~ /^[Tt]$/ && NF == 4 { print $1, $2; exit }' "$tmp/nm.txt")
[ $# -eq 2 ] || {
	there=$(awk -v r="$rel" 'function hex(s, n, i) { n = 0; for (i = 1; i <= length(s); i++) n = n * 16 + index("0123456789abcdef", tolower(substr(s, i, 1))) - 1; return n }
		NF == 4 && $3 ~ /^[Tt]$/ && $4 !~ /\.NON_MATCHING$/ && hex($1) == r { print $4; exit }' "$tmp/nm.txt")
	die "$co defines no text symbol '$fname'${there:+; the symbol at +0x$(printf %X "$rel") is '$there'}. The C name must equal the symbol in [$target] of config/symbols/<image>.toml: rename the definition in $src, or the symbol."
}
coff=$((0x$1)) csize=$((0x$2))

# Relocations in the function that point into the unit's own data (a section, or a symbol the
# object defines in .data/.rodata/.bss) or use the gp. The unit's own .rodata (a jump table, a
# string) and .data (a variable the unit defines) are placed at their retail addresses below; the
# rest is not covered.
refused=$("$BIN/objdump" -r -j .text "$co" | awk -v lo="$coff" -v hi="$((coff + csize))" '
	NR == FNR { if ($(NF - 1) ~ /^[DdBbRrGgSsCc]$/) own[$NF] = $(NF - 1); next }
	$2 ~ /^R_MIPS_/ {
		o = $1; n = 0
		for (i = 1; i <= length(o); i++) n = n * 16 + index("0123456789abcdef", tolower(substr(o, i, 1))) - 1
		if (n < lo || n >= hi) next
		if ($3 == ".rodata" || (($3 in own) && own[$3] ~ /^[Rr]$/)) { rodata = 1; next }
		if ($3 == ".data" || (($3 in own) && own[$3] ~ /^[Dd]$/)) { if (data == "") data = $3; next }
		if (($3 ~ /^\./ && $3 !~ /^\.text/) || $3 in own) { print "own " $3; exit }
		if ($2 ~ /GPREL|LITERAL|GOT/) { print "gp " $2; exit }
	}
	END { if (rodata) print "rodata"; if (data != "") print "data " data }' "$tmp/nm.txt" -)
rodata='' data=''
case $refused in
gp*) die "not covered: $fname uses the gp register (${refused#gp }); the partial link has no gp value. Run: cmake --build $B --target check-$flat" ;;
own*) die "not covered: $fname reads ${refused#own }, which its own unit defines outside .rodata and .data, and the partial link does not place it. Run: cmake --build $B --target check-$flat" ;;
esac
case $refused in rodata*) rodata=1 ;; esac
case $refused in *data\ *) data=${refused##*data } ;; esac

sec_align() { # <section>: the SUBALIGN of the link script section that places the object's <section>
	awk -v o="$obj($1);" '/SUBALIGN\(/ { a = $0; sub(/.*SUBALIGN\(/, "", a); sub(/\).*/, "", a) } $1 == o { print a; exit }' "$ldscript"
}
sec_row() { # <section>: the retail address of the unit's <section> row in splat.yaml, segment vram plus the row's offset; "dup" for several rows
	# A row names its source as layout.source_stem resolves it: a path from src/ when the name
	# has a folder, else the image folder. The unit is the compiled object's own path, so two
	# owners sharing a basename in different folders stay distinct.
	.venv/bin/python - "$target" "$unit_stem" "$1" <<'PY'
import re
import sys

sys.path.insert(0, "tools")
from bof3.resolve.ids import source_folder
from bof3.resolve.layout import source_stem

target, unit, sec = sys.argv[1:4]
src_dir = "src/" + source_folder(target)
row = re.compile(r"^      - \[0x([0-9a-fA-F]+), (\.[a-z]+), (.+)\]$")
n = v = start = vram = 0
with open(f"config/{target}/splat.yaml") as splat:
    for line in splat:
        if line.startswith("  - name:"):
            start = vram = 0
        elif line.startswith("    start:"):
            start = int(line.split()[1], 16)
        elif line.startswith("    vram:"):
            vram = int(line.split()[1], 16)
        else:
            m = row.match(line.rstrip("\n"))
            if m and m.group(2) == sec and source_stem(src_dir, m.group(3)) == unit:
                n += 1
                v = vram + int(m.group(1), 16) - start
if n == 1:
    print(f"{v:08X}")
elif n > 1:
    print("dup")
PY
}

# The unit's retail .rodata address and the SUBALIGN of the link script section that places it.
# A unit with no row or no placement has no .rodata in the retail image; its candidate then
# links at 0x10, where no retail instruction points, and shows as a difference.
rodata_addr=10 rodata_align=4
if [ -n "$rodata" ] && grep -qF "$obj(.rodata);" "$ldscript"; then
	rodata_align=$(sec_align .rodata)
	case $rodata_align in
	1 | 2 | 4 | 8 | 16) ;;
	*) die "not covered: $fname reads .rodata, and $ldscript gives no section alignment for $obj. Run: cmake --build $B --target check-$flat" ;;
	esac
	row=$(sec_row .rodata)
	[ "$row" != dup ] || die "not covered: $fname reads .rodata, and [$target] splat.yaml has several .rodata rows for $unit. Run: cmake --build $B --target check-$flat"
	[ -z "$row" ] || rodata_addr=$row
fi
# The unit's retail .data address, the same way. Without one row the address is unknown.
data_addr=10 data_align=4
if [ -n "$data" ]; then
	data_addr=$(sec_row .data)
	data_align=$(sec_align .data)
	case $data_addr:$data_align in
	'':* | dup:* | *:) die "not covered: $fname reads $data, which its own unit defines in .data, and [$target] splat.yaml and $ldscript do not give $unit one .data row with a section alignment. Run: cmake --build $B --target check-$flat" ;;
	esac
fi

# Partial link: .text at the unit's retail address; every other symbol from the maps.
.venv/bin/python tools/build/link_symbols.py --root . --build-dir "$B" --target "$target" --partial "$co" \
	--output "$tmp/syms.ld" || die "the symbol maps cannot resolve a name of $co (message above)."
{
	# .text at the unit's retail address, its .rodata and .data at theirs when the function reads
	# them (0x10 otherwise), everything else at 0x10.
	printf 'SECTIONS {\n  .text 0x%s : { *(.text) }\n' "$base"
	[ -z "$rodata" ] || printf '  .rodata 0x%s (NOLOAD) : SUBALIGN(%s) { *(.rodata .rodata.*) }\n' "$rodata_addr" "$rodata_align"
	[ -z "$data" ] || printf '  .data 0x%s (NOLOAD) : SUBALIGN(%s) { *(.data) }\n' "$data_addr" "$data_align"
	printf '  .rest 0x10 : { *(.data .sdata .rodata .rodata.* .lit4 .lit8 .sbss .bss .scommon COMMON) }\n  /DISCARD/ : { *(*) }\n}\n'
	for f in "build/asm/$target/undefined_syms_auto.txt" "build/asm/$target/undefined_funcs_auto.txt"; do
		[ ! -f "$f" ] || cat "$f"
	done
	cat "$tmp/syms.ld"
	# shellcheck disable=SC2046 # the output is a few fields to split
	awk '
		/^(glabel|dlabel|jlabel) / { g = $2; next }
		g != "" && $1 == "/*" && $5 == "*/" { printf "PROVIDE(%s = 0x%s);\n", g, $3; g = "" }' \
		"build/asm/$target"/*.s $(ls "asm/$target"/hand/*.s 2>/dev/null || :)
} >"$tmp/link.ld"
link() { LC_ALL=C "$BIN/ld" -EL -e 0 -T "$tmp/link.ld" -o "$tmp/cand.elf" "$co" >"$tmp/ld.log" 2>&1; }
if ! link; then
	# A name left over may be a variable a C data unit of this image defines. Find the unit
	# that covers the name's address in splat.yaml and take the symbol's address from that
	# object's layout; the name only picks the unit.
	for sym in $(sed -n "s/.*undefined reference to \`\(.*\)'\$/\1/p" "$tmp/ld.log" | sort -u); do
		hint=${sym##*_}
		case $hint in
		[0-9A-F][0-9A-F][0-9A-F][0-9A-F][0-9A-F][0-9A-F][0-9A-F][0-9A-F]) ;;
		*) continue ;;
		esac
		row=$(awk -v hint="$hint" '
			function hex(s,  n, i) { n = 0; s = tolower(s); sub(/^0x/, "", s); for (i = 1; i <= length(s); i++) n = n * 16 + index("0123456789abcdef", substr(s, i, 1)) - 1; return n }
			function dig(n,  s, i) { s = ""; for (i = 0; i < 8; i++) { s = substr("0123456789ABCDEF", n % 16 + 1, 1) s; n = int(n / 16) } return s }
			/^  - name:/ { start = vram = 0 }
			/^    start:/ { start = hex($2) }
			/^    vram:/ { vram = hex($2) }
			/^      - \[0x/ {
				l = $0; gsub(/[][,]/, " ", l); split(l, a, " ")
				if (a[3] !~ /^\./) next
				v = dig(vram + hex(a[2]) - start)
				if (v <= hint && v > best) { best = v; row = v " " a[3] " " a[4] }
			}
			END { print row }' "config/$target/splat.yaml") || row=
		set -- $row
		[ $# -eq 3 ] || continue
		dobj=${obj%+*.c.o}+$3.c.o
		ninja -C "$B" "$dobj" >/dev/null 2>&1 || continue
		"$BIN/nm" "$B/$dobj" |
			awk -v s="$sym" -v base="$1" -v want="$hint" -v sec="$2" '
				function hex(s,  n, i) { n = 0; s = tolower(s); for (i = 1; i <= length(s); i++) n = n * 16 + index("0123456789abcdef", substr(s, i, 1)) - 1; return n }
				function dig(n,  s, i) { s = ""; for (i = 0; i < 8; i++) { s = substr("0123456789ABCDEF", n % 16 + 1, 1) s; n = int(n / 16) } return s }
				$3 == s && $2 ~ (sec == ".data" ? "^[Dd]$" : sec == ".rodata" ? "^[Rr]$" : "^[Bb]$") && dig(hex(base) + hex($1)) == want { printf "PROVIDE(%s = 0x%s);\n", s, want }' >>"$tmp/link.ld"
	done
	# A C-defined variable with a plain name: take its address from the image's last link map.
	map=$B/$flat.map
	if [ -f "$map" ]; then
		for sym in $(sed -n "s/.*undefined reference to \`\(.*\)'\$/\1/p" "$tmp/ld.log" | sort -u); do
			awk -v s="$sym" '$2 == s && $1 ~ /^0x[0-9a-f]+$/ { printf "PROVIDE(%s = %s);\n", s, $1; exit }' "$map" >>"$tmp/link.ld"
		done
	fi
	link || {
		sed -n '1,6p' "$tmp/ld.log" >&2
		missing=$(sed -n "s/.*undefined reference to \`\(.*\)'\$/\1/p" "$tmp/ld.log" | sort -u | tr '\n' ' ')
		if [ -f "$map" ]; then
			die "link failed for $fname: ${missing}is in no map of [$target] in config/symbols/<image>.toml, build/asm/$target or $map. Add a row to [$target] of config/symbols/<image>.toml, then retry."
		fi
		die "link failed for $fname: ${missing}is in no map of [$target] in config/symbols/<image>.toml or build/asm/$target. If a C file of the image defines it, build the image once so its map exists (ninja -C $B $flat.bin), then retry; otherwise add a row to [$target] of config/symbols/<image>.toml."
	}
fi
"$BIN/objcopy" -O binary -j .text "$tmp/cand.elf" "$tmp/text.bin"

# --- Compare ---------------------------------------------------------------------------

take() { tail -c "+$(($2 + 1))" "$1" | head -c "$3"; }
take "$payload" $((0x$foff)) "$size" >"$tmp/retail.bin"
take "$tmp/text.bin" $((coff)) "$csize" >"$tmp/cand.bin"
[ -z "${MATCH_CAND_OUT:-}" ] || cp "$tmp/cand.bin" "$MATCH_CAND_OUT"

dis() { # <file> <address of byte 0>: one line per instruction
	"$BIN/objdump" -D -z -b binary -m mips:3000 -EL --adjust-vma="$2" "$1" |
		awk -F'\t' '/^ *[0-9a-f]+:\t/ { sub(/^ +/, "", $1); printf "%s  %s  %s %s\n", toupper($1), $2, $3, $4 }'
}

side_by_side() { # whole function, one row per instruction; "!" marks rows whose bytes differ
	dis "$tmp/retail.bin" "0x$addr" >"$tmp/r.txt"
	dis "$tmp/cand.bin" "0x$addr" >"$tmp/c.txt"
	awk 'NR == FNR { r[NR] = $0; n = NR; next }
		{ c[FNR] = $0; if (FNR > n) n = FNR }
		END {
			printf "  %-50s   %s\n", "retail", "candidate"
			for (i = 1; i <= n; i++) {
				a = (i in r) ? r[i] : ""; b = (i in c) ? c[i] : ""
				printf "%s %-50s | %s\n", (a == b ? " " : "!"), a, b
			}
		}' "$tmp/r.txt" "$tmp/c.txt"
}

finish() { # <exit code> <status>: with --report, the report after the verdict
	if [ -n "$report" ]; then
		side_by_side >/dev/null
		PYTHONPATH=tools .venv/bin/python -m bof3.report "$2" "$tmp/r.txt" "$tmp/c.txt" "$src" "$fname" "$target@0x$addr" || :
	fi
	exit "$1"
}
want=$(printf '%s' "$target@0x$addr $fname")
scope=".text only, relocations resolved against the symbol maps; check-$flat is the gate"
if [ "$coff" -ne "$rel" ]; then
	[ -z "$show" ] || side_by_side
	printf 'differs: %s starts at +0x%X in the candidate, retail +0x%X: code before it in the unit has another size\n' "$fname" "$coff" "$rel"
	finish 1 "offset differs"
fi
if cmp -s "$tmp/retail.bin" "$tmp/cand.bin"; then
	printf 'match: %s, %d bytes (%s)\n' "$want" "$size" "$scope"
	[ -z "$show" ] || side_by_side
	finish 0 match
fi
[ -z "$show" ] || side_by_side
n=$(cmp "$tmp/retail.bin" "$tmp/cand.bin" 2>/dev/null | awk '/differ: /{ sub(/,.*/, "", $5); print $5 }' || :)
if [ -n "$n" ]; then
	w=$(((n - 1) / 4 * 4))
	at=$(printf '0x%08X' $((0x$addr + w)))
	take "$tmp/retail.bin" "$w" 4 >"$tmp/r4.bin"
	take "$tmp/cand.bin" "$w" 4 >"$tmp/c4.bin"
	printf 'differs: %s, first difference at %s (+0x%X, instruction %d of %d)\n' "$want" "$at" "$w" $((w / 4 + 1)) $((size / 4))
	printf '  retail    %s\n' "$(dis "$tmp/r4.bin" "$at")"
	printf '  candidate %s\n' "$(dis "$tmp/c4.bin" "$at")"
else
	printf 'differs: %s, candidate is %d bytes, retail %d; the common bytes are equal\n' "$want" "$csize" "$size"
fi
[ "$csize" -eq "$size" ] || printf '  size: candidate 0x%X, retail 0x%X\n' "$csize" "$size"
printf '  (%s)\n' "$scope"
finish 1 differs
