#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mRootWindow__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_00235CF8(s32 arg0);
extern "C" void mRootWindowHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MRootWindow__resetToolTip(void) {
    struct Buf00109C40 buf;

    mRootWindow__initHandleFromCast(&buf);
    func_00235CF8(buf.unk0);
    mRootWindowHandle__destroy(&buf, 2);
}
