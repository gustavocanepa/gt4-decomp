#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

extern "C" void hClass__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__returnArgument0_002F3A48(s32);
extern "C" s32 hObject__isInstanceOf(s32, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void hClassHandle__destroy(void *, s32);

extern "C" void Object__isInstanceOf(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 v_s1;
    s32 *p_s1;
    s32 t1;
    s32 newVal;
    s32 oldVal;
    hClass__initHandleFromCast(buf0, arg3);
    v_s1 = *(s32 *)(char *)arg1;
    t1 = hObject__isInstanceOf(v_s1, adhoc__returnArgument0_002F3A48(buf0[0]));
    p_s1 = buf1;
    adhoc__boxInt(p_s1, t1 != 0);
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
    HInt__dtor(p_s1, 0x2);
    hClassHandle__destroy(buf0, 0x2);
}
