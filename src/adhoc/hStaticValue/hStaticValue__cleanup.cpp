#include "types.h"

struct Obj {
    char pad0[0xC];
    s32 h;
};

extern "C" void RefHandle__initRetained_00309348(void *arg0, s32 *arg1);
extern "C" void RefHandle__destroy_00309378(void *arg0, int arg1);
extern "C" void RefCounter__cleanup(Obj *self);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void hStaticValue__cleanup(Obj *self) {
    s32 buf[4];
    s32 zero;
    s32 *dst;
    s32 newVal;
    s32 oldVal;
    RefCounter__cleanup(self);
    zero = 0;
    RefHandle__initRetained_00309348(buf, &zero);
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
    RefHandle__destroy_00309378(buf, 2);
}
