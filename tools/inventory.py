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
import project
import symbols

ROOT = match.ROOT
ASM_LIST = os.path.join(ROOT, "config", "asm_functions.txt")
NONCODE_LIST = os.path.join(ROOT, "config", "noncode_text_splits.txt")
INTERNAL_LIST = os.path.join(ROOT, "config", "internal_text_splits.txt")
EH_LIST = os.path.join(ROOT, "config", "eh_function_splits.txt")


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


def internal_text_splits():
    """Explicit reviewed case labels and the original jump tables that reference them."""
    if not os.path.exists(INTERNAL_LIST):
        return []
    entries = []
    with open(INTERNAL_LIST) as f:
        for line in f:
            parts = line.partition("#")[0].split()
            if parts:
                if len(parts) != 5:
                    raise ValueError("invalid internal split declaration")
                entries.append(tuple(int(v, 16) for v in parts[:4]) + (int(parts[4]),))
    return entries


def verified_internal_splits(funcs, entries, sections, text_addr, text, calls, sources, asm=()):
    """Validate the explicit case-label allowlist against the actual image.

    A splat glabel is not a separate entry merely because it has a name. A
    reviewed internal case must lie in its parent's span, be referenced by
    that parent's named jump table, have no independent source, call, or
    original address reference outside that table. Reject rather than silently
    changing the inventory if a declared case no longer satisfies the proof.
    """
    if not entries:
        return set()
    targets = {a for a, *_ in entries}
    if len(targets) != len(entries):
        raise ValueError("duplicate internal split declaration")
    sources, asm = set(sources), set(asm)
    refs = {a: [] for a in targets}
    for base, blob in sections:
        for address in targets:
            needle = struct.pack("<I", address)
            off = blob.find(needle)
            while off >= 0:
                if (base + off) % 4 == 0:
                    refs[address].append(base + off)
                off = blob.find(needle, off + 1)

    direct = {a: [] for a in targets}
    for index, (word,) in enumerate(struct.iter_unpack("<I", text)):
        pc = text_addr + index * 4
        op = word >> 26
        target = None
        if op in (2, 3):
            target = ((pc + 4) & 0xF0000000) | ((word & 0x3FFFFFF) << 2)
        elif (op in (1, 4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17)
              or (op in (0x10, 0x11, 0x12) and ((word >> 21) & 31) == 8)):
            offset = struct.unpack("<h", struct.pack("<H", word & 0xFFFF))[0]
            target = pc + 4 + offset * 4
        if target in targets:
            direct[target].append((pc, op))

    for addr, parent, end, table, count in entries:
        table_bytes = next((blob[table - base:table - base + count * 4]
                            for base, blob in sections
                            if base <= table and table + count * 4 <= base + len(blob)), b"")
        same_parent = {a for a, p, e, _, _ in entries if p == parent and e == end}
        good = (addr in funcs and parent in funcs and parent in sources
                and parent < addr < end and addr + funcs[addr][0] <= end
                and end in funcs
                and {a for a in funcs if parent < a < end} == same_parent
                and len(table_bytes) == count * 4
                and all(parent <= v < end and v % 4 == 0
                        for (v,) in struct.iter_unpack("<I", table_bytes))
                and addr not in sources and addr not in asm and not calls.get(addr, 0)
                and count > 0
                and any(f"jtbl_{table:08X}" in line for line in funcs[parent][1])
                and refs[addr]
                and all(table <= ref < table + count * 4 for ref in refs[addr])
                and all(parent <= pc < end and op != 3 for pc, op in direct[addr]))
        if not good:
            raise ValueError(f"internal split {addr:08X} no longer satisfies review evidence")
    return targets


def eh_function_splits():
    """Reviewed independent function starts identified by original EH frame records."""
    if not os.path.exists(EH_LIST):
        return []
    entries = []
    with open(EH_LIST) as f:
        for line in f:
            parts = line.partition("#")[0].split()
            if parts:
                if len(parts) != 6:
                    raise ValueError("invalid EH split declaration")
                entries.append(tuple(int(v, 16) for v in parts[:5]) + (parts[5],))
    return entries


def verified_eh_splits(funcs, entries, sections, text_addr, text, sources, asm=(),
                       resolve=symbols.address_of):
    """Require adjacent original absolute-address GCC EH FDEs with one shared CIE.

    The explicit reviewed symbol identifies a real function inside a splat span;
    both FDEs must independently describe their full code ranges. Only alignment
    NOPs may separate the FDE ranges from the next function start.
    """
    def read(addr, size):
        for base, blob in sections:
            if base <= addr and addr + size <= base + len(blob):
                return blob[addr - base:addr - base + size]
        raise ValueError("EH record outside original sections")

    def fde(addr):
        length, back, start, size = struct.unpack("<4I", read(addr, 16))
        if length < 12 or length % 4 or back == 0 or back > addr + 4:
            raise ValueError("invalid original EH FDE")
        read(addr, length + 4)
        cie = addr + 4 - back
        clen, cid = struct.unpack("<2I", read(cie, 8))
        if clen < 8 or clen % 4 or cid != 0 or cie + clen + 4 > addr:
            raise ValueError("invalid original EH CIE")
        # This review is specifically the old GCC absolute-address "eh" format.
        if read(cie + 8, 4) != b"\x01eh\x00":
            raise ValueError("unexpected original EH augmentation")
        read(cie, clen + 4)
        return start, size, cie, addr + length + 4

    sources, asm = set(sources), set(asm)
    starts = set()
    for parent, child, end, parent_fde, child_fde, name in entries:
        first, size1, cie1, next_fde = fde(parent_fde)
        second, size2, cie2, _ = fde(child_fde)
        def aligned_end(start, size, boundary):
            off = start + size - text_addr
            return (size >= 8 and size % 4 == 0 and start % 8 == 0
                    and boundary % 8 == 0 and boundary - start - size in (0, 4)
                    and 0 <= off <= boundary - text_addr <= len(text)
                    and not any(text[off:boundary - text_addr]))
        if not (child not in starts and child not in funcs and child not in asm
                and parent in funcs and parent in sources and end in funcs
                and parent < child < end and not any(parent < a < end for a in funcs)
                and first == parent and second == child and cie1 == cie2
                and next_fde == child_fde and resolve(name) == child
                and aligned_end(parent, size1, child) and aligned_end(child, size2, end)):
            raise ValueError(f"EH split {child:08X} no longer satisfies review evidence")
        starts.add(child)
    return starts


def inventory_rows(funcs, end, calls, noncode=(), internal=(), additional=()):
    # A reviewed internal case belongs to the surrounding function rather than
    # defining a boundary. Noncode splits still preserve their boundaries.
    starts = sorted((set(funcs) | set(additional)) - set(internal))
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
    _, sections = project.load_image()
    internal = verified_internal_splits(funcs, internal_text_splits(), sections, text_addr, text,
                                        calls, project.sources(refresh=True), asm_functions())
    additional = verified_eh_splits(funcs, eh_function_splits(), sections, text_addr, text,
                                    project.sources(), asm_functions())
    rows = list(inventory_rows(funcs, end, calls, noncode_text_splits(), internal, additional))
    if os.path.exists(match.FUNCTIONS):
        shutil.copy(match.FUNCTIONS, os.path.join(ROOT, "build", "functions_jal.csv"))
    with open(match.FUNCTIONS, "w", newline="") as f:
        out = csv.writer(f)
        out.writerow(["address", "max_size", "calls"])
        out.writerows(rows)
    print(f"{len(rows)} functions -> {match.FUNCTIONS}; {targets()} to decompile")


if __name__ == "__main__":
    main()
