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

extern "C" void mUpdateContext__initHandleFromCast(void *buf, s32 arg);
extern "C" void mUpdateContextHandle__destroy(void *buf, s32 arg);
extern "C" void func_00251998(s32 a, s32 b);

extern "C" void MUpdateContext__createRenderContext(s32 unused, s32 arg1, s32 arg2, Arg3 *arg3) {
    if (arg2 == 1) {
        ObjA *obj = arg3->obj;
        VEntry *entry = obj->vtbl + 11;
        s32 result = entry->fn((char *)obj + entry->delta);
        s32 buf[4];

        mUpdateContext__initHandleFromCast(buf, arg1);
        func_00251998(buf[0], result);
        mUpdateContextHandle__destroy(buf, 2);
    }
}
