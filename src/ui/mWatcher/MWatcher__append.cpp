#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mWatcher__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void func_002547F0(s32 arg0);
extern "C" void mWatcherHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MWatcher__append(void) {
    struct Buf00109C40 buf;

    mWatcher__initHandleFromCast(&buf);
    func_002547F0(buf.unk0);
    mWatcherHandle__destroy(&buf, 2);
}
