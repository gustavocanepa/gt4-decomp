#include "types.h"
extern char RaceLicenseDisplay__vtable[];
extern char RaceValueDisplayBase__vtable[];
extern "C" void RaceDisplay__dtor(void *, s32);
extern "C" void RaceTexturePanel__dtor(void *, s32);
extern "C" void RaceDisplayObjectBase__dtor(void *, s32);
extern "C" void func_005C1628(void *) throw();
struct VEntry_vcall_0 { short delta; short index; void (*fn)(void *, s32); };
static inline void vcall_0(char *o, s32 a0) {
    VEntry_vcall_0 *e = (VEntry_vcall_0 *)(*(char **)(o + 0x14) + 0x8);
    e->fn(o + e->delta, a0);
}
struct Lic { char pad[0x4360]; char s4360[0x1C]; };
extern "C" void RaceLicenseDisplay__dtor(char *self, s32 deleteFlags) {
    *(char **)self = RaceLicenseDisplay__vtable;
    RaceTexturePanel__dtor(self + 0x4360, 2);
    char *v = self + 0x42C8;
    *(char **)(v + 0x14) = RaceValueDisplayBase__vtable;
    RaceDisplayObjectBase__dtor(v, 0);
    if (self + 0x4080 != 0) {
        char *p0 = self + 0x423C;
        while (self + 0x4080 != p0) {
            p0 -= 0x94;
            vcall_0(p0, 2);
        }
    }
    if (self + 0x3F30 != 0) {
        char *p1 = self + 0x4080;
        while (self + 0x3F30 != p1) {
            p1 -= 0x70;
            vcall_0(p1, 2);
        }
    }
    RaceDisplay__dtor(self, 0);
    if ((deleteFlags & 1) != 0) {
        return func_005C1628(self);
    }
}
