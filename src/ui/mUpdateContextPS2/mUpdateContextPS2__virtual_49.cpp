/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

extern "C" void func_00213B68(void *);
extern Thread *D_00619030;
extern "C" void mUpdateContextPS2__virtual_49(char *self, void *stack, unsigned stackSize) {
    *(int *)(self + 0xE4) = 0;
    Thread *r = func_00578968(ThreadDescriptor(func_00213B68, self), StackDescriptor(stack, stackSize).encoded(),
                              func_00578610(func_00578B50(1, 1)));
    D_00619030 = r;
    func_005788B8(r);
}
