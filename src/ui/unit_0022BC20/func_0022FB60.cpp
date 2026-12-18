#include "types.h"

struct Obj {
    char pad0[0x6D8];
    s32 h;
};

extern "C" void mTransitionHandle__initRetained(void *arg0, s32 *arg1);
extern "C" void mTransitionHandle__destroy(void *arg0, int arg1);
extern "C" void func_0022F6A0(Obj *self);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void func_0022FB60(Obj *self) {
    s32 buf[4];
    s32 zero;
    s32 *dst;
    s32 newVal;
    s32 oldVal;
    func_0022F6A0(self);
    zero = 0;
    mTransitionHandle__initRetained(buf, &zero);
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
    mTransitionHandle__destroy(buf, 2);
}
