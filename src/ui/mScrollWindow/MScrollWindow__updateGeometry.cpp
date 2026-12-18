#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mScrollWindow__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_002D2BF8(s32 arg0);
extern "C" void mScrollWindowHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MScrollWindow__updateGeometry(void) {
    struct Buf00109C40 buf;

    mScrollWindow__initHandleFromCast(&buf);
    func_002D2BF8(buf.unk0);
    mScrollWindowHandle__destroy(&buf, 2);
}
