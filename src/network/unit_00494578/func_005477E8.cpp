/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

extern "C" Thread *D_0064C3C0;
extern "C" char D_0086C8E0[];
extern "C" void func_005477C8(void *arg);

extern "C" void func_005477E8(void)
{
    if (D_0064C3C0 == 0) {
        D_0064C3C0 = func_00575098(ThreadDescriptor(func_005477C8, D_0086C8E0), func_00578610(func_00578B50(3, 0)));
        func_005788B8(D_0064C3C0);
    }
}
