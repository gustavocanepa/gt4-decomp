#include "types.h"

struct VEntry {
    s16 delta;
    s16 pad;
    s32 (*fn)(void *);
};

struct ObjA {
    char pad0[4];
    VEntry *vtbl;
};

struct Arg3 {
    ObjA *obj;
};

extern "C" void mProject__initHandleFromCast(s32 *buf);
extern "C" void func_00229BF8(s32 arg0, s32 arg1);
extern "C" void mProjectHandle__destroy(s32 *buf, s32 arg1);

extern "C" void MProject__exportRootWindow(s32 arg0, s32 arg1, s32 n, Arg3 *arg3) {
    if (n > 0) {
        s32 buf[4];
        s32 s0;
        ObjA *obj;
        VEntry *entry;
        s32 result;

        mProject__initHandleFromCast(buf);
        s0 = buf[0];
        obj = arg3->obj;
        entry = obj->vtbl + 11;
        result = entry->fn((char *)obj + entry->delta);
        func_00229BF8(s0, result != 0);
        mProjectHandle__destroy(buf, 2);
    }
}
