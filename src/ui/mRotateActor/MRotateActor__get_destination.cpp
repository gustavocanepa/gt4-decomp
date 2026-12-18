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

struct VEntry_60 { s16 delta; s16 index; f32 (*fn)(void *); };
struct VObj_60 { char pad0[4]; VEntry_60 *vtbl; };
static inline f32 vcall_60(char *o) {
    VEntry_60 *e = &((VObj_60 *)o)->vtbl[12];
    return e->fn(o + e->delta);
}
extern "C" void * mRotateActor__initHandleFromCast(void *);
extern "C" void mRotateActorHandle__destroy(void *, s32);
extern "C" void * adhoc__boxFloat(void *, f32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HFloat__dtor(void *, s32);

struct MRotateActor__get_destination_v_s0 {
    char pad0[0x1C];
    f32 unk1C;
};

extern "C" void MRotateActor__get_destination(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 v_s0;
    f32 t1;
    s32 *p_s1;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        mRotateActor__initHandleFromCast(buf0);
        v_s0 = buf0[0];
        t1 = vcall_60((char *)*(s32 *)arg3);
        ((struct MRotateActor__get_destination_v_s0 *)v_s0)->unk1C = t1;
        mRotateActorHandle__destroy(buf0, 0x2);
    } else {
        p_s1 = buf1;
        mRotateActor__initHandleFromCast(p_s1);
        adhoc__boxFloat(buf0, *(f32 *)((char *)*p_s1 + 0x1c));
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
        HFloat__dtor(buf0, 0x2);
        mRotateActorHandle__destroy(p_s1, 0x2);
    }
}
