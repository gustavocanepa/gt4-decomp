#include "types.h"

struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

extern "C" void hFloat__initHandleFromCast(void *arg0, void *arg1);
extern "C" f32 adhoc__readFloatAt0x10(void *arg0);
extern "C" void HFloat__dtor(void *arg0, int arg1);
extern "C" void mColorObject__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_00203148(Vec4 *arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3);
extern "C" Vec4 *func_002030E8(Vec4 *arg0, Vec4 *arg1);
extern "C" void ui__destroyAndDeleteIfOwned(void *arg0, int arg1);
extern "C" void mColorObjectHandle__destroy(void *arg0, int arg1);

extern "C" void MColorObject__script_init(void *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf[4];
    Vec4 vec;
    f32 f20;
    f32 f21;
    f32 f22;
    f32 f23;
    s32 v;

    if (arg2 > 0) {
        f21 = 0x1p+0f;
        hFloat__initHandleFromCast(buf, arg3);
        f20 = f21;
        f23 = f20;
        f22 = adhoc__readFloatAt0x10((void *)buf[0]);
        HFloat__dtor(buf, 2);
        if (arg2 >= 2) {
            hFloat__initHandleFromCast(buf, (char *)arg3 + 0x4);
            f21 = adhoc__readFloatAt0x10((void *)buf[0]);
            HFloat__dtor(buf, 2);
        }
        if (arg2 >= 3) {
            hFloat__initHandleFromCast(buf, (char *)arg3 + 0x8);
            f23 = adhoc__readFloatAt0x10((void *)buf[0]);
            HFloat__dtor(buf, 2);
        }
        if (arg2 >= 4) {
            hFloat__initHandleFromCast(buf, (char *)arg3 + 0xC);
            f20 = adhoc__readFloatAt0x10((void *)buf[0]);
            HFloat__dtor(buf, 2);
        }
        mColorObject__initHandleFromCast(buf, arg1);
        v = buf[0];
        func_00203148(&vec, f22, f21, f23, f20);
        func_002030E8((Vec4 *)((char *)v + 0x10), &vec);
        ui__destroyAndDeleteIfOwned(&vec, 2);
        mColorObjectHandle__destroy(buf, 2);
    }
}
