#include "gt4/RaceSteeringDisplay.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceSteeringDisplay__vtable;

extern "C" void RaceSteeringDisplay__dtor(struct RaceSteeringDisplay *self, int deleteFlags) {
    self->unk14 = &RaceSteeringDisplay__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
