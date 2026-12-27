# Original SDK break-stub inventory audit (2026-12-27)

Two remaining inventory spans are formed solely of the same hand-written
trap/identifier pairs used by the neighboring SDK kernel-call stubs already
listed in `config/asm_functions.txt` (0058B300, 0058B320, 0058B360 and
005C1D30). Inspecting the original executable establishes that they are not
ordinary C/C++ bodies, independently of the difficulty of matching them.

| Inventory start | Span | Original contents |
|---|---:|---|
| 0058B2B0 | 0x50 bytes | Four break/identifier pairs (0x34..0x37), six nops, three further pairs (0x03, 0x04, 0x06). |
| 0058B370 | 0x34 bytes | Six break/identifier pairs (0x16, 0x17, 0x18, 0x19, 0x1C, 0x20), then one nop. |

Each pair is a `break 0,1` and an `addiu $zero,$zero,N`; the second
instruction is an identifier, not an arithmetic calculation. There is no
ordinary function body or return at either inventory start. The next
inventory start after the first span is 0058B300, itself an already-excluded
trap run. The separate matched getter at 0058B3B8 is not included in the
second span.

Direct jump/call references to 0058B2B0 occur at 005865E8, 0058809C, 005883C8
and 005887E8; aligned original words at 0068B9DC and 0068B9F8 contain
0058B2D8 and 0058B2E8, inside the same run. Direct references to 0058B370
occur at 0057713C and 00583A5C. These are actual SDK stub targets, not
unreachable padding; the existing source call via 00576B78 to the next
run 0058B300 further corroborates the convention. No individual entry is
claimed to be an original C function.

The two spans are classified as original assembly using the established
project mechanism, not counted as recovered code. The matched/source-linked
function count is unchanged; only the number of C/C++ targets and the
separate original-assembly count change. The full linked image must still
reproduce the original code and data.
