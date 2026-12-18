#include "types.h"

extern "C" void mHttpHandle__destroy(void *arg0, int arg1);
extern "C" void mHttp__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_001D9E68(char *a0, char *a1);
extern "C" void mNetConfHandle__destroy(void *arg0, int arg1);
extern "C" void mNetConf__initHandleFromCast(void *arg0, void *arg1);

extern "C" void MHttp__setProxyByNetConf(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 buf0[4];
    s32 spare[4];
    s32 buf1[4];

    if (arg2 > 0) {
        mHttp__initHandleFromCast(buf0, (void *)arg1);
        s32 base0 = buf0[0];
        s32 *p1 = buf1;
        mNetConf__initHandleFromCast(p1, (void *)arg3);
        func_001D9E68((char *)base0, (char *)(p1[0] + 0x10));
        mNetConfHandle__destroy(p1, 2);
        mHttpHandle__destroy(buf0, 2);
    }
}
