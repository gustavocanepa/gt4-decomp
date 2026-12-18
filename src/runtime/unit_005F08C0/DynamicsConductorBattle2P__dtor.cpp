#include "gt4/DynamicsConductorBattle2P.h"
typedef int s32;

extern "C" void DynamicsConductor__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *DynamicsConductorBattle2P__vtable;

extern "C" void DynamicsConductorBattle2P__dtor(struct DynamicsConductorBattle2P *self, s32 deleteFlags) {
    self->unk10140 = &DynamicsConductorBattle2P__vtable;
    DynamicsConductor__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
