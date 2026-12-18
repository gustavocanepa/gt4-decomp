#include "types.h"

struct Buf002542C8 {
    void *unk0;
    char pad[0xC];
};

struct Target002542C8 {
    char pad[0x10];
    s32 unk10;
};

extern "C" void mWatcher__initHandleFromCast(struct Buf002542C8 *arg0);
extern "C" void mWatcherHandle__destroy(struct Buf002542C8 *arg0, int arg1);

extern "C" void MWatcher__remove(void) {
    struct Buf002542C8 buf;
    struct Target002542C8 *p;

    mWatcher__initHandleFromCast(&buf);
    p = (struct Target002542C8 *)buf.unk0;
    p->unk10 = 1;
    mWatcherHandle__destroy(&buf, 2);
}
