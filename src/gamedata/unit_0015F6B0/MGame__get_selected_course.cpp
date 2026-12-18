#include "types.h"

struct Big {
    char pad0[0x3A374];
    s32 v;
};

struct H {
    char pad0[0x10];
    Big *p10;
};

extern "C" void func_0015F388(void *arg0, int arg1);
extern "C" void func_0015F3E0(void *arg0);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MGame__get_selected_course(s32 *arg0) {
    H *tmp[4];
    s32 buf0[4];
    s32 *pb;
    s32 newVal;
    s32 oldVal;
    func_0015F3E0(tmp);
    pb = buf0;
    adhoc__boxInt(pb, tmp[0]->p10->v);
    if (arg0 != pb) {
        newVal = *pb;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(pb, 2);
    func_0015F388(tmp, 2);
}
