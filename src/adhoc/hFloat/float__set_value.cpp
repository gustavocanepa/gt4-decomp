#include "types.h"

struct VEntry {
    s16 delta;
    s16 pad;
    f32 (*fn)(void *);
};

struct ObjA {
    char pad0[4];
    VEntry *vtbl;
};

struct Arg3 {
    ObjA *obj;
};

extern "C" void hFloat__initHandleFromCast(s32 *buf);
extern "C" void adhoc__writeFloatAt0x10(s32 arg0, f32 arg1);
extern "C" void HFloat__dtor(s32 *buf, s32 arg1);

extern "C" void float__set_value(s32 arg0, s32 arg1, s32 arg2, Arg3 *arg3) {
    s32 buf[4];
    s32 s1;
    ObjA *obj;
    VEntry *entry;
    f32 result;

    hFloat__initHandleFromCast(buf);
    s1 = buf[0];
    obj = arg3->obj;
    entry = obj->vtbl + 12;
    result = entry->fn((char *)obj + entry->delta);
    adhoc__writeFloatAt0x10(s1, result);
    HFloat__dtor(buf, 2);
}
