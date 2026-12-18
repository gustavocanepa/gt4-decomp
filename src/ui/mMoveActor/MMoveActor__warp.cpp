#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mMoveActor__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_002C1850(s32 arg0);
extern "C" void mMoveActorHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MMoveActor__warp(void) {
    struct Buf00109C40 buf;

    mMoveActor__initHandleFromCast(&buf);
    func_002C1850(buf.unk0);
    mMoveActorHandle__destroy(&buf, 2);
}
