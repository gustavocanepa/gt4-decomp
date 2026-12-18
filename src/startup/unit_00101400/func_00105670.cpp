#include "types.h"

struct Obj {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
};

extern "C" void pglAccumBuffer(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

extern "C" void func_00105670(Obj *arg0) {
    pglAccumBuffer(arg0->unk0, arg0->unk4, arg0->unk8, arg0->unkC);
}
