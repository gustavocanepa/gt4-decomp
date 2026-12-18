#include "types.h"

struct VEntry_60 { s16 delta; s16 index; f32 (*fn)(void *); };
struct VObj_60 { char pad0[4]; VEntry_60 *vtbl; };
static inline f32 vcall_60(char *o) {
    VEntry_60 *e = &((VObj_60 *)o)->vtbl[12];
    return e->fn(o + e->delta);
}

extern "C" void mScaleBar__initHandleFromCast(void *arg0, void *arg1);
extern "C" f32 ui__readFloatAt0xD8(s32 arg0);
extern "C" s32 func_00239048(s32 arg0, f32 fparg0);
extern "C" void mScaleBarHandle__destroy(void *arg0, int arg1);

extern "C" void MScaleBar__incValue(s32 arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    f32 f;
    mScaleBar__initHandleFromCast(buf0, arg1);
    f = ui__readFloatAt0xD8(buf0[0]);
    if (arg2 > 0) {
        f = vcall_60((char *)(*(s32 *)(char *)arg3));
    }
    func_00239048(buf0[0], f);
    mScaleBarHandle__destroy(buf0, 2);
}
