/* Returns the 64-bit stamp at +0x10 of the object that *arg0 points to (by value: the 8-byte struct
   comes back in a register, the named copy gives the function its 16-byte frame). */
#include "types.h"

struct Stamp { s64 v; };
struct Obj { char pad[0x10]; Stamp stamp; };

extern "C" Stamp func_001D3138(Obj **selfPtr) {
    Stamp s = (*selfPtr)->stamp;
    return s;
}
