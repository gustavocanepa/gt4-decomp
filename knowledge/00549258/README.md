# 00549258 disc range lookup

[The near miss](../../near_misses/func_00549258.cpp) differs in three of 28 instructions
with ee-gcc 2.96 and strict aliasing disabled. It remains outside the build.
OpenAI Codex assisted with reconstruction, compiler experiments and documentation.

The wrapper clears the caller's two output words before calling 00549130 with
a path, volume base and null volume-size pointer. A failed lookup returns zero.
On success it adds the volume base to the little-endian extent at offset 2,
copies the byte count at offset 10 and returns one. The record belongs to the
shared directory buffer. The field names describe the inferred layout.

## Reproduce the remaining difference

From the repository root with the project compiler and original ELF configured,
use the splat inventory. The inventory based only on direct calls can group
this function with 00549130. If needed, run `bash tools/splat.sh` followed by
`python tools/inventory.py` to identify the 112-byte span.

```sh
f=near_misses/func_00549258.cpp
python tools/match.py check 00549258 "$f"
python tools/alloc_table.py 00549258 "$f"
```

The first command should report a difference. At 0054929C the draft computes
the second field address in `$a0` while the original uses `$v0`. The two loads
at 005492A4 and 005492A8 use that register as their base. All other words agree.

The packed-word draft differed in ten rows. Its offsets folded into the loads.
With a shared cursor, the first scheduling pass moves only the extent address
above the null check. The later assignment must wait until the first read
has consumed the cursor. Both definitions then share one compiler temporary
and receive the same register. The success constant already occupies `$v0`
early in the first schedule, even though the final code sets it later.

## Keep the whole field visible to the compiler

On a little-endian EE, `lwl` addressed at the last byte of an unaligned word
can read several bytes. For a field starting at address 2 modulo 4 it reads
bytes 2 and 3. Naming byte 3 alone allows a write to byte 2 to move relative
to that load. The draft supplies the four-byte field as a memory input as
well as the addressing operand. The second instruction takes the partial
result as a tied input and names the record it reads.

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

For an aligned record, changing 0x33 to 0xaa should give 0x00990000.
The narrow version gives zero. In the scheduling dump the second high
load moves before the store. By global allocation it has become a copy
of the first high load. The complete input fixes this without volatile.

## Diagnostic for maintainer review

In a scratch copy, move the cursor declaration into READ_LE32, initializing
it with `const LittleEndian32 *cursor = &(record).field;`. Remove the cursor
parameter from the macro and both calls, and remove the outer declaration.
Keep the shared word and all memory operands. This gives 10 differing rows.
Changing both asm statements in that copy to `asm volatile` gives 0/28.
This also delays the success constant long enough for the local second
pointer to use `$v0`. The diagnostic is excluded from the submitted draft.

00548FA8 CPU-copies a sector into D_0086D580 before returning a borrowed
entry. I found no independent requirement for observable reads of that copy.
The same family of paired loads also occurs in the volume reader 00548E20
and the path lookup 00549130 (PR #148). The original macro spelling is unknown.
