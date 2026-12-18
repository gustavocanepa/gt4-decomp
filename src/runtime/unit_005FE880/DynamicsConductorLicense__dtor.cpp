#include "gt4/DynamicsConductorLicense.h"
typedef int s32;

extern "C" void DynamicsConductor__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *DynamicsConductorLicense__vtable;

extern "C" void DynamicsConductorLicense__dtor(struct DynamicsConductorLicense *self, s32 deleteFlags) {
    self->unk10140 = &DynamicsConductorLicense__vtable;
    DynamicsConductor__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
