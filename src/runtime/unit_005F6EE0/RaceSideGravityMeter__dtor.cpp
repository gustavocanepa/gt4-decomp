#include "gt4/RaceSideGravityMeter.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceSideGravityMeter__vtable;

extern "C" void RaceSideGravityMeter__dtor(struct RaceSideGravityMeter *self, int deleteFlags) {
    self->unk14_pvoid = &RaceSideGravityMeter__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
