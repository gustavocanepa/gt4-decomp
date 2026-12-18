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
extern "C" void *mTextFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mTextFaceHandle__destroy(void *arg0, s32 arg1);
extern "C" void HFloat__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__boxFloat(void *arg0, f32 fparg0);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

struct func_00244340_v_s0 {
    char pad0[0x30];
    f32 unk30;
    char pad1[4];
    f32 unk38;
};

extern "C" void MTextFace__get_scale_y(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s1;
    s32 newVal;
    s32 oldVal;
    s32 v_s0;
    struct func_00244340_v_s0 *ps0;
    f32 t1;
    if (arg2 <= 0) {
        p_s1 = buf1;
        mTextFace__initHandleFromCast(p_s1, arg1);
        adhoc__boxFloat(buf0, *(f32 *)((char *)(*p_s1) + 0xd0));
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
        mTextFaceHandle__destroy(p_s1, 0x2);
    } else {
        mTextFace__initHandleFromCast(buf0, arg1);
        v_s0 = buf0[0];
        ps0 = (struct func_00244340_v_s0 *)(v_s0 + 0xA0);
        t1 = vcall_60((char *)(*(s32 *)(char *)arg3));
        ps0->unk30 = t1;
        ps0->unk38 = t1;
        mTextFaceHandle__destroy(buf0, 0x2);
    }
}
