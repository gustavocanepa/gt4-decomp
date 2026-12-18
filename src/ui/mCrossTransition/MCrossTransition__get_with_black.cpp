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

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}
extern "C" void * mCrossTransition__initHandleFromCast(void *);
extern "C" void mCrossTransitionHandle__destroy(void *, s32);
extern "C" void * adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

struct MCrossTransition__get_with_black_v_s0 {
    char pad0[0x38];
    s32 unk38;
};

extern "C" void MCrossTransition__get_with_black(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 v_s0;
    s32 *p_s1;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        mCrossTransition__initHandleFromCast(buf0);
        v_s0 = buf0[0];
        ((struct MCrossTransition__get_with_black_v_s0 *)v_s0)->unk38 = vcall_58((char *)*(s32 *)arg3) != 0;
        mCrossTransitionHandle__destroy(buf0, 0x2);
    } else {
        p_s1 = buf1;
        mCrossTransition__initHandleFromCast(p_s1);
        adhoc__boxInt(buf0, *(s32 *)((char *)*p_s1 + 0x38) != 0);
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
        HInt__dtor(buf0, 0x2);
        mCrossTransitionHandle__destroy(p_s1, 0x2);
    }
}
