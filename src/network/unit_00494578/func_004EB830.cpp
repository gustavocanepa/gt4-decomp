/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"
#include "libstream/thread.h"

extern "C" void func_004EB7D0(void *);

extern "C" void func_004EB830(void *arg0)
{
    Thread *o = func_00575098(ThreadDescriptor(func_004EB7D0, arg0),
                              func_00578610(func_00578B50(3, ((s32 *)arg0)[1])));
    o->detached = 1;
    func_005788B8(o);
}
