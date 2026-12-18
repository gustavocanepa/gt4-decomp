#include "gt4/RaceShiftTimingLampDisplay.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceShiftTimingLampDisplay__vtable;

extern "C" void RaceShiftTimingLampDisplay__dtor(struct RaceShiftTimingLampDisplay *self, int deleteFlags) {
    self->unk14 = &RaceShiftTimingLampDisplay__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
