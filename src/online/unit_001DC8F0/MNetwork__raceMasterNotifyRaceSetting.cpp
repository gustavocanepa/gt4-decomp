#include "types.h"
struct Blob32;

extern "C" void mNetworkHandle__destroy(void *arg0, s32 arg1);
extern "C" void mNetwork__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_001F7330(void *ctx, Blob32 *blob);
extern "C" void mBlobHandle__destroy(void *arg0, s32 arg1);
extern "C" void mBlob__initHandleFromCast(void *arg0, s32 arg1);

extern "C" void MNetwork__raceMasterNotifyRaceSetting(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    if (arg2 > 0) {
        s32 buf[4];
        mBlob__initHandleFromCast(buf, arg3);
        void *obj = (void *)buf[0];
        s32 s0val = *(s32 *)((char *)obj + 0x10);
        mBlobHandle__destroy(buf, 2);
        mNetwork__initHandleFromCast(buf, arg1);
        func_001F7330((void *)buf[0], (Blob32 *)s0val);
        mNetworkHandle__destroy(buf, 2);
    }
}
