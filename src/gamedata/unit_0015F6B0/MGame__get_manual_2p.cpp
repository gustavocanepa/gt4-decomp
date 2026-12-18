#include "types.h"

struct S00430830;

struct Inner {
    char pad0[0x140];
    char mD8[4];
};

struct H {
    char pad0[0x10];
    Inner *p10;
};

extern "C" void mGameHandle__destroy(void *arg0, int arg1);
extern "C" void *mGame__initHandleFromCast(void *arg0);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" s32 race__maskWordAt0x4CWith0x1(S00430830 *arg0);

static inline H *get(H **p) {
    return *p;
}

extern "C" void MGame__get_manual_2p(s32 *arg0) {
    H *tmp[4];
    s32 buf0[4];
    s32 *pb;
    s32 v;
    s32 newVal;
    s32 oldVal;
    mGame__initHandleFromCast(tmp);
    v = race__maskWordAt0x4CWith0x1((S00430830 *)get(tmp)->p10->mD8);
    pb = buf0;
    adhoc__boxInt(pb, v);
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
    mGameHandle__destroy(tmp, 2);
}
