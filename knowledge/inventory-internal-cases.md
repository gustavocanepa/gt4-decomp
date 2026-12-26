# Verified internal switch-case splits

This is an inventory correction, not a new code recovery or handwritten-ASM
classification.

In the original SCUS-97328 v1.01, the two already linked source objects at
001D2AA8 and 0039F160 contain switch cases that splat also labels as separate
function starts:

- 001D2B20 and 001D2B38 restore the parent's saved return address and stack
  before tail-calling the same routine. The only aligned original address
  references are at 00695384 and 00695388, in the seven-entry jump table at
  00695370. Each table entry points within 001D2AA8..001D2B50. The parent
  directly references that table; no direct call or external branch targets
  the split labels.
- 0039F1E0 loads the parent's saved registers and returns its selected
  best-time result. The thirteen aligned original address references to
  that label are all within the sixteen-entry table at 006A06C0. Every
  table entry points within 0039F160..0039F200; the parent references that
  table and no independent direct call or external branch reaches the label.

Neither case entry has a separate source file. The parent source objects
already match and link, including the case bodies; the final alignment NOP
after each return belongs to the existing byte image, not a new function.
The original inventory incorrectly counted one case as a covered function
and the other two as unmatched because the source object ends before the
alignment NOP. The three reviewed labels are therefore removed as standalone
inventory entries, joining their spans back to the parent instead.

The explicit list is guarded by the original jump-table references, parent
boundaries, absence of independent source/call/external references, and
loaded-table contents. If these conditions fail, inventory generation
refuses the exclusion. It is not a generic heuristic or an ASM exemption.

Expected accounting change: target denominator decreases by three; the
matched numerator decreases by one (the already-counted covered case), and
the genuinely missing function count decreases by two. Original linked code
and data bytes do not change, and no source function is credited as recovered.
