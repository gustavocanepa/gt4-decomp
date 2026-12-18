#include "gt4/RaceSuggestedGearDisplay.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceSuggestedGearDisplay__vtable;

extern "C" void RaceSuggestedGearDisplay__dtor(struct RaceSuggestedGearDisplay *self, int deleteFlags) {
    self->unk14 = &RaceSuggestedGearDisplay__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
