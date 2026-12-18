#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mSound__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void ui__forwardWordAt0x14_0023FB48(s32 arg0);
extern "C" void mSoundHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MSound__stopStream(void) {
    struct Buf00109C40 buf;

    mSound__initHandleFromCast(&buf);
    ui__forwardWordAt0x14_0023FB48(buf.unk0);
    mSoundHandle__destroy(&buf, 2);
}
