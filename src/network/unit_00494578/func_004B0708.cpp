/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

extern Thread *D_006318C0, *D_006318C4;
extern char D_006318D0[];
extern "C" void func_004B0210(void *);
extern "C" void func_004B0230(void *);
extern "C" void func_004B0708() {
    if (!D_006318C0) {
        Thread *p = func_00578968(ThreadDescriptor(func_004B0210, 0), StackDescriptor(0, 0x2800).encoded(),
                                  func_00578610(func_00578B50(1, 1)));
        D_006318C0 = p;
        p->callback.arg = D_006318D0;
        func_005788B8(D_006318C0);
    }
    if (!D_006318C4) {
        Thread *p = func_00575098(ThreadDescriptor(func_004B0230, 0), func_00578610(func_00578B50(3, -1)));
        D_006318C4 = p;
        p->callback.arg = D_006318D0;
        func_005788B8(D_006318C4);
    }
}
