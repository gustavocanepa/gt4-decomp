#include "gt4/RaceTireWearDisplay.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceTireWearDisplay__vtable;

extern "C" void RaceTireWearDisplay__dtor(struct RaceTireWearDisplay *self, int deleteFlags) {
    self->unk14 = &RaceTireWearDisplay__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
