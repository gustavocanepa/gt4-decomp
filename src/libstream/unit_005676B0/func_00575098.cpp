/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

extern "C" Thread *func_00575098(const ThreadDescriptor &callback, int priority) {
    return func_00578968(callback, StackDescriptor(0, 0).encoded(), priority);
}
