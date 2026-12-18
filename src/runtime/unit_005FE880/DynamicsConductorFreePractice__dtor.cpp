#include "gt4/DynamicsConductorFreePractice.h"
typedef int s32;

extern "C" void DynamicsConductor__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *DynamicsConductorFreePractice__vtable;

extern "C" void DynamicsConductorFreePractice__dtor(struct DynamicsConductorFreePractice *self, s32 deleteFlags) {
    self->unk10140 = &DynamicsConductorFreePractice__vtable;
    DynamicsConductor__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
