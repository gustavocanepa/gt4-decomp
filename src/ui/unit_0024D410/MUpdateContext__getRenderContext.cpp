#include "types.h"

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}

extern "C" void mUpdateContext__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 ui__readWordIndexedAt0xBCStride4(s32 arg0, s32 arg1);
extern "C" s32 mRenderContextHandle__initRetained(s32 *arg0, s32 *arg1);
extern "C" void mRenderContextHandle__destroy(void *arg0, int arg1);
extern "C" void mUpdateContextHandle__destroy(void *arg0, int arg1);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

extern "C" void MUpdateContext__getRenderContext(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 sp20[4];
    s32 *p20;
    s32 v_s0;
    s32 *p_s1;
    s32 r;
    s32 newVal;
    s32 oldVal;
    if (arg2 == 0x1) {
        mUpdateContext__initHandleFromCast(buf0, arg1);
        v_s0 = buf0[0];
        p20 = sp20;
        r = ui__readWordIndexedAt0xBCStride4(v_s0, vcall_58((char *)*(s32 *)arg3));
        p_s1 = buf1;
        sp20[0] = r;
        mRenderContextHandle__initRetained(p_s1, p20);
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
        mRenderContextHandle__destroy(p_s1, 0x2);
        mUpdateContextHandle__destroy(buf0, 0x2);
    }
}
