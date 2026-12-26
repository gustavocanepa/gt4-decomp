/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"
#include "libstream/thread.h"

struct Obj {
    char pad0[0x694];
    s32 unk694;
    char pad698[0x6E0 - 0x698];
    Thread *thread;
};

extern "C" void func_001D25F0(void *);
extern "C" void func_001D2610(Obj *self, s32 value);

extern "C" void func_001D2650(Obj *self) {
    self->thread = func_00575098(ThreadDescriptor(func_001D25F0, self), 0);
    self->unk694 = 0;
    func_001D2610(self, 5);
    func_005788B8(self->thread);
}
