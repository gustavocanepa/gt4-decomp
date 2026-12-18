#include "types.h"

struct Inner {
    char pad0[0x10];
    s32 unk10;
};

struct Buf {
    struct Inner *ptr;
    char pad4[0xC];
};

extern "C" void mOptionHandle__destroy(void *arg0, int arg1);
extern "C" s32 mOption__initHandleFromCast(void *arg0);
extern "C" void func_00435D48(s32 arg0);

extern "C" void MOption__setGameZoneDefault(void) {
    struct Buf buf;
    struct Inner *p;

    mOption__initHandleFromCast(&buf);
    p = buf.ptr;
    func_00435D48(p->unk10 + 0x11C8);
    mOptionHandle__destroy(&buf, 2);
}
