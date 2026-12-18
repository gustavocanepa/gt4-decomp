#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mSwitchActor__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_002E28D8(s32 arg0);
extern "C" void mSwitchActorHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MSwitchActor__start(void) {
    struct Buf00109C40 buf;

    mSwitchActor__initHandleFromCast(&buf);
    func_002E28D8(buf.unk0);
    mSwitchActorHandle__destroy(&buf, 2);
}
