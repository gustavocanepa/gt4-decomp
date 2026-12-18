#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mTransform__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_0024C060(s32 arg0);
extern "C" void mTransformHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MTransform__identity(void) {
    struct Buf00109C40 buf;

    mTransform__initHandleFromCast(&buf);
    func_0024C060(buf.unk0);
    mTransformHandle__destroy(&buf, 2);
}
