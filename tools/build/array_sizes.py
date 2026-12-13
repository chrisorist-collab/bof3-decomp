"""Require named array bounds in game C sources, tracking outstanding conversions."""

import re
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from bof3.core.paths import ROOT
from harness import cparse

BASELINE = Path(__file__).with_name("array_sizes_exempt.txt")
# Match declarations at statement boundaries, including members, parameters,
# arrays of function pointers and the project's alias declaration wrapper.
DECL = re.compile(
    r"(?:^|(?<=[;{}(,]))[ \t]*(?:FAKE_ALIAS_DECL\(\s*)?"
    r"(?!(?:return|case|goto|else|sizeof|if|while|switch|for)\b)"
    r"(?:(?:extern|PORT\(const\)|static|typedef|register|const|volatile|signed|unsigned|struct|union|enum|long|short)\s+)*"
    r"[A-Za-z_]\w*(?:\s+|(?=\*))"
    r"(?:(?:const|volatile)\s+)*(?:\(\s*(?=\*))?(?:\*\s*(?:const\s+)?)*"
    r"(?P<name>[A-Za-z_]\w*)\s*(?P<dims>(?:\[[^\[\];]*\]\s*)+)",
    re.M,
)
DIM = re.compile(r"\[([^\]]*)\]")
LITERAL = re.compile(r"(?:0[xX][\da-fA-F]+|0[bB][01]+|\d+)[uUlL]*")


def violations(source: str) -> list[str]:
    """Count each bad dimension separately, even for repeated local names."""
    names = []
    for decl in DECL.finditer(cparse.strip_comments(source)):
        for bound in DIM.findall(decl["dims"]):
            if not bound.strip() or LITERAL.fullmatch(bound.strip()):
                names.append(decl["name"])
    return names


def scan() -> Counter[str]:
    sites = Counter()
    for path in cparse.tracked_c(ROOT):
        if path.startswith("include/platform/psx/psyq/"):
            continue
        source = cparse.read(ROOT, path)
        if "[" in source:
            sites.update(f"{path}:{name}" for name in violations(source))
    return sites


def main() -> int:
    sites = scan()
    if sys.argv[1:] == ["--list"]:
        print("\n".join(sorted(sites.elements())))
        return 0
    baseline = Counter(BASELINE.read_text().splitlines())
    for site in sorted((sites - baseline).elements()):
        print(f"{site}: use a named array bound")
    for site in sorted((baseline - sites).elements()):
        print(f"{site}: remove stale array size exemption")
    return int(sites != baseline)


if __name__ == "__main__":
    sys.exit(main())
