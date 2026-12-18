#include "types.h"

struct Inner {
    char pad0[0x10];
    s32 unk10;
};

struct Buf00109C40 {
    struct Inner *ptr;
    char pad4[0xC];
};

extern "C" s32 mMemoryCardPlayList__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void media__clearWordAt0xC80(s32 arg0);
extern "C" void mMemoryCardPlayListHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MMemoryCardPlayList__clear(void) {
    struct Buf00109C40 buf;
    struct Inner *p;

    mMemoryCardPlayList__initHandleFromCast(&buf);
    p = buf.ptr;
    media__clearWordAt0xC80(p->unk10);
    mMemoryCardPlayListHandle__destroy(&buf, 2);
}
