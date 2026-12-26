/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

extern "C" void func_00575228(StreamBufferState *o, const MemoryRange *buffer) {
    o->m30 = 1;
    o->m34 = func_00579CB8(*buffer, 4);
    unsigned b = o->m34.size;
    o->m40 = 0;
    o->m44 = o->m34.start;
    o->m48 = 0;
    o->m4C = o->m34.start + b;
    o->m50 = 0;
    o->m54 = 0;
    o->m3C = b;
}
