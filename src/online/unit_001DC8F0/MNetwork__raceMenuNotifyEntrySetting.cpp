#include "types.h"

extern "C" void mBlob__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mBlobHandle__destroy(void *arg0, s32 arg1);
extern "C" void mNetwork__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_001F72A0(void *ctx, void *blob);
extern "C" void mNetworkHandle__destroy(void *arg0, s32 arg1);

extern "C" void MNetwork__raceMenuNotifyEntrySetting(void *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf[4];

    if (arg2 > 0) {
        mBlob__initHandleFromCast(buf, arg3);
        s32 v = ((s32 *)buf[0])[4];
        mBlobHandle__destroy(buf, 2);
        mNetwork__initHandleFromCast(buf, arg1);
        func_001F72A0((void *)buf[0], (void *)v);
        mNetworkHandle__destroy(buf, 2);
    }
}
