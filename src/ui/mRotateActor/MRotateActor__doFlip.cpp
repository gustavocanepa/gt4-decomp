#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mRotateActor__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_002CDAA0(s32 arg0);
extern "C" void mRotateActorHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MRotateActor__doFlip(void) {
    struct Buf00109C40 buf;

    mRotateActor__initHandleFromCast(&buf);
    func_002CDAA0(buf.unk0);
    mRotateActorHandle__destroy(&buf, 2);
}
