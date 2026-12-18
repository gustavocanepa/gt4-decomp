#include "types.h"

struct Obj {
    char pad0[0xC];
    s32 h;
};

extern "C" void func_002F41E0(void *arg0, s32 *arg1);
extern "C" void func_002F4210(void *arg0, int arg1);
extern "C" void RefCounter__cleanup(Obj *self);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void hScriptFunction__cleanup(Obj *self) {
    s32 buf[4];
    s32 zero;
    s32 *dst;
    s32 newVal;
    s32 oldVal;
    RefCounter__cleanup(self);
    zero = 0;
    func_002F41E0(buf, &zero);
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
    func_002F4210(buf, 2);
}
