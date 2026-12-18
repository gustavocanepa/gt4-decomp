#include "types.h"

struct Obj {
    char pad0[0xF4];
    s32 h;
};

extern "C" void hFunctionObjectHandle__initRetained(void *arg0, s32 *arg1);
extern "C" void hFunctionObjectHandle__destroy(void *arg0, int arg1);
extern "C" void IfWidget__structor_0(Obj *self);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void mSelectBox__virtual_64(Obj *self) {
    s32 buf[4];
    s32 zero;
    s32 *dst;
    s32 newVal;
    s32 oldVal;
    IfWidget__structor_0(self);
    zero = 0;
    hFunctionObjectHandle__initRetained(buf, &zero);
    dst = &self->h;
    if (dst != buf) {
        newVal = buf[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *dst;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *dst = newVal;
    }
    hFunctionObjectHandle__destroy(buf, 2);
}
