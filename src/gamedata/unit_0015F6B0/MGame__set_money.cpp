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

struct Out {
    char pad0[0x10];
    s32 unk10;
};

extern "C" void mGameHandle__destroy(void *arg0, int arg1);
extern "C" void mGame__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_0043AF88(int a, int b);

extern "C" void MGame__set_money(s32 arg0, void *arg1, s32 arg2, Arg3 *arg3) {
    s32 buf[4];
    ObjA *obj;
    VEntry *entry;
    s32 result;
    Out *outp;

    obj = arg3->obj;
    entry = obj->vtbl + 11;
    result = entry->fn((char *)obj + entry->delta);
    mGame__initHandleFromCast(buf, arg1);
    outp = (Out *)buf[0];
    func_0043AF88(outp->unk10 + 0x348, result);
    mGameHandle__destroy(buf, 2);
}
