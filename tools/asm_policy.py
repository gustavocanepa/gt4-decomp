#!/usr/bin/env python3
"""What inline assembly a decompiled source may contain.

Allowed: at most MAX_ASM single-instruction intrinsics the C compiler cannot express (e.g.
`sqrt.s`, `max.s`, `pcpyld`) in one source. Asm labels (`asm("_vt$3ios")`, symbol aliases) are not
instructions and are not counted.
Rejected: file-scope assembly, raw instruction words (`.word`), inline blocks of more than one
instruction, more than MAX_ASM instruction statements in one source (a body made of them is
assembly written in C, not decompiled code), and register-pinned variables
(`register T x asm("$3")`, a fakematch). Functions that were hand-written in assembly in the
original belong in config/asm_functions.txt and are counted separately, not as decompiled functions.

Sources that predate the limit are listed in config/asm_grandfathered.txt (one address per line);
they are skipped by the count check until they are rewritten or moved to asm_functions.txt, and
the list only ever shrinks.

The functions in config/asm_unaligned.txt store a VU0 value to an unaligned stack slot, which the
compiler cannot emit from C. In those only, `usd` and `usw` (one per statement) do not count towards
MAX_ASM. The project owner approved that list; do not add to it without asking.

The functions in config/asm_vu0.txt are VU0 vector code. In those only, VU0/COP2 instructions,
MMI instructions and `usd`/`usw` (one per statement, written as named macros, everything else in C)
do not count towards MAX_ASM. The project owner approved that list too.

The functions in config/asm_gp128.txt may call the named one-instruction GP preservation
helpers in ee_kernel.h. The owner approved these two ERX addresses in discussion #100.
No raw GP por assembly or other instruction exemption is added.

config/asm_hardware.txt pairs an address with the one helper of include/ee_hardware.h it may call
(the DMAC condition wait, the performance counter start). Each helper is one asm statement of
several instructions that C cannot express. The same assembly written in a source stays refused.

    asm_policy.py FILE...    print the violations; exit 1 if any
"""
import os
import re
import sys

MAX_ASM = 2
# Scalar and system operations the C compiler has no operator for. Like a compiler builtin, one of
# these may appear any number of times; they do not count towards MAX_ASM. Everything else (VU0 and
# COP2 instructions, MMI sequences, loads and stores) is a body written in assembly and counts.
INTRINSICS = {"sqrt.s", "rsqrt.s", "abs.s", "min.s", "max.s", "neg.s", "sync", "sync.l", "sync.p", "ei", "di",
              "plzcw", "pcpyld", "pcpyud", "pref", "mtc1", "mfc1", "cfc1", "ctc1"}
STRING = r'"(?:[^"\\]|\\.)*"'
ASM_BLOCK = re.compile(r'\b(?:__asm__|asm)\s*(?:volatile|__volatile__)?\s*\(\s*((?:' + STRING + r'\s*)+)')
FILE_SCOPE = re.compile(r'^(?:__asm__|asm)\s*\(', re.M)
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_grandfathered = None
GP128_HELPERS = re.compile(r"\b(?:ReadGp128|WriteGpPointer|RestoreGp128)\b")
HARDWARE_HELPERS = re.compile(r"\b(?:WaitDmacCondition|StartPerformanceCounters)\b")
UNALIGNED_STORES = {"usd", "usw"}
VECTOR = re.compile(r"(?:v[a-z0-9]+|qmfc2|qmtc2|lqc2|sqc2|cfc2|ctc2|usd|usw|"
                    r"p(?:cpy|ext|pac|add|sub|and|or|xor|nor|sll|srl|sra|max|min|rot|ex[ec]|inte|cgt|ceq|mfhl|mult|madd)"
                    r"[a-z0-9]*)(?:\.[a-z]+)*$")


def address_list(name):
    out = set()
    path = os.path.join(ROOT, "config", name)
    if os.path.exists(path):
        for line in open(path, encoding="utf-8"):
            w = line.split("#")[0].split()
            if w:
                out.add(int(w[0], 16))
    return out


