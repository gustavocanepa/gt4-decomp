#include "gt4/RacePriusHybridDisplay.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RacePriusHybridDisplay__vtable;

extern "C" void RacePriusHybridDisplay__dtor(struct RacePriusHybridDisplay *self, int deleteFlags) {
    self->unk14 = &RacePriusHybridDisplay__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
