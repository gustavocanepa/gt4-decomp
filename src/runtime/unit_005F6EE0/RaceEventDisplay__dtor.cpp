#include "gt4/RaceEventDisplay.h"
typedef int s32;

extern void *RaceEventDisplay__vtable;
extern "C" void RaceDisplayObjectBase__dtor(void *, s32);
extern "C" void func_005C1628(void *);
struct VEntry_vcall_0 { short delta; short index; void (*fn)(void *, s32); };
static inline void vcall_0(char *o, s32 a0) {
    VEntry_vcall_0 *e = (VEntry_vcall_0 *)(*(char **)(o + 0x14) + 0x8);
    e->fn(o + e->delta, a0);
}

extern "C" void RaceEventDisplay__dtor(void *self, s32 deleteFlags) {
    ((struct RaceEventDisplay *)self)->unk14 = &RaceEventDisplay__vtable;
    if ((char *)self + 0x50 != 0) {
        char *p0 = (char *)self + 0xad0;
        while ((char *)self + 0x50 != p0) {
            p0 -= 0x150;
            vcall_0((char *)p0, 0x2);
        }
    }
    RaceDisplayObjectBase__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_005C1628(self);
    }
}
