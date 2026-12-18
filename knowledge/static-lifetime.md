# Static lifetime, reference counting and graphics names

The names describe observed behavior. Keep the old address and RTTI aliases
available to resolve older source, tools and annotations.

## Static initialization

Use `tools/gthd_units.py`'s `init_wrappers(here_functions(), here_reader())`
on the GT4 executable. The fourth instruction of each 32-byte wrapper is a JAL.
Its target gives the address in the dispatcher name. The first argument selects
initialization (1) or destruction (0), and the second is 0xFFFF. This gives
370 dispatchers with one initializer each and 320 destruction wrappers.
Some wrappers appear as part of the preceding compiled function in the link.

248 dispatchers initialize all 72 [built-in symbols](adhoc-names.md).
The assignments in each block use the same IDs in order, eight bytes apart.
The suffix on each HSymbol name identifies the owning dispatcher, so the linker
can distinguish copies with the same ID. The 29 previously named symbols
used by the operator implementation retain their unsuffixed names.
A dispatcher can also construct or destroy other objects.

## Destructors and handles

For each of 460 numbered structors, a single class and slot in the primary
vtables in `config/classes.json` identify the dispatch owner. Require either
a matching high-confidence destructor in `config/gthd_names.txt` or slot
zero and the EE delete-flag test. Other classes put ordinary methods in
slot zero. Inlined base vtable stores can place the old structor alias on
the wrong class. The dispatch owner determines the destructor name.

On the first strong reference, 003285A8 acquires a weak reference through
00328660. On the last strong release, 003285F8 calls 00328498, which marks
the counter, calls virtual cleanup and releases the weak reference via
003286B8. The weak decrement decides whether to invoke the virtual destructor.
HInt and HFloat are handles. Their destructors call 00309378 with deletion
disabled, then check their own delete flag. The lower-case hInt and hFloat
classes hold the boxed numbers. Both factories allocate 0x14 bytes.

## PolyphonyGL

[The comparison table](polyphony-gl.tsv) records the source of each graphics
name. The hints come from Nenkai/GT4Hooks, revision
`d89e76bdf3d5846d86a54d57c9f146f4ee44033c`, GameFunctions/PolyphonyGL.h,
via the Spec II v1.10 symbol index. The comparison executable is SCUS_974.36
(SHA-256 `db08421bc26bdc0298e80cb02a8f2067ddf640f0575af5dfe0548f1fd73ac39d`).

For each Spec II address, search GT4 function starts for the first 32 bytes,
then compare the entire GT4 function span. In both passes mask only the
26-bit destination of J and JAL, preserving the opcodes. Require a unique
match, at least 40 bytes, a linked GT4 source in the graphics region and
no pre-existing name. Exclude speculative labels. 27 entries match byte for
byte and 44 differ only in direct transfer destinations. This establishes
the correspondence between bodies. Signatures and original spellings remain
open to further review.
