#include "gt4/RaceFuelMeter.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceFuelMeter__vtable;

extern "C" void RaceFuelMeter__dtor(struct RaceFuelMeter *self, int deleteFlags) {
    self->unk14 = &RaceFuelMeter__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
