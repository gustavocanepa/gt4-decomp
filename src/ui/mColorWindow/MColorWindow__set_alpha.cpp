#include "types.h"

struct VEntry {
    short delta;
    short index;
    void (*fn)(void *, s32, f32);
};

/* Layout backed by include/gt4/mColorWindow.h: slot 59 (0x1D8 / 8) */
struct VObj {
    char pad0[4];
    VEntry *vtbl;
};

extern "C" void mColorWindowHandle__destroy(void *arg0, int arg1);
extern "C" void mColorWindow__initHandleFromCast(void *arg0, void *arg1);
extern "C" void HFloat__dtor(void *arg0, int arg1);
extern "C" void hFloat__initHandleFromCast(void *arg0, void *arg1);
extern "C" f32 adhoc__readFloatAt0x10(void *arg0);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void hInt__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32 arg0);

extern "C" void MColorWindow__set_alpha(void *arg0, void *arg1, s32 arg2, void **arg3)
{
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 v_s3;
    s32 *p_s2;
    s32 *p_s0;
    if (arg2 > 0) {
        v_s3 = -1;
        mColorWindow__initHandleFromCast(buf0, arg1);
        p_s2 = buf1;
        hFloat__initHandleFromCast(p_s2, arg3);
        p_s0 = buf2;
        if (!(arg2 < 2)) {
            hInt__initHandleFromCast(p_s0, arg3 + 1);
            v_s3 = adhoc__readWordAt0x10_002FE250(*p_s0);
            HInt__dtor(p_s0, 2);
        }
        VObj *o = (VObj *)buf0[0];
        VEntry *e = &o->vtbl[59];
        char *self = (char *)o + e->delta;
        f32 f = adhoc__readFloatAt0x10((void *)*p_s2);
        e->fn(self, v_s3, f);
        HFloat__dtor(p_s2, 2);
        mColorWindowHandle__destroy(buf0, 2);
    }
}
