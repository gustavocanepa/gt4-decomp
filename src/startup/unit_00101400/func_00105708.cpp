#include "types.h"

struct S00105708 {
    s32 unk0;
    s32 unk4;
};

extern "C" void pglDepthBuffer(s32 arg0, s32 arg1);

extern "C" void func_00105708(struct S00105708 *arg0) {
    pglDepthBuffer(arg0->unk0, arg0->unk4);
}
