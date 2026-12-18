#include "types.h"

struct Obj {
    char pad[0x10];
    char *unk10;
};

struct Buf {
    struct Obj *unk0;
    char pad[0xC];
};

extern "C" void mGameHandle__destroy(void *arg0, s32 arg1);
extern "C" void mGame__initHandleFromCast(void *arg0, void *arg1);

extern "C" void MGame__setAllAvailable(void *arg0, void *arg1) {
    struct Buf buf;
    struct Obj *p;

    mGame__initHandleFromCast(&buf, arg1);
    p = buf.unk0;
    *(s32 *)(p->unk10 + 0x38958) = 1;
    mGameHandle__destroy(&buf, 2);
}
