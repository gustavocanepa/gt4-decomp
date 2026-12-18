#include "types.h"

struct Big {
    s32 d[0x96];
};

struct Inner {
    char pad[0x10];
    s32 p10;
};

struct Handle {
    Inner *p;
    char pad[0xC];
};

struct Src {
    char pad[0x10];
    Big b;
};

struct SrcHandle {
    Src *p;
    char pad[0xC];
};

static inline Inner *get(Handle *h) {
    return h->p;
}

extern "C" void mOptionHandle__destroy(void *arg0, int arg1);
extern "C" void *mOption__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mNetConfHandle__destroy(void *arg0, int arg1);
extern "C" void mNetConf__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mNetConfPS2__allocateHandle_00221ED0(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);

extern "C" void MOption__get_netconf(void **arg0, void *arg1, s32 arg2, void *arg3) {
    Handle buf;
    if (arg2 > 0) {
        SrcHandle h;
        SrcHandle *ph;
        mOption__initHandleFromCast(&buf, arg1);
        ph = &h;
        mNetConf__initHandleFromCast(ph, arg3);
        *(Big *)(buf.p->p10 + 0x13F8) = ph->p->b;
        mNetConfHandle__destroy(ph, 2);
        mOptionHandle__destroy(&buf, 2);
    } else {
        Handle h;
        Handle *ph;
        mOption__initHandleFromCast(&buf, arg1);
        ph = &h;
        mNetConfPS2__allocateHandle_00221ED0(ph, get(&buf)->p10 + 0x13F8);
        if ((void *)arg0 != (void *)ph) {
            void *p = ph->p;
            if (p != 0) {
                RefCounter__retain(p);
            }
            if (*arg0 != 0) {
                RefCounter__release(*arg0);
            }
            *arg0 = p;
        }
        mNetConfHandle__destroy(ph, 2);
        mOptionHandle__destroy(&buf, 2);
    }
}
