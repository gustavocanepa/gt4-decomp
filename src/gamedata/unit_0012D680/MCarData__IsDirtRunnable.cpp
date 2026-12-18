#include "types.h"

struct RefCounter {
    s32 ref;
};

struct Obj {
    char pad[0x10];
};

extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" char *func_00314AD8(void *);
extern "C" int func_00448AD0(int, int);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" void adhoc__boxInt(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void MCarData__IsDirtRunnable(s32 *arg0, s32 arg1, void *arg2) {
    s32 buf0[16];
    s32 buf3[4];
    s32 buf4[4];
    s32 *p_s1;
    s32 v_s0;
    s32 newVal;
    s32 oldVal;

    if (arg1 > 0) {
        p_s1 = buf4;
        hString__initHandleFromCast(p_s1, arg2);
        v_s0 = func_00448AD0((int)func_00314AD8((void *)p_s1[0]), (int)buf0);
        hStringHandle__destroy(p_s1, 2);
        if (v_s0 != 0) {
            adhoc__boxInt(p_s1, (void *)(s32)(*(s64 *)((char *)buf0 + 0x38) != -1));
            if (arg0 != p_s1) {
                newVal = *p_s1;
                if (newVal != 0) {
                    RefCounter__retain(newVal);
                }
                oldVal = *arg0;
                if (oldVal != 0) {
                    RefCounter__release(oldVal);
                }
                *arg0 = newVal;
            }
            HInt__dtor(p_s1, 2);
        } else {
            adhoc__boxInt(p_s1, (void *)0);
            if (arg0 != p_s1) {
                newVal = *p_s1;
                if (newVal != 0) {
                    RefCounter__retain(newVal);
                }
                oldVal = *arg0;
                if (oldVal != 0) {
                    RefCounter__release(oldVal);
                }
                *arg0 = newVal;
            }
            HInt__dtor(p_s1, 2);
        }
    }
}
