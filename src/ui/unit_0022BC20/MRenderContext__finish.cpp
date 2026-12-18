#include "types.h"

struct Inner {
    char pad0[0x10];
    s32 unk10;
};

struct Buf00109C40 {
    struct Inner *ptr;
    char pad4[0xC];
};

extern "C" s32 mRenderContext__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_00251C08(s32 arg0);
extern "C" void mRenderContextHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MRenderContext__finish(void) {
    struct Buf00109C40 buf;
    struct Inner *p;

    mRenderContext__initHandleFromCast(&buf);
    p = buf.ptr;
    func_00251C08(p->unk10);
    mRenderContextHandle__destroy(&buf, 2);
}
