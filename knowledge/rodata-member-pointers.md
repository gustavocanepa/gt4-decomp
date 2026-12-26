# Named member-function constants in the linker proof

0057A680 was individually matched but not linked from source because
its 32-byte constant section contains four absolute function relocations.
The cached source object contains R_MIPS_32 relocations at offsets 4, 12,
20 and 28, each with zero addend and a known function symbol. All four
targets are independently linked source functions.

The original code's references locate the section at 006CC760. The
existing placement proof compares the fully relocated bytes against the
original data; the four addresses and surrounding constant words agree.
The code now admits only named function symbols in .rodata with direct,
zero-addend, aligned, unique in-bounds R_MIPS_32 relocations into .text.
Other named symbol kinds, data sections, exception tables, unsupported
relocation kinds and nonzero named addends are refused. The existing
own-.text jump-table path still accepts its relative addends.

The former data unit 006CC71C ends precisely at 006CC760. The two short
units starting at 006CC77C and 006CC77F are fully covered by the new
constant section. This should preserve all 32 bytes of existing data
source coverage; the full build is needed to confirm it. No source match
is added to the function numerator by linking an already matched source.
