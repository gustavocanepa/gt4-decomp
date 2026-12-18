#include "types.h"

struct Inner001662B8 {
    char pad0[0x10];
    s32 unk10;
};

struct Buf001662B8 {
    struct Inner001662B8 *ptr;
    char pad4[0xC];
};

extern "C" void mGameHandle__destroy(void *arg0, int arg1);
extern "C" void *mGame__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_0042FE88(s32 a);

extern "C" void MGame__saveMenuStack(void *arg0, void *arg1) {
    struct Buf001662B8 buf;
    struct Inner001662B8 *p;

    mGame__initHandleFromCast(&buf, arg1);
    p = buf.ptr;
    func_0042FE88(p->unk10 + 0x3A368);
    mGameHandle__destroy(&buf, 2);
}
