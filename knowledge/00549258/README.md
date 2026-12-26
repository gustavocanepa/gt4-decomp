# 00549258 disc range lookup

[The function](../../src/network/unit_00494578/func_00549258.cpp) matches with `READ_LE32`
from [disc_record.h](../../include/disc_record.h), as do 00548E20, 00549130 and 004B1C70.
OpenAI Codex assisted with the first reconstruction, compiler experiments and documentation.

The wrapper clears the caller's two output words before calling 00549130 with
a path, volume base and null volume-size pointer. A failed lookup returns zero.
On success it adds the volume base to the little-endian extent at offset 2,
copies the byte count at offset 10 and returns one. The record belongs to the
shared directory buffer. The field names describe the inferred layout.

## Keep the whole field visible to the compiler

On a little-endian EE, `lwl` addressed at the last byte of an unaligned word
can read several bytes. For a field starting at address 2 modulo 4 it reads
bytes 2 and 3. Naming byte 3 alone allows a write to byte 2 to move relative
to that load. The macro makes the whole four-byte field the memory operand of
both loads (`lwl` addresses its last byte as `3+%1`). The second instruction
takes the partial result as a tied input.

[typed.cpp](typed.cpp) reads the length twice around a write through a byte
pointer and returns the XOR. This stresses the helper. The actual wrapper
reads each field once. [check.py](check.py) models the low 32 bits of the
emitted probe instructions, including the return delay slot. It tries every
replacement byte at each of four record alignments.

```sh
python tools/rtl_dumps.py knowledge/00549258/typed.cpp --out build/research/00549258
python knowledge/00549258/check.py
```

| High load declaration | Failures by record address modulo 4 (0, 1, 2, 3) |
|---|---|
| Last byte only | 255, 255, 0, 0 |
| Last byte and full field | 0, 0, 0, 0 |
| Last byte with volatile asm | 0, 0, 0, 0 |
| `READ_LE32` as in `disc_record.h` | 0, 0, 0, 0 |

For an aligned record, changing 0x33 to 0xaa should give 0x00990000.
The narrow version gives zero. In the scheduling dump the second high
load moves before the store. By global allocation it has become a copy
of the first high load. The complete input fixes this without volatile.

## Why the loads are volatile

Without `volatile` the same macro leaves differences in all four functions: 2 of 97
instructions in 00548E20, 2 of 74 in 00549130, 11 of 28 here and 12 of 177 in 004B1C70.
The maintainer accepted volatile asm for the real load pair, not as a general barrier.

00548FA8 CPU-copies a sector into D_0086D580 before returning a borrowed
entry. I found no independent requirement for observable reads of that copy.
The original macro spelling is unknown.
