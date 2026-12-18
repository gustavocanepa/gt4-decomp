#include "types.h"

struct Obj {
    char pad[0x5C];
    s32 unk5C;
};

extern Obj *D_0064B47C;

extern "C" s32 network__readWordAt0x5CViaGlobal0x64B47C(void) {
    return D_0064B47C->unk5C;
}
