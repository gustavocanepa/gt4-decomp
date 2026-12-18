#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mMusic__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_002C3BA0(s32 arg0);
extern "C" void mMusicHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MMusic__unload(void) {
    struct Buf00109C40 buf;

    mMusic__initHandleFromCast(&buf);
    func_002C3BA0(buf.unk0);
    mMusicHandle__destroy(&buf, 2);
}
