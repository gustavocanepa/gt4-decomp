#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mFadeActor__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_0020C3E0(s32 arg0);
extern "C" void mFadeActorHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MFadeActor__warp(void) {
    struct Buf00109C40 buf;

    mFadeActor__initHandleFromCast(&buf);
    func_0020C3E0(buf.unk0);
    mFadeActorHandle__destroy(&buf, 2);
}
