#include "gt4/RaceShiftPositionDisplay.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceShiftPositionDisplay__vtable;

extern "C" void RaceShiftPositionDisplay__dtor(struct RaceShiftPositionDisplay *self, int deleteFlags) {
    self->unk14 = &RaceShiftPositionDisplay__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
