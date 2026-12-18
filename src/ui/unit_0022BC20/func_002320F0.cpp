/* Returns whether the object referenced by the pointer at +0x1D58 resolves (via ui__readWordAt0x8, purpose unknown) back to this object itself, i.e. a self-ownership check (inferred from the comparison with `arg0`). */
#include "types.h"

struct S_002320F0;

struct Obj_002320F0 {
    char pad[0x1D58];
    struct S_002320F0 *unk1D58;
};

extern "C" s32 ui__readWordAt0x8(struct S_002320F0 *obj);

extern "C" s32 func_002320F0(struct Obj_002320F0 *obj) {
    return ui__readWordAt0x8(obj->unk1D58) == (s32)obj;
}
