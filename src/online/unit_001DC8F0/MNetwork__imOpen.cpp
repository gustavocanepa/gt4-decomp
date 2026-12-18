#include "types.h"

struct RefCounter;

extern "C" void mNetwork__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mNetworkHandle__destroy(void *arg0, s32 arg1);
extern "C" void mPipeHandle__copyRetained(void *arg0, s32 arg1);
extern "C" void mPipeHandle__destroy(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(struct RefCounter *p);
extern "C" void RefCounter__release(struct RefCounter *p);

extern "C" void MNetwork__imOpen(s32 *arg0, s32 arg1) {
    s32 buf[4];
    s32 sp10;
    s32 *p10;
    s32 newVal;
    s32 oldVal;
    mNetwork__initHandleFromCast(buf, (void *)arg1);
    *(s32 *)((char *)buf[0] + 0x1C8) = 1;
    mNetworkHandle__destroy(buf, 2);
    p10 = &sp10;
    mNetwork__initHandleFromCast(p10, (void *)arg1);
    mPipeHandle__copyRetained(buf, *p10 + 0x1C4);
    if (arg0 != buf) {
        newVal = buf[0];
        if (newVal != 0) {
            RefCounter__retain((struct RefCounter *)newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release((struct RefCounter *)oldVal);
        }
        *arg0 = newVal;
    }
    mPipeHandle__destroy(buf, 2);
    mNetworkHandle__destroy(p10, 2);
}
