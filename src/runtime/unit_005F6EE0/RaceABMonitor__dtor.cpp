#include "gt4/RaceABMonitor.h"
typedef int s32;

extern void *RaceABMonitor__vtable;
extern "C" void RaceDisplayObjectBase__dtor(void *, s32);
extern "C" void func_005C1628(void *);
struct VEntry_vcall_0 { short delta; short index; void (*fn)(void *, s32); };
static inline void vcall_0(char *o, s32 a0) {
    VEntry_vcall_0 *e = (VEntry_vcall_0 *)(*(char **)(o + 0x14) + 0x8);
    e->fn(o + e->delta, a0);
}

extern "C" void RaceABMonitor__dtor(void *self, s32 deleteFlags) {
    ((struct RaceABMonitor *)self)->unk14 = &RaceABMonitor__vtable;
    if ((char *)self + 0x20 != 0) {
        char *p0 = (char *)self + 0x80;
        while ((char *)self + 0x20 != p0) {
            p0 -= 0x30;
            vcall_0((char *)p0, 0x2);
        }
    }
    RaceDisplayObjectBase__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_005C1628(self);
    }
}
