#include "types.h"

struct RefCounter;

struct Handle {
    void *p;
    char pad[0xC];
};

extern "C" void mNetworkHandle__destroy(void *arg0, int arg1);
extern "C" void mNetwork__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 func_001F16A8(s32 arg0);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(struct RefCounter *p);
extern "C" void RefCounter__release(struct RefCounter *p);

static inline void assign(void **dst, Handle *ph) {
    if ((void *)dst != (void *)ph) {
        void *p = ph->p;
        if (p != 0) {
            RefCounter__retain((struct RefCounter *)p);
        }
        if (*dst != 0) {
            RefCounter__release((struct RefCounter *)*dst);
        }
        *dst = p;
    }
}

extern "C" void MNetwork__disconnect(s32 *arg0, void *arg1) {
    Handle h0;
    Handle h1;
    s32 flag;
    mNetwork__initHandleFromCast(&h0, arg1);
    flag = func_001F16A8(*(s32 *)&h0) ^ 1;
    mNetworkHandle__destroy(&h0, 2);
    if (flag != 0) {
        Handle *ph = &h1;
        adhoc__boxInt(ph, (void *)0);
        assign((void **)arg0, ph);
        HInt__dtor(ph, 2);
    } else {
        Handle *ph = &h0;
        adhoc__boxInt(ph, (void *)1);
        assign((void **)arg0, ph);
        HInt__dtor(ph, 2);
    }
}
