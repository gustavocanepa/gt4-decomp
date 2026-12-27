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
