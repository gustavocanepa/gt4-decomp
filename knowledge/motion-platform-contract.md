# Motion platform (00556F30) integration evidence

Original contribution: Alain Lacroix, #296. Its 87-instruction geometry initializer
and the inferred leg-5-first order reproduce the original source placement in the
local matching tool; the order is corroborated by original coordinate stores and
the float-precision literals, not a claim of recovered member names.

Additional contract reconciliation:

- Both 0035F658 and 0035F700 store v0 from 0035EDD8 to D_00843A18.
  0035EDD8 forwards the result of 00556E48. In 00556E48 the false-ready
  path returns the zero from 00557090; the true path returns the six-leg
  error mask from 00557728. All five functions match with explicit unsigned
  result declarations, including the calls that discard the mask.
- 00557B18 reads the worker handle at +288, stop at +28C, callback at +290
  and argument at +294; the actual jalr receives the opaque argument.
  00557A70 stores that pair and 0035F7C8 registers 0035F700 (which ignores
  its context). Reuse the MotionPlatform layout instead of the misleading
  separate Thread type; the thread entry at 00557AD0 retains void *.
- 00565B88 stores the port transmit callback and argument at +1C/+20;
  both 005660E8 and 005673A8 invoke that callback for the send-completion
  message with the stored argument. Its three registration sites use
  the same void (*)(void *) contract. The 00556610, 005568A0 and 00557818
  wrappers now forward the actual context to their typed callees.
- 00556DC8 reads the same platform flags and six values at +268.
  Size checks document the EE ABI (0x298 and 0x30); this is not a native
  64-bit layout. Other unrelated legacy serial-port signatures are not
  changed by this integration.

All 27 changed function sources match against the original. The original
geometry and its documented uncertainties are retained.

The geometry initializer generates 104 bytes of .rodata at 0x6C8780.
The former 10-byte zero unit at 0x6C877B overlaps the first five bytes
of that pool; keep its five-byte prefix as an independent data source.
The former three-byte unit at 0x6C8785 is fully covered by the pool.
