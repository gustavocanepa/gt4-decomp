#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mRenderContext__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void mRenderContext__closeOSKeyboard(s32 arg0);
extern "C" void mRenderContextHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MRenderContext__closeOSKeyboard(void) {
    struct Buf00109C40 buf;

    mRenderContext__initHandleFromCast(&buf);
    mRenderContext__closeOSKeyboard(buf.unk0);
    mRenderContextHandle__destroy(&buf, 2);
}
