#include "types.h"

struct Buf002839C8 {
    void *unk0;
    char pad[0xC];
};

extern "C" void mChaseActor__initHandleFromCast(struct Buf002839C8 *arg0);
extern "C" void ui__writeWordPairAt0x2CAnd0x30(void *arg0, s32 arg1);
extern "C" void mChaseActorHandle__destroy(struct Buf002839C8 *arg0, int arg1);

extern "C" void MChaseActor__doStop(void) {
    struct Buf002839C8 buf;

    mChaseActor__initHandleFromCast(&buf);
    ui__writeWordPairAt0x2CAnd0x30(buf.unk0, 1);
    mChaseActorHandle__destroy(&buf, 2);
}
