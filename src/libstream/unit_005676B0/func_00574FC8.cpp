/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

Thread::Thread(int detachedState) : detached(detachedState), ownsStack(0) {
}
