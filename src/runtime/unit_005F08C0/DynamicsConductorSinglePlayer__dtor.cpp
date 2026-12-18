#include "gt4/DynamicsConductorSinglePlayer.h"
typedef int s32;

extern "C" void DynamicsConductor__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *DynamicsConductorSinglePlayer__vtable;

extern "C" void DynamicsConductorSinglePlayer__dtor(struct DynamicsConductorSinglePlayer *self, s32 deleteFlags) {
    self->unk10140 = &DynamicsConductorSinglePlayer__vtable;
    DynamicsConductor__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
