#include "types.h"

struct Inner {
    char pad0[0x10];
    s32 unk10;
};

struct Buf00109C40 {
    struct Inner *ptr;
    char pad4[0xC];
};

extern "C" s32 mPlayList__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_00437EF0(s32 arg0);
extern "C" void mPlayListHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MPlayList__initStraight(void) {
    struct Buf00109C40 buf;
    struct Inner *p;

    mPlayList__initHandleFromCast(&buf);
    p = buf.ptr;
    func_00437EF0(p->unk10);
    mPlayListHandle__destroy(&buf, 2);
}
