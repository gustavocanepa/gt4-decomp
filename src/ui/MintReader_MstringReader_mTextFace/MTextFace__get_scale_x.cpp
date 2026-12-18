#include "types.h"

struct VEntry_60 { s16 delta; s16 index; f32 (*fn)(void *); };
struct VObj_60 { char pad0[4]; VEntry_60 *vtbl; };
static inline f32 vcall_60(char *o) {
    VEntry_60 *e = &((VObj_60 *)o)->vtbl[12];
    return e->fn(o + e->delta);
}

extern "C" void * adhoc__boxFloat(void *, f32);
extern "C" void * mTextFace__initHandleFromCast(void *, void *);
extern "C" void mTextFaceHandle__destroy(void *, s32);
extern "C" void HFloat__dtor(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

struct TextFaceData {
    char pad0[0x2C];
    f32 unk2C;
    char pad1[4];
    f32 unk34;
};

struct TextFaceObj {
    char pad0[0xA0];
    TextFaceData data;
};

extern "C" void MTextFace__get_scale_x(s32 *arg0, void *arg1, s32 arg2, VObj_60 **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s1;
    s32 newVal;
    s32 oldVal;
    TextFaceObj *v_s0;
    TextFaceData *s0;
    f32 t1;
    if (arg2 <= 0) {
        p_s1 = buf1;
        mTextFace__initHandleFromCast(p_s1, arg1);
        adhoc__boxFloat(buf0, ((TextFaceObj *)(*p_s1))->data.unk2C);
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
        v_s0 = (TextFaceObj *)buf0[0];
        s0 = &v_s0->data;
        t1 = vcall_60((char *)*arg3);
        s0->unk2C = t1;
        s0->unk34 = t1;
        mTextFaceHandle__destroy(buf0, 0x2);
    }
}
