#include "types.h"

struct Inner {
    char pad0[0x10];
    s32 unk10;
};

struct Buf00109C40 {
    struct Inner *ptr;
    char pad4[0xC];
};

extern "C" s32 mOption__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_00436740(s32 arg0);
extern "C" void mOptionHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MOption__applyMenuDisplayMode(void) {
    struct Buf00109C40 buf;
    struct Inner *p;

    mOption__initHandleFromCast(&buf);
    p = buf.ptr;
    func_00436740(p->unk10);
    mOptionHandle__destroy(&buf, 2);
}
