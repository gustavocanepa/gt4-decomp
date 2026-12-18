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

extern "C" void mPhotoMapWindow__initHandleFromCast(s32 *buf);
extern "C" void gamedata__writeFloatAt0x124(s32 arg0, f32 arg1);
extern "C" void mPhotoMapWindowHandle__destroy(s32 *buf, s32 arg1);

extern "C" void MPhotoMapWindow__setBaseLen(s32 arg0, s32 arg1, s32 arg2, Arg3 *arg3) {
    s32 buf[4];
    s32 s0;
    ObjA *obj;
    VEntry *entry;
    f32 result;

    if (arg2 == 1) {
        mPhotoMapWindow__initHandleFromCast(buf);
        s0 = buf[0];
        obj = arg3->obj;
        entry = obj->vtbl + 12;
        result = entry->fn((char *)obj + entry->delta);
        gamedata__writeFloatAt0x124(s0, result);
        mPhotoMapWindowHandle__destroy(buf, 2);
    }
}
