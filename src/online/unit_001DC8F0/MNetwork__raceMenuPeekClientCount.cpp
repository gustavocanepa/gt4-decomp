#include "types.h"

struct VEntry {
    short delta;
    short index;
    s32 (*fn)(void *);
};

struct Obj {
    char pad0[4];
    char *vtbl;
};

extern "C" void mNetworkHandle__destroy(void *arg0, int arg1);
extern "C" void mNetwork__initHandleFromCast(void *arg0, void *arg1);
extern "C" void *func_001F7230(void *arg0, int arg1);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MNetwork__raceMenuPeekClientCount(s32 *arg0, void *arg1, s32 arg2, Obj **arg3) {
    if (arg2 > 0) {
        s32 buf0[4];
        void *buf1[4];
        void **p1 = buf1;
        s32 newVal;
        s32 oldVal;
        mNetwork__initHandleFromCast(p1, arg1);
        {
            void *h = *p1;
            Obj *o = *arg3;
            VEntry *e = (VEntry *)(o->vtbl + 0x58);
            adhoc__boxInt(buf0, func_001F7230(h, e->fn((char *)o + e->delta)));
        }
        if (arg0 != buf0) {
            newVal = buf0[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(buf0, 2);
        mNetworkHandle__destroy(p1, 2);
    }
}
