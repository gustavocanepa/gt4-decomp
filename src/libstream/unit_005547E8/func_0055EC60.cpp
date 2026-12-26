/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

extern volatile int D_00654A38;
extern Thread *D_00873EC0;
extern "C" void func_0055EB50(void *);
extern "C" void func_0055EC60(void) {
    D_00654A38 = 1;
    Thread *h = func_00575098(ThreadDescriptor(func_0055EB50, 0), func_00578610(func_00578B50(5, 0)));
    D_00873EC0 = h;
    func_005788B8(h);
}
