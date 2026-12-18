#include "types.h"

struct Inner {
    char pad0[0x10];
    s32 unk10;
};

struct Buf00109C40 {
    struct Inner *ptr;
    char pad4[0xC];
};

extern "C" s32 mDemonstration__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void race__clearWordAt0x6C(s32 arg0);
extern "C" void mDemonstrationHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MDemonstration__resetMovieCount(void) {
    struct Buf00109C40 buf;
    struct Inner *p;

    mDemonstration__initHandleFromCast(&buf);
    p = buf.ptr;
    race__clearWordAt0x6C(p->unk10);
    mDemonstrationHandle__destroy(&buf, 2);
}
