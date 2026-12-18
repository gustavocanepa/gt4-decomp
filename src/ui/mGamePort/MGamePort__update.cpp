#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mGamePort__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_0029C658(s32 arg0);
extern "C" void mGamePortHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MGamePort__update(void) {
    struct Buf00109C40 buf;

    mGamePort__initHandleFromCast(&buf);
    func_0029C658(buf.unk0);
    mGamePortHandle__destroy(&buf, 2);
}
