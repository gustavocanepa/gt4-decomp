#include "types.h"

struct Obj;
struct Struct_0020C290;

extern "C" void mButtonActorHandle__destroy(void *arg0, int arg1);
extern "C" void mButtonActor__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_0027E8D0(struct Struct_0020C290 *arg0, f32 fparg0);
extern "C" void HFloat__dtor(void *arg0, int arg1);
extern "C" void hFloat__initHandleFromCast(void *arg0, void *arg1);
extern "C" float adhoc__readFloatAt0x10(struct Obj *arg0);

extern "C" void MButtonActor__set_period(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 s0 = arg3;

    if (arg2 > 0) {
        s32 buf0[4];
        s32 buf1[4];

        mButtonActor__initHandleFromCast(buf0, (void *)arg1);
        s32 *p1 = buf1;
        hFloat__initHandleFromCast(p1, (void *)s0);
        s32 base0 = buf0[0];
        f32 result = adhoc__readFloatAt0x10((struct Obj *)p1[0]);
        func_0027E8D0((struct Struct_0020C290 *)base0, result);
        HFloat__dtor(p1, 2);
        mButtonActorHandle__destroy(buf0, 2);
    }
}
