# Adhoc built-ins and operator names

The spellings in `config/symbol_addrs.txt` marked `reviewed` describe the roles
observed in GT4. They take priority in `tools/symbols.py`. The original registration
keys and RTTI slot names still resolve as aliases. These names do not establish the
original C++ spellings or complete method prototypes.

## Recovering a built-in ID

The body of `MSymbolMap::MSymbolMap` at 00327578 inserts 0x48 pairs from
`data/tables/0061/D_00619EC0.c`. Each pair points to a string and an integer.
The static initializer at 00327A80 assigns the IDs 0 through 71. The first
operator strings are packed little-endian in `data/words/0069/D_0069E960.c`.

Many translation units initialize their own copies of these symbols. Read the
integer assigned by the initializer for the address in a `global_ADDR` registration.
Two different addresses can stand for the same symbol. For example, 0030BB38
initializes the copy used by the operator table. Lookup at 0030B358 compares IDs.

| ID | Script key | Callback suffix | Registrations |
|---:|---|---|---:|
| 1 | `!=` | `op_ne` | 1 |
| 18 | `==` | `op_eq` | 1 |
| 29 | `[]` | `op_elem` | 2 |
| 34 | `__init__` | `script_init` | 47 |
| 35 | `__new__` | `script_new` | 118 |
| 41 | `coerce` | `coerce` | 2 |
| 50 | `isInstanceOf` | `isInstanceOf` | 1 |

The 172 registrations use 167 callbacks. Six classes share the empty initializer
0032AED0. The registration groups 002EE208 and 00309D00 use the Array and Object
symbols respectively (IDs 24 and 27). Script factories and initializers remain
distinct from native constructors.

## Recovering the virtual slots

Each row in `data/words/0061/D_00619CA8.c` holds a symbol pointer followed by a
two-word EE member pointer. For these 28 entries the second word of the member
pointer is 4 (vptr offset). Subtracting two from the high half of the first word
gives the zero-based slot in the primary RTTI method list. Following the slots
through the hObject hierarchy yields 90 distinct implementations.

| Slots | Operations in GT4 order |
|---|---|
| 21–26 | add, sub, mul, div, mod, pow |
| 27–32 | eq, ne, gt, ge, lt, le |
| 33–37 | not, oror, andand, uminus, uplus |
| 38–41 | pre_increment, pre_decrement, post_increment, post_decrement |
| 42–48 | and, or, xor, lshift, rshift, invert, elem |

Two GT HD global pairings conflict with GT4. The initializer sets 0083F5C8
to ID 0 (`!`), 0083F5D8 to ID 2 (`%`) and 0083F5E8 to ID 4 (`&&`). The call
symbol 0083F5F0 has ID 5 and has no row in this dispatch table.

Run `python -m unittest discover -s tests -p test_adhoc_names.py` to check the
initializers, registrations, dispatch table and inheritance against the names.
Use `python tools/gen_headers.py test` with the EE compiler to check layouts,
including the integer and floating-point payloads at offset 0x10.
