#include "types.h"

struct Obj;

extern "C" void mMagnifyActorHandle__destroy(void *arg0, int arg1);
extern "C" void mMagnifyActor__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_002BA248(struct Obj *arg0, f32 fparg0);
extern "C" void HFloat__dtor(void *arg0, int arg1);
extern "C" void hFloat__initHandleFromCast(void *arg0, void *arg1);
extern "C" float adhoc__readFloatAt0x10(struct Obj *arg0);

extern "C" void MMagnifyActor__set_period(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 s0 = arg3;

    if (arg2 > 0) {
        s32 buf0[4];
        s32 buf1[4];

        mMagnifyActor__initHandleFromCast(buf0, (void *)arg1);
        s32 *p1 = buf1;
        hFloat__initHandleFromCast(p1, (void *)s0);
        s32 base0 = buf0[0];
        f32 result = adhoc__readFloatAt0x10((struct Obj *)p1[0]);
        f32 zero = 0.0f;
        f32 v = 1.0f;
        if (result == zero) {
            v = zero;
        }
        func_002BA248((struct Obj *)base0, v);
        HFloat__dtor(p1, 2);
        mMagnifyActorHandle__destroy(buf0, 2);
    }
}
