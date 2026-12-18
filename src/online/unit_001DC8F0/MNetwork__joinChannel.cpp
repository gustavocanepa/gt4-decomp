#include "types.h"

struct Str {
    char *p;
    char pad[0xC];
};

extern "C" void mNetworkHandle__destroy(void *, int) throw();
extern "C" void mNetwork__initHandleFromCast(void *, void *) throw();
extern "C" s32 func_001F16A8(void *);
extern "C" s32 func_001F2358(void *);
extern "C" s32 func_001F2958(void *);
extern "C" s32 func_001F2B40(void *, s32, const char *);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(void *);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" const char *func_00314AD8(void *);
extern "C" void RefCounter__retain(void *);
extern "C" void RefCounter__release(void *);

static inline void assign(void **arg0, Str *h) {
    if ((void *)arg0 != (void *)h) {
        void *p = h->p;
        if (p != 0) {
            RefCounter__retain(p);
        }
        if (*arg0 != 0) {
            RefCounter__release(*arg0);
        }
        *arg0 = p;
    }
}

extern "C" void MNetwork__joinChannel(void **arg0, void *arg1, s32 arg2, void **arg3) {
    Str sp0;
    Str o10;
    Str o20;
    if (arg2 > 0) {
        const char *name = 0;
        mNetwork__initHandleFromCast(&sp0, arg1);
        Str *p10 = &o10;
        hInt__initHandleFromCast(p10, arg3);
        s32 v = adhoc__readWordAt0x10_002FE250(p10->p);
        Str *p20;
        if (arg2 >= 2) {
            p20 = &o20;
            hString__initHandleFromCast(p20, arg3 + 1);
            name = func_00314AD8(p20->p);
            hStringHandle__destroy(p20, 2);
        } else {
            p20 = &o20;
        }
        if (func_001F2B40(sp0.p, v, name) == 0) {
            adhoc__boxInt(p20, 0);
            assign(arg0, p20);
            HInt__dtor(p20, 2);
            HInt__dtor(p10, 2);
            mNetworkHandle__destroy(&sp0, 2);
            return;
        }
        if (func_001F16A8(sp0.p) == 0) {
            adhoc__boxInt(p20, 0);
            assign(arg0, p20);
            HInt__dtor(p20, 2);
            HInt__dtor(p10, 2);
            mNetworkHandle__destroy(&sp0, 2);
            return;
        }
        if (func_001F2358(sp0.p) == 0) {
            adhoc__boxInt(p20, 0);
            assign(arg0, p20);
            HInt__dtor(p20, 2);
            HInt__dtor(p10, 2);
            mNetworkHandle__destroy(&sp0, 2);
            return;
        }
        if (func_001F2958(sp0.p) == 0) {
            adhoc__boxInt(p20, 0);
            assign(arg0, p20);
            HInt__dtor(p20, 2);
            HInt__dtor(p10, 2);
            mNetworkHandle__destroy(&sp0, 2);
            return;
        }
        adhoc__boxInt(p20, 1);
        assign(arg0, p20);
        HInt__dtor(p20, 2);
        HInt__dtor(p10, 2);
        mNetworkHandle__destroy(&sp0, 2);
    }
}
