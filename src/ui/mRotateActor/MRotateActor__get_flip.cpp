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
extern "C" void * mRotateActor__initHandleFromCast(void *);
extern "C" void mRotateActorHandle__destroy(void *, s32);
extern "C" void * adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

struct MRotateActor__get_flip_v_s0 {
    char pad0[0x3C];
    s32 unk3C;
};

extern "C" void MRotateActor__get_flip(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 v_s0;
    s32 *p_s1;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        mRotateActor__initHandleFromCast(buf0);
        v_s0 = buf0[0];
        ((struct MRotateActor__get_flip_v_s0 *)v_s0)->unk3C = vcall_58((char *)*(s32 *)arg3) != 0;
        mRotateActorHandle__destroy(buf0, 0x2);
    } else {
        p_s1 = buf1;
        mRotateActor__initHandleFromCast(p_s1);
        adhoc__boxInt(buf0, *(s32 *)((char *)*p_s1 + 0x3c));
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
        mRotateActorHandle__destroy(p_s1, 0x2);
    }
}
