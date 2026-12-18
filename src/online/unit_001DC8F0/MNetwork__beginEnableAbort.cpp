#include "types.h"

struct Buf001DD348 {
    void *unk0;
    char pad[0xC];
};

struct Target001DD348 {
    char pad[0x14];
    s32 unk14;
};

extern "C" void mNetwork__initHandleFromCast(struct Buf001DD348 *arg0);
extern "C" void mNetworkHandle__destroy(struct Buf001DD348 *arg0, int arg1);

extern "C" void MNetwork__beginEnableAbort(void) {
    struct Buf001DD348 buf;
    struct Target001DD348 *p;

    mNetwork__initHandleFromCast(&buf);
    p = (struct Target001DD348 *)buf.unk0;
    p->unk14 = 1;
    mNetworkHandle__destroy(&buf, 2);
}