def hardware_helpers():
    """{(address, helper)} of config/asm_hardware.txt."""
    out = set()
    path = os.path.join(ROOT, "config", "asm_hardware.txt")
    if os.path.exists(path):
        for line in open(path, encoding="utf-8"):
            w = line.split("#")[0].split()
            if len(w) == 2:
                out.add((int(w[0], 16), w[1]))
    return out


def grandfathered():
    global _grandfathered
    if _grandfathered is None:
        _grandfathered = address_list("asm_grandfathered.txt")
    return _grandfathered


def is_label(text):
    """asm("_vt$3ios") and friends name a symbol; they are not instructions."""
    t = text.strip()
    if not t:
        return True
    if re.search(r"\s", t):                       # an instruction has operands: `mtc1 %1, %0`
        return False
    return t.startswith("_") or "$" in t or re.match(r"(?:func|D)_[0-9A-Fa-f]{6,8}$", t) is not None


def statements(src):
    """The instruction texts of every inline asm statement in src."""
    out = []
    for m in ASM_BLOCK.finditer(src):
        text = "".join(s[1:-1] for s in re.findall(STRING, m.group(1)))
        if not is_label(text):
            out.append(text)
    return out


def violations(src, addr=None):
    out = []
    if re.search(r'(?<![\w)\]])\.word\b', src):  # not a member access such as state.word
        out.append("raw instruction words (.word)")
    if FILE_SCOPE.search(src) or re.search(r'\.globl|glabel', src):
        out.append("file-scope assembly")
    if fakematch(src):
        out.append("register variable pinned to a machine register (register ... asm(\"$n\")); "
                   "the original code did not choose its registers by hand")
    if GP128_HELPERS.search(src) and addr not in address_list("asm_gp128.txt"):
        out.append("ERX GP preservation helpers restricted to config/asm_gp128.txt")
    for name in sorted(set(HARDWARE_HELPERS.findall(src))):
        if (addr, name) not in hardware_helpers():
            out.append(f"hardware helper {name} restricted to config/asm_hardware.txt")
    count = 0
    exempt = INTRINSICS
    if addr is not None and addr in address_list("asm_unaligned.txt"):
        exempt = INTRINSICS | UNALIGNED_STORES
    vector = addr is not None and addr in address_list("asm_vu0.txt")
    for text in statements(src):
        insns = [s for s in re.split(r'\\n|[\r\n;]', text) if s.strip() and not s.strip().startswith(".")]
        # The SDK's enable-interrupts macro is the one two-instruction idiom allowed.
        if len(insns) > 1 and [s.strip() for s in insns] != ["sync", "ei"]:
            out.append(f"inline block of {len(insns)} instructions")
        first = text.strip().split()[0].lower() if text.strip() else ""
        if first == "por" and re.search(r"\$(?:gp|28)\b", text, re.I):
            out.append("full-width GP por must use the approved named helpers")
        if first not in exempt and not (vector and VECTOR.match(first)):
            count += 1
    if count > MAX_ASM and (addr is None or addr not in grandfathered()):
        out.append(f"{count} inline asm statements (at most {MAX_ASM}): a body made of them is assembly, "
                   "not decompiled code; if the original is hand-written assembly the function belongs in "
                   "config/asm_functions.txt")
    return out


def fakematch(src):
    return bool(re.search(r'register\s+[^;=]*(?:\basm|__asm__)\s*\(', src))


def address_of(path):
    m = re.search(r"func_([0-9A-Fa-f]{8})", os.path.basename(path))
    if m:
        return int(m.group(1), 16)
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import project
    for a, p in project.sources().items():
        if os.path.abspath(str(p)) == os.path.abspath(path):
            return a
    return None


if __name__ == "__main__":
    bad = 0
    for path in sys.argv[1:]:
        text = open(path, encoding="utf-8").read()
        v = violations(text, addr=-1)
        if v and any("inline asm statements" in x or "ERX GP preservation helpers" in x
                     or "hardware helper" in x for x in v):
            v = violations(text, addr=address_of(path))
        if v:
            bad += 1
            print(f"{path}: {'; '.join(v)}")
    sys.exit(1 if bad else 0)
