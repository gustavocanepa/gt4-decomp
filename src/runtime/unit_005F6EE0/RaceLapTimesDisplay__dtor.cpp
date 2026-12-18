#include "gt4/RaceLapTimesDisplay.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceLapTimesDisplay__vtable;

extern "C" void RaceLapTimesDisplay__dtor(struct RaceLapTimesDisplay *self, int deleteFlags) {
    self->unk14 = &RaceLapTimesDisplay__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
