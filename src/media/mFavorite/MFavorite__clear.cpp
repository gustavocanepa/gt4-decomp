#include "types.h"

struct Inner {
    char pad0[0x10];
    s32 unk10;
};

struct Buf00109C40 {
    struct Inner *ptr;
    char pad4[0xC];
};

extern "C" s32 mFavorite__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_00430360(s32 arg0);
extern "C" void mFavoriteHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MFavorite__clear(void) {
    struct Buf00109C40 buf;
    struct Inner *p;

    mFavorite__initHandleFromCast(&buf);
    p = buf.ptr;
    func_00430360(p->unk10);
    mFavoriteHandle__destroy(&buf, 2);
}
