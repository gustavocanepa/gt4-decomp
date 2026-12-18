#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mRootWindow__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void RebuildPropagate__structor_0(s32 arg0);
extern "C" void mRootWindowHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MRootWindow__buildDefaultList(void) {
    struct Buf00109C40 buf;

    mRootWindow__initHandleFromCast(&buf);
    RebuildPropagate__structor_0(buf.unk0);
    mRootWindowHandle__destroy(&buf, 2);
}
