#!/usr/bin/env python3
"""Function inventory from splat's split (tools/splat.sh) -> build/functions.csv.

find_functions.py only sees call targets (jal), so functions reached through pointers and vtables
were glued to the one before them. splat also finds those; this rebuilds the inventory from its
output, keeping the same columns: address, max_size (bytes up to the next function, padding
included) and calls (how many jal reach it, for ordering work by impact).

    inventory.py            write build/functions.csv (the old one is kept as functions_jal.csv)
    inventory.py --count    print the number of decompilation targets
"""
import csv
import os
import shutil
import struct
import sys

import build
import match

ROOT = match.ROOT
ASM_LIST = os.path.join(ROOT, "config", "asm_functions.txt")
NONCODE_LIST = os.path.join(ROOT, "config", "noncode_text_splits.txt")


def asm_functions():
    if not os.path.exists(ASM_LIST):
        return set()
    return {int(l.split()[0], 16) for l in open(ASM_LIST) if l.strip() and not l.startswith("#")}


def targets():
    """Number of functions to decompile: the inventory minus functions written in assembly."""
    with open(match.FUNCTIONS) as f:
        addrs = {int(r["address"], 16) for r in csv.DictReader(f)}
    return len(addrs - asm_functions())


def noncode_text_splits():
    """Explicitly reviewed data-only splits in .text (optional, per game)."""
    if not os.path.exists(NONCODE_LIST):
        return set()
    with open(NONCODE_LIST) as f:
        return {int(parts[0], 16) for line in f
                if (parts := line.partition("#")[0].split())}


def data_only_splat_entry(addr, lines):
    """An explicit data label with only word directives is not a function.

    Labels alone are not proof: some real code is emitted as word directives.
    The caller also requires an independently reviewed noncode declaration.
    The split itself keeps these bytes for the full build.
    """
    name = f"func_{addr:08X}"
    labels = {line.strip() for line in lines}
    if (f"dlabel {name}" not in labels or f"enddlabel {name}" not in labels
            or any(line.startswith("glabel ") for line in labels)):
        return False
    words = [line[m.end():].strip().split()
             for line in lines if (m := build.INSN.match(line))]
    return bool(words) and all(parts and parts[0] == ".word" for parts in words)


def inventory_rows(funcs, end, calls, noncode=()):
    starts = sorted(funcs)
    for i, addr in enumerate(starts):
        nxt = starts[i + 1] if i + 1 < len(starts) else end
        # Preserve every split boundary even when its entry is not code.
        if (addr in noncode and not calls.get(addr, 0)
                and data_only_splat_entry(addr, funcs[addr][1])):
            continue
        yield (f"0x{addr:08x}", nxt - addr, calls.get(addr, 0))


def main():
    if "--count" in sys.argv:
        print(targets())
        return
    funcs = build.splat_functions()
    if not funcs:
        sys.exit("no splat output: run tools/splat.sh first")
    text_addr, text = match.load_text()
    end = text_addr + len(text)
    calls = {}
    for (w,) in struct.iter_unpack("<I", text):
        if w >> 26 == 3:  # jal
            t = ((w & 0x3FFFFFF) << 2) | (text_addr & 0xF0000000)
            calls[t] = calls.get(t, 0) + 1
    rows = list(inventory_rows(funcs, end, calls, noncode_text_splits()))
    if os.path.exists(match.FUNCTIONS):
        shutil.copy(match.FUNCTIONS, os.path.join(ROOT, "build", "functions_jal.csv"))
    with open(match.FUNCTIONS, "w", newline="") as f:
        out = csv.writer(f)
        out.writerow(["address", "max_size", "calls"])
        out.writerows(rows)
    print(f"{len(rows)} functions -> {match.FUNCTIONS}; {targets()} to decompile")


if __name__ == "__main__":
    main()
