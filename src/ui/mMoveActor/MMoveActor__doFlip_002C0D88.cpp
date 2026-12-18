#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mMoveActor__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void mMoveActor__doFlip(s32 arg0);
extern "C" void mMoveActorHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MMoveActor__doFlip(void) {
    struct Buf00109C40 buf;

    mMoveActor__initHandleFromCast(&buf);
    mMoveActor__doFlip(buf.unk0);
    mMoveActorHandle__destroy(&buf, 2);
}
