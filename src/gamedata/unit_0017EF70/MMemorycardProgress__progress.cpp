#include "types.h"

extern f32 D_00618A38;
extern f32 D_00618A3C;

extern "C" void HFloat__dtor(void *arg0, int arg1);
extern "C" void hFloat__initHandleFromCast(void *arg0, void *arg1);
extern "C" f32 adhoc__readFloatAt0x10(void *arg0);
extern "C" void adhoc__boxFloat(void *arg0, f32 fparg0);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

extern "C" void MMemorycardProgress__progress(s32 *arg0, s32 arg1, s32 arg2) {
    s32 buf0[4];
    s32 buf1[4];
    f32 *pg;
    f32 *pb;
    s32 *p_s2;
    f32 r;
    f32 cur;
    f32 nxt;
    s32 newVal;
    s32 oldVal;
    if (arg1 > 0) {
        hFloat__initHandleFromCast(buf0, (void *)arg2);
        pg = &D_00618A38;
        r = adhoc__readFloatAt0x10((void *)buf0[0]);
        pb = &D_00618A3C;
        cur = *pg;
        p_s2 = buf1;
        nxt = cur + ((*pb - cur) * r);
        *pg = nxt;
        adhoc__boxFloat(p_s2, nxt);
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
        HFloat__dtor(p_s2, 2);
        HFloat__dtor(buf0, 2);
    }
}
