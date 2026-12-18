#include "types.h"

struct Obj {
    char pad[0x5C];
    s32 unk5C;
};

extern Obj *D_0064B47C;

extern "C" void network__writeWordAt0x5CViaGlobal0x64B47C(s32 arg0) {
    D_0064B47C->unk5C = arg0;
}
