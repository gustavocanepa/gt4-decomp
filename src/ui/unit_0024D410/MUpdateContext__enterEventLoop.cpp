#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mUpdateContext__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_00251CE8(s32 arg0);
extern "C" void mUpdateContextHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MUpdateContext__enterEventLoop(void) {
    struct Buf00109C40 buf;

    mUpdateContext__initHandleFromCast(&buf);
    func_00251CE8(buf.unk0);
    mUpdateContextHandle__destroy(&buf, 2);
}
