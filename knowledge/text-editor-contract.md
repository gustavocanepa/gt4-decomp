# Text editor iterator contract (004B86B8)

The previous near miss matched all 77 instructions but was held because the
sibling 004B87F0 used a volatile count field and the caller had an incompatible
output-pointer declaration. Both issues are addressed without claiming original
source spelling or unobserved asynchronous use.

- The common editor record is 0x864 bytes, matching the embedded iterator
  in both UI callers. It has two 0x41C-byte groups at +0x20, an active index
  at +0x858, a cursor at +0x85C and busy flag at +0x860.
- The group count is at +0x214, entries at +0x218 with stride 8, and the
  focus integer at +0x418 (004B84F8). 004B8520 reads the entry's short at +2;
  the two range endpoints used by 004B8550 and 004B86B8 are at +4/+6.
- 002A8250 passes the address of the Item's first field, its char pointer,
  and separately stores the returned integer in the type member. Passing
  `&item.text` rather than a pointer to the entire Item matches the original.
  002A7FE0 independently passes a char** to 004B87F0. Both callers match
  after using the shared editor type.
- The allocator and release calls are the same explicit pair used in
  004B8550 and other editor functions, preserving the temporary text buffer
  lifetime. The newly included iterator uses no volatile field, artificial
  instruction, or hidden store.

004B87F0 retains the previously matched volatile read at the precise access
site in its scan, rather than declaring the shared record's count volatile.
This preserves that existing function's observed repeated loads exactly and
keeps the shared record type consistent across translation units. It does not
assert asynchronous sharing, a field-wide volatile type or original source
syntax. Ordinary non-volatile loop spellings did not reproduce that sibling;
the localized read preserves existing matched behavior while 004B86B8 and
004B8550 use ordinary count accesses.

All nine affected functions were checked individually against the original.
