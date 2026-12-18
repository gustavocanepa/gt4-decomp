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

extern "C" void mWidgetHandle__destroy(void *arg0, int arg1);
extern "C" void mWidget__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 ui__maskWordAt0x9CWith0x1(s32 arg0);
extern "C" void func_002662E8(s32 arg0, s32 arg1);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MWidget__get_pack_allocate_x(s32 *arg0, void *arg1, s32 arg2, Obj **arg3) {
    s32 buf0[4];
    if (arg2 == 0) {
        s32 buf1[4];
        s32 *p1 = buf1;
        s32 newVal;
        s32 oldVal;

        mWidget__initHandleFromCast(p1, arg1);
        adhoc__boxInt(buf0, ui__maskWordAt0x9CWith0x1(*p1) != 0);
        if (arg0 != buf0) {
            newVal = buf0[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(buf0, 2);
        mWidgetHandle__destroy(p1, 2);
    } else if (arg2 == 1) {
        Obj *o = *arg3;
        VEntry *e = (VEntry *)(o->vtbl + 0x58);
        s32 flag = e->fn((char *)o + e->delta) != 0;
        mWidget__initHandleFromCast(buf0, arg1);
        func_002662E8(buf0[0], flag);
        mWidgetHandle__destroy(buf0, 2);
    }
}
