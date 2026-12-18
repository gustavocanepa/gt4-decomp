#include "types.h"

struct Target {
    char pad0[0x50];
    f32 value;
};

struct Handle {
    Target *obj;
    char pad4[0xC];
};

struct Val {
    s32 v;
    char pad4[0xC];
};

extern "C" void mCarModel__initHandleFromCast(Handle *h);
extern "C" void mCarModelHandle__destroy(Handle *h, s32 flags);
extern "C" void hFloat__initHandleFromCast(Val *v, s32 src);
extern "C" f32 adhoc__readFloatAt0x10(s32 v);
extern "C" void HFloat__dtor(Val *v, s32 flags);

extern "C" void MCarModel__set_alpha(s32 a0, s32 a1, s32 a2, s32 argv) {
    Handle h;
    mCarModel__initHandleFromCast(&h);
    Target *t = h.obj;
    {
        Val v;
        Val *pv = &v;
        hFloat__initHandleFromCast(pv, argv);
        t->value = adhoc__readFloatAt0x10(pv->v);
        HFloat__dtor(pv, 2);
    }
    mCarModelHandle__destroy(&h, 2);
}
