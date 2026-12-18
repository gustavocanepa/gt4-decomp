# Function names from GT4 behavior

Run `python tools/name_progress.py` to count function files in `src`. The
count excludes generic addresses, numbered virtual and structor slots and
address-only globals. It includes descriptive names for operations whose
meaning in the game is still unknown. It measures neither source coverage nor
the recovery of original debug names. Each source file counts once, including
files that link as part of another function. Local variables, fields and types
are outside this count.

The `source` tag in `config/symbol_addrs.txt` records the previous spelling.
The `rule` tag identifies the evidence used to pick a name. Keep the old
spelling resolvable for older callers and for the PC port. The port uses it
to locate overrides and preserve the ABI. A trailing eight-digit address
distinguishes copies of the same operation or a conflicting identifier.
Subsystem prefixes come from the source directory. In particular, the
`runtime` range includes game accessors.

## Class and handle evidence

- `registration` uses the class string and three callback pointers passed to
  `adhoc__initClassRegistration` at 00325010. The callbacks obtain a class
  ID, pass it to the native registration routine and clear it. Existing
  script registration comments also identify native tables.
- `cast` uses the target type-info argument to `__dynamic_cast_2`. A successful
  cast retains the result before releasing the destination. A failed cast
  leaves the destination alone. The paired initializer starts with an empty
  handle and calls the checked assignment.
- `handle` follows simple wrappers to 00328738 or 00328768, both of which
  copy a pointer and retain it if non-null. The two names distinguish
  entry points with equivalent operations. Destruction leads to 00328798,
  which releases the reference and checks the low delete bit.
- `typedHandle` infers the owner from a recurring five-function sequence.
  Relative to the checked cast, the two retained operations are at -0xD0
  and -0xB8, the destructor at -0xA0 and the cast initializer at -0x48.
  The initializer must call the same retained initializer as the first
  wrapper. For example, the sequence for mLoggerControl starts at 001237B0
  and casts at 00123880. This association is provisional.
- `factory` requires an aligned allocation, a constructor installing the
  class vtable and a retained handle operation. `ctor` uses vtable stores
  and construction calls. `deletion` describes conditional calls to the
  delete routine at 005C1628. The flag selects storage deletion.
- `typeInfo` comes from GCC type tags or embedded type names. `library`
  comes from the source attribution for Expat, libio, newlib or the SGI STL
  instantiation. These identifiers can differ from C++ linker spellings.

## Operations with limited context

For EE leaf functions, inspect the instruction in the return delay slot as
part of the body. `access`, `global`, `indirect` and `bit` describe the
width, signed displacement, pointer load or mask visible in the instructions.
Word means 32 bits. Numbered arguments start at zero. `indexed` uses
the index at 0x490 and a stride of 0x178. The field offsets remain explicit
until their game meaning is established. Layout structs describe only the
portion used by one function.

`adapter` and `delegate` describe argument setup and forwarding. `guard`
records the branch condition for a call. `virtualCall` counts eight-byte
member entries from the table pointer, including the adjustment to the
object. `arithmetic`, `constant` and `stub` cover short computations,
return values and empty implementations of known class slots.

`database` identifies the byte taken from the result of
`SPEC_DATABASE__DatabaseStorage__getRow`. `network` records the arguments to
0050B460. `callback` identifies an optional notification and the constant
returned afterwards. `runtime` covers individually inspected support routines,
including aligned allocation, registration, reference handling and locking.

## Validation

Run `python -m unittest discover -s tests`, `python tools/organize.py --check`
and `python tools/gen_headers.py --check`. The tests check the source aliases,
cast targets and handle sequences without game files. With the local disc
and EE toolchain, give `python tools/match.py check-many` a list of address
and source path pairs, including callers. Run `python tools/build.py --jobs 2`
and compare the per-address link results as well as both image hashes.
A matching binary establishes code equivalence. Class ownership and field
interpretation still require evidence from callers.
