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

extern "C" void mListBox__initHandleFromCast(s32 *buf);
extern "C" void mListItem__structor_0(s32 arg0, s32 arg1);
extern "C" void mListBoxHandle__destroy(s32 *buf, s32 arg1);

extern "C" void MListBox__setItemCount(s32 arg0, s32 arg1, s32 arg2, Arg3 *arg3) {
    s32 buf[4];
    s32 s0;
    ObjA *obj;
    VEntry *entry;
    s32 result;

    if (arg2 == 1) {
        mListBox__initHandleFromCast(buf);
        s0 = buf[0];
        obj = arg3->obj;
        entry = obj->vtbl + 11;
        result = entry->fn((char *)obj + entry->delta);
        mListItem__structor_0(s0, result);
        mListBoxHandle__destroy(buf, 2);
    }
}
