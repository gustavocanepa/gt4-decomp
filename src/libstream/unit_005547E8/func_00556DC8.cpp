/* compiler: ee-gcc2.96-no-strict-aliasing */
/* When both flags at +0x284 and +0x280 are set, copies the six words at +0x268 to out, sends the
   4-byte block D_0064D250 on the object's channel (+0x0) through func_00567018 and returns 1;
   else returns 0. The two flag tests are one condition (separate early returns or a nested if
   lay the second failure out differently). */
#include "libstream/motion_platform.h"

extern "C" char D_00655290[];
extern "C" char D_0064D250[];
extern "C" s32 func_00567018(void *obj, s32 channel, void *buf, s32 len, s32 a4);

extern "C" s32 func_00556DC8(MotionPlatform *o, s32 *out) {
    s32 i;
    if (o->connected == 0 || o->ready == 0)
        return 0;
    for (i = 0; i < 6; i++)
        out[i] = o->values[i];
    func_00567018(D_00655290, o->id, D_0064D250, 4, 1);
    return 1;
}
