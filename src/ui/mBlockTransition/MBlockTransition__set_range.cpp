#include "types.h"

struct Obj;
struct S_0027B3E8;

extern "C" void mBlockTransitionHandle__destroy(void *arg0, int arg1);
extern "C" void mBlockTransition__initHandleFromCast(void *arg0);
extern "C" void ui__writeFloatAt0x24_0027B3E8(struct S_0027B3E8 *arg0, f32 arg1);
extern "C" void HFloat__dtor(void *arg0, int arg1);
extern "C" void hFloat__initHandleFromCast(void *arg0, void *arg1);
extern "C" float adhoc__readFloatAt0x10(struct Obj *arg0);

extern "C" void MBlockTransition__set_range(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 buf0[4];
    s32 buf1[4];

    s32 s0 = arg3;
    mBlockTransition__initHandleFromCast(buf0);
    s32 *p1 = buf1;
    hFloat__initHandleFromCast(p1, (void *)s0);
    s32 base0 = buf0[0];
    f32 result = adhoc__readFloatAt0x10((struct Obj *)p1[0]);
    ui__writeFloatAt0x24_0027B3E8((struct S_0027B3E8 *)base0, result);
    HFloat__dtor(p1, 2);
    mBlockTransitionHandle__destroy(buf0, 2);
}
