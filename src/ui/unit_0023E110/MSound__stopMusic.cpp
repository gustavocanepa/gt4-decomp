#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mSound__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void ui__forwardWordAt0x10_0023FA58(s32 arg0);
extern "C" void mSoundHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MSound__stopMusic(void) {
    struct Buf00109C40 buf;

    mSound__initHandleFromCast(&buf);
    ui__forwardWordAt0x10_0023FA58(buf.unk0);
    mSoundHandle__destroy(&buf, 2);
}
