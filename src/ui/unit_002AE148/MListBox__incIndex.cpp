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

extern "C" void mListBoxHandle__destroy(void *arg0, int arg1);
extern "C" void mListBox__initHandleFromCast(void *arg0);
extern "C" s32 func_002B3BC0(s32 arg0, s32 arg1);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, bool arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MListBox__incIndex(s32 *arg0, s32 arg1, s32 n, Obj **args) {
    s32 tmp[4];
    s32 buf0[4];
    s32 *pb;
    s32 newVal;
    s32 oldVal;
    mListBox__initHandleFromCast(tmp);
    {
        s32 r = 1;
        if (n > 0) {
            Obj *o = *args;
            VEntry *e = (VEntry *)(o->vtbl + 0x58);
            r = e->fn((char *)o + e->delta);
        }
        r = func_002B3BC0(tmp[0], r);
        pb = buf0;
        adhoc__boxInt(pb, r != 0);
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
        mListBoxHandle__destroy(tmp, 2);
    }
}
