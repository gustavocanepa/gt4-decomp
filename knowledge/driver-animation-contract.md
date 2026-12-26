# Driver animation update (00403260)

Original contribution by Alain Lacroix (#297). The new source performs the
per-frame animation update (606 matching instructions). The vector references
are ordinary repeated reads of the context fields: 0040D0A0 establishes the
position, velocity and acceleration blocks b0/c0/d0, and the matched 003CE4A0
also binds a const vector reference to a repeated car-position field. A local
random-state object is inferred from the original's address formation and
seed passing; the same 0x0900D309 recurrence is present in matched 00402320,
004060A8, 00405C68 and 0040DDC0. Simpler scalar/ref-generator forms did not
match. Neither the recovered class nor provisional field names claim original
debug names. The indexed shift-phase helper reads bytes +30/+31, paired with
the previous-phase setter at +32/+33; other matched callers use both getters.

ABI corrections in the integration:

- 00386950 ends in either of two tail calls. Its direct loop caller 00386BF8
  does not use a result; both animation functions are void. C++'s void return
  expression reproduces the exact two tail jumps. The actual driver stride is
  0x370, as 00386BF8 increments by that amount. The typed Driver layout is used
  by both updates and the caller from the car at +0x9A0. 16-byte alignment and
  a size check retain the original stride, not a claim of a native PC layout.
- The driver's actual per-frame seed and initial-update word live at +24/+28,
  and the shift phases at +30..+33. Float-address helpers previously defined
  as returning ints return float pointers; their opaque handle contains a
  pointer to the pose or frame block. The seed accessor returns unsigned int*.
  Existing legacy integer-address callers explicitly convert at those
  boundaries. The setters retain the verified word-level mask operations.
  Pose/frame/state constructors retain an actual block pointer.
- 00407208 copies 64 float values and returns the destination; the original
  byte-offset loop expression reproduces both address operands. Caller
  declarations no longer pretend it returns void or an encoded integer.
- 0038D0B8 and 0038DC18 return the actual geometry info pointer. The shared
  leading fields are flags, kind, variant and variant-dependent payload at
  +50; callers preserve their own evidenced payload types. Geometry fixed
  foot/handle virtual-forwarders return the actual result, not void.
- Shifter handles refer to four descriptor words, not integer IDs. The base
  and derived constructors retain the two pointers, the second const pointer
  preserves the proven constructor scheduling. The setter at 00386698
  matches with the existing no-strict-aliasing compiler profile and typed
  storage (the original reloads the stored address before each write).
  Dispatch 00402270 and direct callers now agree that the descriptor is a
  pointer. 0035A458 reads the car field through an opaque car pointer;
  00386C70 retains its first unused argument as a Driver pointer.

Other inherited partial context layouts and legacy APIs have not been
globally reconstructed. These changes are confined to the update and its
direct interface families, not an assertion that the whole engine is
native-pointer-safe. All 88 changed function sources match individually
against the original. The new code uses the project's sized types.
