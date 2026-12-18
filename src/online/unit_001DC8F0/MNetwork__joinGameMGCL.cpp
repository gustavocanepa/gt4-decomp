#include "types.h"

struct Str {
    char *p;
    char pad[0xC];
};

extern "C" void mNetworkHandle__destroy(void *, int);
extern "C" void mNetwork__initHandleFromCast(void *, void *);
extern "C" void *func_001F4D58(void *);
extern "C" s32 func_001F4DA8(void *);
extern "C" void *func_001F64E8(void *, int);
extern "C" void *func_001F6648(void *, int, int);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" int adhoc__readWordAt0x10_002FE250(void *);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" char *func_00314AD8(void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);


static inline void setResult(void **ret, Str *tmp, s32 value) {
    adhoc__boxInt(tmp, value);
    if ((void *)ret != (void *)tmp) {
        void *p = tmp->p;
        if (p != 0) {
            RefCounter__retain(p);
        }
        if (*ret != 0) {
            RefCounter__release(*ret);
        }
        *ret = p;
    }
    HInt__dtor(tmp, 2);
}

extern "C" void MNetwork__joinGameMGCL(void **arg0, void *arg1, s32 arg2, char *arg3) {
    Str sp0;
    if (arg2 > 0) {
        Str a;
        Str b;
        Str *pa;
        s32 v6 = 0;
        s32 v4;
        mNetwork__initHandleFromCast(&sp0, arg1);
        pa = &a;
        hInt__initHandleFromCast(pa, arg3);
        v4 = adhoc__readWordAt0x10_002FE250(pa->p);
        if (arg2 >= 2) {
            Str *t = &b;
            hString__initHandleFromCast(t, arg3 + 4);
            v6 = (s32)func_00314AD8(t->p);
            hStringHandle__destroy(t, 2);
        }
        if (func_001F64E8(sp0.p, v4) == 0) {
            setResult(arg0, &b, 0);
            HInt__dtor(pa, 2);
            mNetworkHandle__destroy(&sp0, 2);
            return;
        }
        if (func_001F6648(sp0.p, v4, v6) == 0) {
            setResult(arg0, &b, 0);
            HInt__dtor(pa, 2);
            mNetworkHandle__destroy(&sp0, 2);
            return;
        }
        if (func_001F4D58(sp0.p) == 0) {
            setResult(arg0, &b, 0);
            HInt__dtor(pa, 2);
            mNetworkHandle__destroy(&sp0, 2);
            return;
        }
        if (func_001F4DA8(sp0.p) == 0) {
            setResult(arg0, &b, 0);
            HInt__dtor(pa, 2);
            mNetworkHandle__destroy(&sp0, 2);
            return;
        }
        setResult(arg0, &b, 1);
        HInt__dtor(pa, 2);
        mNetworkHandle__destroy(&sp0, 2);
    }
}
