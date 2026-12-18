#include "types.h"

struct Obj {
    char pad[0x8];
    s32 unk8;
};

extern void func_003E75E8(s32);

extern "C" void race__callWithNonzeroWordAt0x8(struct Obj *arg0) {
    s32 temp_v0 = arg0->unk8;
    if (temp_v0 != 0) {
        func_003E75E8(temp_v0);
    }
}
