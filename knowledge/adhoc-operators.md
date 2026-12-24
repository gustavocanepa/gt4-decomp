# Adhoc virtual operator aliases

The `__op_*` function aliases tagged `adhoc-operator` in
[`config/symbol_addrs.txt`](../config/symbol_addrs.txt) describe roles observed
in GT4, not recovered C++ or debug-symbol spellings. They are secondary aliases:
RTTI slot names, existing linker spellings, and source paths stay unchanged.

## Evidence

1. The matched initializer [`func_0030BB38`](../src/adhoc/unit_0030BA08/func_0030BB38.cpp)
   assigns numeric IDs to its operator-symbol objects. The object address and ID
   matter here, not the spelling of existing global-symbol aliases.
2. The first 72 pairs in [`D_00619EC0`](../data/tables/0061/D_00619EC0.c)
   associate each ID with its script key. The keys include the packed strings in
   [`D_0069E960`](../data/words/0069/D_0069E960.c) and later entries.
3. Each row of [`D_00619CA8`](../data/words/0061/D_00619CA8.c) contains the
   symbol-object pointer and a two-word EE member pointer. The 28 rows
   have zero this adjustment and a vptr offset of 4. The upper half of
   the first member-pointer word minus two gives the slot in the primary
   RTTI method list in [`config/classes.json`](../config/classes.json).

| Slots | Script keys in GT4 order |
| --- | --- |
| 21-26 | `+`, `-`, `*`, `/`, `%`, `**` |
| 27-32 | `==`, `!=`, `>`, `>=`, `<`, `<=` |
| 33-37 | `!`, `\|\|`, `&&`, `-@`, `+@` |
| 38-41 | `++@`, `--@`, `@++`, `@--` |
| 42-48 | `&`, `\|`, `^`, `<<`, `>>`, `~`, `[]` |

Only the class that introduces an implementation for a slot gets an alias; an
inherited entry is not a new implementation. The resulting 90 addresses are
distinct. For example, `hInt__op_gt` is slot 29 (`0x002FCF80`) and
`hInt__op_not` is slot 33 (`0x002FD1E0`). The input classes' two operator
overrides are covered by the same tables, not by speculation from their names.

This is the virtual-dispatch subset identified in
[PR #192](https://github.com/gustavocanepa/gt4-decomp/pull/192). It does not
rename symbol objects or include script registration, factories, or source
rewrites from that PR.
