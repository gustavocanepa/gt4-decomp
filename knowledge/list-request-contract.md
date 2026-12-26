# List request (00508488) integration evidence

Original contributor Alain Lacroix (#301), following the discussion in #133.
The recovered request matches 100 instructions. The inferred store order is
documented in the source: the reply-reader state at D_0064A244 is real
(00508840 tests it), and the other meaningful assignments follow the
related request's ordering. The original optimized instructions establish
the effects, not the exact source ordering. All assignments are used; no
extra dummy store or artificial barrier is introduced.

Additional verified contracts:

- The request options occupy 8 bytes, located at +0x7A of the session
  context, so the caller uses a named field instead of a raw cast. The two
  list requests share the request and callback layout. The reply reader
  consumes a common 0x18-byte prefix (family/user/error/sequence/index/type/
  flags) followed by the list-specific data. The callback result uses the
  same 0x10-byte layout in both readers; the first field is an array pointer,
  not an encoded integer. The packet decoder still explicitly converts its
  decoded byte layout at the reply-dispatch boundary.
- 004F8900 stores an integer error at +184 (004F8790 clears and 004F0D48
  tests that word). The two list callbacks no longer cast error to pointer;
  the other existing callback wrappers preserve their legacy argument
  representations with an explicit conversion at the setter.
- The actual timer wrapper returns status and accepts one time-stamp
  address. 0053ADE0 copies the two fields; 0053ACD0 computes the time
  difference, 0053AB70 reports whole seconds, and 0053B310 forwards those
  arguments and returns status. The direct callers use the canonical
  opaque timer-storage pointer and genuine result type. Two older callers
  no longer declare a spurious second argument to 0053A860. Other timer
  conversions retain explicit stored-address boundaries where applicable.
- The generic 0050B460 sender remains the existing encoded EE address
  interface; the new typed request is converted at that boundary rather
  than giving its declaration a conflicting pointer signature.

All 70 changed function sources match individually against the original.
The shared types and source form are inferred, and complete-link validation
is required before the function counts toward progress.
