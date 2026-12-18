#include "types.h"

struct Obj {
    s32 a;
    void *vtbl;
    f32 f;
};

extern char mFloatConst__vtable[];
extern "C" Obj *RefCounter__initWordAt0x0AndPointerAt0x4_00328420(Obj *);

extern "C" Obj *mFloatConst__structor_0(Obj *self, f32 f) {
    Obj *r = RefCounter__initWordAt0x0AndPointerAt0x4_00328420(self);
    self->vtbl = mFloatConst__vtable;
    self->f = f;
    return r;
}
