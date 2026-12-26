/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"
#include "libstream/thread.h"

struct Self1CA7B0 {
    char pad0[0x3C];
    volatile s32 f3c;
    volatile float f40;
    volatile s32 f44;
    s32 f48;
    s32 f4c;
    s32 f50;
    s32 f54;
};

extern "C" s32 func_001CA878(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern char D_00693F50[];
extern "C" void func_001CA4B8(void *);

extern "C" s32 func_001CA7B0(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Self1CA7B0 *self = (Self1CA7B0 *)arg0;
    if (self->f54 == 0) {
        return (s32)D_00693F50;
    }
    s32 r = func_001CA878(arg0, arg1, arg2, arg3);
    if (r != 0) {
        return r;
    }
    self->f48 = arg3;
    self->f4c = arg1;
    self->f50 = arg2;
    ThreadDescriptor callback(func_001CA4B8, arg0);
    StackDescriptor stack(0, 0x4000);
    Thread *t = func_00578968(callback, stack.encoded(), 0);
    t->detached = 1;
    self->f3c = 1;
    self->f40 = 0.0f;
    self->f44 = 0;
    func_005788B8(t);
    return 0;
}
