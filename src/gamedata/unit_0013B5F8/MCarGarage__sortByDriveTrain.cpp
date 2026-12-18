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

struct Arg2 {
    char pad0[4];
    ObjA *obj;
};

extern "C" void hArray__initHandleFromCast(void *buf, Arg2 *arg2);
extern "C" void func_001479B8(void *buf, s32 flag);

extern "C" void MCarGarage__sortByDriveTrain(void *arg0, s32 count, Arg2 *arg2) {
    char buf[0x10];
    s32 flag;

    if (count <= 0) {
        return;
    }
    hArray__initHandleFromCast(buf, arg2);
    flag = 1;
    if (count >= 2) {
        ObjA *obj = arg2->obj;
        VEntry *entry = obj->vtbl + 11;
        s32 result = entry->fn((char *)obj + entry->delta);
        flag = (result != 0);
    }
    func_001479B8(buf, flag);
}
