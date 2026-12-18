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
extern "C" void mRenderContext__initHandleFromCast(void *);
extern "C" void adhoc__boxFloat(void *, f32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HFloat__dtor(void *, s32);
extern "C" void mRenderContextHandle__destroy(void *, s32);

struct func_0022C550_v_s0 {
    char pad0[0xA0];
    f32 unkA0;
};

extern "C" void MRenderContext__get_cursor_speed_ratio(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    s32 v_s0;
    f32 t1;
    if (arg2 == 0) {
        mRenderContext__initHandleFromCast(buf0);
        p_s2 = buf1;
        adhoc__boxFloat(p_s2, *(f32 *)((char *)(*(s32 *)((char *)buf0[0] + 0x10)) + 0xa0));
        if (arg0 != p_s2) {
            newVal = *p_s2;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HFloat__dtor(p_s2, 0x2);
        mRenderContextHandle__destroy(buf0, 0x2);
    } else {
        if (arg2 == 1) {
            mRenderContext__initHandleFromCast(buf0);
            v_s0 = *(s32 *)((char *)buf0[0] + 0x10);
            t1 = vcall_60((char *)(*(s32 *)(char *)arg3));
            ((struct func_0022C550_v_s0 *)v_s0)->unkA0 = t1;
            mRenderContextHandle__destroy(buf0, 0x2);
        }
    }
}
