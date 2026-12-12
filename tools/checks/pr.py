# SPDX-License-Identifier: MIT
# Source: https://github.com/raulcorreia7/bof3/blob/132d3e9b511c9c8fbf371f9edb2efac3d0f07f27/tools/check_pr.py
# See LICENSE.pr for the MIT copyright and permission notice.
"""Fail when a pull request's title or body would land a commit that breaks the commit rules.

A squash merge lands the title as the commit header and the body as its message, so the check reads
PR_TITLE and PR_BODY: a `type(scope): subject` title, the template's What, Why and Checks sections
with text in each, and no attribution to a tool, model or co-author.
"""

import os
import re
import sys

TITLE = re.compile(r"[a-z]+(\([^()\s][^()]*\))?!?: \S(.*[^.\s])?")
SECTIONS = ("What", "Why", "Checks")
ATTRIBUTION = re.compile(
    r"co-authored-by:|\bgenerated with|claude\.ai/|chatgpt\.com/|\U0001F916"
    r"|\b(Claude|Anthropic|OpenAI|ChatGPT|Codex|Copilot|Gemini|Qwen|DeepSeek|GLM|Sonnet|Opus|Haiku)\b(?!\.md)",
    re.IGNORECASE,
)
COMMENT = re.compile(r"<!--.*?-->", re.DOTALL)


def problems(title, body):
    found = []
    if not TITLE.fullmatch(title):
        found.append(
            f"title {title!r} is not `type(scope): subject` with no final period"
        )
    text = COMMENT.sub("", body.replace("\r\n", "\n"))
    parts = re.split(r"^## +(\S.*?)\s*$", text, flags=re.MULTILINE)
    heads = parts[1::2]
    filled = {
        h for h, content in zip(heads, parts[2::2], strict=True) if content.strip()
    }
    if [h for h in heads if h in SECTIONS] != list(SECTIONS):
        found.append(
            f"body sections are {heads}, not ## What, ## Why, ## Checks in that order"
        )
    found += [
        f"body section {h} is empty" for h in SECTIONS if h in heads and h not in filled
    ]
    for field, value in (("title", title), ("body", text)):
        for match in ATTRIBUTION.finditer(value):
            found.append(
                f"{field} names {match[0]!r}: no attribution to a tool, model or co-author"
            )
    return found


def main():
    found = problems(os.environ.get("PR_TITLE", ""), os.environ.get("PR_BODY", ""))
    for line in found:
        print(f"check_pr: {line}", file=sys.stderr)
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(main())
