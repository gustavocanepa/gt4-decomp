#include "types.h"

struct Obj {
    s32 unk0;
};

extern Obj *D_0064B47C;

extern "C" s32 network__readWordAt0x0ViaGlobal0x64B47C(void) {
    return D_0064B47C->unk0;
}
