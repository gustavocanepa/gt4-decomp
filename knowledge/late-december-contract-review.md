# Late December contract review

The recovered source forms are descriptive. The following observations distinguish
matching the original executable from a future portable implementation.

- `001CFD50`: the original reads the low word of the stack key before writing
  it, replaces bits 0 through 24 and leaves bits 25 through 31 indeterminate.
  Its filename codec consumes those bits. The matching target preserves this
  original defect; it does not assign an invented value. The key now has the
  eight-byte storage required by the callee. A portable version should
  initialize the reserved bits and define the filename behavior separately.
- `003FFD10`: the original allocates 64 0x74-byte camera spots. At each
  insertion it loads the low halfword of the flags at offset 0x6C and stores
  it back as a word; this preserves whatever low bits were present in the
  allocated storage and clears the high half. No initialization was invented.
- `003721D8`: the sole recovered direct caller of `003FF910` discards the
  result; the return register is overwritten before any read. The constructor
  ends in a tail call to the void cleanup routine. The legacy caller still
  declares an integer return, which influences the old compiler's allocation;
  testing the typed void declaration with an actual CameraSpotList field
  leaves 11 instruction differences. This legacy source declaration is not
  evidence for a real result, and is not a contract for a portable build.
- `00548A80`: the original initializes the eviction candidate's buffer only
  when the unsigned age exceeds the previous best. The only recovered setup
  caller supplies 0x3180 bytes (six sector buffers). The matching target retains
  the positive-capacity precondition, original loop bounds and possible clock
  wrap corner case rather than guessing an altered policy.
- The EE raw timer returns the extended counter in a 64-bit register; the time
  conversion uses unsigned division. The signed comparisons in existing
  callers are preserved with explicit casts. The delay chain `0053AD30` to
  `0053AE38` to `005AED18` passes the original argument through unchanged,
  and the intermediate wrapper explicitly returns zero.
- The VU0 exception list is scoped to the vector operations that the compiler
  cannot emit from ordinary C. The formerly excluded projection `00496EF0`
  has ordinary scalar control flow, memory access and calls surrounding those
  instructions; moving it from the assembly list back to the target inventory
  is justified only together with its verified C++ source. This increases the
  function denominator by one, independently of the newly matched count.

### Driver leg IK and championship records

The original arm and leg IK callers of `00420510` store zero at outgoing
stack offset 8 after each call (six arm calls and two leg calls, in the
delay slots). The mode parameter is unused by the callee; its spelling is
inferred. The paired quaternion arrays occupy adjacent original stack
slots. The quaternion temporary in `00488948` is a 16-byte aligned object.
The arithmetic in `00486FF8` reads quaternion xyzw, vector xyz, and writes
only vector xyz. The original also copies complete 128-bit vector values
even when the fourth component of a direction is indeterminate. Do not
treat that lane as initialized or introduce a fabricated store. A portable
implementation should avoid depending on the indeterminate lane.
The hips passed to the four-component transform are points with w=1.
The head and arm wrappers now declare the actual six forwarded arguments;
unused formal names are not inferred beyond their caller roles.

The championship calendar field at game +0x568 is corroborated by the
calendar accessor and its callers. The race label lookup returns a string
pointer: `00443E60` splits the full 64-bit key, `00443E90` selects a
table, and `00449AF8` returns either null or the string following the
row data. Typed pointer and key declarations preserve the original
instructions. `0042F270` masks a3 and a2 to eight bits in its own
prologue, and `00430A58` masks a2 before its comparison/state update.
The script callers pass full-width integers (rather than pre-masking),
so the recovered definitions take integer arguments and narrow them
internally. Callers which actually narrow rank before the call retain
their explicit conversion; all affected matches were rechecked.
The one-field opaque calendar reference and pointer forms denote the same
address in the EE ABI; the reference-producing accessor is retained where
it accounts for original scheduling. These are inferred contracts, not
assertions of original source spelling.

### Follow-up: skinning position and graphics DMA table (#348, #352)

* `003D0BD0` reads three floats from its fourth argument (original
  `003D0CF8/FC/0D04`), so the two calls in `003D1BE0` at slot +0xA8C
  now explicitly pass a float pointer. The nearby `00455000` also
  forwards the integer-class address argument to `00454F40`: the
  latter saves a0 at `00454F50` and reads a 12-byte vector at
  `00454F58..64`. Previously its no-argument declaration omitted
  this dependence. The pointer is now explicit, consistent with other
  callers; both changed functions match.
* The original `004A0070` stores address 0x628DC8 into 0x628DC0;
  the preceding pointer word and four padding bytes are zero in the
  original data. The 0x1000-byte stack fits up to 0x629DC8.
  The original three words at 0x629DC8 are 0x10008000,
  0x10009000 and 0x1000A000. `004A0D98` initializes channels 0, 1,
  and 2 through `004A0D00`; the other two table consumers use the
  same addresses and DMA register offsets. Use one shared register
  layout and three-entry pointer table, rather than declaring a
  one-word array in one translation unit and indexing subsequent
  independent data fragments. `004ABA50` writes the tag address
  at +0x30, not the memory address at +0x10. The following zero
  word and unrelated words remain source data without a guessed
  meaning. The three source consumers match; data intervals are
  unchanged.
