/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

extern "C" void func_00574C30(const char *format, ...);
extern "C" int func_00578618(int id);
extern "C" int func_005AEDE0(int id, void *arg);
extern "C" void func_005788B8(Thread *thread) {
    if (func_005AEDE0(func_00578618(thread->id), thread) == -1)
        func_00574C30("EE StartThread failed.");
}
