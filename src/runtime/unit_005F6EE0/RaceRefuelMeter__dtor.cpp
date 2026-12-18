#include "gt4/RaceRefuelMeter.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceRefuelMeter__vtable;

extern "C" void RaceRefuelMeter__dtor(struct RaceRefuelMeter *self, int deleteFlags) {
    self->unk14 = &RaceRefuelMeter__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
