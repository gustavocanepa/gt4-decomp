#include "types.h"

struct RefCounter;

struct Obj {
    char pad0[0xBC];
    s32 unkBC;
    s32 h;
    s32 h2;
};

extern "C" void mTextFace__noOp(Obj *self);
extern "C" void RefHandle__initRetained_002106E0(void *arg0, s32 *arg1);
extern "C" void RefHandle__destroy_00210710(void *arg0, int arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void mImageFace__virtual_68(Obj *self) {
    s32 buf[4];
    s32 zero;
    s32 zero2;
    s32 *dst;
    s32 newVal;
    s32 oldVal;
    mTextFace__noOp(self);
    self->unkBC = 0;
    zero = 0;
    RefHandle__initRetained_002106E0(buf, &zero);
    dst = &self->h;
    if (dst != buf) {
        newVal = buf[0];
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *dst;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *dst = newVal;
    }
    RefHandle__destroy_00210710(buf, 2);
    zero2 = 0;
    RefHandle__initRetained_002106E0(buf, &zero2);
    dst = &self->h2;
    if (dst != buf) {
        newVal = buf[0];
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *dst;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *dst = newVal;
    }
    RefHandle__destroy_00210710(buf, 2);
}
