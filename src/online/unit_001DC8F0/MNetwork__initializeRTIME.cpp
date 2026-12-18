#include "types.h"
extern "C" void mNetworkHandle__destroy(void *, int) throw();
extern "C" void mNetwork__initHandleFromCast(void *, void *) throw();
extern "C" s32 func_001F1030(s32, s32);
extern "C" void HInt__dtor(void *, int);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" char *func_00314AD8(s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" int func_0057F238(const char *, const char *) throw();
extern char D_006959C8[];
extern "C" void MNetwork__initializeRTIME(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p;
    s32 v;
    s32 nv, ov;
    mNetwork__initHandleFromCast(buf0, arg1);
    v = 1;
    if (arg2 > 0) {
        p = buf1;
        hString__initHandleFromCast(p, arg3);
        v = func_0057F238(func_00314AD8(p[0]), D_006959C8) != 0;
        hStringHandle__destroy(p, 2);
    } else {
        p = buf1;
    }
    adhoc__boxInt(p, func_001F1030(buf0[0], v));
    if (arg0 != p) {
        nv = *p;
        if (nv != 0) RefCounter__retain(nv);
        ov = *arg0;
        if (ov != 0) RefCounter__release(ov);
        *arg0 = nv;
    }
    HInt__dtor(p, 2);
    mNetworkHandle__destroy(buf0, 2);
}
