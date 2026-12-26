# Render-context slot 64 and its view accessors

The recovered `mRenderContextPS2__virtual_64` (00217058) is based on the
near-miss source by **alainlacroix102** (7c63f62a17), and the separately
guarded blend calls described in their later attempt (a5bc9b425b).
The two guards are complementary and neither call has the flag by address.
The copy/destruction of frame buffers and texture holder can be expressed
as C++ lifetimes with the actual existing entry points instead of manually
calling the destructors. The destructor receives the nondeleting flag 2.

Evidence, not names inferred from numeric constants:

- The vtable lists virtual slot 64 at 00217058. The original code loads
  the vptr at +4 and reads the gate at +0x1DA0; the generated class has
  size 0x1DAC. Other view vtable calls use the +0x48 table and the source
  object's +4 table, with signed adjustment and typed signatures.
- The frame index is loaded at D_0061850C+0x78 and multiplied by 0x3C.
  The copy routine 00105378 accesses the fields through +0x38, including
  float fields at +0x20 and +0x24, and clears +0x34. 00105818 reads height
  at +0xC and the flag at +0x38. The separate frame record at +0xF8 is
  D_00618604. This also agrees with virtual slot 65.
- 00107AE8 initializes the first five-word texture holder record;
  00107B98 uses the address word, reference/resource word and ownership
  flag. Slot 65 uses a 0x40-byte holder slot; slot 64 places the holder
  at sp+0xB0 and the next frame copy at sp+0xF0. Leave unknown fields
  opaque. The destructor 00107B00 forwards the holder to 00107B98.
- 0021A760 returns its input; the slot 64 and 65 callers load four float
  components from the returned address. 0021A798 and 0021A7C8 load +0x10
  and +0x1C. Both render slots and MModel virtual 02 dereference those
  words as pointers, so the shared accessors return pointers instead of
  the previous integer declarations. No more precise class identity is
  claimed. 00216E78 ignores the first argument, but both slot 64 calls
  pass the address of the output rectangle; its other view arguments
  are also pointers and their vtable accesses confirm that contract.

Local match: slot 64 471/471 instructions; the three accessors 2/2 each;
00216E78 120/120; 00107B00 21/21; slot 65 239/239; MModel virtual 02
65/65. Only slot 64 is newly recovered.
