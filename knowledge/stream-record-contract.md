# Stream record / queued stream update (005186A8)

Original contribution by Alain Lacroix, #298. The recovered send loop matches
186 instructions. Its first clamp is ordinary field reads using the same
minimum expression as the merged receive path (0051A9D8); its second limit is
0xFF. The rate check uses the payload length, then the packet-building call
returns the complete packet length. Reusing that local is semantically valid.

The embedded stream test is deliberately documented as an inferred defensive
source expression. Original 005187B0005187B4 compares the record pointer to
-0x2C before adding 0x2C. Original 00518620 and 00518C80 independently contain
the same comparison. A valid nonnull record's embedded stream cannot be null;
this is not a new runtime behavior or invented sentinel. Ordinary local,
pointer-getter and reference-getter variants remove the observed check under
the original compiler. The exact original expression cannot be recovered from
the optimized binary alone. Retain the observed branch, not a claim that
the original programmers literally wrote this spelling.

Layout and interface evidence:

- 00515EE8 allocates 0x8800 bytes for 512 records of stride 0x44; its real
  return (and 00515EC8's forwarded return) is a record pointer. The wrapper
  requires the no-sibling-call profile for the original prologue and call.
  Direct callers now share the record layout, including the +24 setting
  written by 00516F10. The embedded ring is 0x18 bytes from +2C.
- 00537FC8 sets capacity and backing buffer, and stores its target pointer
  at +14. 00538530 returns the used-byte word at +0C through an output
  pointer, 005385B0 returns free capacity, 00538630/005386A0 return actual
  buffer pointers; ring operations share these types. 005380D8 consumes at
  head, 00538228 writes at tail and accounts for wraparound. 00538418
  validates a target and invokes the real ring flush operation.
- The receiver callback table at +A578 and the close callback table at
  +A5B8 have 16 four-byte entries each; 0051AC68's flags start +A5F8, and
  00519E08 shows the following field starts +A638. Thus the earlier 256
  element placeholders were not the actual table extents. Valid record
  types index these 16 entries; the original's indexing is retained.
- 00531738 is a conditional release wrapper; a void return expression
  explicitly forwards the pointer-field address to 00538C68 and preserves
  the original tail jump. Its wrappers that previously declared an unused
  return value now match the void contract. Existing legacy raw address
  boundaries remain explicit, including the inherited long-address helper
  declaration in 00538460 (EE register representation), and the legacy
  pointer-storage allocation/free helpers. This is not a native-64-bit
  portability claim.

All 49 changed function sources match individually. The candidate still
requires a complete clean link and original code/data hash verification
before counting the new function.

The 005186A8 compiler-generated eight-byte constant occupies 006C24D0; the existing data unit is split at 006C24D8 to retain its uncovered 68-byte suffix.
