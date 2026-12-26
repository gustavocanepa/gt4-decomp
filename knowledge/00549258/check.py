"""Check the low 32 bits of the four leaf functions compiled from typed.cpp."""

import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import match


def run(words, alignment, replacement):
    """Model this probe's instruction subset, including the return delay slot."""
    regs = [0xDEADBEEF] * 32
    regs[0] = 0
    regs[4] = 16 + alignment
    regs[5] = replacement
    memory = bytearray(80)
    field = regs[4] + 10
    memory[field:field + 4] = bytes.fromhex("11 22 33 44")
    delay_slot = None
    for i, word in enumerate(words):
        op = word >> 26
        rs, rt, rd = (word >> shift & 31 for shift in (21, 16, 11))
        fn = word & 63
        imm = word & 0xFFFF
        address = (regs[rs] + (imm ^ 0x8000) - 0x8000) & 0xFFFFFFFF
        if op == 9:  # addiu
            regs[rt] = address
        elif op == 12:  # andi
            regs[rt] = regs[rs] & imm
        elif op == 40:  # sb
            memory[address] = regs[rt] & 255
        elif op in (34, 38):
            merged = bytearray(regs[rt].to_bytes(4, "little"))
            start = address & ~3
            index = address - start
            if op == 34:  # lwl
                merged[3 - index:] = memory[start:address + 1]
            else:  # lwr
                merged[:4 - index] = memory[address:start + 4]
            regs[rt] = int.from_bytes(merged, "little")
        elif op == 0 and fn == 38:  # xor
            regs[rd] = regs[rs] ^ regs[rt]
        elif op == 0 and fn in (33, 45):  # addu, daddu
            regs[rd] = (regs[rs] + regs[rt]) & 0xFFFFFFFF
        elif op == 0 and fn == 37:  # or
            regs[rd] = regs[rs] | regs[rt]
        elif op == 0 and fn == 8 and rs == 31:  # jr ra
            delay_slot = i + 1
        elif word:
            raise ValueError(f"Unexpected instruction at word {i}: {word:#x}")
        regs[0] = 0
        if i == delay_slot:
            assert memory[field + 2] == replacement
            return regs[2]
    raise ValueError("Missing return or delay slot")


def main():
    blob, relocs, funcs = match.read_object(ROOT / "build/research/00549258/out.o")
    expected = {"narrow": [255, 255, 0, 0], "complete": [0] * 4, "observable": [0] * 4,
                "shipped": [0] * 4}
    assert not relocs and {name for name, _, _ in funcs} == set(expected)
    for name, offset, size in funcs:
        words = struct.unpack_from(f"<{size // 4}I", blob, offset)
        failures = []
        for alignment in range(4):
            # Only byte 2 changes, so the XOR must be zero outside bits 16..23.
            failures.append(sum(
                run(words, alignment, byte) != ((0x33 ^ byte) << 16)
                for byte in range(256)
            ))
        print(name, failures)
        assert failures == expected[name]


if __name__ == "__main__":
    main()
