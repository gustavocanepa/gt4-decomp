#include "types.h"

struct RefCounter;

struct Obj {
    char pad0[0xF8];
    s32 h;
    s32 h2;
};

extern "C" void IfWidget__structor_0(Obj *arg0, void *arg1);
extern "C" void hFunctionObjectHandle__initRetained(void *arg0, s32 *arg1);
extern "C" void hFunctionObjectHandle__destroy(void *arg0, int arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void mScaleBar__virtual_64(Obj *self, void *arg1) {
    s32 buf[4];
    s32 zero;
    s32 zero2;
    s32 *dst;
    s32 newVal;
    s32 oldVal;
    IfWidget__structor_0(self, arg1);
    zero = 0;
    hFunctionObjectHandle__initRetained(buf, &zero);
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
    hFunctionObjectHandle__destroy(buf, 2);
    zero2 = 0;
    hFunctionObjectHandle__initRetained(buf, &zero2);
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
    hFunctionObjectHandle__destroy(buf, 2);
}
