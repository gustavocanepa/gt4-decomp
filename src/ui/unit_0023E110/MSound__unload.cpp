#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mSound__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_0023F890(s32 arg0);
extern "C" void mSoundHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MSound__unload(void) {
    struct Buf00109C40 buf;

    mSound__initHandleFromCast(&buf);
    func_0023F890(buf.unk0);
    mSoundHandle__destroy(&buf, 2);
}
