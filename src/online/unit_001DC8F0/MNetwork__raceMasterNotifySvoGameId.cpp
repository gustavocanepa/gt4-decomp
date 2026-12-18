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

extern "C" void mNetworkHandle__destroy(void *arg0, int arg1);
extern "C" void mNetwork__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_001F7410(s32 arg0, s32 arg1);

extern "C" void MNetwork__raceMasterNotifySvoGameId(s32 arg0, void *arg1, s32 arg2, Arg3 *arg3) {
    s32 buf[4];
    ObjA *obj;
    VEntry *entry;
    s32 result;

    if (arg2 > 0) {
        obj = arg3->obj;
        entry = obj->vtbl + 11;
        result = entry->fn((char *)obj + entry->delta);
        mNetwork__initHandleFromCast(buf, arg1);
        func_001F7410(buf[0], result);
        mNetworkHandle__destroy(buf, 2);
    }
}
