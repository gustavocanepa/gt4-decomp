# Independent function inside an exception-runtime split

The original GCC exception support has two separate FDEs, but splat groups
`__throw_bad_typeid` and `std::uncaught_exception` in its 005C1C00 entry.
The original FDE at 006D5BA0 describes 005C1C00, length 0x64; the immediately
following FDE at 006D5BC0 describes 005C1C68, length 0x34. Both reference CIE
006D5A20 (old GCC EH absolute-address format). Each ends with exactly one
alignment word before the next function. The latter starts with its own stack
frame and ends with a return; the independent symbol is in
`config/libs/gcc-exception_symbols.txt`. The already linked source group in
`src/runtime/bad_typeid_exception/exception__structor_1.cpp` contains both.

Inventory now verifies these original FDEs and inserts 005C1C68 as an
independent start. It does not remove any outstanding function or recover new
code. The combined source interval had previously been reported as not linked
because the splat span ended with an alignment word. The existing aligned-tail
logic can now verify the separately named last function at the actual address.

Two other copied runtime accessor groups had a second function named after
a different identical routine (00385F40). Naming the existing second
definitions 00603828 and 00604080 according to their actual linked addresses
allows the same aligned-tail verification. Their code is unchanged; the
separate child sources were already present. This is improved source-link
accounting, not new source recovery.
