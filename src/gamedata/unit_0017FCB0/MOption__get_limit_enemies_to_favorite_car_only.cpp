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

struct OptionData {
    char pad[0x10f0];
    s32 limit_enemies_to_favorite_car_only;
};

struct Inner {
    char pad[0x10];
    OptionData *p10;
};

struct Handle {
    Inner *p;
    char pad[0xC];
};

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(VObj_58 *o) {
    VEntry_58 *e = &o->vtbl[11];
    return e->fn((char *)o + e->delta);
}
extern "C" void mOption__initHandleFromCast(void *);
extern "C" void mOptionHandle__destroy(void *, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void MOption__get_limit_enemies_to_favorite_car_only(s32 *arg0, void *arg1, s32 arg2, VObj_58 **arg3) {
    Handle buf0;
    s32 buf1[4];
    Inner *v_s0;
    s32 t1;
    s32 *p_s1;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        mOption__initHandleFromCast(&buf0);
        v_s0 = buf0.p;
        t1 = vcall_58(*arg3) != 0;
        v_s0->p10->limit_enemies_to_favorite_car_only = (s32)t1;
        mOptionHandle__destroy(&buf0, 0x2);
    } else {
        mOption__initHandleFromCast(&buf0);
        p_s1 = buf1;
        adhoc__boxInt(p_s1, buf0.p->p10->limit_enemies_to_favorite_car_only);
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
        mOptionHandle__destroy(&buf0, 0x2);
    }
}
