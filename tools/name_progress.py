#!/usr/bin/env python3
"""Count descriptive function source names separately from address and RTTI placeholders."""
import re
from collections import Counter
from pathlib import Path

SRC = Path(__file__).resolve().parents[1] / "src"


def category(stem):
    if re.fullmatch(r"func_[0-9A-Fa-f]{8}", stem):
        return "address"
    if re.search(r"__(?:virtual|structor)_\d+$", stem):
        return "RTTI slot"
    if re.search(r"__global_[0-9A-Fa-f]{8}$", stem):
        return "global address"
    return "named"


def counts(root=SRC):
    return Counter(category(p.stem) for p in root.rglob("*") if p.suffix in (".c", ".cpp"))


if __name__ == "__main__":
    tally = counts()
    total = sum(tally.values())
    if not total:
        raise SystemExit("No function sources found")
    print(f"Named function files {tally['named']:,} / {total:,} ({tally['named'] / total:.2%})")
    for kind in ("address", "RTTI slot", "global address"):
        print(f"  {kind} placeholders {tally[kind]:,}")
