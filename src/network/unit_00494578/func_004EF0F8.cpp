/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"
#include "libstream/thread.h"

extern "C" {
int func_004EEFE8(void *dev, s32 mode);
void func_004EF258(void *);
}

extern "C" s32 func_004EF0F8(void *arg0, s32 arg1) {
    s32 r = func_004EEFE8(arg0, arg1);
    if (r != 0) {
        Thread *t = func_00575098(ThreadDescriptor(func_004EF258, arg0), func_00578610(func_00578B50(3, 0)));
        t->detached = 1;
        func_005788B8(t);
        return 1;
    }
    return r;
}
