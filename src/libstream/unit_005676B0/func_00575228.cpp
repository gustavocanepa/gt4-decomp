/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/thread.h"

struct Obj { char pad[0x30]; int m30; MemoryRange m34; unsigned m3C; int m40; char *m44; int m48; char *m4C; int m50, m54; };
extern "C" void func_00575228(Obj *o, const MemoryRange &buffer) {
    o->m30 = 1;
    o->m34 = func_00579CB8(buffer, 4);
    unsigned b = o->m34.size;
    o->m40 = 0;
    o->m44 = o->m34.start;
    o->m48 = 0;
    o->m4C = o->m34.start + b;
    o->m50 = 0;
    o->m54 = 0;
    o->m3C = b;
}
